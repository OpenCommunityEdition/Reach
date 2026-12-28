/* ---------- headers */

#include "interfacelib\matchmaking_options_writer_component.h"

#include "interfacelib\matchmaking_options_list_data_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_property_matchmaking_preference_skill = 0x000E040E,
    k_property_matchmaking_preference_good_connection = 0x000E040C,
    k_property_matchmaking_preference_language = 0x000E040D,
    k_property_social_motivation = 0x000E05CB,
    k_property_social_motivation_name = 0x000E05CD,
    k_property_social_tone = 0x000E05D1,
    k_property_social_tone_name = 0x000E05D3,
    k_property_social_chattiness = 0x000E05C8,
    k_property_social_chattiness_name = 0x000E05CA,
    k_property_social_teamwork = 0x000E05CE,
    k_property_social_teamwork_name = 0x000E05D0,
};

/* ---------- definitions */

/* ---------- prototypes */

bool get_preference(e_matchmaking_preference_flags flag);
bool get_axis(e_network_social_axis axis, float * out_value);
void set_preference(e_matchmaking_preference_flags flag, bool value);
void set_axis(e_network_social_axis axis, float value);

/* ---------- globals */

static s_cui_object_property_table_entry g_matchmaking_options_writer_component_properties[] =
{
    {
        { k_property_matchmaking_preference_skill, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, bool, &c_matchmaking_options_writer_component::get_matchmaking_preference_skill>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, bool, &c_matchmaking_options_writer_component::set_matchmaking_preference_skill>,
    },
    {
        { k_property_matchmaking_preference_good_connection, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, bool, &c_matchmaking_options_writer_component::get_matchmaking_preference_good_connection>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, bool, &c_matchmaking_options_writer_component::set_matchmaking_preference_good_connection>,
    },
    {
        { k_property_matchmaking_preference_language, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, bool, &c_matchmaking_options_writer_component::get_matchmaking_preference_language>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, bool, &c_matchmaking_options_writer_component::set_matchmaking_preference_language>,
    },
    {
        { k_property_social_motivation, _cui_property_type_real, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::get_social_motivation>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::set_social_motivation>,
    },
    {
        { k_property_social_motivation_name, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, c_cui_string_id, &c_matchmaking_options_writer_component::get_social_motivation_name>,
        0,
    },
    {
        { k_property_social_tone, _cui_property_type_real, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::get_social_tone>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::set_social_tone>,
    },
    {
        { k_property_social_tone_name, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, c_cui_string_id, &c_matchmaking_options_writer_component::get_social_tone_name>,
        0,
    },
    {
        { k_property_social_chattiness, _cui_property_type_real, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::get_social_chattiness>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::set_social_chattiness>,
    },
    {
        { k_property_social_chattiness_name, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, c_cui_string_id, &c_matchmaking_options_writer_component::get_social_chattiness_name>,
        0,
    },
    {
        { k_property_social_teamwork, _cui_property_type_real, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::get_social_teamwork>,
        cui_set_scalar_property_by_value<c_matchmaking_options_writer_component, float, &c_matchmaking_options_writer_component::set_social_teamwork>,
    },
    {
        { k_property_social_teamwork_name, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_options_writer_component, c_cui_string_id, &c_matchmaking_options_writer_component::get_social_teamwork_name>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_matchmaking_options_writer_component>::g_instance(
    g_matchmaking_options_writer_component_properties,
    11);

/* ---------- public code */

bool get_preference(e_matchmaking_preference_flags flag)
{
    return user_interface_matchmaking_squad_get_preferences().test(flag);
}

bool get_axis(e_network_social_axis axis, float * out_value)
{
    s_network_social_preferences preferences;
    bool result = false;
    *out_value = 0.0f;
    if (network_session_interface_get_social_preferences(&preferences, true))
    {
        *out_value = preferences.axis_values[axis];
        result = true;
    }
    return result;
}

void set_preference(e_matchmaking_preference_flags flag, bool value)
{
    t_matchmaking_preference_flags preferences;
    preferences = user_interface_matchmaking_squad_get_preferences();
    if (preferences.test(flag) != value)
    {
        preferences.set(flag, value);
        user_interface_matchmaking_squad_set_preferences(preferences);
    }
}

void set_axis(e_network_social_axis axis, float value)
{
    s_network_social_preferences preferences;
    if (network_session_interface_get_social_preferences(&preferences, true))
    {
        if (preferences.axis_values[axis] != value)
        {
            preferences.axis_values[axis] = value;
            network_session_interface_set_social_preferences(&preferences);
        }
    }
}

c_matchmaking_options_writer_component::c_matchmaking_options_writer_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_matchmaking_options_writer_component>::get(),
        c_cui_class_property_table<c_matchmaking_options_writer_component>::get_instance())
{
}

c_matchmaking_options_writer_component::c_matchmaking_options_writer_component(c_matchmaking_options_writer_component const & other) :
    c_cui_object_component(other)
{
}

template c_cui_component * cui_component_create<c_matchmaking_options_writer_component>(void);
template c_cui_component * cui_component_clone<c_matchmaking_options_writer_component>(c_cui_component const *);

bool c_matchmaking_options_writer_component::get_matchmaking_preference_skill(void) const
{
    return get_preference(_matchmaking_preference_flag_0);
}

void c_matchmaking_options_writer_component::set_matchmaking_preference_skill(bool value)
{
    set_preference(_matchmaking_preference_flag_0, value);
}

bool c_matchmaking_options_writer_component::get_matchmaking_preference_good_connection(void) const
{
    return get_preference(_matchmaking_preference_flag_1);
}

void c_matchmaking_options_writer_component::set_matchmaking_preference_good_connection(bool value)
{
    set_preference(_matchmaking_preference_flag_1, value);
}

bool c_matchmaking_options_writer_component::get_matchmaking_preference_language(void) const
{
    return get_preference(_matchmaking_preference_flag_2);
}

void c_matchmaking_options_writer_component::set_matchmaking_preference_language(bool value)
{
    set_preference(_matchmaking_preference_flag_2, value);
}

float c_matchmaking_options_writer_component::get_social_motivation(void) const
{
    float value = 0.0f;
    get_axis(_network_social_axis_motivation, &value);
    return value;
}

void c_matchmaking_options_writer_component::set_social_motivation(float value)
{
    set_axis(_network_social_axis_motivation, value);
}

c_cui_string_id c_matchmaking_options_writer_component::get_social_motivation_name(void) const
{
    return c_cui_string_id(c_matchmaking_options_list_data_component::get_social_motivation_name_for_value(get_social_motivation()));
}

float c_matchmaking_options_writer_component::get_social_tone(void) const
{
    float value = 0.0f;
    get_axis(_network_social_axis_tone, &value);
    return value;
}

void c_matchmaking_options_writer_component::set_social_tone(float value)
{
    set_axis(_network_social_axis_tone, value);
}

c_cui_string_id c_matchmaking_options_writer_component::get_social_tone_name(void) const
{
    return c_cui_string_id(c_matchmaking_options_list_data_component::get_social_tone_name_for_value(get_social_tone()));
}

float c_matchmaking_options_writer_component::get_social_chattiness(void) const
{
    float value = 0.0f;
    get_axis(_network_social_axis_chattiness, &value);
    return value;
}

void c_matchmaking_options_writer_component::set_social_chattiness(float value)
{
    set_axis(_network_social_axis_chattiness, value);
}

c_cui_string_id c_matchmaking_options_writer_component::get_social_chattiness_name(void) const
{
    return c_cui_string_id(c_matchmaking_options_list_data_component::get_social_chattiness_name_for_value(get_social_chattiness()));
}

float c_matchmaking_options_writer_component::get_social_teamwork(void) const
{
    float value = 0.0f;
    get_axis(_network_social_axis_teamwork, &value);
    return value;
}

void c_matchmaking_options_writer_component::set_social_teamwork(float value)
{
    set_axis(_network_social_axis_teamwork, value);
}

c_cui_string_id c_matchmaking_options_writer_component::get_social_teamwork_name(void) const
{
    return c_cui_string_id(c_matchmaking_options_list_data_component::get_social_teamwork_name_for_value(get_social_teamwork()));
}
