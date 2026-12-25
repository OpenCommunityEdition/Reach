#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_event_handler.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_event_handler.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\replication\replication_event.h"
#include "omaha\networking\replication\replication_event_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_event_definition.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_queue_events.h"
#include "omaha\simulation\simulation_type_collection.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_simulation_event_handler::initialize(
    c_simulation_world * world,
    c_replication_event_manager * event_manager,
    c_simulation_type_collection * type_collection,
    c_simulation_entity_database * entity_database)
{
    assert_tag_debug_untracked_jul_11_2011(40, !m_initialized);
    assert_tag_debug_untracked_jul_11_2011(41, world);
    assert_tag_debug_untracked_jul_11_2011(42, event_manager);
    assert_tag_debug_untracked_jul_11_2011(43, type_collection);
    assert_tag_debug_untracked_jul_11_2011(44, entity_database);
    m_world = world;
    m_event_manager = event_manager;
    m_type_collection = type_collection;
    m_entity_database = entity_database;
    m_event_manager->register_client(this);
    m_initialized = true;
}

void c_simulation_event_handler::reset(void)
{
}

void c_simulation_event_handler::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(72, m_initialized);
    m_event_manager->deregister_client(this);
    m_world = NULL;
    m_event_manager = NULL;
    m_type_collection = NULL;
    m_initialized = false;
}

char const * c_simulation_event_handler::get_event_type_name(e_simulation_event_type event_type) const
{
    assert_tag_debug_untracked_jul_11_2011(91, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(92, m_type_collection);
    return m_type_collection->get_event_type_name(event_type);
}

c_simulation_event_definition * c_simulation_event_handler::get_event_definition(e_simulation_event_type event_type) const
{
    assert_tag_debug_untracked_jul_11_2011(99, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(100, m_type_collection);
    return m_type_collection->get_event_definition(event_type);
}

e_network_read_result c_simulation_event_handler::read_incoming_event(
    long event_type,
    long const * entity_reference_indices,
    long maximum_block_count,
    long * block_count,
    s_replication_allocation_block * blocks,
    c_bitstream * packet)
{
    void * payload = NULL;
    e_network_read_result result = _network_read_result_ok;
    if (event_type >= 0 && event_type < m_type_collection->get_event_definition_count())
    {
        c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
        long payload_size = event_definition->payload_size();
        if (payload_size > 0)
        {
            payload = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 127, _network_memory_block_simulation_event, payload_size);
            if (payload != NULL)
            {
                bandwidth_profiler_record_push(static_cast<e_bandwidth_usage_type>(_bandwidth_usage_type_first_simulation_event + event_type), _bandwidth_usage_context_receive, packet);
                if (event_definition->event_payload_decode(payload_size, payload, packet, true))
                {
                    assert_tag_debug_untracked_jul_11_2011(137, block_count);
                    assert_tag_debug_untracked_jul_11_2011(138, *block_count<maximum_block_count);
                    s_replication_allocation_block * payload_block = &blocks[(*block_count)++];
                    payload_block->block_size = static_cast<short>(payload_size);
                    payload_block->block_type = _network_memory_block_simulation_event;
                    payload_block->block_data = payload;
                    payload = NULL;
                }
                else
                {
                    generate_event(_event_error, "networking:simulation:event: event type %d/%s payload [%d] bytes failed to decode", event_type, event_definition->event_type_name(), payload_size);
                    result = _network_read_result_corrupt;
                }
                bandwidth_profiler_record_pop(static_cast<e_bandwidth_usage_type>(_bandwidth_usage_type_first_simulation_event + event_type), _bandwidth_usage_context_receive, packet);
            }
            else
            {
                generate_event(_event_error, "networking:simulation:event: OUT OF MEMORY allocating event type %d/%s payload [%d] bytes", event_type, event_definition->event_type_name(), payload_size);
                result = _network_read_result_error;
            }
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:event: unknown event type %d, failed to read event", event_type);
        result = _network_read_result_corrupt;
    }
    if (payload != NULL)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 177, _network_memory_block_simulation_event, payload);
        payload = NULL;
    }
    return result;
}

