#pragma once
#ifndef __ACTOR_TYPES_H__
#define __ACTOR_TYPES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

// Leading fields of actor_datum used to locate its scenario spawn point.
struct s_actor_spawn_data
{
    unsigned char pad_00[0x1C];
    long unit_index;
    long m_unknown_20;
    unsigned char pad_24[0x3C - 0x24];
    long squad_index;
    unsigned char pad_40[0x44 - 0x40];
    short cell_index;
    short spawn_point_index;
    short fire_team_index;
};

/* ---------- prototypes */

/* ---------- globals */

extern __declspec(thread) struct s_data_array * actor_data;

/* ---------- public code */

#endif // __ACTOR_TYPES_H__

