#pragma once
#ifndef __CL_ENGINE_H__
#define __CL_ENGINE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

enum
{
    k_ai_atom_count = 32,
    k_command_script_channel_count = 4
};

struct s_atom_info
{
    long type;
    long channel;
    long flags;
};

struct cs_command
{
    signed char atom_type;
    bool queued;
    short modifier;
    union
    {
        float value;
        long ticks;
    };
    union
    {
        float secondary_value;
        bool stop_at_object;
    };
    real_point3d position;
    real_point3d secondary_position;
    long reference;
    long secondary_reference;
};

struct command_script_datum
{
    union
    {
        struct
        {
    unsigned short identifier;
    unsigned char pad_02[0x1EC - 0x02];
        };
        struct
        {
            unsigned char m_prefix[0x08];
            long script_index;
            unsigned char m_data_0C[0x24 - 0x0C];
            cs_command commands[k_command_script_channel_count];
            unsigned char m_data_D4[356 - 212];
            bool shoot;
            bool secondary_trigger;
            bool posture;
            bool custom_animation;
            bool walk;
            bool crouch;
            float crouch_rate;
            bool look;
            unsigned char m_data_171[3];
            short look_type;
            union
            {
                long look_reference;
                real_point3d look_position;
            };
            bool face_only;
            bool lower_weapon;
            bool aim;
            bool face;
            short aim_type;
            union
            {
                long aim_reference;
                real_point3d aim_position;
            };
            bool override_speed;
            float vehicle_speed;
            bool override_sharpness;
            float turn_sharpness;
            bool boost;
            bool ignore_obstacles;
            bool enable_pathfinding_failsafe;
            bool enable_targeting;
            bool enable_looking;
            bool enable_moving;
            bool enable_dialogue;
            bool suppress_activity_termination;
            bool suppress_dialogue_global;
            bool override_style;
            short combat_status;
            long style_index;
            long m_unknown_1B8;
            long stance;
            unsigned char m_data_1C0[468 - 448];
            bool approach;
            long approach_object_index;
            float approach_distance_squared;
            float approach_tolerance_squared;
            float approach_repath_distance_squared;
            long spline_index;
        };
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern __declspec(thread) struct s_data_array * command_script_data;
extern s_atom_info g_atom_info[];
extern bool cs_atom_executing(long actor_index, long cs_index, short channel_mask);
extern cs_command * cs_initialize_command(long cs_index, short atom_type, bool queued);

extern bool valid_point_set(long point_set);

#endif // __CL_ENGINE_H__

