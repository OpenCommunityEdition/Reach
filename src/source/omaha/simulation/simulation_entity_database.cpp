#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_entity_database.cpp"

/* ---------- headers */

#include <limits.h>
#include <string.h>

#include "omaha\simulation\simulation_entity_database.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "networkinglib\simulation_profiler.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\replication\replication_entity_manager.h"
#include "omaha\networking\replication\replication_event.h"
#include "omaha\networking\replication\replication_scheduler.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_entity_encoding.h"
#include "omaha\simulation\simulation_event_definition.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_queue_entities.h"
#include "omaha\simulation\simulation_type_collection.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_simulation_entity_validate = false;

/* ---------- public code */

void c_simulation_entity_database::initialize(
    c_simulation_world * world,
    c_replication_entity_manager * entity_manager,
    c_simulation_type_collection * type_collection)
{
    assert_tag_debug_untracked_jul_11_2011(60, !m_initialized);
    assert_tag_debug_untracked_jul_11_2011(61, world);
    assert_tag_debug_untracked_jul_11_2011(62, world->exists());
    assert_tag_debug_untracked_jul_11_2011(63, entity_manager);
    assert_tag_debug_untracked_jul_11_2011(64, type_collection);

    m_resetting = false;
    m_world = world;
    m_entity_manager = entity_manager;
    m_type_collection = type_collection;
    entity_manager->attach_client(this);
    reset();
    m_initialized = true;
}

void c_simulation_entity_database::reset(void)
{
    m_resetting = true;
    if (!m_initialized)
    {
        memset(m_entity_data, 0, sizeof(m_entity_data));
        m_entity_created_internally_mask.clear();
    }

    for (long absolute_index = 0; absolute_index < k_simulation_entity_database_maximum_entities; absolute_index++)
    {
        s_simulation_entity * entity = &m_entity_data[absolute_index];
        if (m_initialized)
        {
            if (entity->entity_index != NONE)
            {
                entity_delete_internal(entity->entity_index);
            }
        }
        else
        {
            entity->entity_index = NONE;
            entity->entity_type = k_simulation_entity_type_none;
        }
        assert_tag_debug_untracked_jul_11_2011(122, entity->entity_index==NONE);
        assert_tag_debug_untracked_jul_11_2011(123, entity->entity_type==k_simulation_entity_type_none);
        assert_tag_debug_untracked_jul_11_2011(124, entity->creation_data_size==0);
        assert_tag_debug_untracked_jul_11_2011(125, entity->creation_data==NULL);
        assert_tag_debug_untracked_jul_11_2011(126, entity->state_data_size==0);
        assert_tag_debug_untracked_jul_11_2011(127, entity->state_data==NULL);
    }

    assert_tag_debug_untracked_jul_11_2011(130, m_entity_created_internally_mask.is_clear());
    m_resetting = false;
}

void c_simulation_entity_database::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(143, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(144, m_entity_manager);
    reset();
    m_entity_manager->detach_client(this);
    m_initialized = false;
    m_world = NULL;
    m_entity_manager = NULL;
    m_type_collection = NULL;
}

