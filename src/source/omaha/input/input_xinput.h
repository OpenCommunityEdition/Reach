#pragma once
#ifndef __INPUT_XINPUT_H__
#define __INPUT_XINPUT_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"

/* ---------- constants */

enum
{
    FIRST_GAMEPAD_ANALOG_BUTTON = 0,
    _gamepad_analog_button_left_trigger = FIRST_GAMEPAD_ANALOG_BUTTON,
    _gamepad_analog_button_right_trigger,
    NUMBER_OF_GAMEPAD_ANALOG_BUTTONS,
    FIRST_GAMEPAD_BINARY_BUTTON = NUMBER_OF_GAMEPAD_ANALOG_BUTTONS,
    _gamepad_binary_button_dpad_up = FIRST_GAMEPAD_BINARY_BUTTON,
    _gamepad_binary_button_dpad_down,
    _gamepad_binary_button_dpad_left,
    _gamepad_binary_button_dpad_right,
    _gamepad_binary_button_start,
    _gamepad_binary_button_back,
    _gamepad_binary_button_left_thumb,
    _gamepad_binary_button_right_thumb,
    _gamepad_binary_button_a,
    _gamepad_binary_button_b,
    _gamepad_binary_button_x,
    _gamepad_binary_button_y,
    _gamepad_binary_button_left_bumper,
    _gamepad_binary_button_right_bumper,
    NUMBER_OF_GAMEPAD_BUTTONS,
    NUMBER_OF_GAMEPAD_BINARY_BUTTONS = NUMBER_OF_GAMEPAD_BUTTONS - FIRST_GAMEPAD_BINARY_BUTTON,
};

enum e_gamepad_stick
{
    _gamepad_stick_left = 0,
    _gamepad_stick_right,
    NUMBER_OF_GAMEPAD_STICKS,
};

/* ---------- definitions */

struct _XINPUT_STATE;
struct _XINPUT_VIBRATION;

struct rumble_state
{
    unsigned short left_speed;
    unsigned short right_speed;
};

struct debug_gamepad_data
{
    int16_point2d sticks[NUMBER_OF_GAMEPAD_STICKS];
};

struct gamepad_state
{
    unsigned char analog_buttons[NUMBER_OF_GAMEPAD_ANALOG_BUTTONS];
    unsigned char analog_button_thresholds[NUMBER_OF_GAMEPAD_ANALOG_BUTTONS];
    unsigned char button_frames[NUMBER_OF_GAMEPAD_BUTTONS];
    unsigned short button_msec[NUMBER_OF_GAMEPAD_BUTTONS];
    int16_point2d sticks[NUMBER_OF_GAMEPAD_STICKS];
};

namespace XCR
{
    struct Result
    {
        unsigned long code;
    };

    namespace ControlUnit
    {
        class Core
        {
        public:
            virtual void LogMessage(char const * message) = 0;
            virtual bool IsConnected(unsigned long port) const = 0;
            virtual void const * GetCapabilities(unsigned long port) const = 0;
            virtual void const * GetGamepadState(unsigned long port) const = 0;
            virtual void const * GetKeyboardState(unsigned long port) const = 0;
            virtual unsigned long const GetDeviceType(unsigned long port) const = 0;
            virtual void Connect(unsigned long port, void const * capabilities) = 0;
            virtual void Disconnect(unsigned long port) = 0;
            virtual void SetGamepadState(unsigned long port, void const * gamepad) = 0;
            virtual void SetKeyboardState(unsigned long port, void const * keystroke) = 0;
            virtual void SetDeviceType(unsigned long port, unsigned long device_type) = 0;
            virtual void GetComponentNames(void * out_names) const = 0;
            virtual Result SetComponentStringProperty(char const * component, char const * property_name, char const * value_a, char const * value_b) = 0;
            virtual Result SetComponentDefault(char const * component) = 0;
            virtual Result StartComponent(char const * component) = 0;
            virtual Result StartComponent(char const * component, bool wait) = 0;
            virtual Result StopComponent(char const * component) = 0;
            virtual Result SelectComponent(char const * component) = 0;
            virtual Result SelectComponent(char const * component, bool wait) = 0;
            virtual Result GetComponentStatus(char const * component) const = 0;
            virtual Result GetComponentStatus2(char const * component) const = 0;

            unsigned long __cdecl InputGetState(unsigned long user_index, _XINPUT_STATE * state);
            unsigned long __cdecl InputSetState(unsigned long user_index, _XINPUT_VIBRATION * vibration);
        };
    }

    ControlUnit::Core * __cdecl XcrGet(void);
}

/* ---------- prototypes */

extern bool input_xinput_update_gamepad(unsigned long gamepad_index, unsigned long elapsed_msec, gamepad_state * in_out_gamepad_state, debug_gamepad_data * out_debug_gamepad_data);
extern void update_button(unsigned char * frames, unsigned short * msec, bool down, long elapsed_msec);
extern void update_threshold(unsigned char * threshold, bool down, unsigned char current_value);
extern void input_xinput_update_rumble_state(unsigned long gamepad_index, rumble_state const * rumble_state, bool suppress_rumble);
extern bool input_xinput_available(void);
extern unsigned long input_xinput_get_state(unsigned long user_index, _XINPUT_STATE * state);
extern unsigned long input_xinput_set_state(unsigned long user_index, _XINPUT_VIBRATION * vibration);

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_XINPUT_H__
