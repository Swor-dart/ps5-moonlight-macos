#pragma once

#include <cstdint>
#include <moonlight-common-c/src/Limelight.h>
#include <chiaki/controller.h>

namespace ps5_input {

// Moonlight reports up as positive. The PS stick reports up as negative.
inline std::int16_t ps_y(std::int16_t value) {
    return value == INT16_MIN ? INT16_MAX : static_cast<std::int16_t>(-value);
}

// Accepts Sunshine's platf::gamepad_state_t after packet decoding.
// Each report replaces the entire basic controller state, including releases.
template<class SunshineState>
ChiakiControllerState from_sunshine(const SunshineState& input) {
    struct Binding {
        std::uint32_t moonlight;
        ChiakiControllerButton ps;
    };
    static constexpr Binding bindings[] = {
        {A_FLAG, CHIAKI_CONTROLLER_BUTTON_CROSS},
        {B_FLAG, CHIAKI_CONTROLLER_BUTTON_MOON},
        {X_FLAG, CHIAKI_CONTROLLER_BUTTON_BOX},
        {Y_FLAG, CHIAKI_CONTROLLER_BUTTON_PYRAMID},
        {UP_FLAG, CHIAKI_CONTROLLER_BUTTON_DPAD_UP},
        {DOWN_FLAG, CHIAKI_CONTROLLER_BUTTON_DPAD_DOWN},
        {LEFT_FLAG, CHIAKI_CONTROLLER_BUTTON_DPAD_LEFT},
        {RIGHT_FLAG, CHIAKI_CONTROLLER_BUTTON_DPAD_RIGHT},
        {LB_FLAG, CHIAKI_CONTROLLER_BUTTON_L1},
        {RB_FLAG, CHIAKI_CONTROLLER_BUTTON_R1},
        {LS_CLK_FLAG, CHIAKI_CONTROLLER_BUTTON_L3},
        {RS_CLK_FLAG, CHIAKI_CONTROLLER_BUTTON_R3},
        {BACK_FLAG, CHIAKI_CONTROLLER_BUTTON_SHARE},
        {PLAY_FLAG, CHIAKI_CONTROLLER_BUTTON_OPTIONS},
        {SPECIAL_FLAG, CHIAKI_CONTROLLER_BUTTON_PS},
        {TOUCHPAD_FLAG, CHIAKI_CONTROLLER_BUTTON_TOUCHPAD},
    };
    ChiakiControllerState output{};
    chiaki_controller_state_set_idle(&output);
    for (const auto& binding : bindings) {
        if (input.buttonFlags & binding.moonlight) {
            output.buttons |= binding.ps;
        }
    }
    output.l2_state = input.lt;
    output.r2_state = input.rt;
    output.left_x = input.lsX;
    output.left_y = ps_y(input.lsY);
    output.right_x = input.rsX;
    output.right_y = ps_y(input.rsY);
    return output;
}

}  // namespace ps5_input
