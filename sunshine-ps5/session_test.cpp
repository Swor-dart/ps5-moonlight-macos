// Offline lifecycle regression. Link this with ps5_session.cpp instead of libchiaki.
#include "ps5_session.hpp"
#include "ps5_wake.hpp"

#include <chiaki/session.h>
#include <atomic>
#include <cassert>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <vector>
#include <thread>
#include <sys/stat.h>
#include <unistd.h>

static ChiakiSession *active;
static unsigned stops, joins, finishes;
static bool fail_start;
static std::atomic<unsigned> session_starts{0};
static std::atomic<unsigned> wake_requests{0};
static std::atomic<ps5_input::ConsolePower> fake_power{ps5_input::ConsolePower::ready};
static bool fail_wake = false;

namespace ps5_input {
ConsolePower console_power(const char *host) {
    assert(!strcmp(host, "192.0.2.1"));
    return fake_power.load();
}
bool wake_console(const ChiakiConnectInfo &info, ChiakiLog &) {
    assert(!strcmp(info.host, "192.0.2.1"));
    assert(info.regist_key[0] == 0x11);
    ++wake_requests;
    return !fail_wake;
}
}

static std::mutex report_mutex;
static std::condition_variable report_changed;
static std::vector<ChiakiControllerState> history;

using namespace std::chrono_literals;
constexpr uint32_t options = CHIAKI_CONTROLLER_BUTTON_OPTIONS;
constexpr uint32_t ps = CHIAKI_CONTROLLER_BUTTON_PS;
constexpr uint32_t menu_buttons = options | ps;
constexpr uint32_t l3 = CHIAKI_CONTROLLER_BUTTON_L3;
constexpr uint32_t touchpad = CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;

static size_t report_index() {
    std::lock_guard lock(report_mutex);
    return history.size();
}

static ChiakiControllerState last_report() {
    std::lock_guard lock(report_mutex);
    return history.back();
}

static bool wait_for_button_state(size_t start, uint32_t buttons, std::chrono::milliseconds timeout,
                                  uint32_t mask = menu_buttons) {
    std::unique_lock lock(report_mutex);
    return report_changed.wait_for(lock, timeout, [&] {
        for (size_t i = start; i < history.size(); ++i) {
            if ((history[i].buttons & mask) == buttons) return true;
        }
        return false;
    });
}

static bool wait_for_menu_idle() {
    std::unique_lock lock(report_mutex);
    return report_changed.wait_for(lock, 500ms, [] {
        return !history.empty() && !(history.back().buttons & menu_buttons);
    });
}

static std::vector<uint32_t> menu_changes(size_t start) {
    std::lock_guard lock(report_mutex);
    std::vector<uint32_t> changes;
    uint32_t previous = start ? history[start - 1].buttons & menu_buttons : 0;
    for (size_t i = start; i < history.size(); ++i) {
        uint32_t buttons = history[i].buttons & menu_buttons;
        if (buttons != previous) changes.push_back(buttons);
        previous = buttons;
    }
    return changes;
}
static void signal_event(ChiakiEventType type) {
    ChiakiEvent event{};
    event.type = type;
    active->event_cb(&event, active->event_cb_user);
}

extern "C" {
ChiakiErrorCode chiaki_lib_init() { return CHIAKI_ERR_SUCCESS; }
void chiaki_log_init(ChiakiLog *, uint32_t, ChiakiLogCb callback, void *context) {
    if (session_starts == 0) {
        callback(CHIAKI_LOG_INFO, "Takion received init ack with remote tag synthetic-tag", context);
        callback(CHIAKI_LOG_INFO, "unlisted synthetic payload", context);
    }
}
void chiaki_connect_video_profile_preset(ChiakiConnectVideoProfile *, ChiakiVideoResolutionPreset, ChiakiVideoFPSPreset) {}
ChiakiErrorCode chiaki_session_init(ChiakiSession *s, ChiakiConnectInfo *cfg, ChiakiLog *) {
    assert(cfg->ps5 && cfg->audio_video_disabled == CHIAKI_AUDIO_VIDEO_DISABLED);
    assert(!strcmp(cfg->host, "192.0.2.1"));
    assert(cfg->regist_key[0] == 0x11 && cfg->morning[15] == 0x22);
    assert(active == nullptr);
    active = s;
    return CHIAKI_ERR_SUCCESS;
}
ChiakiErrorCode chiaki_session_start(ChiakiSession *) {
    ++session_starts;
    return fail_start ? CHIAKI_ERR_THREAD : CHIAKI_ERR_SUCCESS;
}
ChiakiErrorCode chiaki_session_stop(ChiakiSession *) { ++stops; return CHIAKI_ERR_SUCCESS; }
ChiakiErrorCode chiaki_session_join(ChiakiSession *) { ++joins; return CHIAKI_ERR_SUCCESS; }
void chiaki_session_fini(ChiakiSession *) { ++finishes; active = nullptr; }
ChiakiErrorCode chiaki_session_set_controller_state(ChiakiSession *, ChiakiControllerState *s) {
    std::lock_guard lock(report_mutex);
    history.push_back(*s);
    report_changed.notify_one();
    return CHIAKI_ERR_SUCCESS;
}
void chiaki_controller_state_set_idle(ChiakiControllerState *s) { *s = {}; }
}

