/* ---------- headers */

#include "omaha\ai\ai_creatures.h"

/* ---------- definitions */

#define creature_get(index) \
    static_cast<creature_datum const *>(object_get_and_verify_type((index), FLAG(_object_type_creature)))

#define swarm_creature_get_data(index, creature) \
    ((creature)->ai_type == _creature_ai_swarm ? static_cast<s_swarm_creature_data const *>(object_header_block_get((index), &(creature)->ai_data)) : NULL)

/* ---------- prototypes */

extern void swarm_handle_creature_death(long creature_index, long damage_owner_index, short damage_reporting_info);
extern void flock_handle_creature_death(long creature_index, long damage_owner_index, short damage_reporting_info);
extern void swarm_handle_delete_object(long creature_index);
extern void flock_handle_creature_delete(long creature_index);
extern bool swarm_creature_aim_jump(long creature_index, vector3d * aim);
extern void swarm_creature_handle_action_finished(long creature_index, long action, long result);

/* ---------- public code */

long ai_creature_get_actor(long creature_index)
{
    creature_datum const * creature = creature_get(creature_index);
    long actor_index = NONE;
    if (creature->ai_type == _creature_ai_swarm)
    {
        s_swarm_creature_data const * swarm_data = swarm_creature_get_data(creature_index, creature);
        actor_index = swarm_data->actor_index;
    }
    return actor_index;
}

void ai_handle_creature_death(long creature_index, long damage_owner_index, short damage_reporting_info)
{
    creature_datum const * creature = creature_get(creature_index);
    switch (creature->ai_type)
    {
    case _creature_ai_swarm:
        swarm_handle_creature_death(creature_index, damage_owner_index, damage_reporting_info);
        break;
    case _creature_ai_flock:
        flock_handle_creature_death(creature_index, damage_owner_index, damage_reporting_info);
        break;
    }
}

void ai_handle_creature_delete(long creature_index)
{
    creature_datum const * creature = creature_get(creature_index);
    switch (creature->ai_type)
    {
    case _creature_ai_swarm:
        swarm_handle_delete_object(creature_index);
        break;
    case _creature_ai_flock:
        flock_handle_creature_delete(creature_index);
        break;
    }
}

bool ai_creature_aim_jump(long creature_index, vector3d * aim)
{
    bool result = false;
    creature_datum const * creature = creature_get(creature_index);
    switch (creature->ai_type)
    {
    case _creature_ai_swarm:
        result = swarm_creature_aim_jump(creature_index, aim);
        break;
    }
    return result;
}

void ai_creature_handle_action_finished(long creature_index, long action, long result)
{
    creature_datum const * creature = creature_get(creature_index);
    switch (creature->ai_type)
    {
    case _creature_ai_swarm:
        swarm_creature_handle_action_finished(creature_index, action, result);
        break;
    }
}
