#pragma once
#ifndef __ANIMATION_MANAGER_H__
#define __ANIMATION_MANAGER_H__

#include "omaha\math\fixed_point_math.h"
#include "omaha\animations\animation_constants.h"

/* ---------- constants */

enum e_physics_animation_state
{
    _physics_animation_state_none = -1,
    _physics_animation_state_idle = 0,
    _physics_animation_state_move_front = 1,
    _physics_animation_state_move_back = 2,
    _physics_animation_state_move_left = 3,
    _physics_animation_state_move_right = 4,
    _physics_animation_state_turn_left = 5,
    _physics_animation_state_turn_right = 6,
    _physics_animation_state_climb_up = 7,
    _physics_animation_state_climb_down = 8,
    _physics_animation_state_default = 12,
};

enum e_unit_slider
{
    _unit_slider_lower_weapon = 0,
    _unit_slider_aim_screen = 2,
};

/* ---------- definitions */

class c_model_animation_graph;
class c_mixing_board_slider;

enum e_setup_animation_channel_flags
{
    _setup_animation_channel_flag_2 = 2,
    k_setup_animation_channel_flag_count = 3,
};

struct s_animation_auxillary_settings
{
    s_animation_auxillary_settings(void)
    {
    }

    void clear(void)
    {
        flags.clear();
        auxillary_animation_index = 0;
    }

    c_flags<e_setup_animation_channel_flags, unsigned long, k_setup_animation_channel_flag_count> flags;
    long auxillary_animation_index;
};


struct s_animation_state_change_settings
{
    s_animation_state_change_settings(void);
    ~s_animation_state_change_settings(void);

    long mode;
    long weapon_class;
    union
    {
        unsigned char m_unknown_08[0xB4];
        struct
        {
            unsigned char pad_08[0xB0];
            float interpolation_time;
        };
    };
};
class c_model_animation;
class c_animation_channel;
class c_facial_animation_channel;

class suspension_animation_iterator;
class c_animation_manager
{
public:
    bool find_next_vehicle_suspension(suspension_animation_iterator * iterator) const;
    bool valid(void) const;
    bool active_channel_playing(void) const;
    bool state_channel_reached_last_frame(void) const;
    void clear_search_cache_function(void);
    long get_mixing_board_address(void) const;
    long get_interpolation_mixing_board_address(void) const;
    c_short_fixed_unit get_slider_value_from_chain(c_mixing_board_slider const * slider) const;
    c_model_animation_graph const * get_graph(void) const;
    long get_node_count(void) const;
    void get_current_settings(s_animation_state_change_settings * settings) const;
    c_model_animation const * get_active_animation(void) const;
    c_animation_channel const * get_state_channel(void) const;
    c_facial_animation_channel * get_mixing_board_facial_animation_channel(void) const;
    c_mixing_board_slider * get_mixing_board_slider(long slider_index) const;
    bool set_goal(long graph_index, long mode_name, long weapon_class, long weapon_type, e_physics_animation_state state, c_animation_state_change_flags state_change_flags, c_animation_playback_flags playback_flags);
    void locate_auxilary_animations(void * settings, long object_index);
    long get_mode_name(void) const;
    long get_weapon_class_name(void) const;
    long get_weapon_type_name(void) const;
    long get_state_name(void) const;
    e_physics_animation_state get_physics_animation_state(void) const;

private:
    unsigned char m_data[548];
};

#endif // __ANIMATION_MANAGER_H__
