#pragma once

#include <chiaki/session.h>

namespace ps5_input {
enum class ConsolePower { unknown, ready, standby };

ConsolePower console_power(const char *host);
bool wake_console(const ChiakiConnectInfo &info, ChiakiLog &log);
}