void c_simulation_event_handler::process_incoming_event(
    long event_type,
    long const * entity_reference_indices,
    long block_count,
    s_replication_allocation_block * blocks)
{
    assert_tag_debug_untracked_jul_11_2011(197, event_type>=0 && event_type<m_type_collection->get_event_definition_count());
    assert_tag_debug_untracked_jul_11_2011(198, entity_reference_indices);
    c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
    assert_tag_debug_untracked_jul_11_2011(201, event_definition);
    long reference_count = event_definition->number_of_entity_references();
    long const * references = (reference_count > 0) ? entity_reference_indices : NULL;
    long payload_size;
    void * payload;
    if (event_definition->payload_size() > 0)
    {
        s_replication_allocation_block * payload_block = blocks;
        assert_tag_debug_untracked_jul_11_2011(210, block_count==1);
        assert_tag_debug_untracked_jul_11_2011(211, payload_block->block_size==event_definition->payload_size());
        assert_tag_debug_untracked_jul_11_2011(212, payload_block->block_type==_network_memory_block_simulation_event);
        assert_tag_debug_untracked_jul_11_2011(213, payload_block->block_data!=NULL);
        payload_size = payload_block->block_size;
        payload = payload_block->block_data;
        payload_block->block_data = NULL;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(222, block_count==0);
        payload_size = 0;
        payload = NULL;
    }
    simulation_queue_event_insert(static_cast<e_simulation_event_type>(event_type), reference_count, entity_reference_indices, payload_size, payload);
    if (payload != NULL)
    {
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 237, _network_memory_block_simulation_event, payload);
        payload = NULL;
    }
}

void c_simulation_event_handler::write_outgoing_event(
    long event_type,
    long payload_size,
    void const * payload,
    c_bitstream * packet,
    s_event_payload_encode_parameters const * encode_parameters)
{
    c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
    assert_tag_debug_untracked_jul_11_2011(254, payload_size==event_definition->payload_size());
    bandwidth_profiler_record_push(static_cast<e_bandwidth_usage_type>(_bandwidth_usage_type_first_simulation_event + event_type), _bandwidth_usage_context_send, packet);
    event_definition->event_payload_encode(payload_size, payload, packet, true, encode_parameters);
    bandwidth_profiler_record_pop(static_cast<e_bandwidth_usage_type>(_bandwidth_usage_type_first_simulation_event + event_type), _bandwidth_usage_context_send, packet);
}

bool c_simulation_event_handler::calculate_requirements(
    c_replication_outgoing_event const * event,
    void const * telemetry,
    float * out_priority,
    float * out_relevance)
{
    c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event->get_type()));
    s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(telemetry);
    bool event_can_be_transmitted = false;
    float priority = 0.0f;
    float relevance = 0.0f;
    assert_tag_debug_untracked_jul_11_2011(278, telemetry_data);
    assert_tag_debug_untracked_jul_11_2011(279, telemetry_data->provider);
    assert_tag_debug_untracked_jul_11_2011(280, event->get_payload_size()==event_definition->payload_size());
    c_simulation_event_definition::simulation_event_definition_return_value requirements;
    requirements = event_definition->gather_requirements_data(event, telemetry_data);
    event_can_be_transmitted = requirements.event_can_be_transmitted != 0;
    if (event_can_be_transmitted)
    {
        long reference_count = requirements.number_of_entity_references;
        for (long reference_index = 0; reference_index < reference_count; reference_index++)
        {
            long entity_index = event->get_entity_reference(reference_index);
            if (entity_index != NONE && !telemetry_data->provider->entity_is_active(entity_index))
            {
                if (requirements.reference_delays_entity_deletion && telemetry_data->provider->entity_is_marked_for_deletion(entity_index))
                {
                    // the reference is what keeps the entity from being deleted, so the event can still be sent
                }
                else
                {
                    event_can_be_transmitted = false;
                    break;
                }
            }
        }
    }
    if ((out_priority != NULL || out_relevance != NULL) && event_can_be_transmitted)
    {
        priority = simulation_calculate_event_priority(event_definition, event, telemetry_data, &relevance);
    }
    if (out_priority != NULL)
    {
        *out_priority = priority;
    }
    if (out_relevance != NULL)
    {
        *out_relevance = relevance;
    }
    return event_can_be_transmitted;
}

void c_simulation_event_handler::write_description_to_string(
    c_replication_outgoing_event const * event,
    void const * telemetry,
    long buffer_size,
    char * buffer)
{
    long event_type = event->get_type();
    c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
    s_simulation_view_telemetry_data const * telemetry_data = static_cast<s_simulation_view_telemetry_data const *>(telemetry);
    float zero_relevance_distance = simulation_get_event_zero_relevance_distance(event_definition);
    assert_tag_debug_untracked_jul_11_2011(350, event->get_payload_size()==event_definition->payload_size());
    event_definition->write_description_to_string(event, telemetry_data, zero_relevance_distance, buffer_size, buffer);
}

