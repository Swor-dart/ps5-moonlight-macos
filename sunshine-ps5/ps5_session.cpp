#include "ps5_session.hpp"
#include "ps5_wake.hpp"

#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <mutex>
#include <optional>
#include <string>
#include <system_error>
#include <thread>

#include <chiaki/session.h>

namespace ps5_input {
namespace {
enum class Phase { waking, connecting, ready, ended };
enum class Press { wait_for_release, idle, pending };

using Clock = std::chrono::steady_clock;
constexpr auto no_deadline = Clock::time_point::max();
constexpr auto shortcut_hold = std::chrono::seconds{1};
constexpr auto button_pulse = std::chrono::milliseconds{100};
constexpr uint32_t options_button = CHIAKI_CONTROLLER_BUTTON_OPTIONS;
constexpr uint32_t ps_button = CHIAKI_CONTROLLER_BUTTON_PS;
constexpr uint32_t touchpad_button = CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
constexpr uint32_t l3_button = CHIAKI_CONTROLLER_BUTTON_L3;

void log_event(const char *format, ...) {
    const auto now = std::time(nullptr);
    std::tm local{};
    char timestamp[32] = "time unavailable";
    if (localtime_r(&now, &local))
        std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%S%z", &local);
    char message[200];
    va_list arguments;
    va_start(arguments, format);
    std::vsnprintf(message, sizeof(message), format, arguments);
    va_end(arguments);
    std::fprintf(stderr, "[%s] PS5 %s\n", timestamp, message);
}

bool decode_key(const char *text, void *out, size_t size) {
    if (std::strlen(text) != size * 2) return false;
    auto digit = [](char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    auto *bytes = static_cast<unsigned char *>(out);
    for (size_t i = 0; i < size; ++i) {
        int high = digit(text[2*i]), low = digit(text[2*i+1]);
        if (high < 0 || low < 0) return false;
        bytes[i] = static_cast<unsigned char>((high << 4) | low);
    }
    return true;
}

// Private file: console IPv4, registration key, morning key, one field per line.
// Credentials stay out of command lines and Sunshine logs.
bool read_profile(ChiakiConnectInfo &info, std::array<char, INET_ADDRSTRLEN> &host) {
    const char *path = std::getenv("SUNSHINE_PS5_PROFILE");
    std::string default_path;
    if (!path || !*path) {
        const char *home = std::getenv("HOME");
        if (!home || !*home) return false;
        default_path = std::string(home) + "/.config/sunshine-ps5/console.profile";
        path = default_path.c_str();
    }
    int fd = open(path, O_RDONLY | O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK);
    if (fd < 0) return false;
    struct stat st{};
    bool valid = fstat(fd, &st) == 0 && S_ISREG(st.st_mode) &&
                 st.st_uid == geteuid() && !(st.st_mode & 0077);
    FILE *f = fdopen(fd, "r");
    if (!f) { close(fd); return false; }
    char ip[32]{}, reg[40]{}, morning[40]{};
    auto line = [f](char *dst, int cap) {
        if (!fgets(dst, cap, f)) return false;
        dst[strcspn(dst, "\r\n")] = 0;
        return true;
    };
    in_addr addr{};
    valid = valid && line(ip, sizeof(ip)) && line(reg, sizeof(reg)) &&
            line(morning, sizeof(morning)) && fgetc(f) == EOF && !ferror(f) &&
            inet_pton(AF_INET, ip, &addr) == 1 &&
            inet_ntop(AF_INET, &addr, host.data(), host.size()) &&
            decode_key(reg, info.regist_key, sizeof(info.regist_key)) &&
            decode_key(morning, info.morning, sizeof(info.morning));
    fclose(f);
    return valid;
}

void log_connection_stage(ChiakiLogLevel, const char *message, void *) {
    // libchiaki also logs protocol payloads. Emit only these fixed status messages.
    constexpr char init_ack[] = "Takion received init ack with remote tag ";
    if (std::strncmp(message, init_ack, sizeof(init_ack) - 1) == 0) {
        log_event("link: Takion received init ack");
        return;
    }
    static constexpr const char *stages[] = {
        "Senkusha completed successfully",
        "Senkusha connect timeout",
        "Senkusha failed, but we still try to connect with fallback values",
        "Takion failed to send init",
        "Takion failed to receive init ack",
        "Takion failed to send cookie",
        "Takion failed to receive cookie ack",
        "Takion received cookie ack",
        "StreamConnection connect failed",
        "StreamConnection Takion connect failed",
        "StreamConnection sending big",
        "StreamConnection bang receive timeout",
        "StreamConnection successfully received bang",
        "StreamConnection streaminfo receive timeout",
        "StreamConnection successfully received streaminfo",
        "StreamConnection failed to start Feedback Sender",
    };
    for (const char *stage : stages) {
        if (std::strcmp(message, stage) == 0) {
            log_event("link: %s", stage);
            return;
        }
    }
}

// Sunshine may have several clients. A PS5 session owns exactly one controller.
class Backend {
public:
    std::mutex mutex;
    int owner = -1;
    std::atomic<Phase> phase{Phase::ended};
    ChiakiSession session{};
    ChiakiLog log{};
    bool session_started = false;
    std::optional<ChiakiConnectInfo> waking;
    Clock::time_point wake_due = no_deadline;
    Clock::time_point wake_until = no_deadline;
    Clock::time_point attach_started{};
    std::array<char, INET_ADDRSTRLEN> host{};

    ChiakiControllerState latest{};
    Press menu = Press::wait_for_release;
    Clock::time_point hold_due = no_deadline;
    Clock::time_point pulse_due = no_deadline;
    Clock::time_point touchpad_due = no_deadline;
    uint32_t pulse = 0;
    bool l3_was_down = false;
    bool l3_consumed = false;
    std::condition_variable timer_changed;
    std::thread timer;
    bool timer_stopping = false;
    bool timer_unavailable = false;

    ~Backend() {
        {
            std::lock_guard lock(mutex);
            timer_stopping = true;
            timer_changed.notify_one();
        }
        if (timer.joinable()) timer.join();
        close_session();
    }

    void start_timer() {
        if (timer.joinable() || timer_unavailable) return;
        try {
            timer = std::thread([this] { run_timer(); });
        } catch (const std::system_error &) {
            timer_unavailable = true;
            log_event("controller: could not start shortcut timer; forwarding physical buttons");
        }
    }

    void send_state() {
        auto report = latest;
        report.buttons |= pulse;
        if (touchpad_due != no_deadline) report.buttons |= touchpad_button;
        chiaki_session_set_controller_state(&session, &report);
    }

    void start_pulse(uint32_t button, Clock::time_point now) {
        if (pulse == button) {
            // Record a release between two rapid taps that overlap the pulse.
            pulse = 0;
            send_state();
        }
        pulse = button;
        pulse_due = now + button_pulse;
    }

    void advance_shortcuts(Clock::time_point now) {
        if (pulse_due <= now) {
            pulse = 0;
            pulse_due = no_deadline;
        }
        if (touchpad_due <= now) touchpad_due = no_deadline;
        if (hold_due <= now) {
            hold_due = no_deadline;
            menu = Press::wait_for_release;
            log_event("controller: PS shortcut triggered");
            start_pulse(ps_button, now);
        }
    }

    Clock::time_point next_deadline() const {
        return std::min({hold_due, pulse_due, touchpad_due, wake_due});
    }

    bool start_session(ChiakiConnectInfo &info) {
        const auto init_result = chiaki_session_init(&session, &info, &log);
        if (init_result != CHIAKI_ERR_SUCCESS) {
            log_event("controller session initialization failed (%d)", int(init_result));
            return false;
        }
        phase.store(Phase::connecting);
        chiaki_session_set_event_cb(&session, Backend::event, this);
        log_event("controller session connecting");
        const auto start_result = chiaki_session_start(&session);
        if (start_result != CHIAKI_ERR_SUCCESS) {
            log_event("controller session start failed (%d)", int(start_result));
            chiaki_session_fini(&session);
            phase.store(Phase::ended);
            return false;
        }
        session_started = true;
        return true;
    }

    void advance_wakeup(Clock::time_point now) {
        if (console_power(host.data()) == ConsolePower::ready) {
            log_event("wake: console ready; starting controller session");
            if (!start_session(*waking)) {
                phase.store(Phase::ended);
            }
        } else if (now < wake_until) {
            wake_due = Clock::now() + std::chrono::milliseconds{500};
            return;
        } else {
            phase.store(Phase::ended);
            log_event("wake: timed out waiting for console");
        }
        waking.reset();
        wake_due = no_deadline;
    }

    void run_timer() {
        std::unique_lock lock(mutex);
        while (!timer_stopping) {
            auto deadline = next_deadline();
            if (deadline == no_deadline) {
                timer_changed.wait(lock);
            } else if (timer_changed.wait_until(lock, deadline) == std::cv_status::timeout) {
                const auto now = Clock::now();
                if (next_deadline() > now) continue;
                if (wake_due <= now) {
                    advance_wakeup(now);
                    continue;
                }
                if (phase.load() != Phase::ready) {
                    reset_shortcuts();
                    continue;
                }
                advance_shortcuts(now);
                send_state();
            }
        }
    }

    void reset_shortcuts() {
        chiaki_controller_state_set_idle(&latest);
        // A held button from the last session must be released before it can start a gesture.
        menu = Press::wait_for_release;
        hold_due = pulse_due = touchpad_due = no_deadline;
        pulse = 0;
        l3_was_down = l3_consumed = false;
        timer_changed.notify_one();
    }

    static void event(ChiakiEvent *ev, void *context) {
        if (ev->type != CHIAKI_EVENT_CONNECTED && ev->type != CHIAKI_EVENT_QUIT) return;
        auto &self = *static_cast<Backend *>(context);
        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - self.attach_started);
        if (ev->type == CHIAKI_EVENT_CONNECTED) {
            self.phase.store(Phase::ready);
            log_event("controller session connected (attach +%lld ms)", static_cast<long long>(elapsed.count()));
        } else {
            self.phase.store(Phase::ended);
            log_event("controller session ended (reason %d, attach +%lld ms)", int(ev->quit.reason), static_cast<long long>(elapsed.count()));
        }
    }

    void close_session() {
        if (owner < 0) return;
        reset_shortcuts();
        if (waking) log_event("wake: waiting cancelled on controller detach");
        waking.reset();
        wake_due = no_deadline;
        if (session_started) {
            if (phase.load() == Phase::ready) {
                const auto result = chiaki_session_set_controller_state(&session, &latest);
                log_event("controller: neutral state submitted on detach (result %d)", int(result));
            }
            chiaki_session_stop(&session);
            chiaki_session_join(&session);
            chiaki_session_fini(&session);
            session_started = false;
        }
        phase.store(Phase::ended);
        owner = -1;
    }
};

Backend &backend() {
    static Backend instance;
    return instance;
}
}

int attach(int slot) {
    auto &b = backend();
    std::lock_guard lock(b.mutex);
    if (slot < 0) return -1;
    if (b.owner >= 0 && b.owner != slot) {
        log_event("controller: slot %d refused; slot %d owns the session", slot, b.owner);
        return -1;
    }
    if (b.owner == slot) {
        if (b.phase.load() != Phase::ended) return 0;
        b.close_session();
    }
    b.attach_started = Clock::now();
    log_event("controller: attach slot %d", slot);
    ChiakiConnectInfo info{};
    if (!read_profile(info, b.host)) {
        log_event("controller needs a private registered host profile");
        return -1;
    }
    static const auto init_result = chiaki_lib_init();
    if (init_result != CHIAKI_ERR_SUCCESS) {
        log_event("controller: libchiaki initialization failed (%d)", int(init_result));
        return -1;
    }
    info.host = b.host.data();
    info.ps5 = true;
    info.audio_video_disabled = CHIAKI_AUDIO_VIDEO_DISABLED;
    chiaki_connect_video_profile_preset(&info.video_profile, CHIAKI_VIDEO_RESOLUTION_PRESET_1080p, CHIAKI_VIDEO_FPS_PRESET_30);
    chiaki_log_init(&b.log, CHIAKI_LOG_INFO | CHIAKI_LOG_WARNING | CHIAKI_LOG_ERROR, log_connection_stage, nullptr);
    const auto power = console_power(b.host.data());
    if (power == ConsolePower::standby) {
        b.start_timer();
        if (b.timer_unavailable || !wake_console(info, b.log)) {
            log_event("wake: could not send wake request");
            return -1;
        }
        log_event("wake: standby detected and wake request sent");
        b.waking = info;
        b.phase.store(Phase::waking);
        b.wake_due = Clock::now() + std::chrono::milliseconds{500};
        b.wake_until = Clock::now() + std::chrono::seconds{25};
        b.timer_changed.notify_one();
    } else {
        log_event("controller: console %s before connecting", power == ConsolePower::ready ? "ready" : "power unknown");
        if (!b.start_session(info)) return -1;
    }
    b.owner = slot;
    return 0;
}

bool owns(int slot) {
    auto &b = backend();
    std::lock_guard lock(b.mutex);
    return slot >= 0 && slot == b.owner;
}

void submit(int slot, ChiakiControllerState state) {
    auto &b = backend();
    std::lock_guard lock(b.mutex);
    if (slot < 0 || slot != b.owner) return;
    const bool options_down = state.buttons & options_button;
    const bool l3_down = state.buttons & l3_button;
    const auto phase = b.phase.load();
    if (phase != Phase::ready) {
        if (phase == Phase::connecting || phase == Phase::waking) {
            b.menu = options_down ? Press::wait_for_release : Press::idle;
            b.l3_was_down = l3_down;
        }
        return;
    }

    if (options_down && b.menu == Press::idle) b.start_timer();
    if (b.timer_unavailable) {
        chiaki_session_set_controller_state(&b.session, &state);
        return;
    }

    const auto old_deadline = b.next_deadline();
    const bool native_touchpad_down = b.latest.buttons & touchpad_button;
    state.buttons &= ~options_button;
    if (b.l3_consumed && l3_down) state.buttons &= ~l3_button;
    b.latest = state;
    const auto now = Clock::now();
    b.advance_shortcuts(now);
    if (!native_touchpad_down && (state.buttons & touchpad_button))
        log_event("controller: native touchpad pressed");

    if (options_down) {
        if (b.menu == Press::pending && l3_down && !b.l3_was_down) {
            b.hold_due = no_deadline;
            b.menu = Press::wait_for_release;
            b.l3_consumed = true;
            b.latest.buttons &= ~l3_button;
            log_event("controller: touchpad shortcut triggered");
            if (b.touchpad_due != no_deadline) {
                b.touchpad_due = no_deadline;
                b.send_state();
            }
            b.touchpad_due = now + button_pulse;
        } else if (b.menu == Press::idle) {
            b.menu = Press::pending;
            b.hold_due = now + shortcut_hold;
        }
    } else {
        if (b.menu == Press::pending) {
            b.hold_due = no_deadline;
            b.start_pulse(options_button, now);
        }
        b.menu = Press::idle;
    }
    if (!l3_down) b.l3_consumed = false;
    b.l3_was_down = l3_down;

    b.send_state();
    if (b.next_deadline() != old_deadline) b.timer_changed.notify_one();
}

void detach(int slot) {
    auto &b = backend();
    std::lock_guard lock(b.mutex);
    if (slot >= 0 && slot == b.owner) b.close_session();
}
}