void c_simulation_entity_database::process_pending_updates(void)
{
    assert_tag_debug_untracked_jul_11_2011(166, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(167, m_world);
    assert_tag_debug_untracked_jul_11_2011(168, m_world->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(169, m_world->is_authority());

    for (long absolute_index = 0; absolute_index < k_simulation_entity_database_maximum_entities; absolute_index++)
    {
        if (m_entity_created_internally_mask.test(absolute_index))
        {
            s_simulation_entity * entity = &m_entity_data[absolute_index];
            assert_tag_debug_untracked_jul_11_2011(180, entity->entity_index!=NONE);
            if (!entity->pending_update_mask.is_clear())
            {
                if (entity->flags.test(_simulation_entity_exists_in_gameworld))
                {
                    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
                    t_simulation_entity_update_mask actual_update_mask;

                    assert_tag_debug_untracked_jul_11_2011(190, m_entity_manager);
                    assert_tag_debug_untracked_jul_11_2011(191, m_entity_manager->is_entity_local(entity->entity_index));
                    assert_tag_debug_untracked_jul_11_2011(192, !m_entity_manager->is_entity_being_deleted(entity->entity_index));
                    assert_tag_debug_untracked_jul_11_2011(195, entity_definition!=NULL);
                    assert_tag_debug_untracked_jul_11_2011(196, entity->state_data_size==entity_definition->state_data_size());

                    *static_cast<t_simulation_entity_update_mask_no_init *>(&actual_update_mask) = entity->pending_update_mask;
                    entity_definition->filter_update_flags(&actual_update_mask, true);
                    if (entity_definition->build_updated_state_data(entity, &actual_update_mask, entity->state_data_size, entity->state_data))
                    {
                        t_simulation_entity_update_mask unused_mask;
                        actual_update_mask |= entity->force_update_mask;
                        assert_tag_debug_untracked_jul_11_2011(217, !actual_update_mask.any_flagged_outside_range(0, entity_definition->update_flag_count()-1));
                        entity_validate_state_data(entity->entity_index);
                        if (!actual_update_mask.is_clear())
                        {
                            m_entity_manager->set_entity_dirty(entity->entity_index, actual_update_mask);
                        }
                    }
                    else
                    {
                        generate_event(_event_error, "networking:simulation:entity:process_pending_updates: cannot capture state data for entity [0x%08X] type %d", entity->entity_index, entity->entity_type);
                    }
                }
                entity->pending_update_mask.clear();
                entity->force_update_mask.clear();
            }
        }
    }
}

char const * c_simulation_entity_database::get_entity_type_name(e_simulation_entity_type entity_type) const
{
    assert_tag_debug_untracked_jul_11_2011(260, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(261, m_type_collection);
    return m_type_collection->get_entity_type_name(entity_type);
}

s_simulation_entity const * c_simulation_entity_database::entity_get(long entity_index) const
{
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    assert_tag_debug_untracked_jul_11_2011(271, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(272, m_entity_manager->is_entity_allocated(entity_index));
    assert_tag_debug_untracked_jul_11_2011(273, m_entity_data[absolute_index].entity_index==entity_index);
    return &m_entity_data[absolute_index];
}

s_simulation_entity * c_simulation_entity_database::entity_get(long entity_index)
{
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    assert_tag_debug_untracked_jul_11_2011(284, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(285, m_entity_manager->is_entity_allocated(entity_index));
    assert_tag_debug_untracked_jul_11_2011(286, m_entity_data[absolute_index].entity_index==entity_index);
    return &m_entity_data[absolute_index];
}

s_simulation_entity const * c_simulation_entity_database::entity_try_and_get(long entity_index) const
{
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    s_simulation_entity const * entity = NULL;
    if (entity_index != NONE && m_entity_data[absolute_index].entity_index == entity_index)
    {
        entity = entity_get(entity_index);
    }
    return entity;
}

s_simulation_entity * c_simulation_entity_database::entity_try_and_get(long entity_index)
{
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    s_simulation_entity * entity = NULL;
    if (entity_index != NONE && m_entity_data[absolute_index].entity_index == entity_index)
    {
        entity = entity_get(entity_index);
    }
    return entity;
}

bool c_simulation_entity_database::entity_is_required_to_join(long entity_index) const
{
    s_simulation_entity const * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    assert_tag_debug_untracked_jul_11_2011(334, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(335, entity->simulation_object_glue_index != NONE);
    return entity_definition->entity_replication_required_for_view_activation(entity);
}

bool c_simulation_entity_database::entity_is_local(long entity_index) const
{
    assert_tag_debug_untracked_jul_11_2011(344, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(345, m_world->is_distributed());
    return m_entity_manager->is_entity_local(entity_index);
}

long c_simulation_entity_database::entity_create(e_simulation_entity_type entity_type)
{
    long entity_index = NONE;
    void * creation_data = NULL;
    void * state_data = NULL;
    long creation_data_size;
    long state_data_size;

    assert_tag_debug_untracked_jul_11_2011(360, m_world);
    assert_tag_debug_untracked_jul_11_2011(361, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(362, m_world->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(363, m_world->is_authority());

    if (entity_allocate_creation_data(entity_type, &creation_data_size, &creation_data) &&
        entity_allocate_state_data(entity_type, &state_data_size, &state_data))
    {
        entity_index = m_entity_manager->create_local_entity(entity_type);
        if (entity_index != NONE)
        {
            entity_create_internal(entity_index, entity_type, creation_data_size, creation_data, state_data_size, state_data);
            creation_data = NULL;
            state_data = NULL;
            generate_event(_event_status, "networking:simulation:entity: created entity 0x%08X of type %d", entity_index, entity_type);
        }
        else
        {
            generate_event(_event_error, "networking:simulation:entity: unable to allocate replication instance for new simulation entity (type %d)", entity_type);
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:entity: unable to allocate memory for new simulation entity (type %d)", entity_type);
    }

    if (creation_data != NULL)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 401, _network_memory_block_simulation_entity_creation, creation_data);
    }
    if (state_data != NULL)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 402, _network_memory_block_simulation_entity_state, state_data);
    }

    return entity_index;
}

void c_simulation_entity_database::entity_capture_creation_data(long entity_index)
{
    s_simulation_entity * entity = entity_get(entity_index);
    assert_tag_debug_untracked_jul_11_2011(415, m_world);
    assert_tag_debug_untracked_jul_11_2011(416, m_world->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(417, m_world->is_authority());
    assert_tag_debug_untracked_jul_11_2011(418, m_type_collection);
    assert_tag_debug_untracked_jul_11_2011(421, !entity->flags.test(_simulation_entity_creation_finalized));

    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    assert_tag_debug_untracked_jul_11_2011(424, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(427, entity->creation_data_size==entity_definition->creation_data_size());

    entity_definition->build_creation_data(entity->simulation_object_glue_index, entity->creation_data_size, entity->creation_data);
    assert_tag_debug_untracked_jul_11_2011(431, entity->state_data_size==entity_definition->state_data_size());

    bool baseline_valid = entity_definition->build_baseline_state_data(entity->creation_data_size, entity->creation_data, entity->state_data_size, entity->state_data);
    assert_tag_debug_untracked_jul_11_2011(433, baseline_valid);
    entity_validate_creation_data(entity_index);

    entity->flags.set(_simulation_entity_exists_in_gameworld, true);
    entity->force_update_mask.clear();

    if (simulation_entity_type_is_object(entity_definition->entity_type()))
    {
        t_simulation_entity_update_mask actual_update_mask;
        entity->pending_update_mask.clear();
        actual_update_mask.set_range(0, entity_definition->update_flag_count() - 1, true);
        entity_definition->filter_update_flags(&actual_update_mask, false);
        if (entity_definition->build_updated_state_data(entity, &actual_update_mask, entity->state_data_size, entity->state_data))
        {
            if (!actual_update_mask.is_clear())
            {
                entity_validate_state_data(entity->entity_index);
                m_entity_manager->set_entity_dirty(entity->entity_index, actual_update_mask);
            }
        }
        else
        {
            generate_event(_event_error, "networking:simulation:entity:entity_capture_creation_data: cannot capture state data for entity [0x%08X] type %d", entity->entity_index, entity->entity_type);
        }
    }
    else
    {
        entity->pending_update_mask.set_range(0, entity_definition->update_flag_count() - 1, true);
        entity_definition->filter_update_flags(static_cast<t_simulation_entity_update_mask *>(&entity->pending_update_mask), false);
    }
}

bool simulation_entity_type_is_object(e_simulation_entity_type entity_type)
{
    bool entity_is_object = false;
    switch (entity_type)
    {
        case _simulation_entity_type_biped:
        case _simulation_entity_type_item:
        case _simulation_entity_type_generic:
        case _simulation_entity_type_generic_garbage:
        case _simulation_entity_type_vehicle:
        case _simulation_entity_type_projectile:
        case _simulation_entity_type_weapon:
        case _simulation_entity_type_device:
            entity_is_object = true;
            break;
    }
    return entity_is_object;
}

void c_simulation_entity_database::entity_delete(long entity_index)
{
    assert_tag_debug_untracked_jul_11_2011(490, m_world);
    assert_tag_debug_untracked_jul_11_2011(491, m_world->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(492, m_world->is_authority());
    assert_tag_debug_untracked_jul_11_2011(493, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(494, m_entity_manager->is_entity_local(entity_index));
    m_entity_manager->delete_local_entity(entity_index);
}

void c_simulation_entity_database::entity_update(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    bool force_update)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);

    assert_tag_debug_untracked_jul_11_2011(514, !update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(515, entity->flags.test(_simulation_entity_exists_in_gameworld));
    assert_tag_debug_untracked_jul_11_2011(517, m_world);
    assert_tag_debug_untracked_jul_11_2011(518, m_world->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(519, m_world->is_authority());
    assert_tag_debug_untracked_jul_11_2011(520, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(521, m_entity_manager->is_entity_local(entity_index));
    assert_tag_debug_untracked_jul_11_2011(522, !m_entity_manager->is_entity_being_deleted(entity_index));

    if (!entity_definition->gameworld_attachment_valid(entity->simulation_object_glue_index))
    {
        generate_event(
            _event_error,
            "networking:simulation:entity_database: entity type %d index 0x%8X not attached properly to object_glue 0x%8X (update)",
            entity->entity_type,
            entity_index,
            entity->simulation_object_glue_index);
    }
    else if (simulation_object_glue_get_simulation_entity_index(entity->simulation_object_glue_index) != entity->entity_index)
    {
        generate_event(
            _event_error,
            "networking:simulation:entity_database: entity type %d index 0x%8X (!= 0x%08X) not attached properly to object_glue 0x%8X (update)",
            entity->entity_type,
            entity_index,
            simulation_object_glue_get_simulation_entity_index(entity->simulation_object_glue_index),
            entity->simulation_object_glue_index);
    }

    entity_definition->filter_update_flags(&update_mask, false);
    entity->pending_update_mask |= update_mask;
    if (force_update)
    {
        entity->force_update_mask |= update_mask;
    }
}

void c_simulation_entity_database::rotate_entity_index(long * entity_index) const
{
    assert_tag_debug_untracked_jul_11_2011(564, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(565, entity_index);
    if (*entity_index != NONE)
    {
        *entity_index = m_entity_manager->rotate_entity_index(*entity_index);
    }
}

void c_simulation_entity_database::event_reference_add(long entity_index, c_replication_outgoing_event const * event)
{
    s_simulation_entity * entity = entity_get(entity_index);
    long event_type = event->get_type();
    {
        c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
        assert_tag_debug_untracked_jul_11_2011(587, event_definition);
        assert_tag_debug_untracked_jul_11_2011(588, event_definition->reference_delays_entity_deletion());
        assert_tag_debug_untracked_jul_11_2011(594, !m_entity_manager->is_entity_being_deleted(entity_index));
        assert_tag_debug_untracked_jul_11_2011(596, entity->event_reference_count<CHAR_MAX);
        entity->event_reference_count += 1;
        assert_tag_debug_untracked_jul_11_2011(600, event_type>=0 && event_type<=CHAR_MAX);
        if (entity->field_34 < NUMBEROF(entity->field_38))
        {
            entity->field_38[entity->field_34++] = static_cast<char>(event_type);
        }
    }
}

void c_simulation_entity_database::event_reference_remove(long entity_index, c_replication_outgoing_event const * event)
{
    long event_type = event->get_type();
    s_simulation_entity * entity = entity_try_and_get(entity_index);
    {
        c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
        assert_tag_debug_untracked_jul_11_2011(621, event_definition);
        assert_tag_debug_untracked_jul_11_2011(622, event_definition->reference_delays_entity_deletion());
        if (entity != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(633, entity->event_reference_count>0);
            entity->event_reference_count -= 1;
            for (long i = 0; i < static_cast<long>(entity->field_34); i++)
            {
                if (entity->field_38[i] == event_type)
                {
                    if (i < static_cast<long>(entity->field_34) - 1)
                    {
                        entity->field_38[i] = entity->field_38[entity->field_34 - 1];
                    }
                    entity->field_34--;
                    break;
                }
            }
        }
    }
}

bool c_simulation_entity_database::calculate_creation_requirements(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    void const * in_telemetry_data,
    float * out_relevance)
{
    s_simulation_entity * entity = entity_get(entity_index);
    {
        c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
        s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(in_telemetry_data);
        t_simulation_entity_update_mask potential_update_mask;
        bool can_create = false;

        assert_tag_debug_untracked_jul_11_2011(672, entity_definition);
        assert_tag_debug_untracked_jul_11_2011(673, entity->creation_data_size==entity_definition->creation_data_size());
        assert_tag_debug_untracked_jul_11_2011(678, entity->pending_update_mask.is_clear());
        assert_tag_debug_untracked_jul_11_2011(679, entity->force_update_mask.is_clear());

        if ((telemetry_data->joining && !entity_definition->entity_replication_required_for_view_activation(entity)) ||
            !entity_definition->entity_can_be_created(entity, telemetry_data))
        {
            *out_relevance = 0.0f;
        }
        else
        {
            *out_relevance = simulation_calculate_entity_creation_priority(entity, telemetry_data, NULL);
            can_create = true;
        }

        return can_create;
    }
}

void c_simulation_entity_database::write_creation_description_to_string(
    long entity_index,
    void const * in_telemetry_data,
    long buffer_length,
    char * buffer)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(in_telemetry_data);
    assert_tag_debug_untracked_jul_11_2011(709, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(710, entity->creation_data_size==entity_definition->creation_data_size());
    entity_definition->write_creation_description_to_string(
        entity,
        telemetry_data,
        buffer_length,
        buffer);
}

bool c_simulation_entity_database::write_creation_to_packet(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    void const * in_telemetry_data,
    c_bitstream * packet,
    long must_leave_space_bits,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_update_mask)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(in_telemetry_data);
    t_simulation_entity_update_mask potential_update_mask;
    bool write_success = true;

    assert_tag_debug_untracked_jul_11_2011(732, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(733, entity->creation_data_size==entity_definition->creation_data_size());
    assert_tag_debug_untracked_jul_11_2011(734, entity->state_data_size==entity_definition->state_data_size());
    assert_tag_debug_untracked_jul_11_2011(736, out_update_mask);

    out_update_mask->clear();

    bandwidth_profiler_record_push(
        static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_creation_first) + entity->entity_type),
        _bandwidth_usage_context_send,
        packet);
    simulation_profiler_recorder_record_start(packet, _simulation_profiler_bandwidth_use_context_0, _simulation_profiler_attribute_type_value_1);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_message_type, static_cast<unsigned char>(entity->entity_type));

    packet->write_integer("entity-type", static_cast<unsigned long>(entity->entity_type), k_simulation_entity_type_bits);
    entity_definition->entity_creation_encode(
        entity->creation_data_size,
        entity->creation_data,
        telemetry_data,
        packet,
        true);

    if (packet->get_space_left_in_bits() < must_leave_space_bits)
    {
        write_success = false;
    }

    potential_update_mask = entity_definition->initial_update_mask();
    if (write_success && !potential_update_mask.is_clear())
    {
        t_simulation_entity_update_mask desired_update_mask = update_mask & potential_update_mask;
        packet->write_bool("initial-update-exists", !desired_update_mask.is_clear());
        if (!desired_update_mask.is_clear())
        {
            s_entity_update_encode_data encode_data;
            encode_data.is_creation = true;
            encode_data.update_mask = desired_update_mask;
            encode_data.update_mask_written = out_update_mask;
            encode_data.m_unknown_1C = const_cast<s_simulation_view_telemetry_data *>(telemetry_data);
            encode_data.set_entity_index(entity_index);
            encode_data.entity_type = entity->entity_type;
            encode_data.state_data_size = entity->state_data_size;
            encode_data.state_data = entity->state_data;
            encode_data.bitstream = packet;
            encode_data.m_unknown_28 = must_leave_space_bits;
            encode_data.m_unknown_2C = true;
            entity_validate_state_data(entity_index);
            bool wrote_update = entity_definition->entity_update_encode(&encode_data);
            assert_tag_debug_untracked_jul_11_2011(785, (*out_update_mask&~desired_update_mask).is_clear());
            if (!wrote_update || *out_update_mask != desired_update_mask)
            {
                generate_event(
                    _event_verbose,
                    "networking:simulation:entity:write_creation_to_packet: entity %d/%s/0x%08X unable to write entire initial update (write-%s, actual 0x%08X, desired 0x%08X)",
                    entity->entity_type,
                    entity_definition->entity_type_name(),
                    entity_index,
                    wrote_update ? "success" : "failed",
                    *out_update_mask,
                    desired_update_mask);
                write_success = false;
            }
        }
    }

    if (write_success)
    {
        simulation_profiler_recorder_record_stop(packet);
    }
    else
    {
        simulation_profiler_recorder_record_cancel();
    }
    bandwidth_profiler_record_pop(
        static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_creation_first) + entity->entity_type),
        _bandwidth_usage_context_send,
        packet);

    return write_success;
}

e_network_read_result c_simulation_entity_database::read_creation_from_packet(
    long entity_index,
    long * out_entity_type,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_entity_initial_update_mask,
    long maximum_block_count,
    long * block_count,
    s_replication_allocation_block * blocks,
    c_bitstream * packet)
{
    e_network_read_result result = _network_read_result_corrupt;
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    assert_tag_debug_untracked_jul_11_2011(846, absolute_index>=0 && absolute_index<k_simulation_entity_database_maximum_entities);
    assert_tag_debug_untracked_jul_11_2011(847, packet);

    e_simulation_entity_type entity_type = static_cast<e_simulation_entity_type>(packet->read_integer("entity-type", k_simulation_entity_type_bits));
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity_type);

    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope tag_defense(false);
        if (entity_definition != NULL)
        {
            long object_glue_size;
            {
                c_simulation_queue_element ** simulation_queue_element_data;
                {
                    void * creation_data;
                    {
                        long state_data_size;
                        {
                            long creation_data_size;
                            {
                                long * object_glue_data;
                                {
                                    void * state_data;
                                    {
                                        long simulation_queue_element_size;
                                        creation_data_size = entity_definition->creation_data_size();
                                        state_data_size = entity_definition->state_data_size();
                                        creation_data = NULL;
                                        state_data = NULL;
                                        object_glue_data = NULL;
                                        object_glue_size = sizeof(long);
                                        simulation_queue_element_data = NULL;
                                        simulation_queue_element_size = sizeof(c_simulation_queue_element *);
            if (creation_data_size > 0)
            {
                creation_data = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 871, _network_memory_block_simulation_entity_creation, creation_data_size);
                if (creation_data == NULL)
                {
                    char heapbuf[1024];
                    generate_event(
                        _event_error,
                        "networking:simulation:entity: OUT OF MEMORY allocating %s creation data [%d] bytes [%s]",
                        entity_definition->entity_type_name(),
                        creation_data_size,
                        network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
                    result = _network_read_result_discarded;
                }
            }

            state_data = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 886, _network_memory_block_simulation_entity_state, state_data_size);
            if (state_data == NULL)
            {
                char heapbuf[1024];
                generate_event(
                    _event_error,
                    "networking:simulation:entity: OUT OF MEMORY allocating %s state data [%d] bytes, heap [%s]",
                    entity_definition->entity_type_name(),
                    state_data_size,
                    network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
                result = _network_read_result_discarded;
            }

            object_glue_data = static_cast<long *>(network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 900, _network_memory_block_forward_object_glue_element, object_glue_size));
            if (object_glue_data == NULL)
            {
                char heapbuf[1024];
                generate_event(
                    _event_error,
                    "networking:simulation:entity: OUT OF MEMORY allocating %s object_glue data [%d] bytes [%s]",
                    entity_definition->entity_type_name(),
                    object_glue_size,
                    network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
                result = _network_read_result_discarded;
            }

            simulation_queue_element_data = static_cast<c_simulation_queue_element **>(network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 914, _network_memory_block_forward_simulation_queue_element, simulation_queue_element_size));
            if (simulation_queue_element_data == NULL)
            {
                char heapbuf[1024];
                generate_event(
                    _event_error,
                    "networking:simulation:entity: OUT OF MEMORY allocating %s simulation queue data [%d] bytes [%s]",
                    entity_definition->entity_type_name(),
                    simulation_queue_element_size,
                    network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
                result = _network_read_result_discarded;
            }

            if ((creation_data_size == 0 || creation_data != NULL) && state_data != NULL && object_glue_data != NULL && simulation_queue_element_data != NULL)
            {
                if (creation_data_size > 0)
                {
                    memset(creation_data, 0, creation_data_size);
                }

                bandwidth_profiler_record_push(
                    static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_creation_first) + entity_type),
                    _bandwidth_usage_context_receive,
                    packet);
                simulation_profiler_recorder_record_start(packet, _simulation_profiler_bandwidth_use_context_1, _simulation_profiler_attribute_type_value_1);
                simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_message_type, static_cast<unsigned char>(entity_type));
                simulation_profiler_recorder_set_current_object_index(NONE);

                if (entity_definition->entity_creation_decode(creation_data_size, creation_data, packet, true) &&
                    entity_definition->build_baseline_state_data(creation_data_size, creation_data, state_data_size, state_data))
                {
                    t_simulation_entity_update_mask potential_update_mask = entity_definition->initial_update_mask();
                    t_simulation_entity_update_mask update_mask;
                    bool initial_update_success = true;

                    if (!potential_update_mask.is_clear() && packet->read_bool("initial-update-exists"))
                    {
                        s_entity_update_decode_data decode_data;
                        decode_data.is_creation = true;
                        decode_data.update_mask = &update_mask;
                        decode_data.state_data_size = state_data_size;
                        decode_data.state_data = state_data;
                        decode_data.bitstream = packet;
                        decode_data.m_unknown_14 = true;
                        decode_data.entity_type = entity_definition->entity_type();

                        if (entity_definition->entity_update_decode(&decode_data))
                        {
                            if ((update_mask & ~potential_update_mask).is_clear())
                            {
                            }
                            else
                            {
                                generate_event(
                                    _event_error,
                                    "networking:simulation:entity:read_update_from_packet: initial creation update read [0x%08X] (expecting mask of [0x%08X]) for entity [0x%08X] type %d",
                                    update_mask,
                                    potential_update_mask,
                                    entity_type,
                                    entity_definition->entity_type_name(),
                                    entity_index);
                                initial_update_success = false;
                            }
                        }
                        else
                        {
                            generate_event(
                                _event_error,
                                "networking:simulation:entity:read_update_from_packet: failed to decode initial creation update for entity %d/%s/0x%08X",
                                entity_type,
                                entity_definition->entity_type_name(),
                                entity_index);
                            initial_update_success = false;
                        }
                    }

                    simulation_profiler_recorder_record_stop(packet);

                    if (initial_update_success)
                    {
                        s_simulation_queue_entity_data entity_data;
                        entity_data.entity_index = entity_index;
                        entity_data.entity_type = entity_type;
                        entity_data.creation_data_size = creation_data_size;
                        entity_data.creation_data = creation_data;
                        entity_data.state_data_size = state_data_size;
                        entity_data.state_data = state_data;
                        if (packet->read_only_for_consistency())
                        {
                        }
                        else if (!simulation_queue_entity_creation_allocate(&entity_data, update_mask, simulation_queue_element_data, object_glue_data))
                        {
                            initial_update_success = false;
                        }
                    }

                    if (initial_update_success)
                    {
                        assert_tag_debug_untracked_jul_11_2011(1019, out_entity_type);
                        assert_tag_debug_untracked_jul_11_2011(1020, out_entity_initial_update_mask);
                        *out_entity_type = entity_type;
                        *out_entity_initial_update_mask = update_mask;
                        assert_tag_debug_untracked_jul_11_2011(1024, block_count);
                        assert_tag_debug_untracked_jul_11_2011(1025, blocks);
                        assert_tag_debug_untracked_jul_11_2011(1026, *block_count+4<=maximum_block_count);

                        blocks[*block_count].block_type = _network_memory_block_simulation_entity_creation;
                        blocks[*block_count].block_size = static_cast<short>(creation_data_size);
                        blocks[*block_count].block_data = creation_data;
                        blocks[*block_count + 1].block_type = _network_memory_block_simulation_entity_state;
                        blocks[*block_count + 1].block_size = static_cast<short>(state_data_size);
                        blocks[*block_count + 1].block_data = state_data;
                        blocks[*block_count + 2].block_type = _network_memory_block_forward_object_glue_element;
                        blocks[*block_count + 2].block_size = static_cast<short>(object_glue_size);
                        blocks[*block_count + 2].block_data = object_glue_data;
                        blocks[*block_count + 3].block_type = _network_memory_block_forward_simulation_queue_element;
                        blocks[*block_count + 3].block_size = static_cast<short>(simulation_queue_element_size);
                        blocks[*block_count + 3].block_data = simulation_queue_element_data;
                        *block_count += 4;
                        creation_data = NULL;
                        state_data = NULL;
                        object_glue_data = NULL;
                        simulation_queue_element_data = NULL;
                        result = _network_read_result_ok;
                    }
                    else
                    {
                        generate_event(
                            _event_error,
                            "networking:simulation:entity:read_creation_from_packet: unable to read initial update for entity %d/%s/[0x%08X]",
                            entity_type,
                            entity_definition->entity_type_name(),
                            entity_index);
                        result = _network_read_result_corrupt;
                        vassert_tag_debug_untracked_jul_11_2011(1063, !packet->read_only_for_consistency(), "entity initial update decode failed consistency checking a packet");
                    }
                }
                else
                {
                    generate_event(
                        _event_error,
                        "networking:simulation:entity:read_creation_from_packet: corrupt creation data reading entity %d/%s/[0x%08X]",
                        entity_type,
                        entity_definition->entity_type_name(),
                        entity_index);
                    result = _network_read_result_corrupt;
                    vassert_tag_debug_untracked_jul_11_2011(1075, !packet->read_only_for_consistency(), "entity creation data decode failed consistency checking a packet");
                }

                simulation_profiler_recorder_record_cancel_if_necessary();
                bandwidth_profiler_record_pop(
                    static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_creation_first) + entity_type),
                    _bandwidth_usage_context_receive,
                    packet);
            }

            if (creation_data != NULL)
            {
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1084, _network_memory_block_simulation_entity_creation, creation_data);
            }
            if (state_data != NULL)
            {
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1085, _network_memory_block_simulation_entity_state, state_data);
            }
            if (object_glue_data != NULL)
            {
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1086, _network_memory_block_forward_object_glue_element, object_glue_data);
            }
            if (simulation_queue_element_data != NULL)
            {
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1087, _network_memory_block_forward_simulation_queue_element, simulation_queue_element_data);
            }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            generate_event(_event_error, "networking:simulation:entity:read_creation_from_packet: unknown entity type %d", entity_type);
            result = _network_read_result_corrupt;
        }
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:entity:read_creation_from_packet: discarding packet because tags are unavailable");
        result = _network_read_result_discarded;
    }

    return result;
}

void c_simulation_entity_database::process_creation(
    long entity_index,
    long entity_type,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> initial_update_mask,
    long block_count,
    s_replication_allocation_block * blocks)
{
    long creation_data_size;
    void * creation_data;
    long state_data_size;
    void * state_data;
    long simulation_object_glue_index = NONE;
    c_simulation_queue_element * simulation_queue_element = NULL;

    assert_tag_debug_untracked_jul_11_2011(1125, entity_index!=NONE);
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    assert_tag_debug_untracked_jul_11_2011(1127, absolute_index>=0 && absolute_index<k_simulation_entity_database_maximum_entities);
    assert_tag_debug_untracked_jul_11_2011(1130, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(1131, m_entity_manager->is_entity_allocated(entity_index));
    assert_tag_debug_untracked_jul_11_2011(1135, entity_type!=NONE);
    assert_tag_debug_untracked_jul_11_2011(1136, block_count==4);
    assert_tag_debug_untracked_jul_11_2011(1137, blocks[0].block_type==_network_memory_block_simulation_entity_creation);
    assert_tag_debug_untracked_jul_11_2011(1138, blocks[1].block_type==_network_memory_block_simulation_entity_state);
    assert_tag_debug_untracked_jul_11_2011(1139, blocks[2].block_type==_network_memory_block_forward_object_glue_element);
    assert_tag_debug_untracked_jul_11_2011(1140, blocks[3].block_type==_network_memory_block_forward_simulation_queue_element);

    creation_data_size = blocks[0].block_size;
    creation_data = blocks[0].block_data;
    state_data_size = blocks[1].block_size;
    state_data = blocks[1].block_data;
    simulation_object_glue_index = *static_cast<long *>(blocks[2].block_data);
    simulation_queue_element = *static_cast<c_simulation_queue_element **>(blocks[3].block_data);

    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1150, _network_memory_block_forward_object_glue_element, blocks[2].block_data);
    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1151, _network_memory_block_forward_simulation_queue_element, blocks[3].block_data);
    memset(blocks, 0, sizeof(s_replication_allocation_block) * block_count);

    assert_tag_debug_untracked_jul_11_2011(1157, entity_type!=NONE);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(static_cast<e_simulation_entity_type>(entity_type));
    assert_tag_debug_untracked_jul_11_2011(1159, entity_definition!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1162, creation_data_size==entity_definition->creation_data_size());
    assert_tag_debug_untracked_jul_11_2011(1163, state_data_size==entity_definition->state_data_size());
    assert_tag_debug_untracked_jul_11_2011(1164, (creation_data==NULL)==(creation_data_size==0));
    assert_tag_debug_untracked_jul_11_2011(1165, (state_data==NULL)==(state_data_size==0));
    assert_tag_debug_untracked_jul_11_2011(1166, simulation_object_glue_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(1167, simulation_queue_element != NULL);

    entity_create_internal(entity_index, static_cast<e_simulation_entity_type>(entity_type), creation_data_size, creation_data, state_data_size, state_data);
    s_simulation_entity * entity = entity_get(entity_index);
    assert_tag_debug_untracked_jul_11_2011(1173, entity!=NULL);
    entity_validate_creation_data(entity_index);
    entity_validate_state_data(entity_index);
    entity->simulation_object_glue_index = simulation_object_glue_index;
    simulation_object_glue_set_simulation_entity_index(entity->simulation_object_glue_index, entity->entity_index);
    simulation_queue_entity_creation_insert(simulation_queue_element);
    entity->flags.set(_simulation_entity_exists_in_gameworld, true);
}

bool c_simulation_entity_database::calculate_update_requirements(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    unsigned long update_timestamp,
    void const * in_telemetry_data,
    float * out_relevance)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(in_telemetry_data);
    bool can_update = false;

    assert_tag_debug_untracked_jul_11_2011(1206, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(1207, entity->state_data_size==entity_definition->state_data_size());
    assert_tag_debug_untracked_jul_11_2011(1212, entity->pending_update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(1213, entity->force_update_mask.is_clear());

    if (telemetry_data->joining)
    {
        *out_relevance = 0.0f;
    }
    else
    {
        s_entity_evaluate_update_inputs update_inputs;
        s_entity_evaluate_update_outputs update_outputs;
        assert_tag_debug_untracked_jul_11_2011(1225, !update_mask.is_clear());
        update_inputs.update_mask = update_mask;
        update_inputs.update_timestamp = update_timestamp;
        update_inputs.telemetry_data = telemetry_data;
        update_inputs.state_data = entity->state_data;
        entity_definition->evaluate_update_cost(entity, &update_inputs, &update_outputs);
        *out_relevance = simulation_calculate_entity_update_priority(entity, &update_inputs, NULL, NULL);
        can_update = true;
    }

    return can_update;
}

void c_simulation_entity_database::write_update_description_to_string(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    unsigned long update_timestamp,
    void const * in_telemetry_data,
    long buffer_length,
    char * buffer)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    s_entity_evaluate_update_inputs inputs;

    assert_tag_debug_untracked_jul_11_2011(1255, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(1256, entity->state_data_size==entity_definition->state_data_size());

    inputs.update_mask = update_mask;
    inputs.update_timestamp = update_timestamp;
    inputs.telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(in_telemetry_data);
    inputs.state_data = entity->state_data;
    entity_definition->write_update_description_to_string(entity, &inputs, buffer_length, buffer);
}

bool c_simulation_entity_database::write_update_to_packet(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    void const * in_telemetry_data,
    c_bitstream * packet,
    long must_leave_space_bits,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_update_mask)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(in_telemetry_data);
    long object_index = simulation_object_glue_get_object_index(entity->simulation_object_glue_index);
    bool wrote_update = false;
    s_entity_update_encode_data encode_data;

    assert_tag_debug_untracked_jul_11_2011(1286, !update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(1287, packet);
    assert_tag_debug_untracked_jul_11_2011(1288, out_update_mask);
    assert_tag_debug_untracked_jul_11_2011(1291, entity_definition!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1292, entity->state_data_size==entity_definition->state_data_size());

    entity_validate_state_data(entity_index);

    encode_data.is_creation = false;
    encode_data.update_mask = update_mask;
    encode_data.update_mask_written = out_update_mask;
    encode_data.m_unknown_1C = const_cast<s_simulation_view_telemetry_data *>(telemetry_data);
    encode_data.set_entity_index(entity_index);
    encode_data.entity_type = entity->entity_type;
    encode_data.state_data_size = entity->state_data_size;
    encode_data.state_data = entity->state_data;
    encode_data.bitstream = packet;
    encode_data.m_unknown_28 = must_leave_space_bits;
    encode_data.m_unknown_2C = true;

    out_update_mask->clear();
    bandwidth_profiler_record_push(
        static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_update_first) + entity->entity_type),
        _bandwidth_usage_context_send,
        packet);
    simulation_profiler_recorder_record_start(packet, _simulation_profiler_bandwidth_use_context_0, _simulation_profiler_attribute_type_value_2);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_message_type, static_cast<unsigned char>(entity->entity_type));
    simulation_profiler_recorder_set_current_object_index(object_index);
    wrote_update = entity_definition->entity_update_encode(&encode_data);
    simulation_profiler_recorder_set_current_object_index(NONE);
    simulation_profiler_recorder_record_stop(packet);
    bandwidth_profiler_record_pop(
        static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_update_first) + entity->entity_type),
        _bandwidth_usage_context_send,
        packet);

    wrote_update = wrote_update && !out_update_mask->is_clear();
    return wrote_update;
}

