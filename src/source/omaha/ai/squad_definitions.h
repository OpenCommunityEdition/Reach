#pragma once
#ifndef __SQUAD_DEFINITIONS_H__
#define __SQUAD_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_squad_flags
{
    _squad_is_runtime_bit = 7,
    _squad_flag_bit_8 = 8,
    k_squad_flags_count = 9
};

/* ---------- definitions */

class c_ai_point3d
{
public:
    real_point3d const * point(void) const;
    void set(real_point3d const * position);

    union
    {
    unsigned char m_data[0x10];
        struct
        {
            real_point3d m_position;
            short m_reference_frame_index;
            short m_structure_bsp_index;
        };
    };
};

struct s_fire_team_definition
{
    unsigned char pad_00[0x3C];
    long activity_name;
    unsigned char pad_40[0x04];
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
};

struct s_cell_palette_choice
{
    unsigned char place_on[0xC];
    short palette_index;
    short chance;
};

struct s_cell_definition
{
    union
    {
    unsigned char pad_00[0x54];
        struct
        {
            long name;
            unsigned char place_on[0xC];
            short spawn_count;
            short major_upgrade;
            s_tag_block character_types;
            s_tag_block initial_weapons;
            s_tag_block secondary_weapons;
            s_tag_block initial_equipment;
            short grenade_type;
            short vehicle_type;
        };
    };
    long activity_name;
    unsigned char pad_58[0x04];
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
};

struct s_spawn_point_definition
{
    union
    {
    unsigned char pad_00[0x14];
        struct
        {
            unsigned char place_on[0xC];
            long name;
            short cell_index;
        };
    };
    c_ai_point3d position;
    euler_angles2d facing_angles;
    union
    {
    unsigned char pad_2C[0x64 - 0x2C];
        struct
        {
            float roll;
            unsigned short flags;
            short character_type;
            short initial_weapon;
            short initial_secondary_weapon;
            short initial_equipment;
            short vehicle_type;
            short seat_type;
            short grenade_type;
            short swarm_count;
            short post_swarm_count_pad;
            long actor_variant_name;
            long vehicle_variant_name;
        };
    };
    long activity_name;
    unsigned char pad_68[0x04];
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
};

struct s_squad_definition
{
    s_tag_block * get_designer_cell_block(void);

    long get_cell_count(void) const;
    s_cell_definition * get_cell(long cell_index) const;

    union
    {
    unsigned char pad_00[0x30];
        struct
        {
            char name[32];
            c_flags_no_init<e_squad_flags, unsigned long, k_squad_flags_count> flags;
            short team_index;
            short parent_index;
            short initial_zone_index;
            short initial_objective_index;
            short initial_task_index;
            short editor_folder_index;
        };
    };
    union
    {
    s_tag_block fire_teams;
        s_tag_block spawn_formations; // 0x30
    };
    s_tag_block spawn_points;
    union
    {
    unsigned char pad_48[0x6C - 0x48];
        struct
        {
            long wave_placement_filter; // 0x48, wave_placement_filter_enum
            long squad_template;
            long squad_template_index;
        };
    };
};

/* ---------- prototypes */

extern real_point3d * ai_point_get_position(c_ai_point3d const * point, real_point3d * result);

/* ---------- globals */

/* ---------- public code */

#endif // __SQUAD_DEFINITIONS_H__
