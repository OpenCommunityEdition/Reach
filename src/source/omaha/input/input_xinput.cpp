/* ---------- headers */

#include <xtl.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\input_xinput.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\input\\input_xinput.cpp"

/* ---------- constants */

static long const k_xinput_button_masks[NUMBER_OF_GAMEPAD_BINARY_BUTTONS] =
{
    XINPUT_GAMEPAD_DPAD_UP,
    XINPUT_GAMEPAD_DPAD_DOWN,
    XINPUT_GAMEPAD_DPAD_LEFT,
    XINPUT_GAMEPAD_DPAD_RIGHT,
    XINPUT_GAMEPAD_START,
    XINPUT_GAMEPAD_BACK,
    XINPUT_GAMEPAD_LEFT_THUMB,
    XINPUT_GAMEPAD_RIGHT_THUMB,
    XINPUT_GAMEPAD_A,
    XINPUT_GAMEPAD_B,
    XINPUT_GAMEPAD_X,
    XINPUT_GAMEPAD_Y,
    XINPUT_GAMEPAD_LEFT_SHOULDER,
    XINPUT_GAMEPAD_RIGHT_SHOULDER,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool input_xinput_update_gamepad(unsigned long gamepad_index, unsigned long elapsed_msec, gamepad_state * in_out_gamepad_state, debug_gamepad_data * out_debug_gamepad_data)
{
    bool result = false;

    if (input_xinput_available())
    {
        XINPUT_STATE xinput_state;
        unsigned long status = input_xinput_get_state(gamepad_index, &xinput_state);
        if (status == ERROR_SUCCESS)
        {
            gamepad_state * state = in_out_gamepad_state;

            for (short button_index = 0; button_index < NUMBER_OF_GAMEPAD_ANALOG_BUTTONS; button_index++)
            {
                state->analog_buttons[button_index] = button_index ? xinput_state.Gamepad.bRightTrigger : xinput_state.Gamepad.bLeftTrigger;

                bool down = state->analog_buttons[button_index] > state->analog_button_thresholds[button_index];
                update_button(
                    &state->button_frames[button_index],
                    &state->button_msec[button_index],
                    down,
                    elapsed_msec);
                update_threshold(
                    &state->analog_button_thresholds[button_index],
                    down,
                    state->analog_buttons[button_index]);
            }

            for (short button_index = 0; button_index < NUMBER_OF_GAMEPAD_BINARY_BUTTONS; button_index++)
            {
                update_button(
                    &state->button_frames[button_index + FIRST_GAMEPAD_BINARY_BUTTON],
                    &state->button_msec[button_index + FIRST_GAMEPAD_BINARY_BUTTON],
                    (xinput_state.Gamepad.wButtons & k_xinput_button_masks[button_index]) > 0,
                    elapsed_msec);
            }

            state->sticks[_gamepad_stick_left].x = xinput_state.Gamepad.sThumbLX;
            state->sticks[_gamepad_stick_left].y = xinput_state.Gamepad.sThumbLY;
            state->sticks[_gamepad_stick_right].x = xinput_state.Gamepad.sThumbRX;
            state->sticks[_gamepad_stick_right].y = xinput_state.Gamepad.sThumbRY;

            assert_tag_debug_untracked_jul_11_2011(202, out_debug_gamepad_data);
            out_debug_gamepad_data->sticks[_gamepad_stick_left] = state->sticks[_gamepad_stick_left];
            out_debug_gamepad_data->sticks[_gamepad_stick_right] = state->sticks[_gamepad_stick_right];

            result = true;
        }
        else
        {
            memset(in_out_gamepad_state, 0, sizeof(gamepad_state));
        }
    }

    return result;
}

void update_button(unsigned char * frames, unsigned short * msec, bool down, long elapsed_msec)
{
    *frames = static_cast<unsigned char>(down ? ((*frames + 1) < UCHAR_MAX ? (*frames + 1) : UCHAR_MAX) : 0);
    *msec = static_cast<unsigned short>(down ? ((*msec + elapsed_msec) < USHRT_MAX ? (*msec + elapsed_msec) : USHRT_MAX) : 0);
}

void update_threshold(unsigned char * threshold, bool down, unsigned char current_value)
{
    enum
    {
        ANALOG_BUTTON_DOWN = 64,
        ANALOG_BUTTON_UP = 32,
    };

    if (down)
    {
        unsigned char new_threshold = static_cast<unsigned char>(current_value < ANALOG_BUTTON_UP ? 0 : current_value - ANALOG_BUTTON_UP);
        if (new_threshold > *threshold)
        {
            *threshold = new_threshold;
        }
    }
    else
    {
        unsigned char new_threshold = static_cast<unsigned char>(current_value > (UCHAR_MAX - ANALOG_BUTTON_DOWN) ? UCHAR_MAX : current_value + ANALOG_BUTTON_DOWN);
        if (new_threshold < *threshold)
        {
            *threshold = new_threshold;
        }
    }
}

void input_xinput_update_rumble_state(unsigned long gamepad_index, rumble_state const * rumble_state, bool suppress_rumble)
{
    assert_tag_debug_untracked_jul_11_2011(224, rumble_state);

    if (input_xinput_available())
    {
        XINPUT_VIBRATION state;
        state.wLeftMotorSpeed = suppress_rumble ? 0 : rumble_state->left_speed;
        state.wRightMotorSpeed = suppress_rumble ? 0 : rumble_state->right_speed;
        input_xinput_set_state(gamepad_index, &state);
    }
}

bool input_xinput_available(void)
{
    return true;
}

unsigned long input_xinput_get_state(unsigned long user_index, _XINPUT_STATE * state)
{
    return XCR::XcrGet()->InputGetState(user_index, state);
}

unsigned long input_xinput_set_state(unsigned long user_index, _XINPUT_VIBRATION * vibration)
{
    return XCR::XcrGet()->InputSetState(user_index, vibration);
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