e_network_read_result c_simulation_entity_database::read_update_from_packet(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> * out_update_mask,
    s_received_packet_info const * packet_info,
    long maximum_block_count,
    long * block_count,
    s_replication_allocation_block * blocks,
    c_bitstream * packet)
{
    e_network_read_result read_result = _network_read_result_corrupt;
    s_simulation_entity * entity = entity_try_and_get(entity_index);

    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope tag_defense(false);
        if (entity != NULL)
        {
            c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
            bool state_data_valid = false;
            c_simulation_queue_element ** simulation_queue_element_data = NULL;
            long simulation_queue_element_size = sizeof(c_simulation_queue_element *);
            assert_tag_debug_untracked_jul_11_2011(1354, entity_definition!=NULL);
            assert_tag_debug_untracked_jul_11_2011(1355, entity->state_data_size==entity_definition->state_data_size());

            void * state_data = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1357, _network_memory_block_simulation_entity_state, entity->state_data_size);
            if (state_data != NULL)
            {
                if (packet->read_only_for_consistency())
                {
                    memset(state_data, 0, entity->state_data_size);
                    state_data_valid = entity_definition->build_baseline_state_data(entity->creation_data_size, entity->creation_data, entity->state_data_size, state_data);
                    if (!state_data_valid)
                    {
                        generate_event(
                            _event_error,
                            "networking:simulation:entity:read_update_from_packet: unable to build baseline data for entity [0x%08X] type %d",
                            entity_index,
                            entity->entity_type);
                        read_result = _network_read_result_corrupt;
                    }
                }
                else
                {
                    memcpy(state_data, entity->state_data, entity->state_data_size);
                    state_data_valid = true;
                }
            }
            else
            {
                char heapbuf[1024];
                generate_event(
                    _event_error,
                    "networking:simulation:entity: OUT OF MEMORY allocating %s pending state data [%d] bytes, heap [%s]",
                    entity_definition->entity_type_name(),
                    entity->state_data_size,
                    network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
                read_result = _network_read_result_discarded;
            }

            simulation_queue_element_data = static_cast<c_simulation_queue_element **>(network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1398, _network_memory_block_forward_simulation_queue_element, simulation_queue_element_size));
            if (simulation_queue_element_data == NULL)
            {
                char heapbuf[1024];
                generate_event(
                    _event_error,
                    "networking:simulation:entity: OUT OF MEMORY allocating %s simulation queue data for update [%d] bytes [%s]",
                    entity_definition->entity_type_name(),
                    simulation_queue_element_size,
                    network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
                read_result = _network_read_result_discarded;
            }

            if (state_data_valid)
            {
                t_simulation_entity_update_mask update_mask;
                long object_index = simulation_object_glue_get_object_index(entity->simulation_object_glue_index);
                s_entity_update_decode_data decode_data;
                bool out_of_order = false;

                if (!packet->read_only_for_consistency())
                {
                    if (packet_info->out_of_order)
                    {
                        if (packet_info->sequence_number > entity->highest_update_packet_sequence_number)
                        {
                            out_of_order = false;
                        }
                        else
                        {
                            out_of_order = true;
                        }
                    }
                    else
                    {
                        out_of_order = false;
                        assert_tag_debug_untracked_jul_11_2011(1446, packet_info->sequence_number > entity->highest_update_packet_sequence_number);
                    }
                    entity->highest_update_packet_sequence_number = MAX(entity->highest_update_packet_sequence_number, packet_info->sequence_number);
                }

                decode_data.is_creation = false;
                decode_data.update_mask = &update_mask;
                decode_data.state_data_size = entity->state_data_size;
                decode_data.state_data = state_data;
                decode_data.bitstream = packet;
                decode_data.m_unknown_14 = true;
                decode_data.entity_type = entity_definition->entity_type();

                bandwidth_profiler_record_push(
                    static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_update_first) + entity->entity_type),
                    _bandwidth_usage_context_receive,
                    packet);
                simulation_profiler_recorder_record_start(packet, _simulation_profiler_bandwidth_use_context_1, _simulation_profiler_attribute_type_value_2);
                simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_message_type, static_cast<unsigned char>(entity->entity_type));
                simulation_profiler_recorder_set_current_object_index(object_index);

                if (entity_definition->entity_update_decode(&decode_data))
                {
                    s_simulation_queue_entity_data entity_data;
                    entity_data.entity_index = entity_index;
                    entity_data.entity_type = entity->entity_type;
                    entity_data.creation_data_size = entity->creation_data_size;
                    entity_data.creation_data = entity->creation_data;
                    entity_data.state_data_size = entity->state_data_size;
                    entity_data.state_data = state_data;

                    simulation_profiler_recorder_record_stop(packet);

                    if (packet->read_only_for_consistency())
                    {
                    }
                    else if (!simulation_queue_entity_update_allocate(&entity_data, entity->simulation_object_glue_index, update_mask, out_of_order, simulation_queue_element_data))
                    {
                        state_data_valid = false;
                    }
                    if (state_data_valid)
                    {
                        assert_tag_debug_untracked_jul_11_2011(1501, out_update_mask);
                        *out_update_mask = update_mask;
                        assert_tag_debug_untracked_jul_11_2011(1504, block_count);
                        assert_tag_debug_untracked_jul_11_2011(1505, blocks);
                        assert_tag_debug_untracked_jul_11_2011(1506, *block_count+2<=maximum_block_count);

                        blocks[*block_count].block_type = _network_memory_block_simulation_entity_state;
                        blocks[*block_count].block_size = static_cast<short>(entity->state_data_size);
                        blocks[*block_count].block_data = state_data;
                        blocks[*block_count + 1].block_type = _network_memory_block_forward_simulation_queue_element;
                        blocks[*block_count + 1].block_size = static_cast<short>(simulation_queue_element_size);
                        blocks[*block_count + 1].block_data = simulation_queue_element_data;
                        *block_count += 2;
                        state_data = NULL;
                        simulation_queue_element_data = NULL;
                        read_result = _network_read_result_ok;
                    }
                }
                else
                {
                    generate_event(
                        _event_error,
                        "networking:simulation:entity:read_update_from_packet: failed to decode update for entity [0x%08X] type %d",
                        entity_index,
                        entity->entity_type);
                    read_result = _network_read_result_corrupt;
                    vassert_tag_debug_untracked_jul_11_2011(1536, !packet->read_only_for_consistency(), "entity decode failed consistency checking a packet");
                }

                simulation_profiler_recorder_record_cancel_if_necessary();
                bandwidth_profiler_record_pop(
                    static_cast<e_bandwidth_usage_type>(static_cast<long>(_bandwidth_usage_type_simulation_entity_update_first) + entity->entity_type),
                    _bandwidth_usage_context_receive,
                    packet);
            }

            if (state_data != NULL)
            {
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1545, _network_memory_block_simulation_entity_state, state_data);
            }
            if (simulation_queue_element_data != NULL)
            {
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1546, _network_memory_block_forward_simulation_queue_element, simulation_queue_element_data);
            }
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:entity:read_update_from_packet: invalid entity 0x%08X", entity_index);
            read_result = _network_read_result_corrupt;
        }
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:entity:read_update_from_packet: discarding packet because tags are unavailable");
        read_result = _network_read_result_discarded;
    }

    return read_result;
}

