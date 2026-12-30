#pragma once
#ifndef __CHUD_NAVPOINTS_H__
#define __CHUD_NAVPOINTS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_chud_navpoint_arrow_type
{
    _chud_navpoint_arrow_type_none = -1,
    _chud_navpoint_arrow_type_player = 0,
    _chud_navpoint_arrow_type_enemy = 1,
    _chud_navpoint_arrow_type_laser_designation = 5,
    _chud_navpoint_arrow_type_laser_designation_locked_on = 6
};

enum e_chud_navpoint_icon_type
{
    _chud_navpoint_icon_type_none = -1,
    _chud_navpoint_icon_type_0 = 0,
    _chud_navpoint_icon_type_speaker = 0,
    _chud_navpoint_icon_type_dead_teammate = 1,
    k_chud_navpoint_icon_type_count = 28
};

enum
{
    k_first_territory_navpoint_icon_type = 11 // the territory index selects one of the following icons
};

enum e_chud_navpoint_color_type
{
    _chud_navpoint_color_type_none = -1,
    _chud_navpoint_color_type_normal = 0,
    _chud_navpoint_color_type_other_fireteam = 1,
    _chud_navpoint_color_type_neutral = 2,
    _chud_navpoint_color_type_enemy = 3,
    _chud_navpoint_color_type_dead = 4,
    _chud_navpoint_color_type_laser_designation = 9,
    _chud_navpoint_color_type_laser_designation_locked_on = 10
};

enum e_chud_navpoint_flags
{
    _chud_navpoint_draw_offscreen_bit = 0,
    _chud_navpoint_firing_bit = 1,
    _chud_navpoint_taking_damage_bit = 2,
    _chud_navpoint_speaking_bit = 3,
    _chud_navpoint_custom_blip_bit = 4,
    _chud_navpoint_name_bit = 5,
    _chud_navpoint_show_on_motion_sensor_bit = 6,
    _chud_navpoint_can_display_distance_bit = 7,
    _chud_navpoint_emphasized_bit = 7,
    _chud_navpoint_objective_respawn_bit = 8,
    k_chud_navpoint_flag_count = 9
};

enum e_player_navpoint_action
{
    _player_navpoint_action_none = 0,
    _player_navpoint_action_firing = 1,
    _player_navpoint_action_talking = 2,
    _player_navpoint_action_taking_damage = 3
};

/* ---------- definitions */

struct c_chud_navpoint
{
    enum
    {
        k_navpoint_text_length = 16
    };

    c_chud_navpoint(void)
    {
        arrow_type = _chud_navpoint_arrow_type_none;
        icon_type = _chud_navpoint_icon_type_none;
        color_type = _chud_navpoint_color_type_none;
        flags.clear();
        alpha = 1.0f;
        scale = 1.0f;
        navpoint_text[0] = 0;
        text_color_type = _chud_navpoint_color_type_none;
        progress = 1.0f;
    }

    long navpoint_identifier; // 0x0
    e_chud_navpoint_arrow_type arrow_type; // 0x4
    e_chud_navpoint_icon_type icon_type; // 0x8
    e_chud_navpoint_color_type color_type; // 0xC
    c_flags<e_chud_navpoint_flags, unsigned short, k_chud_navpoint_flag_count> flags; // 0x10
    float alpha; // 0x14
    float scale; // 0x18
    wchar_t navpoint_text[k_navpoint_text_length]; // 0x1C
    real_point3d position_worldspace; // 0x3C
    e_chud_navpoint_color_type text_color_type; // 0x48
    float progress; // 0x4C
};


class c_chud_navpoint_manager
{
public:
    enum
    {
        k_managed_navpoint_count = 20
    };

    struct s_managed_navpoint_state
    {
        bool valid;
        unsigned char pad_01;
    };

    struct s_managed_navpoint
    {
        c_chud_navpoint navpoint;
        unsigned char pad_50[0x88 - 0x50];
    };

    s_managed_navpoint_state m_managed_navpoint_states[k_managed_navpoint_count];
    s_managed_navpoint m_managed_navpoints[k_managed_navpoint_count];
};
/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_NAVPOINTS_H__
