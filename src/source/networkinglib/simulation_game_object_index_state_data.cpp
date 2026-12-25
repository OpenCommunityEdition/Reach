#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\networkinglib\\simulation_game_object_index_state_data.cpp"

/* ---------- headers */

#include "networkinglib\simulation_game_object_index_state_data.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_simulation_object_index_state_data::build_simulation_baseline(void)
{
    m_entity_index = NONE;
    m_simulation_object_glue_index = NONE;
}

bool c_simulation_object_index_state_data::build_update(long object_index)
{
    long original_entity_index = m_entity_index;
    long original_simulation_object_glue_index = m_simulation_object_glue_index;

    m_entity_index = NONE;
    m_simulation_object_glue_index = NONE;
    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));

        m_simulation_object_glue_index = object->object.simulation_object_glue_index;
        if (m_simulation_object_glue_index != NONE)
        {
            m_entity_index = simulation_object_glue_get_simulation_entity_index(m_simulation_object_glue_index);
            if (m_entity_index == NONE)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:object_index_state_data: failed to get entity index for object_glue 0x%8X (object %s)",
                    m_simulation_object_glue_index,
                    object_describe(object_index));
            }
        }
    }

    return original_entity_index != m_entity_index ||
        original_simulation_object_glue_index != m_simulation_object_glue_index;
}

bool c_simulation_object_index_state_data::apply_update(long * out_object_index) const
{
    *out_object_index = NONE;

    bool success = true;
    if (m_simulation_object_glue_index != NONE)
    {
        *out_object_index = simulation_object_glue_get_object_index(m_simulation_object_glue_index);
        if (*out_object_index == NONE)
        {
            generate_event(
                _event_warning,
                "networking:simulation:objects: failed to get object index for object_glue 0x%8X",
                m_simulation_object_glue_index);
            success = false;
        }
    }
    else if (m_entity_index != NONE)
    {
        generate_event(
            _event_warning,
            "networking:simulation:objects: Attempted to apply_update without a valid object_glue, but you have a valid entity. Did you remember to prepare_state_data_for_gameworld()?");
    }

    return success;
}

void c_simulation_object_index_state_data::prepare_state_data_for_gameworld(void)
{
    m_simulation_object_glue_index = simulation_entity_get_simulation_object_glue_index(m_entity_index);
    if (m_entity_index != NONE && m_simulation_object_glue_index == NONE)
    {
        generate_event(
            _event_warning,
            "networking:simulation:object: failed to get object_glue index for entity 0x%8X during gameworld apply",
            m_entity_index);
    }
}

void c_simulation_object_index_state_data::rotate_entity_index(void)
{
    c_simulation_world * world = simulation_get_world();
    c_simulation_entity_database const * entity_database = world->get_entity_database();

    entity_database->rotate_entity_index(&m_entity_index);
}

bool c_simulation_object_index_state_data::update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const
{
    bool possible = true;

    if (use_entity_index && m_simulation_object_glue_index != NONE)
    {
        possible = telemetry_data->telemetry_provider->entity_is_active(m_entity_index);
    }

    return possible;
}

void c_simulation_object_index_state_data::encode(c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, bool use_entity_index) const
{
    if (!use_entity_index)
    {
        packet->write_integer("m_entity_index", m_entity_index, 32);
        packet->write_integer("m_simulation_object_glue_index", m_simulation_object_glue_index, 32);
    }
    else if (use_entity_index)
    {
        bool object_exists = m_entity_index != NONE;

        packet->write_bool("object-exists", object_exists);
        if (object_exists)
        {
            replication_entity_index_encode("object_index_state_data", packet, entity_encoding_type, m_entity_index);
        }
    }
    else
    {
        bool object_exists = m_simulation_object_glue_index != NONE;

        packet->write_bool("object-exists", object_exists);
        if (object_exists)
        {
            simulation_object_glue_index_encode(packet, m_simulation_object_glue_index);
        }
    }
}

void c_simulation_object_index_state_data::decode(c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, bool use_entity_index)
{
    if (!use_entity_index)
    {
        m_entity_index = packet->read_integer("m_entity_index", 32);
        m_simulation_object_glue_index = packet->read_integer("m_simulation_object_glue_index", 32);
    }
    else
    {
        bool object_exists = packet->read_bool("object-exists");

        if (!object_exists)
        {
            m_entity_index = NONE;
            m_simulation_object_glue_index = NONE;
        }
        else if (use_entity_index)
        {
            replication_entity_index_decode("object_index_state_data", packet, entity_encoding_type, &m_entity_index);
        }
        else
        {
            simulation_object_glue_index_decode(packet, &m_simulation_object_glue_index);
        }
    }
}

/* ---------- private code */
