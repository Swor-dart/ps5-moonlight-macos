// One-time LAN registration for the PS5 input backend.
#include <arpa/inet.h>
#include <readpassphrase.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>

#include <chiaki/base64.h>
#include <chiaki/regist.h>

static void log_cb(ChiakiLogLevel level, const char *msg, void *) {
    std::fprintf(stderr, "[chiaki:%d] %s\n", static_cast<int>(level), msg);
}

struct Registration {
    ChiakiRegisteredHost host{};
    bool success = false;
};

static void registered(ChiakiRegistEvent *event, void *data) {
    if (event->type == CHIAKI_REGIST_EVENT_TYPE_FINISHED_SUCCESS && event->registered_host) {
        auto &result = *static_cast<Registration *>(data);
        result.host = *event->registered_host;
        result.success = true;
    }
}

static bool save_profile(const std::filesystem::path &file, const char *ip, const ChiakiRegisteredHost &host) {
    std::string pattern = file.string() + ".XXXXXX";
    int fd = mkstemp(pattern.data());
    if (fd < 0) return false;
    FILE *out = fdopen(fd, "w");
    if (!out) { close(fd); unlink(pattern.c_str()); return false; }
    std::fprintf(out, "%s\n", ip);
    for (unsigned char b : host.rp_regist_key) std::fprintf(out, "%02x", static_cast<unsigned>(b));
    std::fputc('\n', out);
    for (unsigned char b : host.rp_key) std::fprintf(out, "%02x", static_cast<unsigned>(b));
    std::fputc('\n', out);
    bool ok = !ferror(out) && fflush(out) == 0 && fsync(fd) == 0;
    if (fclose(out) != 0) ok = false;
    if (ok) ok = link(pattern.c_str(), file.c_str()) == 0;
    unlink(pattern.c_str());
    return ok;
}

int main(int argc, char **argv) {
    in_addr addr{};
    if (argc != 2 || inet_pton(AF_INET, argv[1], &addr) != 1 || !std::getenv("HOME")) {
        std::fputs("Usage: ps5-pair <console LAN IPv4>\n", stderr);
        return 2;
    }
    umask(0077);
    const auto dir = std::filesystem::path(std::getenv("HOME")) / ".config/sunshine-ps5";
    const auto file = dir / "console.profile";
    std::error_code error;
    std::filesystem::create_directories(dir, error);
    if (error || std::filesystem::exists(file)) {
        std::fputs("Profile already exists or directory is unavailable.\n", stderr);
        return 1;
    }
    ChiakiRegistInfo info{};
    info.target = CHIAKI_TARGET_PS5_1;
    info.host = argv[1];
    char account[32]{}, pin[16]{};
    size_t size = sizeof(info.psn_account_id);
    if (!readpassphrase("PSN account ID (base64): ", account, sizeof(account), RPP_REQUIRE_TTY) ||
        chiaki_base64_decode(account, strlen(account), info.psn_account_id, &size) != CHIAKI_ERR_SUCCESS ||
        size != sizeof(info.psn_account_id) ||
        !readpassphrase("PS5 pairing code (8 digits): ", pin, sizeof(pin), RPP_REQUIRE_TTY) ||
        strlen(pin) != 8 || strspn(pin, "0123456789") != 8) {
        std::fputs("Invalid account ID or pairing code.\n", stderr);
        return 2;
    }
    info.pin = static_cast<uint32_t>(std::strtoul(pin, nullptr, 10));
    if (chiaki_lib_init() != CHIAKI_ERR_SUCCESS) return 1;
    ChiakiLog log{};
    const bool verbose = std::getenv("PS5_PAIR_LOG") != nullptr;
    chiaki_log_init(&log, verbose ? CHIAKI_LOG_ALL : 0, verbose ? log_cb : nullptr, nullptr);
    Registration result;
    ChiakiRegist reg{};
    if (chiaki_regist_start(&reg, &log, &info, registered, &result) != CHIAKI_ERR_SUCCESS) return 1;
    chiaki_regist_fini(&reg); // Joins the worker before reading its result.
    if (!result.success || !save_profile(file, argv[1], result.host)) {
        std::fputs("PS5 registration or private profile save failed.\n", stderr);
        return 1;
    }
    std::puts("PS5 input profile saved.");
}