void c_simulation_entity_database::process_update(
    long entity_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask,
    long block_count,
    s_replication_allocation_block * blocks)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);

    assert_tag_debug_untracked_jul_11_2011(1574, entity_definition!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1575, !update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(1578, block_count==2);
    assert_tag_debug_untracked_jul_11_2011(1579, blocks[0].block_type==_network_memory_block_simulation_entity_state);
    assert_tag_debug_untracked_jul_11_2011(1580, blocks[0].block_size==entity->state_data_size);
    assert_tag_debug_untracked_jul_11_2011(1581, blocks[0].block_data!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1582, blocks[1].block_type==_network_memory_block_forward_simulation_queue_element);
    assert_tag_debug_untracked_jul_11_2011(1583, blocks[1].block_size==sizeof(c_simulation_queue_element *));
    assert_tag_debug_untracked_jul_11_2011(1584, blocks[1].block_data!=NULL);

    memcpy(entity->state_data, blocks[0].block_data, entity->state_data_size);
    c_simulation_queue_element * simulation_queue_element = *static_cast<c_simulation_queue_element **>(blocks[1].block_data);
    simulation_queue_entity_update_insert(simulation_queue_element);
    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1595, _network_memory_block_forward_simulation_queue_element, blocks[1].block_data);
    memset(&blocks[1], 0, sizeof(s_replication_allocation_block));
}

