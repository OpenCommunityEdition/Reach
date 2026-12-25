#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_entity_manager.cpp"
/* ---------- headers */

#include <string.h>

#include "omaha\networking\replication\replication_entity_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\networking\replication\replication_entity_manager_view.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_replication_entity_manager::c_replication_entity_manager(void)
{
}

c_replication_entity_manager::~c_replication_entity_manager(void)
{
}

void c_replication_entity_manager::initialize(void)
{
    m_client = NULL;
    m_view_mask = 0;

    for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
    {
        m_views[view_index] = NULL;
    }

    reset();
}

void c_replication_entity_manager::reset(void)
{
    for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
    {
        if (m_views[view_index] != NULL)
        {
            m_current_view_index = view_index;
            m_views[view_index]->reset();
            m_current_view_index = NONE;
        }
    }

    m_current_view_index = NONE;
    m_entity_data.set_memory(0);

    for (long index = 0; index < m_entity_data.get_count(); index++)
    {
        m_entity_data[index].creation_nonce = 1;
    }

    memset(m_entity_creation_start_position, 0, sizeof(m_entity_creation_start_position));
    replication_entity_reset_on_entity_manager_reset();
}

void c_replication_entity_manager::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(89, m_view_mask==0);

    for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(92, m_views[view_index]==NULL);
    }
}

void c_replication_entity_manager::attach_client(c_simulation_entity_database * client)
{
    assert_tag_debug_untracked_jul_11_2011(102, client);
    assert_tag_debug_untracked_jul_11_2011(103, m_client==NULL);
    assert_tag_debug_untracked_jul_11_2011(104, m_view_mask==0);

    m_client = client;
}

void c_replication_entity_manager::detach_client(c_simulation_entity_database const * client)
{
    assert_tag_debug_untracked_jul_11_2011(115, client==m_client);
    m_client = NULL;
}

long c_replication_entity_manager::create_local_entity(e_simulation_entity_type entity_type)
{
    long new_entity_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(128, m_client!=NULL);

    long new_absolute_index = preallocate_entity(entity_type);
    if (new_absolute_index != NONE)
    {
        new_entity_index = create_local_entity_internal(new_absolute_index);
        generate_event(_event_status, "networking:replication:entity: local entity created %lx", new_entity_index);
    }
    else
    {
        generate_event(_event_error, "networking:replication:entity: unable to create local entity for type %d, table is full", entity_type);
        dump_state();
    }

    return new_entity_index;
}

void c_replication_entity_manager::delete_local_entity(long entity_index)
{
    s_replication_entity_data * entity = get_entity(entity_index);
    assert_tag_debug_untracked_jul_11_2011(157, entity->flags.test(_replication_entity_local_flag));
    assert_tag_debug_untracked_jul_11_2011(158, entity->flags.test(_replication_entity_allocated_flag));
    assert_tag_debug_untracked_jul_11_2011(159, !entity->flags.test(_replication_entity_marked_for_deletion_flag));
    assert_tag_debug_untracked_jul_11_2011(160, entity->deletion_mask==0);

    entity->flags.set(_replication_entity_marked_for_deletion_flag, true);
    generate_event(_event_status, "networking:replication:entity: local entity marked for deletion %lx", entity_index);

    assert_tag_debug_untracked_jul_11_2011(166, m_client);
    m_client->notify_mark_entity_for_deletion(entity_index, false);

    if (m_view_mask != 0)
    {
        for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
        {
            if (TEST_BIT(m_view_mask, view_index))
            {
                assert_tag_debug_untracked_jul_11_2011(177, m_views[view_index]!=NULL);
                m_views[view_index]->mark_entity_for_deletion(entity_index);
            }
        }
    }
    else
    {
        entity->flags.set(_replication_entity_requires_explicit_deletion_flag, false);
    }

    if (entity->deletion_mask == 0)
    {
        delete_entity_internal(entity_index);
    }
}