static void test_menu_button() {
    constexpr int slot = 2;
    ChiakiControllerState neutral{};
    ChiakiControllerState menu{};
    menu.buttons = options;
    ChiakiControllerState menu_and_right = menu;
    menu_and_right.buttons |= CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT;
    menu_and_right.left_x = 1234;

    assert(ps5_input::attach(slot) == 0);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::submit(slot, neutral);

    // Short press is deferred to release, then released even without more client packets.
    auto start = report_index();
    ps5_input::submit(slot, menu);
    assert(menu_changes(start).empty());
    ps5_input::submit(slot, neutral);
    assert(wait_for_button_state(start, options, 500ms));
    assert(wait_for_button_state(start + 2, 0, 500ms));
    assert((menu_changes(start) == std::vector<uint32_t>{options, 0}));

    // Fast taps still submit distinct edges.
    start = report_index();
    ps5_input::submit(slot, menu);
    ps5_input::submit(slot, neutral);
    ps5_input::submit(slot, menu);
    ps5_input::submit(slot, neutral);
    assert(wait_for_menu_idle());
    assert((menu_changes(start) == std::vector<uint32_t>{options, 0, options, 0}));

    // The PS pulse starts while held, preserves other input, and does not repeat.
    start = report_index();
    ps5_input::submit(slot, menu_and_right);
    assert(!wait_for_button_state(start, ps, 200ms));
    // The initial hold report had no menu buttons, so the next report is the timed PS pulse.
    assert(wait_for_button_state(start + 1, ps, 1500ms));
    {
        std::lock_guard lock(report_mutex);
        const auto &state = history[start + 1];
        assert(state.buttons == (ps | CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT));
        assert(state.left_x == 1234);
    }
    assert(wait_for_menu_idle());
    const auto after_pulse = report_index();
    ps5_input::submit(slot, menu);
    assert(!wait_for_button_state(after_pulse, ps, 1100ms));
    ps5_input::submit(slot, neutral);
    assert((menu_changes(start) == std::vector<uint32_t>{ps, 0}));

    // Native PS reports go through unchanged.
    ChiakiControllerState native_ps{};
    native_ps.buttons = ps;
    start = report_index();
    ps5_input::submit(slot, native_ps);
    ps5_input::submit(slot, neutral);
    assert((menu_changes(start) == std::vector<uint32_t>{ps, 0}));

    // Drop a pending hold, then reconnect with the same slot and button still down.
    start = report_index();
    ps5_input::submit(slot, menu);
    ps5_input::detach(slot);
    assert(ps5_input::attach(slot) == 0);
    ps5_input::submit(slot, menu);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::submit(slot, menu);
    assert(!wait_for_button_state(start, ps, 1150ms));
    ps5_input::submit(slot, neutral);
    assert(menu_changes(start).empty());

    // An ended chiaki session also discards a hold, before a detach arrives.
    start = report_index();
    ps5_input::submit(slot, menu);
    signal_event(CHIAKI_EVENT_QUIT);
    assert(!wait_for_button_state(start, ps, 1150ms));
    assert(ps5_input::attach(slot) == 0);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::submit(slot, neutral);
    ps5_input::submit(slot, menu);
    ps5_input::submit(slot, neutral);
    assert(wait_for_button_state(start, options, 500ms));
    ps5_input::detach(slot);
    assert((menu_changes(start) == std::vector<uint32_t>{options, 0}));
}