bool c_simulation_entity_database::calculate_deletion_requirements(long entity_index, void const * in_telemetry_data, float * out_relevance)
{
    s_simulation_entity * entity = entity_get(entity_index);
    {
        bool can_delete = false;
        if (entity->event_reference_count > 0)
        {
            *out_relevance = 0.0f;
        }
        else
        {
            *out_relevance = 0.85f;
            can_delete = true;
        }
        return can_delete;
    }
}

void c_simulation_entity_database::notify_mark_entity_for_deletion(long entity_index, bool deletion_from_entity_collision)
{
    entity_delete_gameworld(entity_index, deletion_from_entity_collision);
}

void c_simulation_entity_database::notify_delete_entity(long entity_index)
{
    s_simulation_entity * entity = entity_get(entity_index);
    assert_tag_debug_untracked_jul_11_2011(1652, !entity->flags.test(_simulation_entity_exists_in_gameworld));
    entity_delete_internal(entity_index);
}

bool c_simulation_entity_database::notify_promote_to_authority(long entity_index)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    assert_tag_debug_untracked_jul_11_2011(1670, entity->creation_data_size==entity_definition->creation_data_size());
    assert_tag_debug_untracked_jul_11_2011(1671, entity->state_data_size==entity_definition->state_data_size());
    entity_definition->build_baseline_state_data(entity->creation_data_size, entity->creation_data, entity->state_data_size, entity->state_data);
    entity->pending_update_mask.set_range(0, entity_definition->update_flag_count() - 1, true);
    entity_definition->filter_update_flags(static_cast<t_simulation_entity_update_mask *>(&entity->pending_update_mask), false);
    simulation_queue_entity_promotion_insert(entity);
    return true;
}

