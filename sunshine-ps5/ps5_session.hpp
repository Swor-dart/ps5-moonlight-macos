#pragma once

#include <chiaki/controller.h>

namespace ps5_input {
int attach(int slot);
void submit(int slot, ChiakiControllerState state);
void detach(int slot);
bool owns(int slot);
}
