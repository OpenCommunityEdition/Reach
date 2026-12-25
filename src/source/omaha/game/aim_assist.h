#pragma once
#ifndef __AIM_ASSIST_H__
#define __AIM_ASSIST_H__

/* ---------- headers */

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
    unsigned long m_data[40 / 4];
};

/* ---------- prototypes */

extern bool aim_assist_targeting_valid(s_aim_assist_targeting_result const * result);
extern void aim_assist_targeting_clear(s_aim_assist_targeting_result * result);

/* ---------- globals */

/* ---------- public code */

#endif // __AIM_ASSIST_H__

