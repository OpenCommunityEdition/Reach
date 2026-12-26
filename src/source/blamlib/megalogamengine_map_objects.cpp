/* ---------- headers */

#include "blamlib\megalogamengine_map_objects.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

static long const k_maximum_filter_label_length = 128;
static long const k_map_label_length = 32;

/* ---------- public code */

void c_object_filter::initialize(void)
{
    m_object_type.initialize();
    m_label_string_index = NONE;
    m_team = _object_team_filter_none;
    m_user_data = 0;
    m_minimum = 0;
    m_valid_parameters.clear();
}

void c_object_filter::encode(c_bitstream * packet) const
{
    packet->write_index<k_maximum_megalo_strings>("label-string-index", m_label_string_index);
    packet->write_flags("valid-parameters", m_valid_parameters);
    if (m_valid_parameters.test(_filter_parameter_object_type))
        m_object_type.encode(packet);
    if (m_valid_parameters.test(_filter_parameter_team))
        packet->write_enum("team", m_team);
    if (m_valid_parameters.test(_filter_parameter_user_data))
        packet->write_signed_integer("user-data", m_user_data, 16);
    packet->write_integer("min", m_minimum, 7);
}

void c_object_filter::decode(c_bitstream * packet)
{
    initialize();
    m_label_string_index = packet->read_index<k_maximum_megalo_strings>("label-string-index");
    packet->read_flags("valid-parameters", &m_valid_parameters);
    if (m_valid_parameters.test(_filter_parameter_object_type))
        m_object_type.decode(packet);
    if (m_valid_parameters.test(_filter_parameter_team))
        packet->read_enum("team", &m_team);
    if (m_valid_parameters.test(_filter_parameter_user_data))
        m_user_data = static_cast<short>(packet->read_signed_integer("user-data", 16));
    m_minimum = static_cast<short>(packet->read_integer("min", 7));
}

char const * c_object_filter::get_label_string(void) const
{
    char const * label = NULL;
    if (m_label_string_index != NONE)
        label = reinterpret_cast<char const *>(get_custom_game_engine_variant()->m_string_table.get(_language_english, m_label_string_index));
    return label;
}

bool c_object_filter::scenario_object_matches_filter(long object_definition_index, e_object_type object_type, long scenario_object_index, s_scenario_object const * scenario_object, s_scenario_multiplayer_object_properties const * multiplayer_properties) const
{
    return test_label_filter(multiplayer_properties->megalo_label, k_map_label_length) &&
        test_type_filter(object_definition_index) &&
        test_user_data_filter(multiplayer_properties->spawn_order) &&
        test_team_filter(multiplayer_properties->team_designator);
}

bool c_object_filter::object_matches_filter(long object_index) const
{
    bool matches = false;
    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
        matches = test_type_filter(object->object.definition_index);
        if (matches)
        {
            s_multiplayer_object_properties const * properties = object_try_and_get_multiplayer(object_index);
            if (properties)
            {
                matches = test_label_filter(properties->megalo_label_index) &&
                    test_user_data_filter(properties->spawn_order) &&
                    test_team_filter(properties->get_team_designator());
            }
            else if (m_valid_parameters.test(_filter_parameter_team) ||
                m_valid_parameters.test(_filter_parameter_user_data) ||
                m_label_string_index != NONE)
            {
                matches = false;
            }
        }
    }
    return matches;
}

bool c_object_filter::object_placement_data_matches_filter(s_object_placement_data const * placement_data) const
{
    bool matches = test_type_filter(placement_data->definition_index);
    if (matches)
    {
        s_scenario_multiplayer_object_properties const * properties = placement_data->multiplayer_properties.get_const();
        matches = test_label_filter(placement_data->megalo_label_index) &&
            test_user_data_filter(properties->spawn_order) &&
            test_team_filter(properties->team_designator);
    }
    return matches;
}

bool c_object_filter::satisfied_by_map_variant(c_game_engine_custom_variant const * custom_variant, c_map_variant const * map_variant) const
{
    bool satisfied = true;
    if (m_minimum > 0 && m_label_string_index != NONE)
    {
        if (m_valid_parameters.test(_filter_parameter_object_type))
        {
            generate_event(_event_error, "megalo:object_filter:required filter has an object type parameter.  It will not be respected!");
        }
        if (m_minimum > 1)
        {
            generate_event(_event_error, "megalo:object_filter:required filter has minimum>1.  We will only check for at least one.");
        }
        satisfied = false;
        char const * label = reinterpret_cast<char const *>(custom_variant->get_string(m_label_string_index));
        for (long object_index = 0; object_index < k_maximum_map_variant_objects; ++object_index)
        {
            s_variant_object_datum const * object = &reinterpret_cast<c_map_variant::t_variant_objects const &>(map_variant->m_variant_objects)[object_index];
            if (object->flags.test(_variant_object_placement_occupied_slot_bit) &&
                object->multiplayer_properties.megalo_label_index != NONE &&
                (!object->multiplayer_properties.placement_flags.test(_variant_placement_hide_unless_required_bit) ||
                    (test_user_data_filter(object->multiplayer_properties.spawn_order) &&
                     test_team_filter(object->multiplayer_properties.team_designator))))
            {
                char const * object_label = map_variant->get_megalo_label_string(object->multiplayer_properties.megalo_label_index);
                if (strncmp(label, object_label, k_maximum_filter_label_length) == 0)
                {
                    satisfied = true;
                    break;
                }
            }
        }
    }
    return satisfied;
}

/* ---------- private code */

bool c_object_filter::test_label_filter(long label_index) const
{
    bool matches;
    if (label_index == NONE)
        matches = test_label_filter(NULL, 0);
    else
        matches = test_label_filter(game_engine_get_runtime_map_variant()->get_megalo_label_string(label_index), k_map_label_length);
    return matches;
}

bool c_object_filter::test_label_filter(char const * label, long label_length) const
{
    bool matches = true;
    if (m_label_string_index != NONE)
    {
        if (!label)
        {
            matches = false;
        }
        else
        {
            long length = MIN(k_maximum_filter_label_length, label_length);
            char const * filter_label = reinterpret_cast<char const *>(get_custom_game_engine_variant()->get_string(m_label_string_index));
            matches = 0 == strncmp(label, filter_label, length);
        }
    }
    return matches;
}

bool c_object_filter::test_type_filter(long object_definition_index) const
{
    bool matches = true;
    if (m_valid_parameters.test(_filter_parameter_object_type))
        matches = object_definition_index == m_object_type.get_object_definition_index();
    return matches;
}

bool c_object_filter::test_user_data_filter(long user_data) const
{
    bool matches = true;
    if (m_valid_parameters.test(_filter_parameter_user_data))
        matches = user_data == m_user_data;
    return matches;
}

bool c_object_filter::test_team_filter(e_multiplayer_team_designator team_designator) const
{
    bool matches = true;
    if (m_valid_parameters.test(_filter_parameter_team))
        matches = m_team == _object_team_filter_any || static_cast<e_object_team_filter>(m_team) == team_designator;
    return matches;
}