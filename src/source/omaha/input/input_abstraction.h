#ifndef __INPUT_ABSTRACTION_H__
#define __INPUT_ABSTRACTION_H__
#pragma once

/* ---------- headers */

#include "blamlib\player_control_debug.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input.h"
#include "omaha\input\input_xinput.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\math\real_math.h"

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
    _button_start = 11,
    _button_scope_zoom = 14,
    _button_action_weapon_secondary = 4,
    _button_melee_attack = 5,
    _button_left_bumper = 8,
    _button_right_bumper = 9,
    _button_saved_film_control_pad = 12,
    k_abstract_gamepad_button_count = 16
};

enum e_camera_panning_mode
{
    _camera_panning_hold_to_pan = 0U,
    _camera_panning_toggle = 1U,
};

enum
{
    k_abstract_gamepad_stick_count = NUMBER_OF_GAMEPAD_STICKS,
};

enum e_button_action
{
    _button_action_jump = 0,
    _button_action_melee_attack = 1,
    _button_action_switch_weapon = 2,
    _button_action_reload_right = 3,
    _button_action_reload_left = 4,
    _button_action_switch_grenade = 5,
    _button_action_throw_grenade = 6,
    _button_action_fire_primary = 7,
    _button_action_crouch = 8,
    _button_action_scope_zoom = 9,
    _button_action_fire_secondary = 10,
    _button_action_fire_tertiary = 11,
    _button_action_context_primary = 12,
    _button_action_context_secondary = 13,
    _button_action_equipment = 14,
    _button_action_integrated_flashlight = 15,
    _button_action_start = 16,
    _button_action_back = 17,
    _button_action_lean_left = 18,
    _button_action_lean_right = 19,
    _button_action_vehicle_trick_primary = 20,
    _button_action_accept = 21,
    _button_action_cancel = 22,
    _button_action_machinima_lower_weapon_toggle = 23,
    _button_action_machinima_camera_enable_toggle = 24,
    _button_action_machinima_camera_control_toggle = 25,
    _button_action_machinima_camera_debug_toggle = 26,
    _button_action_lift_editor = 27,
    _button_action_drop_editor = 28,
    _button_action_push_to_talk = 29,
    _button_action_cinematic_skip = 30,
    _button_action_dpad_up = 31,
    _button_action_dpad_down = 32,
    _button_action_back_alt = 33,
    _button_action_objective_buy_menu = 34,
    _button_action_35 = 35,
    k_button_action_count = 36,
    k_button_action_invalid = 37
};

enum e_joystick_presets
{
    _joystick_preset_standard = 0,
    _joystick_preset_south_paw = 1,
    _joystick_preset_legacy = 2,
    _joystick_preset_legacy_south_paw = 3,
    k_joystick_preset_count = 4
};

enum
{
    _device_change_controller0_removed_bit = 0,
    DEVICES_REMOVED = 0x00000FFF,
    DEVICES_INSERTED = 0x00FFF000,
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

struct s_gamepad_input_preferences_layout
{
    float yaw_rate;
    float pitch_rate;
    e_gamepad_button control_to_gamepad_button_mapping[k_button_action_count];
    short joystick_controls;
    bool invert_look;
    bool invert_aircraft_control;
    unsigned short panning;
    unsigned char m_pad_9E[0x02];
    float flying_camera_speed;
    float flying_camera_thrust;
};

union real64_vector2d
{
    double n[2];
    struct
    {
        double i;
        double j;
    };
};

class c_abstract_button
{
public:
    c_abstract_button(void);
    bool is_down(void) const;
    bool latched(void) const;
    float down_amount(void);
    unsigned char down_frames(void) const;
    unsigned short down_msec(void);
    bool access_valid(void) const;
    void latch(void);
    bool locked(void) const;
    void unlock(void);
    void update(unsigned short down_msec, unsigned short down_frames, unsigned char down_amount);

private:
    void set_latch_bit(bool latch);

