#pragma once
#ifndef __ACTORS_H__
#define __ACTORS_H__

/* ---------- headers */

#include "omaha\ai\activities.h"

/* ---------- constants */

/* ---------- definitions */

struct s_actor_meta_data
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
    unsigned char pad_4A[0x454 - 0x4A];
    float m_unknown_454;
    unsigned char pad_458[0x568 - 0x458];
};

struct s_actor_activity_data
{
    short activity_index;
    short variant_index;
    short point_set_index;
    short pad_06;
    e_patrol_definition_types patrol_definition_type;
    long stimulus_ref;
};

struct actor_datum
{
    union
    {
        s_actor_meta_data meta;
        struct
        {
            unsigned char pad_00[0x1C];
            long unit_index;
            long m_unknown_20;
            unsigned char pad_24[0x3C - 0x24];
            long squad_index;
            unsigned char pad_40[0x454 - 0x40];
            float m_unknown_454;
            union
            {
            unsigned char pad_458[0x568 - 0x458];
                struct
                {
                    unsigned char pad_458_to_510[0x510 - 0x458];
                    long fire_team_target_squad;
                };
            };
        };
    };
    s_actor_activity_data activity;
    long m_unknown_578;
    unsigned char pad_57C[0xCE0 - 0x57C];
};

/* ---------- globals */

extern __declspec(thread) struct s_data_array * actor_data;

/* ---------- prototypes */

extern long actor_get_fireteam_index(long actor_index);

extern void actor_initiate_combat(long actor_index);

#endif // __ACTORS_H__
