#pragma once
#ifndef __SIMULATION_ENTITY_DATABASE_H__
#define __SIMULATION_ENTITY_DATABASE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\simulation_entity_encoding.h"

/* ---------- constants */

enum
{
    k_simulation_entity_database_maximum_entities = 1024,
};

enum e_simulation_entity_flag
{
    _simulation_entity_exists_in_gameworld = 0,
    _simulation_entity_creation_finalized = 1,
    _simulation_entity_flag_1 = 1,
    k_simulation_entity_flag_count = 2
};

/* ---------- definitions */

class c_bitstream;
class c_replication_entity_manager;
class c_replication_outgoing_event;
class c_simulation_type_collection;
class c_simulation_world;
struct s_received_packet_info;
struct s_replication_allocation_block;
enum e_network_read_result;

struct s_simulation_entity
{
    long entity_index;
    e_simulation_entity_type entity_type;
    c_flags_no_init<e_simulation_entity_flag, unsigned char, k_simulation_entity_flag_count, s_default_enum_string_resolver> flags;
    char event_reference_count; // 0x9
    unsigned char pad0A[2];
    long simulation_object_glue_index; // 0xC
    c_flags_no_init<long, unsigned __int64, 64, s_default_enum_string_resolver> pending_update_mask; // 0x10
    c_flags_no_init<long, unsigned __int64, 64, s_default_enum_string_resolver> force_update_mask; // 0x18
    union
    {
        long field_20; // 0x20
        long highest_update_packet_sequence_number; // 0x20
    };
    long creation_data_size; // 0x24
    void * creation_data; // 0x28
    long state_data_size; // 0x2C
    void * state_data; // 0x30
    unsigned long field_34; // 0x34
    char field_38[4]; // 0x38
    unsigned char pad3C[4];
};

class c_simulation_entity_database
{
public:
    void initialize(c_simulation_world * world, c_replication_entity_manager * entity_manager, c_simulation_type_collection * type_collection);
    void reset(void);
    void destroy(void);
    void process_pending_updates(void);
    long entity_create(e_simulation_entity_type entity_type);
    void entity_delete(long entity_index);
    s_simulation_entity const * entity_get(long entity_index) const;
    s_simulation_entity * entity_get(long entity_index);
    s_simulation_entity const * entity_try_and_get(long entity_index) const;
    s_simulation_entity * entity_try_and_get(long entity_index);
    bool entity_is_local(long entity_index) const;
    void entity_update(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags, bool force_update);
    void rotate_entity_index(long * entity_index) const;
    bool calculate_creation_requirements(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask, void const * telemetry_data, float * out_relevance);
    void write_creation_description_to_string(long entity_index, void const * telemetry_data, long buffer_length, char * buffer);
    bool write_creation_to_packet(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask, void const * telemetry_data, c_bitstream * packet, long must_leave_space_bits, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_update_mask);
    e_network_read_result read_creation_from_packet(long entity_index, long * out_entity_type, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_entity_initial_update_mask, long maximum_block_count, long * block_count, s_replication_allocation_block * blocks, c_bitstream * packet);
    void process_creation(long entity_index, long entity_type, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> initial_update_mask, long block_count, s_replication_allocation_block * blocks);
    bool calculate_update_requirements(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask, unsigned long update_timestamp, void const * telemetry_data, float * out_relevance);
    bool write_update_to_packet(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask, void const * telemetry_data, c_bitstream * packet, long must_leave_space_bits, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_update_mask);
    e_network_read_result read_update_from_packet(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_update_mask, s_received_packet_info const * packet_info, long maximum_block_count, long * block_count, s_replication_allocation_block * blocks, c_bitstream * packet);
    void process_update(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask, long block_count, s_replication_allocation_block * blocks);
    bool calculate_deletion_requirements(long entity_index, void const * telemetry_data, float * out_relevance);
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
    void entity_capture_creation_data(long entity_index);
    static void debug_render(void);

private:
    void entity_create_internal(long entity_index, e_simulation_entity_type entity_type, long creation_data_size, void * creation_data, long state_data_size, void * state_data);
    void entity_delete_gameworld(long entity_index, bool deletion_from_entity_collision);
    void entity_delete_internal(long entity_index);
    void entity_validate_creation_data(long entity_index) const;
    void entity_validate_state_data(long entity_index) const;
    bool entity_allocate_creation_data(e_simulation_entity_type entity_type, long * out_creation_data_size, void ** out_creation_data) const;
    bool entity_allocate_state_data(e_simulation_entity_type entity_type, long * out_state_data_size, void ** out_state_data) const;

    bool m_initialized; // 0x00
    bool m_resetting; // 0x01
    c_simulation_world * m_world; // 0x04
    c_replication_entity_manager * m_entity_manager; // 0x08
    c_simulation_type_collection * m_type_collection; // 0x0C
    s_simulation_entity m_entity_data[k_simulation_entity_database_maximum_entities]; // 0x10
    c_big_flags_typed_no_init<long, k_simulation_entity_database_maximum_entities> m_entity_created_internally_mask; // 0x10010
};

/* ---------- prototypes */

extern e_simulation_entity_type simulation_entity_get_type(long entity_index);
extern long simulation_entity_get_simulation_object_glue_index(long entity_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_ENTITY_DATABASE_H__