    unsigned char m_data[0x10];
};

inline void c_abstract_button::latch(void)
{
    set_latch_bit(true);
}

inline void c_abstract_button::set_latch_bit(bool latch)
{
    unsigned char set_flag;
    unsigned char updated_flag;
    if (latch)
    {
        set_flag = m_data[3] | 1;
        m_data[3] = set_flag;
        updated_flag = set_flag;
    }
    else
    {
        unsigned char cleared_flag = m_data[3] & ~1;
        m_data[3] = cleared_flag;
        updated_flag = cleared_flag;
    }
}

inline unsigned char c_abstract_button::down_frames(void) const
{
    unsigned char result = 0;
    if (!latched() && access_valid())
    {
        result = m_data[2];
    }
    return result;
}

inline bool c_abstract_button::latched(void) const
{
    return (m_data[3] & 1) != 0;
}

inline float c_abstract_button::down_amount(void)
{
    float result = 0.0f;
    if (!latched() && access_valid())
    {
        result = *reinterpret_cast<float const *>(&m_data[4]);
    }
    return result;
}

inline bool c_abstract_button::access_valid(void) const
{
    return *reinterpret_cast<long const *>(&m_data[12]) == k_button_action_invalid
        || *reinterpret_cast<long const *>(&m_data[12]) == *reinterpret_cast<long const *>(&m_data[8]);
}

struct s_stick_throw_data
{
    void clear(void);

    long direction;
    long timer;
    float x;
    float y;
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
    float aircraft_pitch;
    float lookstick_pitch;
    unsigned char m_pad_1B0[0x1C];
    float stick_angles[k_abstract_gamepad_stick_count];
    bool aim_instantaneously;

    c_abstract_button & get_button(e_button_action button_index);
};

struct s_input_abstraction_globals
{
    s_gamepad_input_preferences player_controller_settings[k_number_of_controllers];
    s_game_input_state input_state[k_number_of_controllers];
    unsigned long device_enumeration_startup_timer;
    bool controller_available[k_number_of_controllers];
    s_input_abstraction_debug input_debug[k_number_of_controllers];
    bool initialized;
    bool initialized_for_new_map;
};

struct s_game_globals_input_abstraction;

/* ---------- prototypes */

enum e_output_user_index;
union euler_angles2d;

extern e_controller_index debug_controller_index_from_output_user_index(e_output_user_index output_user_index);
extern void input_abstraction_get_player_look_angular_velocity(e_controller_index controller_index, euler_angles2d * out_velocity);

extern void input_abstraction_get_input_state(e_controller_index controller_index, s_game_input_state ** out_state);
extern void input_abstraction_get_controller_preferences(e_controller_index controller_index, s_gamepad_input_preferences * out_preferences);

extern double magnitude2d(real64_vector2d const * v);

extern void input_abstraction_initialize(void);
extern void input_abstraction_dispose(void);
extern void input_abstraction_initialize_for_new_map(void);
extern void input_abstraction_dispose_from_old_map(void);
extern void input_abstraction_reset_controller_detection_timer(void);
extern short input_abstraction_get_axial_dead_zone(long stick_index);
extern s_game_globals_input_abstraction const * get_global_input_abstraction(void);
extern short input_abstraction_get_radial_dead_zone(long stick_index);
extern void input_abstraction_update(void);
extern void input_abstraction_apply_dead_zones(e_controller_index controller_index, long stick_index, int16_point2d * stick, float * stick_angle);
extern double input_abstraction_dead_zone_and_rescale(double value, double dead_zone);
extern void input_abstraction_get_default_preferences(s_gamepad_input_preferences * preferences);
extern void input_abstraction_set_controller_preferences(e_controller_index controller_index, s_gamepad_input_preferences const * preferences);
extern short input_abstraction_get_abstract_stick_pitch(e_controller_index controller_index);
extern void input_abstraction_update_device_changes(unsigned long device_change_flags);
extern void input_abstraction_latch_all_buttons(e_controller_index controller_index);

/* ---------- globals */

extern bool jaime_control_hack;
extern bool bertone_control_hack;
extern bool g_objective_buy_menu_screen_button_override_dpad_up;

/* ---------- public code */

#endif // __INPUT_ABSTRACTION_H__
