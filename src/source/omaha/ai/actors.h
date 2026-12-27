#pragma once
#ifndef __ACTORS_H__
#define __ACTORS_H__

/* ---------- headers */

#include "omaha\ai\actor_types.h"
#include "omaha\ai\activities.h"
#include "omaha\ai\ai_actions.h"
#include "omaha\ai\ai_object_interaction.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

#include "omaha\motor\action_system.h"

/* ---------- constants */

/* ---------- definitions */

struct s_actor_meta_data
{
    union
    {
        unsigned char pad_00[0x1C];
        struct
        {
            unsigned char pad_00_type[0x04];
            short type; // 0x04
        };
    };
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

struct s_actor_obstacles_data
{
    unsigned char pad_00[0x484];
    c_interaction_target interaction_target;
    unsigned char pad_48C[0x568 - 0x48C];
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
        struct
        {
            unsigned char clump_data_00[0x7C];
            long clump_index;
        };
        struct
        {
            unsigned char pad_000_to_004[0x4];
            unsigned short actor_type;
            unsigned char pad_006[0x2A0 - 0x6];
            short current_behavior_layer;
        };
        s_actor_obstacles_data obstacles;
        s_actor_spawn_data spawn;
        s_actor_meta_data meta;
        struct
        {
            unsigned char pad_00[0x1C];
            long unit_index;
            long m_unknown_20;
            unsigned char pad_24[0x3C - 0x24];
            long squad_index;
            union
            {
            unsigned char pad_40[0x454 - 0x40];
                struct
                {
                    unsigned char m_data_40[0x32A - 0x40];
                    short combat_status;
                    unsigned char m_data_32C[0x345 - 0x32C];
                    bool flying;
                    unsigned char m_data_346[0x38C - 0x346];
                    real_point3d head_position;
                    unsigned char m_data_398[0x3D0 - 0x398];
                    bool vehicle_driver;
                    unsigned char m_data_3D1[0x3DC - 0x3D1];
                    unsigned short vehicle_type;
                };
                struct
                {
                    unsigned char pad_40_to_398[0x398 - 0x40];
                    real_point3d position;
                    unsigned char pad_3A4[0x3D8 - 0x3A4];
                    long attached_vehicle_index;
                };
            };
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
        struct
        {
            unsigned char pad_000[0x6C];
            long character_definition_index;
        };
    };
    s_actor_activity_data activity;
    long m_unknown_578;
    union
    {
    unsigned char pad_57C[0xCE0 - 0x57C];
        struct
        {
            unsigned char interaction_pad_57C[0x5C0 - 0x57C];
            actor_object_interaction_data interaction;
        };
        struct
        {
            unsigned char m_data_57C[0x794 - 0x57C];
            c_ai_action action;
            unsigned char m_data_7CC[0x98C - 0x7CC];
            float ground_vehicle_throttle;
            unsigned char m_data_990[0x9A8 - 0x990];
            float flying_vehicle_throttle;
            unsigned char m_data_9AC[0xCC4 - 0x9AC];
            long command_script_index;
        };
        struct
        {
            unsigned char pad_57C_to_5C0[0x5C0 - 0x57C];
            c_enum_no_init<e_actor_object_interaction_state, unsigned char, _actor_object_interaction_state_none, k_actor_object_interaction_state_count> object_interaction_state;
        };
    };
};

class c_character_general_properties_internal
{
public:
    unsigned long flags; // 0x00
    unsigned char pad_04[0x2C - 0x04];
};

#include "omaha\ai\character_definitions.h"

/* ---------- globals */

extern __declspec(thread) struct s_data_array * actor_data;

/* ---------- prototypes */

extern long actor_get_fireteam_index(long actor_index);
extern float actor_get_max_jump_speed(long actor_index, bool * out_has_leap);

extern void actor_initiate_combat(long actor_index);
extern void actor_suppress_combat(long actor_index);

#endif // __ACTORS_H__
