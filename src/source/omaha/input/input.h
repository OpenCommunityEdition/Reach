#ifndef __INPUT_H__
#define __INPUT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_input_key_code
{
    _key_none = -1,
    _key_1 = 17,
    _key_0 = 26,
    _key_backspace = 29,
    _key_q = 31,
    _key_w = 32,
    _key_e = 33,
    _key_r = 34,
    _key_t = 35,
    _key_y = 36,
    _key_u = 37,
    _key_i = 38,
    _key_o = 39,
    _key_p = 40,
    _key_a = 45,
    _key_s = 46,
    _key_d = 47,
    _key_f = 48,
    _key_g = 49,
    _key_h = 50,
    _key_j = 51,
    _key_k = 52,
    _key_l = 53,
    _key_return = 56,
    _key_z = 58,
    _key_x = 59,
    _key_c = 60,
    _key_v = 61,
    _key_b = 62,
    _key_n = 63,
    _key_m = 64,
    _key_up_arrow = 77,
    _key_down_arrow = 78,
    _key_left_arrow = 79,
    _key_right_arrow = 80,
    _key_home = 82,
    _key_delete = 84,
    _key_end = 85,
    _keypad_0 = 90,
    _keypad_1 = 91,
    _keypad_9 = 99,
    _keypad_enter = 102,
};

enum e_gamepad_button
{
    _gamepad_button_left_trigger = 0,
    _gamepad_button_right_trigger = 1,
    _gamepad_button_dpad_up = 2,
    _gamepad_button_dpad_down = 3,
    _gamepad_button_dpad_left = 4,
    _gamepad_button_dpad_right = 5,
    _gamepad_button_start = 6,
    _gamepad_button_back = 7,
    _gamepad_button_left_thumb = 8,
    _gamepad_button_right_thumb = 9,
    _gamepad_button_a = 10,
    _gamepad_button_b = 11,
    _gamepad_button_x = 12,
    _gamepad_button_y = 13,
    _gamepad_button_left_bumper = 14,
    _gamepad_button_right_bumper = 15,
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

struct gamepad_state;
enum e_controller_index;

enum e_memory_unit
{
    _memory_unit_hard_drive = 0,
};

struct key_stroke
{
    unsigned char modifier_flags; // 0x0
    char ascii_code; // 0x1
    short key_code; // 0x2
    bool repeating; // 0x4
};

/* ---------- prototypes */

extern gamepad_state const * input_get_gamepad_state(short controller_index);
extern bool input_any_controller_button_down(e_gamepad_button button);
extern e_controller_index gamepad_from_memory_unit(e_memory_unit mu);

extern bool input_any_controller_button_down_this_frame(e_gamepad_button button);
extern bool input_get_key(key_stroke * key);
extern unsigned char input_key_frames_down(short key_code);
extern void input_suppress(void);

extern bool input_has_gamepad(short gamepad_index);
extern void input_clear_all_rumblers(void);
extern void input_set_gamepad_rumbler_state(short controller_index, unsigned short left_frequency, unsigned short right_frequency);

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_H__
