#ifndef __REPLICATION_ENTITY_MANAGER_H__
#define __REPLICATION_ENTITY_MANAGER_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_entity_manager.h"

/* ---------- constants */

enum
{
    k_network_maximum_views_per_simulation = 15,
};

#ifndef ENTITY_INDEX_TO_ABSOLUTE_INDEX
#define ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index) ((entity_index) & k_replication_entity_index_mask)
#endif
#ifndef ENTITY_INDEX_TO_SEED
#define ENTITY_INDEX_TO_SEED(entity_index) (static_cast<unsigned long>(entity_index) >> k_replication_entity_seed_shift)
#endif

/* ---------- definitions */

class c_simulation_entity_database;
class c_replication_entity_manager_view;

class c_replication_entity_manager
{
public:
    c_replication_entity_manager(void);
    ~c_replication_entity_manager(void);

    void initialize(void);
    void reset(void);
    void destroy(void);
    void attach_client(c_simulation_entity_database * client);
    void detach_client(c_simulation_entity_database const * client);
    long create_local_entity(e_simulation_entity_type entity_type);
    void delete_local_entity(long entity_index);
    void set_entity_dirty(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask);
    void register_view(long view_index, c_replication_entity_manager_view * view);
    void deregister_view(long view_index);
    bool is_entity_local(long entity_index) const
    {
        s_replication_entity_data * entity = get_entity(entity_index);
        return entity->flags.test(_replication_entity_local_flag);
    }
    bool is_entity_allocated(long entity_index) const
    {
        return try_and_get_entity(entity_index) != NULL;
    }
    bool is_entity_being_deleted(long entity_index) const
    {
        s_replication_entity_data * entity = get_entity(entity_index);
        return entity->flags.test(_replication_entity_marked_for_deletion_flag);
    }
    void validate(void) const;
    void dump_state(void) const;
    void make_all_local(void);
    static unsigned char rotate_seed(unsigned char seed);
    static unsigned long rotate_nonce(unsigned long nonce);
    long rotate_entity_index(long entity_index);

private:
    s_replication_entity_data * get_entity(long entity_index) const
    {
        long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
        s_replication_entity_data * entity = const_cast<s_replication_entity_data *>(&m_entity_data[absolute_index]);
        assert_tag_debug_untracked_jul_11_2011(180, entity_index!=NONE);
        assert_tag_debug_untracked_jul_11_2011(181, absolute_index>=0 && absolute_index<NUMBEROF(m_entity_data));
        assert_tag_debug_untracked_jul_11_2011(182, entity->flags.test(_replication_entity_allocated_flag));
        assert_tag_debug_untracked_jul_11_2011(183, entity->seed==ENTITY_INDEX_TO_SEED(entity_index));
        return entity;
    }
    s_replication_entity_data * try_and_get_entity(long entity_index) const
    {
        long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
        s_replication_entity_data * result = NULL;
        if (VALID_INDEX(absolute_index, NUMBEROF(m_entity_data)))
        {
            s_replication_entity_data * entity = const_cast<s_replication_entity_data *>(&m_entity_data[absolute_index]);
            if (entity->flags.test(_replication_entity_allocated_flag) && entity->seed == ENTITY_INDEX_TO_SEED(entity_index))
            {
                result = entity;
            }
        }
        return result;
    }
    void notify_delete_remote_entity(long entity_index, bool deletion_from_entity_collision);
    void notify_creation_sent(long entity_index);
    void write_update_description_to_string(
        long entity_index,
        c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
        unsigned long update_timestamp,
        void const * telemetry_data,
        long buffer_length,
        char * buffer);
    void acknowledge_entity_deletion(long view_index, long entity_index, bool explicit_deletion);
    long find_slot_for_creation(e_simulation_entity_type entity_type);
    long preallocate_entity(e_simulation_entity_type entity_type);
    long create_local_entity_internal(long absolute_index);
    void create_remote_entity_internal(long entity_index, unsigned long creation_nonce);
    void delete_entity_internal(long entity_index);

    c_simulation_entity_database * m_client; // 0x0
    c_replication_entity_manager_view * m_views[k_network_maximum_views_per_simulation]; // 0x4
    unsigned long m_view_mask; // 0x40
    long m_current_view_index; // 0x44
    s_static_array<s_replication_entity_data, k_replication_entity_table_length> m_entity_data; // 0x48
    long m_entity_creation_start_position[k_replication_entity_allocation_bucket_count]; // 0x3048
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __REPLICATION_ENTITY_MANAGER_H__