void c_simulation_entity_database::notify_creation_sent(long entity_index)
{
    s_simulation_entity * entity = entity_get(entity_index);
    entity->flags.set(_simulation_entity_creation_finalized, true);
}

void c_simulation_entity_database::rotate_entity_seed(long entity_index)
{
    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    s_simulation_entity * entity = &m_entity_data[absolute_index];
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    assert_tag_debug_untracked_jul_11_2011(1705, entity->entity_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(1706, entity->simulation_object_glue_index != NONE);
    entity->entity_index = m_entity_manager->rotate_entity_index(entity->entity_index);
    entity_definition->rotate_entity_indices(entity);
    if (entity->simulation_object_glue_index != NONE)
    {
        simulation_object_glue_set_simulation_entity_index(entity->simulation_object_glue_index, entity->entity_index);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1721, !entity->flags.test(_simulation_entity_exists_in_gameworld));
        generate_event(_event_warning, "networking:simulation:entity: entity 0x%08X [type %d %s] has no object_glue to rotate entity for", entity->entity_index, entity->entity_type);
    }
}

c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> c_simulation_entity_database::generate_current_entity_update_mask(long entity_index)
{
    s_simulation_entity * entity = entity_get(entity_index);
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
    long baseline_state_data_size = entity_definition->state_data_size();
    t_simulation_entity_update_mask update_mask;
    unsigned char baseline_state_data[k_simulation_entity_maximum_state_data_size];

    assert_tag_debug_untracked_jul_11_2011(1746, baseline_state_data_size<=sizeof(baseline_state_data));
    memset(baseline_state_data, 0, baseline_state_data_size);
    assert_tag_debug_untracked_jul_11_2011(1750, entity->creation_data_size==entity_definition->creation_data_size());
    bool baseline_valid = entity_definition->build_baseline_state_data(entity->creation_data_size, entity->creation_data, baseline_state_data_size, baseline_state_data);
    assert_tag_debug_untracked_jul_11_2011(1752, baseline_valid);
    update_mask.set_range(0, entity_definition->update_flag_count() - 1, true);
    entity_definition->filter_update_flags(&update_mask, false);
    if (entity_definition->build_updated_state_data(entity, &update_mask, baseline_state_data_size, baseline_state_data))
    {
    }
    else
    {
        generate_event(_event_error, "networking:simulation:entity: generate_current_entity_update_mask: cannot build state data for entity [0x%08X] type %d", entity_index, entity->entity_type);
        update_mask.clear();
    }
    return update_mask;
}

