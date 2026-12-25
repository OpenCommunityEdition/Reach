#pragma once
#ifndef __SQUAD_DEFINITIONS_H__
#define __SQUAD_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_ai_point3d
{
public:
    unsigned char m_data[0x10];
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

struct s_cell_definition
{
    unsigned char pad_00[0x54];
    long activity_name;
    unsigned char pad_58[0x04];
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
};

struct s_spawn_point_definition
{
    unsigned char pad_00[0x14];
    c_ai_point3d position;
    euler_angles2d facing_angles;
    unsigned char pad_2C[0x64 - 0x2C];
    long activity_name;
    unsigned char pad_68[0x04];
    short point_set_index;
    short patrol_mode;
    s_tag_block patrol_points;
};

struct s_squad_definition
{
    long get_cell_count(void) const;
    s_cell_definition * get_cell(long cell_index) const;

    unsigned char pad_00[0x30];
    s_tag_block fire_teams;
    s_tag_block spawn_points;
    unsigned char pad_48[0x6C - 0x48];
};

/* ---------- prototypes */

extern real_point3d * ai_point_get_position(c_ai_point3d const * point, real_point3d * result);

/* ---------- globals */

/* ---------- public code */

#endif // __SQUAD_DEFINITIONS_H__
