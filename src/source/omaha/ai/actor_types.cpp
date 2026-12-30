/* ---------- headers */

#include "omaha\ai\actor_types.h"
#include "omaha\ai\squads.h"
#include "omaha\cseries\cseries.h"

/* ---------- prototypes */

extern void * datum_get(s_data_array * data, long index);
extern void * datum_get_absolute(s_data_array * data, long index);

/* ---------- public code */

bool actor_is_leader(long actor_index, long leader_actor_index)
{
    s_actor_spawn_data const * leader_actor = static_cast<s_actor_spawn_data const *>(datum_get(actor_data, leader_actor_index));
    s_actor_spawn_data const * actor = static_cast<s_actor_spawn_data const *>(datum_get(actor_data, actor_index));
    bool result = false;

    if (leader_actor->squad_index != NONE && actor->squad_index != NONE)
    {
        squad_datum const * lead_squad = static_cast<squad_datum const *>(datum_get_absolute(squad_data, leader_actor->squad_index & 0xFFFF));
        squad_datum const * current_squad = static_cast<squad_datum const *>(datum_get_absolute(squad_data, leader_actor->squad_index & 0xFFFF));

        if (squad_valid_task(lead_squad)
            && squad_get_task(lead_squad) == squad_get_task(current_squad)
            && objective_task_get_leader(
                *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(lead_squad) + 0x94),
                *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(lead_squad) + 0x96)) == leader_actor_index)
        {
            result = true;
        }
    }

    return result;
}
