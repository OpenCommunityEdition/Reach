/* ---------- headers */

#include "interfacelib\matchmaking_options_list_data_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_property_social_motivation_count = 0x000E05CC,
    k_property_social_motivation_name = 0x000E05CD,
    k_property_social_motivation = 0x000E05CB,
    k_property_initial_social_motivation_index = 0x000E02EF,
    k_property_social_tone_count = 0x000E05D2,
    k_property_social_tone_name = 0x000E05D3,
    k_property_social_tone = 0x000E05D1,
    k_property_initial_social_tone_index = 0x000E02F1,
    k_property_social_chattiness_count = 0x000E05C9,
    k_property_social_chattiness_name = 0x000E05CA,
    k_property_social_chattiness = 0x000E05C8,
    k_property_initial_social_chattiness_index = 0x000E02EE,
    k_property_social_teamwork_count = 0x000E05CF,
    k_property_social_teamwork_name = 0x000E05D0,
    k_property_social_teamwork = 0x000E05CE,
    k_property_initial_social_teamwork_index = 0x000E02F0,
};

struct s_social_preference_option
{
    long name;
    float value;
};

static s_social_preference_option const k_social_motivation_options[3] =
{
    { 0x00020178, -1.0f },
    { 0x00020179,  0.0f },
    { 0x0002017A,  1.0f },
};

static s_social_preference_option const k_social_tone_options[3] =
{
    { 0x0002017B, -1.0f },
    { 0x0002017C,  0.0f },
    { 0x0002017D,  1.0f },
};

static s_social_preference_option const k_social_chattiness_options[3] =
{
    { 0x0002017E, -1.0f },
    { 0x0002017F,  0.0f },
    { 0x00020180,  1.0f },
};

