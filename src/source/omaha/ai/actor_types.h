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


struct squad_datum;
struct s_task;

extern bool actor_is_leader(long actor_index, long leader_actor_index);
extern bool squad_valid_task(squad_datum const * squad);
extern s_task * squad_get_task(squad_datum const * squad);
extern long objective_task_get_leader(short objective_index, short task_index);

inline short squad_get_objective_index_raw(squad_datum const * squad)
{
    return *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(squad) + 0x94);
}

inline short squad_get_task_index_raw(squad_datum const * squad)
{
    return *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(squad) + 0x96);
}

#endif // __ACTOR_TYPES_H__

