#pragma once
#ifndef __SIMULATION_GAME_ACTION_H__
#define __SIMULATION_GAME_ACTION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_simulation_object_update_flag;

class c_simulation_object_update_flags
{
public:
    c_simulation_object_update_flags(void);
    void set_flag(long object_index, e_simulation_object_update_flag flag);

private:
    c_flags<long, unsigned __int64, 64> m_flags;
};
struct s_incident_networked;

/* ---------- prototypes */

extern void simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_engine_player_update(short player_index, c_flags<long, unsigned __int64, 64> update_flags);

template<typename t_update_flag>
extern void simulation_action_object_update(long object_index, t_update_flag update_flag);
extern bool simulation_query_object_is_predicted(long object_index);
extern bool simulation_query_control(long object_index, long a2, long * out_player_index);
extern void simulation_action_debug_globals_create(void);
extern void simulation_action_debug_globals_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_debug_globals_delete(void);
extern void simulation_action_unit_debug_teleport(long unit_index, union real_point3d const * position);
extern void simulation_request_unit_debug_teleport(long unit_index, union real_point3d const * position);
extern void simulation_request_player_loadout(long player_index, long loadout_index);

extern bool simulation_object_is_attached_to_distributed_networking(long object_index);
extern void simulation_action_game_engine_globals_force_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_map_variant_create_for_chunk(long chunk_index);
extern void simulation_action_game_map_variant_update(long variant_object_index, unsigned __int64 update_flags);
extern void simulation_action_object_delete(long object_index);
extern void simulation_action_object_recapture_creation_data(long object_index);
extern void simulation_action_object_update_multiplayer_properties(long object_index, bool force_update);
extern void simulation_action_object_update(long object_index, c_simulation_object_update_flags update_flags);
extern void simulation_action_incident(s_incident_networked const * incident, long * player_response_list, long player_response_count);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ACTION_H__

