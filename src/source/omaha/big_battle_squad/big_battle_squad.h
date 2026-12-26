#pragma once
#ifndef __BIG_BATTLE_SQUAD_H__
#define __BIG_BATTLE_SQUAD_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_bbsquad
{
    long flags;                          // 0x00
    float start_time;                    // 0x04
    long imposter_tag_index;             // 0x08
    long unit_count;                     // 0x0C
    long animation_parameter;            // 0x10
    long reserved_14;                    // 0x14
    long bsp_index;                      // 0x18
    float bounding_sphere_radius;        // 0x1C
    real_point3d bounding_sphere_center; // 0x20
};

struct s_bbsquad_unit
{
    unsigned char header[0x0C];          // 0x00
    float animation_phase;               // 0x0C
    unsigned char reserved_10[0x18];     // 0x10
    vector3d velocity;                   // 0x28
    unsigned char reserved_34[0x28];     // 0x34
    real_point3d position;               // 0x5C
    vector3d forward;                    // 0x68
    vector3d up;                         // 0x74
};

class c_bbsquad_manager
{
public:
    static bool get_squad_data(
        s_bbsquad const ** out_squads,
        long & out_squad_count,
        s_bbsquad_unit const ** out_units,
        long & out_unit_count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BIG_BATTLE_SQUAD_H__

