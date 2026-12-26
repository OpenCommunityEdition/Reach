#pragma once
#ifndef __AIM_ASSIST_H__
#define __AIM_ASSIST_H__

/* ---------- headers */

#include "omaha\game\aim_target.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_aim_assist_targeting_result_flags
{
    _aim_assist_targeting_result_only_lead_vector_valid_bit = 0,
    _aim_assist_targeting_result_lead_vector_valid_bit,
    _aim_assist_targeting_result_bit_2,
    k_aim_assist_targeting_result_flag_count
};

/* ---------- definitions */

struct s_aim_assist_targeting_result
{
    c_aim_target_object target; // 0x0
    long m_unknown_0C;
    float primary_autoaim_level; // 0x10
    float secondary_autoaim_level; // 0x14
    vector3d lead_vector; // 0x18
    c_flags<e_aim_assist_targeting_result_flags, unsigned char, k_aim_assist_targeting_result_flag_count> flags; // 0x24
};

/* ---------- prototypes */

extern bool aim_assist_targeting_valid(s_aim_assist_targeting_result const * result);
extern void aim_assist_targeting_clear(s_aim_assist_targeting_result * result);

/* ---------- globals */

/* ---------- public code */

#endif // __AIM_ASSIST_H__

