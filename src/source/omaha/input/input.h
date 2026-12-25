#ifndef __INPUT_H__
#define __INPUT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_input_key_code
{
    _key_none = -1,
    _key_backspace = 29,
    _key_left_arrow = 79,
    _key_right_arrow = 80,
    _key_home = 82,
    _key_delete = 84,
    _key_end = 85,
};

enum e_gamepad_button
{
    k_gamepad_button_count = 16,
};

enum
{
    _key_modifier_shift_bit = 0,
    _key_modifier_control_bit,
    _key_modifier_alt_bit,
    NUMBER_OF_KEY_MODIFIER_FLAGS,
};

/* ---------- definitions */

struct key_stroke
{
    unsigned char modifier_flags; // 0x0
    char ascii_code; // 0x1
    short key_code; // 0x2
    bool repeating; // 0x4
};

/* ---------- prototypes */

extern bool input_any_controller_button_down_this_frame(e_gamepad_button button);
extern bool input_get_key(key_stroke * key);
extern void input_suppress(void);

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_H__