c_static_string<256> c_simulation_entity_database::describe_entity(long entity_index) const
{
    c_static_string<256> result;
    s_simulation_entity const * entity = entity_get(entity_index);
    result.print("%s", simulation_entity_type_get_name(entity->entity_type));
    return result;
}

void c_simulation_entity_database::debug_render(void)
{
}

/* ---------- private code */

void c_simulation_entity_database::entity_create_internal(
    long entity_index,
    e_simulation_entity_type entity_type,
    long creation_data_size,
    void * creation_data,
    long state_data_size,
    void * state_data)
{
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity_type);
    assert_tag_debug_untracked_jul_11_2011(1800, m_entity_manager);
    assert_tag_debug_untracked_jul_11_2011(1801, m_entity_manager->is_entity_allocated(entity_index));
    assert_tag_debug_untracked_jul_11_2011(1802, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(1804, creation_data_size==entity_definition->creation_data_size());
    assert_tag_debug_untracked_jul_11_2011(1805, creation_data_size==0 || creation_data!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1806, state_data_size==entity_definition->state_data_size());
    assert_tag_debug_untracked_jul_11_2011(1807, state_data!=NULL);

    long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
    assert_tag_debug_untracked_jul_11_2011(1811, absolute_index>=0 && absolute_index<NUMBEROF(m_entity_data));
    s_simulation_entity * entity = &m_entity_data[absolute_index];
    assert_tag_debug_untracked_jul_11_2011(1815, entity->entity_index==NONE);
    assert_tag_debug_untracked_jul_11_2011(1816, entity->entity_type==NONE);

    entity->entity_index = entity_index;
    entity->entity_type = entity_type;
    entity->flags.clear();
    entity->simulation_object_glue_index = NONE;
    entity->pending_update_mask.clear();
    entity->force_update_mask.clear();
    entity->event_reference_count = 0;
    entity->field_20 = NONE;
    entity->creation_data_size = creation_data_size;
    entity->creation_data = creation_data;
    entity->state_data_size = state_data_size;
    entity->state_data = state_data;
    m_entity_created_internally_mask.set(absolute_index, true);
}

void c_simulation_entity_database::entity_delete_gameworld(long entity_index, bool deletion_from_entity_collision)
{
    s_simulation_entity * entity = entity_get(entity_index);
    if (entity->simulation_object_glue_index != NONE)
    {
        simulation_object_glue_set_simulation_entity_index(entity->simulation_object_glue_index, NONE);
        simulation_queue_entity_deletion_insert(entity, deletion_from_entity_collision);
    }
    entity->simulation_object_glue_index = NONE;
    entity->flags.clear();
    entity->pending_update_mask.clear();
    entity->force_update_mask.clear();
}

void c_simulation_entity_database::entity_delete_internal(long entity_index)
{
    s_simulation_entity * entity;
    if (m_resetting)
    {
        long absolute_index = ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index);
        assert_tag_debug_untracked_jul_11_2011(1881, absolute_index>=0 && absolute_index<NUMBEROF(m_entity_data));
        entity = &m_entity_data[absolute_index];
    }
    else
    {
        entity = entity_get(entity_index);
        assert_tag_debug_untracked_jul_11_2011(1890, m_entity_manager);
        assert_tag_debug_untracked_jul_11_2011(1891, m_entity_manager->is_entity_allocated(entity_index));
        assert_tag_debug_untracked_jul_11_2011(1892, m_entity_manager->is_entity_being_deleted(entity_index));
        assert_tag_debug_untracked_jul_11_2011(1895, !entity->flags.test(_simulation_entity_exists_in_gameworld));
        assert_tag_debug_untracked_jul_11_2011(1896, entity->simulation_object_glue_index==NONE);
    }

    if (entity->creation_data != NULL)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1908, _network_memory_block_simulation_entity_creation, entity->creation_data);
        entity->creation_data = NULL;
        entity->creation_data_size = 0;
    }
    if (entity->state_data != NULL)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1916, _network_memory_block_simulation_entity_state, entity->state_data);
        entity->state_data = NULL;
        entity->state_data_size = 0;
    }
    entity->entity_index = NONE;
    entity->entity_type = k_simulation_entity_type_none;
    m_entity_created_internally_mask.set(ENTITY_INDEX_TO_ABSOLUTE_INDEX(entity_index), false);
}

