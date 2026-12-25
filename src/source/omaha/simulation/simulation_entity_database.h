#pragma once
#ifndef __SIMULATION_ENTITY_DATABASE_H__
#define __SIMULATION_ENTITY_DATABASE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"

/* ---------- constants */

enum e_simulation_entity_flag
{
    _simulation_entity_exists_in_gameworld = 0,
    _simulation_entity_flag_1 = 1,
    k_simulation_entity_flag_count = 2
};

/* ---------- definitions */

class c_replication_outgoing_event;

struct s_simulation_entity
{
    long entity_index;
    e_simulation_entity_type entity_type;
    c_flags_no_init<e_simulation_entity_flag, unsigned char, k_simulation_entity_flag_count, s_default_enum_string_resolver> flags;
    unsigned char pad09[3];
    long simulation_object_glue_index;
};

class c_simulation_entity_database
{
public:
    long entity_create(e_simulation_entity_type entity_type);
    void entity_delete(long entity_index);
    s_simulation_entity * entity_get(long entity_index);
    s_simulation_entity * entity_try_and_get(long entity_index);
    bool entity_is_local(long entity_index) const;
    void entity_update(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags, bool force_update);
    void rotate_entity_index(long * entity_index) const;
    void notify_mark_entity_for_deletion(long entity_index, bool deletion_from_entity_collision);
    void notify_creation_sent(long entity_index);
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> generate_current_entity_update_mask(long entity_index);
    void write_update_description_to_string(
        long entity_index,
        c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
        unsigned long update_timestamp,
        void const * telemetry_data,
        long buffer_length,
        char * buffer);
    c_static_string<256> describe_entity(long entity_index) const;
    void rotate_entity_seed(long entity_index);
    bool notify_promote_to_authority(long entity_index);
    void notify_delete_entity(long entity_index);
    char const * get_entity_type_name(e_simulation_entity_type entity_type) const;
    bool entity_is_required_to_join(long entity_index) const;
    void event_reference_add(long entity_index, c_replication_outgoing_event const * event);
    void event_reference_remove(long entity_index, c_replication_outgoing_event const * event);
};

/* ---------- prototypes */

extern e_simulation_entity_type simulation_entity_get_type(long entity_index);
extern long simulation_entity_get_simulation_object_glue_index(long entity_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_ENTITY_DATABASE_H__
