#ifndef __INPUT_ABSTRACTION_H__
#define __INPUT_ABSTRACTION_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\input\input_xinput.h"
#include "omaha\interface\c_player_profile.h"

/* ---------- constants */

enum e_abstract_gamepad_button
{
    _button_jump = 0,
    _button_switch_grenade = 1,
    _button_switch_weapon = 2,
    _button_action_weapon_primary = 3,
    _button_dpad_left = 4,
    _button_dpad_right = 5,
    _button_fire_primary = 8,
    _button_fire_secondary = 9,
    _button_fire_tertiary = 10,
    _button_menu_back = 11,
    _button_crouch = 13,
    _button_back = 14,
    _button_lean_left = 15,
    k_abstract_gamepad_button_count = 16
};

enum e_camera_panning_mode
{
    _camera_panning_hold_to_pan = 0U,
    _camera_panning_toggle = 1U,
};

/* ---------- definitions */

struct s_gamepad_input_preferences
{
    unsigned char m_pad_00[0x9C];
    unsigned short panning;
    unsigned char m_pad_9E[0x02];
    float flying_camera_speed;
    float flying_camera_thrust;
};

class c_abstract_button
{
public:
    bool is_down(void) const;
    float down_amount(void);
    unsigned char down_frames(void) const;
    unsigned short down_msec(void);
    void latch(void);

private:
    unsigned char m_data[0x10];
};

struct s_game_input_state
{
    c_abstract_button abstract_gamepad_buttons[k_abstract_gamepad_button_count];
    union
    {
    unsigned char m_pad_100[0x98];
        struct
        {
            unsigned char m_data_100[0x190 - 0x100];
            int16_point2d abstract_sticks[NUMBER_OF_GAMEPAD_STICKS];
        };
    };
    float forward_movement;
    float strafe;
    float yaw;
    float pitch;
};

/* ---------- prototypes */

enum e_output_user_index;
union euler_angles2d;

extern e_controller_index debug_controller_index_from_output_user_index(e_output_user_index output_user_index);
extern void input_abstraction_get_player_look_angular_velocity(e_controller_index controller_index, euler_angles2d * out_velocity);

extern void input_abstraction_get_input_state(e_controller_index controller_index, s_game_input_state ** out_state);
extern void input_abstraction_get_controller_preferences(e_controller_index controller_index, s_gamepad_input_preferences * out_preferences);

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_ABSTRACTION_H__
