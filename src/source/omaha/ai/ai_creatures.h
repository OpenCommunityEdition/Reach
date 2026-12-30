#pragma once
#ifndef __AI_CREATURES_H__
#define __AI_CREATURES_H__

/* ---------- headers */

#include "omaha\objects\objects.h"

/* ---------- constants */

enum e_creature_ai_type
{
    _creature_ai_swarm = 0,
    _creature_ai_flock = 1
};

/* ---------- definitions */

struct creature_datum
{
    union
    {
        struct
        {
            unsigned char pad_000_to_1BA[0x1BA];
            c_enum_no_init<e_campaign_team, char, k_campaign_team_none, k_campaign_team_count, s_default_enum_string_resolver> campaign_team; // 0x1BA
        };
    unsigned char pad_000[0x1BC];
    };
    e_creature_ai_type ai_type;
    object_header_block_reference ai_data;
};

struct s_swarm_creature_data
{
    long swarm_index;
    long actor_index;
};

/* ---------- prototypes */

extern long ai_creature_get_actor(long creature_index);
extern void ai_handle_creature_death(long creature_index, long damage_owner_index, short damage_reporting_info);
extern void ai_handle_creature_delete(long creature_index);
extern bool ai_creature_aim_jump(long creature_index, vector3d * aim);
extern void ai_creature_handle_action_finished(long creature_index, long action, long result);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_CREATURES_H__