e_replication_entity_encoding_type c_simulation_event_handler::get_event_entity_reference_encoding_type(long event_type, long reference_index) const
{
    c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event_type));
    assert_tag_debug_untracked_jul_11_2011(364, event_definition);
    e_replication_entity_encoding_type encoding_type = event_definition->entity_reference_encoding_type(reference_index);
    return encoding_type;
}

void c_simulation_event_handler::notify_outgoing_event_retired(c_replication_outgoing_event const * event)
{
    c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(static_cast<e_simulation_event_type>(event->get_type()));
    assert_tag_debug_untracked_jul_11_2011(376, event_definition);
    if (event_definition->reference_delays_entity_deletion())
    {
        for (long reference_index = 0; reference_index < k_simulation_event_maximum_entity_references; reference_index++)
        {
            long entity_index = event->get_entity_reference(reference_index);
            if (entity_index != NONE)
            {
                m_entity_database->event_reference_remove(entity_index, event);
            }
        }
    }
}

void c_simulation_event_handler::send_event(
    e_simulation_event_type event_type,
    long entity_reference_count,
    long const * entity_reference_indices,
    unsigned long send_machine_mask,
    long event_payload_size,
    void const * event_payload,
    long cancel_timer_milliseconds) const
{
    unsigned long outgoing_view_mask = 0;
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(410, m_world);
    assert_tag_debug_untracked_jul_11_2011(411, m_world->is_distributed());
    {
        s_simulation_world_view_iterator iterator;
        c_simulation_view * view;
        c_simulation_world::iterator_begin(&iterator, static_cast<unsigned long>(NONE));
        while (m_world->iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(421, view);
            if (view->established())
            {
                long machine_index = view->get_machine_index();
                if (VALID_INDEX(machine_index, k_maximum_machines) && TEST_BIT(send_machine_mask, machine_index))
                {
                    SET_FLAG(outgoing_view_mask, view->get_world_view_index(), true);
                }
            }
        }
    }
    if (outgoing_view_mask != 0)
    {
        assert_tag_debug_untracked_jul_11_2011(441, m_event_manager);
        c_replication_outgoing_event * event = m_event_manager->new_outgoing_event();
        if (event != NULL)
        {
            c_simulation_event_definition * event_definition = m_type_collection->get_event_definition(event_type);
            assert_tag_debug_untracked_jul_11_2011(448, event_payload_size==event_definition->payload_size());
            assert_tag_debug_untracked_jul_11_2011(449, entity_reference_count==event_definition->number_of_entity_references());
            assert_tag_debug_untracked_jul_11_2011(451, (entity_reference_count==0) == (entity_reference_indices==NULL));
            assert_tag_debug_untracked_jul_11_2011(452, (event_payload_size==0) == (event_payload==NULL));
            event->set_type(event_type);
            event->set_cancel_timer(cancel_timer_milliseconds);
            event->set_replication_family_index(simulation_queue_event_get_replication_family_index(event_type, entity_reference_count, entity_reference_indices, event_payload_size, event_payload));
            for (long reference_index = 0; reference_index < entity_reference_count; reference_index++)
            {
                if (entity_reference_indices[reference_index] != NONE)
                {
                    event->set_entity_reference(reference_index, entity_reference_indices[reference_index]);
                }
            }
            if (event_payload_size > 0)
            {
                if (event->set_payload(static_cast<unsigned char const *>(event_payload), event_payload_size))
                {
                    // payload copied into the outgoing event
                }
                else
                {
                    char heap_description[1024];
                    generate_event(_event_error, "networking:simulation:event: OUT OF MEMORY unable to allocate payload for new outgoing event of type %d/%s [%d] bytes, heap [%s]", event_type, m_type_collection->get_event_type_name(event_type), event_payload_size, network_heap_describe(heap_description, NUMBEROF(heap_description)));
                    success = false;
                }
            }
            if (success)
            {
                if (event_definition->reference_delays_entity_deletion())
                {
                    for (long reference_index = 0; reference_index < entity_reference_count; reference_index++)
                    {
                        if (entity_reference_indices[reference_index] != NONE)
                        {
                            m_entity_database->event_reference_add(entity_reference_indices[reference_index], event);
                        }
                    }
                }
                m_event_manager->send_event(outgoing_view_mask, event);
            }
            else
            {
                m_event_manager->delete_outgoing_event(event);
            }
            m_event_manager->validate();
        }
        else
        {
            char heap_description[1024];
            generate_event(_event_error, "networking:simulation:event: OUT OF MEMORY unable to allocate new outgoing event of type %d/%s [%s]", event_type, m_type_collection->get_event_type_name(event_type), network_heap_describe(heap_description, NUMBEROF(heap_description)));
            success = false;
        }
    }
}

/* ---------- private code */