void c_replication_entity_manager::notify_delete_remote_entity(long entity_index, bool deletion_from_entity_collision)
{
    s_replication_entity_data * entity = get_entity(entity_index);
    assert_tag_debug_untracked_jul_11_2011(209, m_client!=NULL);
    assert_tag_debug_untracked_jul_11_2011(210, !entity->flags.test(_replication_entity_local_flag));

    generate_event(_event_status, "networking:replication:entity: remote entity deleted %lx", entity_index);
    entity->flags.set(_replication_entity_marked_for_deletion_flag, true);
    entity->deletion_mask = 0;
    m_client->notify_mark_entity_for_deletion(entity_index, deletion_from_entity_collision);
    delete_entity_internal(entity_index);
}

void c_replication_entity_manager::notify_creation_sent(long entity_index)
{
    assert_tag_debug_untracked_jul_11_2011(229, m_client!=NULL);
    m_client->notify_creation_sent(entity_index);
}

void c_replication_entity_manager::set_entity_dirty(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask)
{
    s_replication_entity_data * entity = get_entity(entity_index);
    assert_tag_debug_untracked_jul_11_2011(240, !update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(241, entity->flags.test(_replication_entity_local_flag));
    assert_tag_debug_untracked_jul_11_2011(242, !entity->flags.test(_replication_entity_marked_for_deletion_flag));

    for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
    {
        if (m_views[view_index] != NULL)
        {
            m_views[view_index]->set_entity_dirty(entity_index, update_mask);
        }
    }
}

void c_replication_entity_manager::register_view(long view_index, c_replication_entity_manager_view * view)
{
    assert_tag_debug_untracked_jul_11_2011(260, m_client!=NULL);
    assert_tag_debug_untracked_jul_11_2011(261, view_index>=0 && view_index<k_network_maximum_views_per_simulation);
    assert_tag_debug_untracked_jul_11_2011(262, m_views[view_index]==NULL);

    m_views[view_index] = view;
    m_view_mask |= FLAG(view_index);

    for (long absolute_index = 0; absolute_index < k_replication_entity_table_length; absolute_index++)
    {
        if (m_entity_data[absolute_index].flags.test(_replication_entity_allocated_flag)
            && m_entity_data[absolute_index].flags.test(_replication_entity_local_flag)
            && !m_entity_data[absolute_index].flags.test(_replication_entity_marked_for_deletion_flag))
        {
            long entity_index = absolute_index | (m_entity_data[absolute_index].seed << k_replication_entity_seed_shift);
            m_views[view_index]->create_entity(entity_index);
            c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> initial_update_mask = m_client->generate_current_entity_update_mask(entity_index);
            if (!initial_update_mask.is_clear())
            {
                m_views[view_index]->set_entity_dirty(entity_index, initial_update_mask);
            }
        }
    }
}

void c_replication_entity_manager::deregister_view(long view_index)
{
    assert_tag_debug_untracked_jul_11_2011(297, view_index>=0 && view_index<k_network_maximum_views_per_simulation);
    assert_tag_debug_untracked_jul_11_2011(298, m_views[view_index]!=NULL);

    m_current_view_index = view_index;
    m_views[view_index]->reset();
    m_current_view_index = NONE;

    for (long absolute_index = 0; absolute_index < k_replication_entity_table_length; absolute_index++)
    {
        if (m_entity_data[absolute_index].flags.test(_replication_entity_allocated_flag)
            && m_entity_data[absolute_index].flags.test(_replication_entity_marked_for_deletion_flag))
        {
            long entity_index = absolute_index | (m_entity_data[absolute_index].seed << k_replication_entity_seed_shift);
            s_replication_entity_data * entity = get_entity(entity_index);
            assert_tag_debug_untracked_jul_11_2011(315, !TEST_BIT(entity->deletion_mask, view_index));
        }
    }

    m_views[view_index] = NULL;
    m_view_mask &= ~FLAG(view_index);
}

void c_replication_entity_manager::write_update_description_to_string(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    unsigned long update_timestamp,
    void const * telemetry_data,
    long buffer_length,
    char * buffer)
{
    s_replication_entity_data * entity = get_entity(entity_index);
    assert_tag_debug_untracked_jul_11_2011(339, m_client!=NULL);
    assert_tag_debug_untracked_jul_11_2011(340, entity->flags.test(_replication_entity_allocated_flag));

    m_client->write_update_description_to_string(entity_index, update_mask, update_timestamp, telemetry_data, buffer_length, buffer);
}

void c_replication_entity_manager::validate(void) const
{
    for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
    {
        if (m_views[view_index] != NULL)
        {
            m_views[view_index]->validate();
        }
    }

    for (long absolute_index = 0; absolute_index < k_replication_entity_table_length; absolute_index++)
    {
        s_replication_entity_data const * entity = &m_entity_data[absolute_index];
        assert_tag_debug_untracked_jul_11_2011(366, entity->creation_nonce != 0);
    }
}

void c_replication_entity_manager::dump_state(void) const
{
    for (long absolute_index = 0; absolute_index < k_replication_entity_table_length; absolute_index++)
    {
        s_replication_entity_data const * entity = &m_entity_data[absolute_index];
        if (entity->flags.test(_replication_entity_allocated_flag))
        {
            long entity_index = absolute_index | (m_entity_data[absolute_index].seed << k_replication_entity_seed_shift);
            generate_event(
                _event_critical,
                "networking:replication:entity: %d: 0x%x '%s'",
                absolute_index,
                entity->flags.get_unsafe(),
                m_client->describe_entity(entity_index).get_string());
        }
    }
}

void c_replication_entity_manager::acknowledge_entity_deletion(long view_index, long entity_index, bool explicit_deletion)
{
    s_replication_entity_data * entity = get_entity(entity_index);
    assert_tag_debug_untracked_jul_11_2011(407, entity->flags.test(_replication_entity_allocated_flag));
    assert_tag_debug_untracked_jul_11_2011(408, entity->flags.test(_replication_entity_marked_for_deletion_flag));
    assert_tag_debug_untracked_jul_11_2011(409, entity->flags.test(_replication_entity_local_flag));
    assert_tag_debug_untracked_jul_11_2011(412, !TEST_BIT(entity->deletion_mask, view_index));

    if (entity->deletion_mask == 0)
    {
        if (explicit_deletion || m_current_view_index == view_index)
        {
            entity->flags.set(_replication_entity_requires_explicit_deletion_flag, false);
        }

        generate_event(_event_status, "networking:replication:entity:local entity deleted %lx after view %d acknowledge", entity_index, view_index);
        delete_entity_internal(entity_index);
    }

    if (!explicit_deletion)
    {
        if (m_current_view_index == view_index)
        {
            // this view is being reset, so the entity does not need an explicit deletion
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(450, entity->flags.test(_replication_entity_processing_for_reuse_flag));
            entity->flags.set(_replication_entity_requires_explicit_deletion_flag, true);
        }
    }
}

void c_replication_entity_manager::make_all_local(void)
{
    assert_tag_debug_untracked_jul_11_2011(464, m_view_mask==0);
    assert_tag_debug_untracked_jul_11_2011(465, m_client!=NULL);

    for (long absolute_entity_index = 0; absolute_entity_index < k_replication_entity_table_length; absolute_entity_index++)
    {
        s_replication_entity_data * entity = &m_entity_data[absolute_entity_index];
        if (entity->flags.test(_replication_entity_allocated_flag))
        {
            long entity_index = absolute_entity_index | (entity->seed << k_replication_entity_seed_shift);
            entity->seed = rotate_seed(entity->seed);
            m_client->rotate_entity_seed(entity_index);
            entity_index = absolute_entity_index | (entity->seed << k_replication_entity_seed_shift);
            entity->flags.set(_replication_entity_requires_explicit_deletion_flag, false);

            if (!entity->flags.test(_replication_entity_local_flag))
            {
                entity->flags.set(_replication_entity_local_flag, true);
                if (m_client->notify_promote_to_authority(entity_index))
                {
                    generate_event(_event_status, "networking:replication:entity:local entity promoted 0x%08x", entity_index);
                }
                else
                {
                    generate_event(_event_status, "networking:replication:entity:local entity promotion denied for 0x%08x", entity_index);
                    delete_local_entity(entity_index);
                }
            }
        }
    }

    validate();
}

unsigned char c_replication_entity_manager::rotate_seed(unsigned char seed)
{
    assert_tag_debug_untracked_jul_11_2011(520, seed>=0 && seed<1<<k_replication_entity_seed_bits);
    return (seed + 1) & ((1 << k_replication_entity_seed_bits) - 1);
}

unsigned long c_replication_entity_manager::rotate_nonce(unsigned long nonce)
{
    assert_tag_debug_untracked_jul_11_2011(528, nonce>=1 && nonce<1<<k_replication_entity_creation_nonce_bits);
    nonce++;
    if (nonce >= (1 << k_replication_entity_creation_nonce_bits))
    {
        nonce = 1;
    }
    return nonce;
}

long c_replication_entity_manager::rotate_entity_index(long entity_index)
{
    long absolute_index = entity_index & k_replication_entity_index_mask;
    unsigned char seed = static_cast<unsigned char>(static_cast<unsigned long>(entity_index) >> k_replication_entity_seed_shift);

    assert_tag_debug_untracked_jul_11_2011(548, entity_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(549, absolute_index>=0 && absolute_index<k_replication_entity_table_length);

    unsigned char new_seed = rotate_seed(seed);
    long new_entity_index = absolute_index | (new_seed << k_replication_entity_seed_shift);
    return new_entity_index;
}

long c_replication_entity_manager::find_slot_for_creation(e_simulation_entity_type entity_type)
{
    long new_absolute_entity_index = NONE;
    long first_absolute_index = NONE;
    long count_to_search = NONE;
    long initial_index = NONE;
    long bucket_index = NONE;
    long search_bucket = 0;
    long last_index = NONE;

    replication_entity_get_allocation_range_for_type(entity_type, &first_absolute_index, &count_to_search, &bucket_index);
    assert_tag_debug_untracked_jul_11_2011(572, first_absolute_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(573, count_to_search!=NONE);

    last_index = first_absolute_index + count_to_search - 1;
    if (bucket_index != NONE)
    {
        search_bucket = bucket_index;
    }

    if (m_entity_creation_start_position[search_bucket] >= first_absolute_index
        && m_entity_creation_start_position[search_bucket] <= first_absolute_index + count_to_search - 1)
    {
        initial_index = m_entity_creation_start_position[search_bucket];
    }
    else
    {
        initial_index = first_absolute_index;
        m_entity_creation_start_position[search_bucket] = NONE;
    }

    for (long entity_index = initial_index; entity_index <= last_index; entity_index++)
    {
        if (!m_entity_data[entity_index].flags.test(_replication_entity_allocated_flag)
            || m_entity_data[entity_index].flags.test(_replication_entity_marked_for_deletion_flag))
        {
            new_absolute_entity_index = entity_index;
            break;
        }
    }

    if (new_absolute_entity_index == NONE && initial_index != first_absolute_index)
    {
        for (long entity_index = first_absolute_index; entity_index < initial_index; entity_index++)
        {
            if (!m_entity_data[entity_index].flags.test(_replication_entity_allocated_flag)
                || m_entity_data[entity_index].flags.test(_replication_entity_marked_for_deletion_flag))
            {
                new_absolute_entity_index = entity_index;
                break;
            }
        }
    }

    if (new_absolute_entity_index != NONE)
    {
        m_entity_creation_start_position[search_bucket] = new_absolute_entity_index + 1;
        if (m_entity_creation_start_position[search_bucket] > last_index)
        {
            m_entity_creation_start_position[search_bucket] = first_absolute_index;
        }
    }

    return new_absolute_entity_index;
}

long c_replication_entity_manager::preallocate_entity(e_simulation_entity_type entity_type)
{
    long new_absolute_entity_index = find_slot_for_creation(entity_type);
    if (new_absolute_entity_index == NONE && replication_entity_get_bucket_encoding_enabled())
    {
        generate_event(
            _event_error,
            "networking:replication: Overflowed a replication entity bucket (entity type %d). Switching to less efficient encoding.",
            entity_type);
        replication_entity_set_bucket_encoding_enabled(false);
        new_absolute_entity_index = find_slot_for_creation(entity_type);
    }

    if (new_absolute_entity_index != NONE)
    {
        if (m_entity_data[new_absolute_entity_index].flags.test(_replication_entity_allocated_flag)
            && m_entity_data[new_absolute_entity_index].flags.test(_replication_entity_marked_for_deletion_flag))
        {
            m_entity_data[new_absolute_entity_index].flags.set(_replication_entity_processing_for_reuse_flag, true);

            for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
            {
                if (TEST_BIT(m_view_mask, view_index))
                {
                    assert_tag_debug_untracked_jul_11_2011(674, m_views[view_index]!=NULL);
                    m_views[view_index]->delete_entity_immediate(
                        new_absolute_entity_index | (m_entity_data[new_absolute_entity_index].seed << k_replication_entity_seed_shift));
                }
                if (!m_entity_data[new_absolute_entity_index].flags.test(_replication_entity_allocated_flag))
                {
                    break;
                }
            }

            m_entity_data[new_absolute_entity_index].flags.set(_replication_entity_processing_for_reuse_flag, false);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(696, !m_entity_data[new_absolute_entity_index].flags.test( _replication_entity_requires_explicit_deletion_flag));
        }

        assert_tag_debug_untracked_jul_11_2011(700, !m_entity_data[new_absolute_entity_index].flags.test(_replication_entity_allocated_flag));
        m_entity_data[new_absolute_entity_index].flags.set(_replication_entity_allocated_flag, true);
    }

    return new_absolute_entity_index;
}

long c_replication_entity_manager::create_local_entity_internal(long absolute_index)
{
    s_replication_entity_data * entity = &m_entity_data[absolute_index];
    assert_tag_debug_untracked_jul_11_2011(719, absolute_index>=0 && absolute_index<NUMBEROF(m_entity_data));
    assert_tag_debug_untracked_jul_11_2011(730, ( m_entity_data[absolute_index].flags & ~( c_replication_entity_flags::make_flag(_replication_entity_allocated_flag) | c_replication_entity_flags::make_flag(_replication_entity_requires_explicit_deletion_flag) ) ).is_clear());

    entity->flags.set(_replication_entity_local_flag, true);
    entity->seed = rotate_seed(entity->seed);
    long entity_index = absolute_index | (entity->seed << k_replication_entity_seed_shift);
    entity->creation_nonce = rotate_nonce(entity->creation_nonce);
    assert_tag_debug_untracked_jul_11_2011(740, entity->creation_nonce!=0);

    for (long view_index = 0; view_index < k_network_maximum_views_per_simulation; view_index++)
    {
        if (m_views[view_index] != NULL)
        {
            m_views[view_index]->create_entity(entity_index);
        }
    }

    return entity_index;
}

void c_replication_entity_manager::create_remote_entity_internal(long entity_index, unsigned long creation_nonce)
{
    long absolute_entity_index = entity_index & k_replication_entity_index_mask;
    s_replication_entity_data * entity = &m_entity_data[absolute_entity_index];
    assert_tag_debug_untracked_jul_11_2011(769, try_and_get_entity(entity_index)==NULL);
    assert_tag_debug_untracked_jul_11_2011(770, !entity->flags.test(_replication_entity_allocated_flag));

    entity->flags.clear();
    entity->flags.set(_replication_entity_allocated_flag, true);
    entity->creation_nonce = creation_nonce;
    assert_tag_debug_untracked_jul_11_2011(776, entity->creation_nonce != 0);
    entity->seed = static_cast<unsigned char>(static_cast<unsigned long>(entity_index) >> k_replication_entity_seed_shift);
    entity->deletion_mask = 0;
}

void c_replication_entity_manager::delete_entity_internal(long entity_index)
{
    s_replication_entity_data * entity = get_entity(entity_index);
    assert_tag_debug_untracked_jul_11_2011(793, m_client!=NULL);
    assert_tag_debug_untracked_jul_11_2011(794, entity->flags.test(_replication_entity_allocated_flag));
    assert_tag_debug_untracked_jul_11_2011(795, entity->flags.test(_replication_entity_marked_for_deletion_flag));
    assert_tag_debug_untracked_jul_11_2011(796, entity->deletion_mask==0);
    if (!entity->flags.test(_replication_entity_processing_for_reuse_flag))
    {
        assert_tag_debug_untracked_jul_11_2011(801, !entity->flags.test(_replication_entity_requires_explicit_deletion_flag));
    }

    m_client->notify_delete_entity(entity_index);
    entity->flags.set(_replication_entity_marked_for_deletion_flag, false);
    entity->flags.set(_replication_entity_allocated_flag, false);
    entity->flags.set(_replication_entity_local_flag, false);
    generate_event(_event_status, "networking:replication:entity: entity deleted %lx", entity_index);
}

/* ---------- private code */
