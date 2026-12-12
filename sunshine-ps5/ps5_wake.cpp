#include "ps5_wake.hpp"

#include <arpa/inet.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <charconv>
#include <cstring>
#include <string_view>

#include <chiaki/discovery.h>

namespace ps5_input {

ConsolePower console_power(const char *host) {
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(CHIAKI_DISCOVERY_PORT_PS5);
    if (inet_pton(AF_INET, host, &address.sin_addr) != 1) return ConsolePower::unknown;

    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return ConsolePower::unknown;
    constexpr char request[] =
        "SRCH * HTTP/1.1\ndevice-discovery-protocol-version:" CHIAKI_DISCOVERY_PROTOCOL_VERSION_PS5 "\n";
    char reply[2048];
    ssize_t size = -1;
    pollfd pending{fd, POLLIN, 0};
    if (connect(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == 0 &&
        send(fd, request, sizeof(request) - 1, 0) == sizeof(request) - 1 &&
        poll(&pending, 1, 250) > 0 && (pending.revents & POLLIN)) {
        size = recv(fd, reply, sizeof(reply), MSG_DONTWAIT);
    }
    close(fd);
    if (size <= 0) return ConsolePower::unknown;

    // A connected UDP socket only accepts replies from the paired console.
    std::string_view response(reply, static_cast<size_t>(size));
    constexpr std::string_view version =
        "device-discovery-protocol-version:" CHIAKI_DISCOVERY_PROTOCOL_VERSION_PS5;
    if (response.find(version) == std::string_view::npos) return ConsolePower::unknown;
    if (response.substr(0, 13) == "HTTP/1.1 200 ") return ConsolePower::ready;
    if (response.substr(0, 13) == "HTTP/1.1 620 ") return ConsolePower::standby;
    return ConsolePower::unknown;
}

bool wake_console(const ChiakiConnectInfo &info, ChiakiLog &log) {
    // Match chiaki-ng: the registration key is NUL-padded ASCII hex, not a binary integer.
    const auto *key = reinterpret_cast<const char *>(info.regist_key);
    const auto size = strnlen(key, sizeof(info.regist_key));
    uint64_t credential = 0;
    if (size == 0 || size > 8) return false;
    const auto parsed = std::from_chars(key, key + size, credential, 16);
    if (parsed.ec != std::errc{} || parsed.ptr != key + size) return false;
    return chiaki_discovery_wakeup(&log, nullptr, info.host, credential, true) == CHIAKI_ERR_SUCCESS;
}

} // namespace ps5_input
