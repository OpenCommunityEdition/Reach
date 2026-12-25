#pragma once
#ifndef __SIMULATION_GAME_ENTITIES_H__
#define __SIMULATION_GAME_ENTITIES_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_simulation_entity_type
{
    k_simulation_entity_type_none = -1,

    _simulation_entity_type_sandbox_engine = 0,
    _simulation_entity_type_custom_engine,
    _simulation_entity_type_game_engine_player,
    _simulation_entity_type_game_engine_megalo_team,

    _simulation_entity_type_game_statborg,
    _simulation_entity_type_breakable_surface_group,
    _simulation_entity_type_map_variant,
    _simulation_entity_type_debug_globals,

    _simulation_entity_type_biped, // previously `_simulation_entity_type_unit`
    _simulation_entity_type_item,
    _simulation_entity_type_generic,
    _simulation_entity_type_generic_garbage,
    _simulation_entity_type_vehicle,
    _simulation_entity_type_projectile,
    _simulation_entity_type_weapon,
    _simulation_entity_type_device,

    k_simulation_entity_type_count,

    k_simulation_entity_type_first_game_engine = _simulation_entity_type_sandbox_engine,
    k_simulation_entity_type_last_game_engine = _simulation_entity_type_game_engine_megalo_team,
};

/* ---------- definitions */

struct object_definition;

/* ---------- prototypes */

extern long simulation_entity_create(e_simulation_entity_type entity_type, long object_index, long simulation_object_glue_index);
extern void simulation_entity_update(long entity_index, long object_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags);
extern void simulation_entity_force_update(long entity_index, long object_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags);
extern void simulation_entity_delete(long entity_index, long object_index, long simulation_object_glue_index);
extern bool simulation_entity_type_is_object(e_simulation_entity_type entity_type);
extern e_simulation_entity_type simulation_entity_type_from_object_creation(long object_definition_index, long parent_object_index, bool is_garbage);
extern bool object_definition_has_multiplayer_properties(object_definition const * definition);
extern e_simulation_entity_type simulation_entity_type_from_game_engine(void);
extern e_simulation_entity_type simulation_entity_get_type(long entity_index);
extern char const * simulation_entity_type_get_name(e_simulation_entity_type entity_type);
extern bool simulation_entity_indices_are_equivalent(long entity_index_a, long entity_index_b);
extern long simulation_entity_get_simulation_object_glue_index(long entity_index);
extern bool simulation_entity_is_object(long entity_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENTITIES_H__