static void test_wake() {
    using ps5_input::ConsolePower;
    const auto before = session_starts.load();
    auto requests = wake_requests.load();
    fake_power = ConsolePower::standby;
    fail_wake = true;
    assert(ps5_input::attach(2) < 0 && !ps5_input::owns(2));
    assert(wake_requests == ++requests && session_starts == before);
    fail_wake = false;
    assert(ps5_input::attach(2) == 0 && ps5_input::owns(2));
    assert(ps5_input::attach(2) == 0);
    assert(wake_requests == ++requests && session_starts == before);
    assert(ps5_input::attach(3) < 0);
    fake_power = ConsolePower::ready;
    const auto deadline = std::chrono::steady_clock::now() + 2s;
    while (session_starts == before && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(20ms);
    assert(session_starts == before + 1);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::detach(2);

    fake_power = ConsolePower::standby;
    assert(ps5_input::attach(2) == 0);
    assert(wake_requests == ++requests);
    ps5_input::detach(2);
    fake_power = ConsolePower::ready;
    std::this_thread::sleep_for(650ms);
    assert(session_starts == before + 1 && !ps5_input::owns(2));

    fake_power = ConsolePower::unknown;
    assert(ps5_input::attach(2) == 0 && session_starts == before + 2);
    assert(wake_requests == requests);
    ps5_input::detach(2);
}

static void test_touchpad_shortcut() {
    constexpr int slot = 2;
    constexpr uint32_t share = CHIAKI_CONTROLLER_BUTTON_SHARE;
    ChiakiControllerState neutral{}, menu{}, stick{}, both{}, capture{}, native_touchpad{};
    menu.buttons = options;
    stick.buttons = l3;
    both.buttons = options | l3 | CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT;
    both.left_x = 1234;
    capture.buttons = share;
    native_touchpad.buttons = touchpad;

    assert(ps5_input::attach(slot) == 0);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::submit(slot, neutral);
    ps5_input::submit(slot, capture);
    assert(last_report().buttons == share);
    ps5_input::submit(slot, native_touchpad);
    assert(last_report().buttons == touchpad);
    ps5_input::submit(slot, neutral);

    // A stick held before Options stays a regular L3 press.
    ps5_input::submit(slot, stick);
    assert(last_report().buttons == l3);
    ps5_input::submit(slot, both);
    assert((last_report().buttons & (l3 | touchpad)) == l3);
    ps5_input::submit(slot, neutral);
    assert(wait_for_menu_idle());

    // Options first, then L3, triggers only a touchpad click alongside unrelated inputs.
    const auto start = report_index();
    ps5_input::submit(slot, menu);
    ps5_input::submit(slot, both);
    assert(last_report().buttons == (touchpad | CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT));
    assert(last_report().left_x == 1234);
    assert(wait_for_button_state(start + 2, 0, 500ms, touchpad));
    assert(!wait_for_button_state(start, ps, 1050ms));
    ps5_input::submit(slot, stick);
    assert(last_report().buttons == 0);
    assert(menu_changes(start).empty());
    ps5_input::submit(slot, neutral);
    ps5_input::submit(slot, stick);
    assert(last_report().buttons == l3);

    ps5_input::submit(slot, neutral);
    ps5_input::submit(slot, menu);
    ps5_input::submit(slot, both);
    ps5_input::detach(slot);
    assert(last_report().buttons == 0);
    assert(ps5_input::attach(slot) == 0);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::submit(slot, both);
    assert((last_report().buttons & (menu_buttons | touchpad)) == 0);
    ps5_input::detach(slot);
}

int main() {
    char profile[] = "/tmp/ps5-synthetic-XXXXXX";
    FILE *file = fdopen(mkstemp(profile), "w");
    assert(file);
    fputs("192.0.2.1\n11111111111111111111111111111111\n22222222222222222222222222222222\n", file);
    assert(fclose(file) == 0);
    setenv("SUNSHINE_PS5_PROFILE", profile, 1);
    chmod(profile, 0644);
    assert(ps5_input::attach(2) < 0);
    chmod(profile, 0600);
    fail_start = true;
    assert(ps5_input::attach(2) < 0 && !ps5_input::owns(2) && !active);
    fail_start = false;
    assert(ps5_input::attach(2) == 0 && ps5_input::owns(2));
    assert(ps5_input::attach(3) < 0);
    ChiakiControllerState pressed{};
    pressed.buttons = CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT;
    ps5_input::submit(2, pressed);
    assert(report_index() == 0);
    signal_event(CHIAKI_EVENT_CONNECTED);
    ps5_input::submit(3, pressed);
    ps5_input::detach(3);
    assert(report_index() == 0 && ps5_input::owns(2));
    ps5_input::submit(2, pressed);
    assert(report_index() == 1 && last_report().buttons == pressed.buttons);
    ps5_input::detach(2);
    assert(report_index() == 2 && last_report().buttons == 0 && !ps5_input::owns(2));
    assert(stops == 1 && joins == 1 && finishes == 2);
    assert(ps5_input::attach(2) == 0);
    signal_event(CHIAKI_EVENT_QUIT);
    ps5_input::submit(2, pressed);
    assert(report_index() == 2);
    assert(ps5_input::attach(2) == 0);
    ps5_input::detach(2);
    assert(!active && stops == 3 && joins == 3 && finishes == 4);
    test_menu_button();
    test_touchpad_shortcut();
    test_wake();
    assert(!active);
    assert(unlink(profile) == 0);
}
