#pragma once
#ifndef __ACTOR_FIRING_POSITION_H__
#define __ACTOR_FIRING_POSITION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_firing_position_ref
{
    short area_index;
    short firing_position_index;
};

/* ---------- prototypes */

extern void actor_set_current_firing_position(long actor_index, s_firing_position_ref firing_position_ref);

/* ---------- globals */

extern s_firing_position_ref FP_REF_NONE;

/* ---------- public code */

#endif // __ACTOR_FIRING_POSITION_H__