void c_simulation_entity_database::entity_validate_creation_data(long entity_index) const
{
    if (game_in_progress() && g_simulation_entity_validate)
    {
        s_simulation_entity const * entity = entity_get(entity_index);
        c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
        unsigned char encoded_buffer[k_simulation_entity_maximum_creation_data_size];
        c_bitstream stream(encoded_buffer, sizeof(encoded_buffer));
        assert_tag_debug_untracked_jul_11_2011(1942, entity_definition);
        stream.begin_writing(1);
        entity_definition->entity_creation_encode(entity->creation_data_size, entity->creation_data, NULL, &stream, true);
        stream.finish_writing(NULL);
        if (stream.begin_consistency_check())
        {
            unsigned char decoded_creation_data[k_simulation_entity_maximum_creation_data_size];
            long decoded_creation_data_size = entity_definition->creation_data_size();
            assert_tag_debug_untracked_jul_11_2011(1955, decoded_creation_data_size<=sizeof(decoded_creation_data));
            memset(decoded_creation_data, 0, decoded_creation_data_size);
            bool decode_success = entity_definition->entity_creation_decode(decoded_creation_data_size, decoded_creation_data, &stream, true);
            stream.finish_consistency_check();
            vassert_tag_debug_untracked_jul_11_2011(1962, decode_success, "decode failed on outgoing entity creation");

            {
                unsigned char copied_creation_data[k_simulation_entity_maximum_creation_data_size];
                {
                    unsigned char copied_decoded_data[k_simulation_entity_maximum_creation_data_size];
                    assert_tag_debug_untracked_jul_11_2011(1970, entity->creation_data_size<=sizeof(copied_creation_data));
                    memcpy(copied_creation_data, entity->creation_data, entity->creation_data_size);
                    memcpy(copied_decoded_data, decoded_creation_data, entity->creation_data_size);
                    vassert_tag_debug_untracked_jul_11_2011(1975, entity_definition->entity_creation_lossy_compare(copied_creation_data, copied_decoded_data, decoded_creation_data_size), "decode compare mismatch on outgoing entity creation");
                    vassert_tag_debug_untracked_jul_11_2011(1978, memcmp(copied_creation_data, copied_decoded_data, entity->creation_data_size)==0, "decode memcmp mismatch on outgoing creation state");
                }
            }
        }
    }
}

void c_simulation_entity_database::entity_validate_state_data(long entity_index) const
{
    if (game_in_progress() && g_simulation_entity_validate)
    {
        s_simulation_entity const * entity = entity_get(entity_index);
        c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity->entity_type);
        unsigned char encoded_buffer[k_simulation_entity_maximum_state_data_size];
        c_bitstream stream(encoded_buffer, sizeof(encoded_buffer));
        t_simulation_entity_update_mask actual_mask;
        t_simulation_entity_update_mask desired_update_mask;
        s_entity_update_encode_data encode_data;

        encode_data.is_creation = false;
        encode_data.update_mask = desired_update_mask;
        encode_data.update_mask_written = &actual_mask;
        encode_data.m_unknown_1C = NULL;
        encode_data.set_entity_index(entity_index);
        encode_data.entity_type = entity->entity_type;
        encode_data.state_data_size = entity->state_data_size;
        encode_data.state_data = entity->state_data;
        encode_data.bitstream = &stream;
        encode_data.m_unknown_28 = 0;
        encode_data.m_unknown_2C = true;

        assert_tag_debug_untracked_jul_11_2011(2018, entity_definition);
        desired_update_mask.set_range(0, entity_definition->update_flag_count() - 1, true);
        actual_mask.clear();
        stream.begin_writing(1);
        if (entity_definition->entity_update_encode(&encode_data))
        {
            stream.finish_writing(NULL);
            vassert_tag_debug_untracked_jul_11_2011(2030, actual_mask==desired_update_mask, "entity update encode failed to write complete state");
            if (stream.begin_consistency_check())
            {
                long decoded_state_data_size = entity_definition->state_data_size();
                t_simulation_entity_update_mask decoded_update_mask;
                s_entity_update_decode_data decode_data;
                unsigned char decoded_state_data[k_simulation_entity_maximum_state_data_size];

                decode_data.is_creation = false;
                decode_data.update_mask = &decoded_update_mask;
                decode_data.state_data_size = decoded_state_data_size;
                decode_data.state_data = decoded_state_data;
                decode_data.bitstream = &stream;
                decode_data.m_unknown_14 = true;
                decode_data.entity_type = entity_definition->entity_type();

                assert_tag_debug_untracked_jul_11_2011(2050, decoded_state_data_size<=sizeof(decoded_state_data));
                memset(decoded_state_data, 0, decoded_state_data_size);
                bool decode_success = entity_definition->entity_update_decode(&decode_data);
                stream.finish_consistency_check();
                vassert_tag_debug_untracked_jul_11_2011(2057, decode_success, "decode failed on outgoing entity state");

                {
                    unsigned char copied_state_data[k_simulation_entity_maximum_state_data_size];
                    {
                        unsigned char copied_decoded_data[k_simulation_entity_maximum_state_data_size];
                        assert_tag_debug_untracked_jul_11_2011(2065, entity->state_data_size<=sizeof(copied_state_data));
                        memcpy(copied_state_data, entity->state_data, entity->state_data_size);
                        memcpy(copied_decoded_data, decoded_state_data, entity->state_data_size);
                        vassert_tag_debug_untracked_jul_11_2011(2070, entity_definition->entity_state_lossy_compare(copied_state_data, copied_decoded_data, decoded_state_data_size), "decode compare mismatch on outgoing entity state");
                        if (memcmp(copied_state_data, copied_decoded_data, entity->state_data_size) != 0)
                        {
                            for (long byte_index = 0; byte_index < entity->state_data_size; byte_index++)
                            {
                                vassert_tag_debug_untracked_jul_11_2011(2077, copied_state_data[byte_index]==copied_decoded_data[byte_index], "decode memcmp mismatch on outgoing entity state");
                            }
                        }
                    }
                }
            }
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(2089, "entity update encode overflowed buffer");
        }
    }
}

bool c_simulation_entity_database::entity_allocate_creation_data(
    e_simulation_entity_type entity_type,
    long * out_creation_data_size,
    void ** out_creation_data) const
{
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity_type);
    void * creation_data = NULL;
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(2107, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(2108, out_creation_data_size);
    assert_tag_debug_untracked_jul_11_2011(2109, out_creation_data);

    long creation_data_size = entity_definition->creation_data_size();
    assert_tag_debug_untracked_jul_11_2011(2112, creation_data_size>=0 && creation_data_size<=k_simulation_entity_maximum_creation_data_size);
    if (creation_data_size > 0)
    {
        creation_data = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2116, _network_memory_block_simulation_entity_creation, creation_data_size);
        if (creation_data != NULL)
        {
            memset(creation_data, 0, creation_data_size);
        }
        else
        {
            char heapbuf[1024];
            generate_event(
                _event_error,
                "networking:simulation:entity: OUT OF MEMORY allocating creation data for new simulation entity (type %d, [%d] bytes) [%s]",
                entity_type,
                creation_data_size,
                network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
            success = false;
        }
    }
    *out_creation_data_size = creation_data_size;
    *out_creation_data = creation_data;
    return success;
}

bool c_simulation_entity_database::entity_allocate_state_data(
    e_simulation_entity_type entity_type,
    long * out_state_data_size,
    void ** out_state_data) const
{
    c_simulation_entity_definition * entity_definition = m_type_collection->get_entity_definition(entity_type);
    void * state_data = NULL;
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(2151, entity_definition);
    assert_tag_debug_untracked_jul_11_2011(2152, out_state_data_size);
    assert_tag_debug_untracked_jul_11_2011(2153, out_state_data);

    long state_data_size = entity_definition->state_data_size();
    assert_tag_debug_untracked_jul_11_2011(2156, state_data_size>=0 && state_data_size<=k_simulation_entity_maximum_state_data_size);
    state_data = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2158, _network_memory_block_simulation_entity_state, state_data_size);
    if (state_data != NULL)
    {
        memset(state_data, 0, state_data_size);
    }
    else
    {
        char heapbuf[1024];
        generate_event(
            _event_error,
            "networking:simulation:entity: OUT OF MEMORY allocating state data for new simulation entity (type %d, [%d] bytes) [%s]",
            entity_type,
            state_data_size,
            network_heap_describe(heapbuf, NUMBEROF(heapbuf)));
        success = false;
    }
    *out_state_data_size = state_data_size;
    *out_state_data = state_data;
    return success;
}