static s_social_preference_option const k_social_teamwork_options[3] =
{
    { 0x00020181, -1.0f },
    { 0x00020182,  0.0f },
    { 0x00020183,  1.0f },
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_matchmaking_options_list_data_component_properties[] =
{
    {
        { k_property_social_motivation_count, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_social_motivation_count>,
        0,
    },
    {
        { k_property_social_motivation_name, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_motivation_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, c_cui_string_id, &c_matchmaking_options_list_data_component::get_social_motivation_count, &c_matchmaking_options_list_data_component::get_social_motivation_name>,
        0,
    },
    {
        { k_property_social_motivation, _cui_property_type_real, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_motivation_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, float, &c_matchmaking_options_list_data_component::get_social_motivation_count, &c_matchmaking_options_list_data_component::get_social_motivation>,
        0,
    },
    {
        { k_property_initial_social_motivation_index, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_initial_social_motivation_index>,
        0,
    },
    {
        { k_property_social_tone_count, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_social_tone_count>,
        0,
    },
    {
        { k_property_social_tone_name, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_tone_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, c_cui_string_id, &c_matchmaking_options_list_data_component::get_social_tone_count, &c_matchmaking_options_list_data_component::get_social_tone_name>,
        0,
    },
    {
        { k_property_social_tone, _cui_property_type_real, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_tone_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, float, &c_matchmaking_options_list_data_component::get_social_tone_count, &c_matchmaking_options_list_data_component::get_social_tone>,
        0,
    },
    {
        { k_property_initial_social_tone_index, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_initial_social_tone_index>,
        0,
    },
    {
        { k_property_social_chattiness_count, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_social_chattiness_count>,
        0,
    },
    {
        { k_property_social_chattiness_name, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_chattiness_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, c_cui_string_id, &c_matchmaking_options_list_data_component::get_social_chattiness_count, &c_matchmaking_options_list_data_component::get_social_chattiness_name>,
        0,
    },
    {
        { k_property_social_chattiness, _cui_property_type_real, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_chattiness_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, float, &c_matchmaking_options_list_data_component::get_social_chattiness_count, &c_matchmaking_options_list_data_component::get_social_chattiness>,
        0,
    },
    {
        { k_property_initial_social_chattiness_index, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_initial_social_chattiness_index>,
        0,
    },
    {
        { k_property_social_teamwork_count, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_social_teamwork_count>,
        0,
    },
    {
        { k_property_social_teamwork_name, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_teamwork_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, c_cui_string_id, &c_matchmaking_options_list_data_component::get_social_teamwork_count, &c_matchmaking_options_list_data_component::get_social_teamwork_name>,
        0,
    },
    {
        { k_property_social_teamwork, _cui_property_type_real, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_options_list_data_component, &c_matchmaking_options_list_data_component::get_social_teamwork_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_options_list_data_component, float, &c_matchmaking_options_list_data_component::get_social_teamwork_count, &c_matchmaking_options_list_data_component::get_social_teamwork>,
        0,
    },
    {
        { k_property_initial_social_teamwork_index, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_list_data_component, long, &c_matchmaking_options_list_data_component::get_initial_social_teamwork_index>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_matchmaking_options_list_data_component>::g_instance(
    g_matchmaking_options_list_data_component_properties,
    16);

/* ---------- public code */

c_matchmaking_options_list_data_component::c_matchmaking_options_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_matchmaking_options_list_data_component>::get(),
        c_cui_class_property_table<c_matchmaking_options_list_data_component>::get_instance())
{
}

c_matchmaking_options_list_data_component::c_matchmaking_options_list_data_component(c_matchmaking_options_list_data_component const & other) :
    c_cui_object_component(other)
{
}

template c_cui_component * cui_component_create<c_matchmaking_options_list_data_component>(void);
template c_cui_component * cui_component_clone<c_matchmaking_options_list_data_component>(c_cui_component const *);

long c_matchmaking_options_list_data_component::get_social_motivation_count(void) const
{
    return 3;
}

c_cui_string_id c_matchmaking_options_list_data_component::get_social_motivation_name(long index) const
{
    return c_cui_string_id(k_social_motivation_options[index].name);
}

float c_matchmaking_options_list_data_component::get_social_motivation(long index) const
{
    return k_social_motivation_options[index].value;
}

long c_matchmaking_options_list_data_component::get_initial_social_motivation_index(void) const
{
    s_network_social_preferences preferences;
    long result = -1;
    if (network_session_interface_get_social_preferences(&preferences, true))
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            if (k_social_motivation_options[i].value == preferences.axis_values[_network_social_axis_motivation])
            {
                result = static_cast<long>(i);
                break;
            }
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_motivation_name_for_value(float value)
{
    long result = 0;
    for (unsigned int i = 0; i < 3; i++)
    {
        if (k_social_motivation_options[i].value == value)
        {
            result = k_social_motivation_options[i].name;
            break;
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_tone_count(void) const
{
    return 3;
}

c_cui_string_id c_matchmaking_options_list_data_component::get_social_tone_name(long index) const
{
    return c_cui_string_id(k_social_tone_options[index].name);
}

float c_matchmaking_options_list_data_component::get_social_tone(long index) const
{
    return k_social_tone_options[index].value;
}

long c_matchmaking_options_list_data_component::get_initial_social_tone_index(void) const
{
    s_network_social_preferences preferences;
    long result = -1;
    if (network_session_interface_get_social_preferences(&preferences, true))
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            if (k_social_tone_options[i].value == preferences.axis_values[_network_social_axis_tone])
            {
                result = static_cast<long>(i);
                break;
            }
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_tone_name_for_value(float value)
{
    long result = 0;
    for (unsigned int i = 0; i < 3; i++)
    {
        if (k_social_tone_options[i].value == value)
        {
            result = k_social_tone_options[i].name;
            break;
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_chattiness_count(void) const
{
    return 3;
}

c_cui_string_id c_matchmaking_options_list_data_component::get_social_chattiness_name(long index) const
{
    return c_cui_string_id(k_social_chattiness_options[index].name);
}

float c_matchmaking_options_list_data_component::get_social_chattiness(long index) const
{
    return k_social_chattiness_options[index].value;
}

long c_matchmaking_options_list_data_component::get_initial_social_chattiness_index(void) const
{
    s_network_social_preferences preferences;
    long result = -1;
    if (network_session_interface_get_social_preferences(&preferences, true))
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            if (k_social_chattiness_options[i].value == preferences.axis_values[_network_social_axis_chattiness])
            {
                result = static_cast<long>(i);
                break;
            }
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_chattiness_name_for_value(float value)
{
    long result = 0;
    for (unsigned int i = 0; i < 3; i++)
    {
        if (k_social_chattiness_options[i].value == value)
        {
            result = k_social_chattiness_options[i].name;
            break;
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_teamwork_count(void) const
{
    return 3;
}

c_cui_string_id c_matchmaking_options_list_data_component::get_social_teamwork_name(long index) const
{
    return c_cui_string_id(k_social_teamwork_options[index].name);
}

float c_matchmaking_options_list_data_component::get_social_teamwork(long index) const
{
    return k_social_teamwork_options[index].value;
}

long c_matchmaking_options_list_data_component::get_initial_social_teamwork_index(void) const
{
    s_network_social_preferences preferences;
    long result = -1;
    if (network_session_interface_get_social_preferences(&preferences, true))
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            if (k_social_teamwork_options[i].value == preferences.axis_values[_network_social_axis_teamwork])
            {
                result = static_cast<long>(i);
                break;
            }
        }
    }
    return result;
}

long c_matchmaking_options_list_data_component::get_social_teamwork_name_for_value(float value)
{
    long result = 0;
    for (unsigned int i = 0; i < 3; i++)
    {
        if (k_social_teamwork_options[i].value == value)
        {
            result = k_social_teamwork_options[i].name;
            break;
        }
    }
    return result;
}
