/* ---------- headers */

#include "interfacelib\exit_experience_pipe_reader_component.h"

#include <string.h>

#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

enum
{
    k_exit_experience_pipe_reader_component_type_name = 0x0010004E,
    k_exit_experience_pipe_reader_component_category = 13,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_player_configuration = 0x000E049D,
    k_property_player_primary_model_tint_color = 0x000E04D6,
    k_property_player_secondary_model_tint_color = 0x000E04E3,
    k_property_player_tertiary_model_tint_color = 0x000E04F9,
    k_property_player_quaternary_model_tint_color = 0x000E04D7,
    k_property_item_count = 0x000E032F,
    k_property_visible_item_count = 0x000E0686,
    k_property_current_item_index = 0x000E01A6,
    k_property_current_state = 0x000E01BA,
    k_property_current_item_sound_reference = 0x000E01A7,
    k_property_item_name = 0x000E036B,
    k_property_item_value = 0x000E03A3,
    k_property_item_bonus_type = 0x000E0326,
    k_property_commendation_count = 0x000E0107,
    k_property_commendation_name = 0x000E010C,
    k_property_commendation_previous_value = 0x000E010E,
    k_property_commendation_new_value = 0x000E010D,
    k_property_challenge_count = 0x000E00B6,
    k_property_challenge_name = 0x000E00E0,
    k_property_challenge_value = 0x000E00E4,
    k_property_achievements_count = 0x000E0005,
    k_property_cookies_total = 0x000E018A,
    k_property_cookies_previous_value = 0x000E0189,
    k_property_cookies_new_value = 0x000E0188,
    k_property_credits_previous_value = 0x000E0199,
    k_property_credits_new_value = 0x000E0198,
    k_property_went_to_next_item_event = 0x000E06B5,
    k_property_rank_increased_event = 0x000E0537,
    k_property_subrank_increased_event = 0x000E060F,
    k_property_is_complete = 0x000E02FF,
    k_property_counting_sound_reference = 0x000E0193,

    k_string_id_invalid_local = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_exit_experience_state_enum_entries[] =
{
    { 0, k_string_id_invalid_local },
    { 1, k_string_id_invalid_local },
    { 2, k_string_id_invalid_local },
    { 3, k_string_id_invalid_local },
    { 4, k_string_id_invalid_local },
    { 5, k_string_id_invalid_local },
    { 6, k_string_id_invalid_local },
    { 7, k_string_id_invalid_local },
    { 8, k_string_id_invalid_local },
    { 9, k_string_id_invalid_local },
    { 10, k_string_id_invalid_local },
    { 11, k_string_id_invalid_local },
    { 12, k_string_id_invalid_local },
    { 13, k_string_id_invalid_local },
    { 14, k_string_id_invalid_local },
    { 15, k_string_id_invalid_local },
};

c_cui_long_property_enum_table g_exit_experience_state_enum_table(
    g_exit_experience_state_enum_entries,
    NUMBEROF(g_exit_experience_state_enum_entries));

typedef c_enum<c_exit_experience_pipe::e_state, unsigned char, 0, c_exit_experience_pipe::k_state_count> t_exit_experience_state_enum;

static s_cui_object_property_table_entry g_exit_experience_pipe_reader_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 2, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_exit_experience_pipe_reader_component::get_driving_controller_index>,
        NULL,
    },
    {
        { k_property_player_configuration, _cui_property_type_player_configuration_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            s_player_configuration const *,
            &c_exit_experience_pipe_reader_component::get_player_configuration>,
        NULL,
    },
    {
        { k_property_player_primary_model_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_exit_experience_pipe_reader_component,
            argb_color,
            &c_exit_experience_pipe_reader_component::get_player_primary_model_tint_color>,
        NULL,
    },
    {
        { k_property_player_secondary_model_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_exit_experience_pipe_reader_component,
            argb_color,
            &c_exit_experience_pipe_reader_component::get_player_secondary_model_tint_color>,
        NULL,
    },
    {
        { k_property_player_tertiary_model_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_exit_experience_pipe_reader_component,
            argb_color,
            &c_exit_experience_pipe_reader_component::get_player_tertiary_model_tint_color>,
        NULL,
    },
    {
        { k_property_player_quaternary_model_tint_color, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_exit_experience_pipe_reader_component,
            argb_color,
            &c_exit_experience_pipe_reader_component::get_player_quaternary_model_tint_color>,
        NULL,
    },
    {
        { k_property_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_item_count>,
        NULL,
    },
    {
        { k_property_visible_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_visible_item_count>,
        NULL,
    },
    {
        { k_property_current_item_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_current_item_index>,
        NULL,
    },
    {
        { k_property_current_state, _cui_property_type_long, 2, &g_exit_experience_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            t_exit_experience_state_enum,
            &c_exit_experience_pipe_reader_component::get_current_state>,
        NULL,
    },
    {
        { k_property_current_item_sound_reference, _cui_property_type_tag_reference, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_exit_experience_pipe_reader_component,
            s_tag_reference,
            &c_exit_experience_pipe_reader_component::get_current_item_sound_reference>,
        NULL,
    },
    {
        { k_property_item_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_cui_string_id,
            &c_exit_experience_pipe_reader_component::get_item_count,
            &c_exit_experience_pipe_reader_component::get_item_name>,
        NULL,
    },
    {
        { k_property_item_value, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_item_count,
            &c_exit_experience_pipe_reader_component::get_item_value>,
        NULL,
    },
    {
        { k_property_item_bonus_type, _cui_property_type_long, 2, &g_exit_experience_state_enum_table },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            t_exit_experience_state_enum,
            &c_exit_experience_pipe_reader_component::get_item_count,
            &c_exit_experience_pipe_reader_component::get_item_bonus_type>,
        NULL,
    },
    {
        { k_property_commendation_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_commendation_count>,
        NULL,
    },
    {
        { k_property_commendation_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_commendation_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_cui_string_id,
            &c_exit_experience_pipe_reader_component::get_commendation_count,
            &c_exit_experience_pipe_reader_component::get_commendation_name>,
        NULL,
    },
    {
        { k_property_commendation_previous_value, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_commendation_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_commendation_count,
            &c_exit_experience_pipe_reader_component::get_commendation_previous_value>,
        NULL,
    },
    {
        { k_property_commendation_new_value, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_commendation_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_commendation_count,
            &c_exit_experience_pipe_reader_component::get_commendation_new_value>,
        NULL,
    },
    {
        { k_property_challenge_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_challenge_count>,
        NULL,
    },
    {
        { k_property_challenge_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_challenge_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_cui_string_id,
            &c_exit_experience_pipe_reader_component::get_challenge_count,
            &c_exit_experience_pipe_reader_component::get_challenge_name>,
        NULL,
    },
    {
        { k_property_challenge_value, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_exit_experience_pipe_reader_component,
            &c_exit_experience_pipe_reader_component::get_challenge_count>,
        cui_get_array_property_element_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_challenge_count,
            &c_exit_experience_pipe_reader_component::get_challenge_value>,
        NULL,
    },
    {
        { k_property_achievements_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_achievements_count>,
        NULL,
    },
    {
        { k_property_cookies_total, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_cookies_total>,
        NULL,
    },
    {
        { k_property_cookies_previous_value, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_cookies_previous_value>,
        NULL,
    },
    {
        { k_property_cookies_new_value, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_cookies_new_value>,
        NULL,
    },
    {
        { k_property_credits_previous_value, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_credits_previous_value>,
        NULL,
    },
    {
        { k_property_credits_new_value, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            long,
            &c_exit_experience_pipe_reader_component::get_credits_new_value>,
        NULL,
    },
    {
        { k_property_went_to_next_item_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_input_event_component *,
            &c_exit_experience_pipe_reader_component::get_went_to_next_item_event>,
        NULL,
    },
    {
        { k_property_rank_increased_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_input_event_component *,
            &c_exit_experience_pipe_reader_component::get_rank_increased_event>,
        NULL,
    },
    {
        { k_property_subrank_increased_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            c_input_event_component *,
            &c_exit_experience_pipe_reader_component::get_subrank_increased_event>,
        NULL,
    },
    {
        { k_property_is_complete, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_reader_component,
            bool,
            &c_exit_experience_pipe_reader_component::is_complete>,
        NULL,
    },
    {
        { k_property_counting_sound_reference, _cui_property_type_tag_reference, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_exit_experience_pipe_reader_component,
            s_tag_reference,
            &c_exit_experience_pipe_reader_component::get_counting_sound_reference>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_exit_experience_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_exit_experience_pipe_reader_component_type_name,
    k_exit_experience_pipe_reader_component_category,
    &cui_component_create<c_exit_experience_pipe_reader_component>,
    &cui_component_clone<c_exit_experience_pipe_reader_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_exit_experience_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_exit_experience_pipe_reader_component_properties,
    NUMBEROF(g_exit_experience_pipe_reader_component_properties));

/* ---------- public code */

c_exit_experience_pipe_reader_component::c_exit_experience_pipe_reader_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_exit_experience_pipe_reader_component>::get(),
        c_cui_class_property_table<c_exit_experience_pipe_reader_component>::get_instance()),
    m_went_to_next_item_event(NULL),
    m_rank_increased_event(NULL),
    m_subrank_increased_event(NULL)
{
    memset(&m_default_player_configuration, 0, sizeof(m_default_player_configuration));
}

c_exit_experience_pipe_reader_component::c_exit_experience_pipe_reader_component(c_exit_experience_pipe_reader_component const & other) :
    c_screen_pipe_client_component(other)
{
}

c_exit_experience_pipe_reader_component::~c_exit_experience_pipe_reader_component(void)
{
    destroy_events();
}

void c_exit_experience_pipe_reader_component::get_player_primary_model_tint_color(argb_color * out_color) const
{
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        exit_experience_pipe->get_player_primary_model_tint_color(out_color);
    }
    else
    {
        memset(out_color, 0, sizeof(*out_color));
    }
}

void c_exit_experience_pipe_reader_component::get_player_secondary_model_tint_color(argb_color * out_color) const
{
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        exit_experience_pipe->get_player_secondary_model_tint_color(out_color);
    }
    else
    {
        memset(out_color, 0, sizeof(*out_color));
    }
}

void c_exit_experience_pipe_reader_component::get_player_tertiary_model_tint_color(argb_color * out_color) const
{
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        exit_experience_pipe->get_player_tertiary_model_tint_color(out_color);
    }
    else
    {
        memset(out_color, 0, sizeof(*out_color));
    }
}

void c_exit_experience_pipe_reader_component::get_player_quaternary_model_tint_color(argb_color * out_color) const
{
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        exit_experience_pipe->get_player_quaternary_model_tint_color(out_color);
    }
    else
    {
        memset(out_color, 0, sizeof(*out_color));
    }
}

t_exit_experience_state_enum c_exit_experience_pipe_reader_component::get_current_state(void) const
{
    t_exit_experience_state_enum state(static_cast<c_exit_experience_pipe::e_state>(0));
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        state = exit_experience_pipe->get_current_state();
    }
    return state;
}

t_exit_experience_state_enum c_exit_experience_pipe_reader_component::get_item_bonus_type(long index) const
{
    t_exit_experience_state_enum bonus_type(static_cast<c_exit_experience_pipe::e_state>(1));
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        bonus_type = exit_experience_pipe->get_item_bonus_type(index);
    }
    return bonus_type;
}

long c_exit_experience_pipe_reader_component::get_commendation_count(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_commendation_count();
    }
    return result;
}

c_cui_string_id c_exit_experience_pipe_reader_component::get_commendation_name(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_commendation_name(index);
    }
    return c_cui_string_id(result);
}

long c_exit_experience_pipe_reader_component::get_commendation_previous_value(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_commendation_previous_value(index);
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_commendation_new_value(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_commendation_new_value(index);
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_challenge_count(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_challenge_count();
    }
    return result;
}

c_cui_string_id c_exit_experience_pipe_reader_component::get_challenge_name(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_challenge_name(index);
    }
    return c_cui_string_id(result);
}

long c_exit_experience_pipe_reader_component::get_challenge_value(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_challenge_value(index);
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_achievements_count(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_achievements_count();
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_cookies_total(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_cookies_total();
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_cookies_previous_value(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_cookies_previous_value();
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_cookies_new_value(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_cookies_new_value();
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_credits_previous_value(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_credits_previous_value();
    }
    return result;
}

long c_exit_experience_pipe_reader_component::get_credits_new_value(void) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_credits_new_value();
    }
    return result;
}

/* ---------- private code */

c_exit_experience_pipe const * c_exit_experience_pipe_reader_component::get_exit_experience_pipe(void) const
{
    c_exit_experience_pipe_component * pipe_component = cui_dynamic_cast<c_exit_experience_pipe_component *>(get_pipe_component());
    c_exit_experience_pipe const * pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    return pipe;
}

void c_exit_experience_pipe_reader_component::destroy_events(void)
{
    if (m_went_to_next_item_event != NULL)
    {
        ui_track_delete(m_went_to_next_item_event);
        m_went_to_next_item_event = NULL;
    }

    if (m_rank_increased_event != NULL)
    {
        ui_track_delete(m_rank_increased_event);
        m_rank_increased_event = NULL;
    }

    if (m_subrank_increased_event != NULL)
    {
        ui_track_delete(m_subrank_increased_event);
        m_subrank_increased_event = NULL;
    }
}

void c_exit_experience_pipe_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            destroy_events();

            c_cui_input_event input_event(
                static_cast<e_event_type>(0),
                exit_experience_pipe->get_driving_controller_index(),
                static_cast<e_controller_component>(30),
                0);

            if (exit_experience_pipe->get_went_to_next_item_event_name() != k_string_id_invalid_local &&
                c_input_event_component::create_or_update(&m_went_to_next_item_event, &input_event))
            {
                m_went_to_next_item_event->set_event_name(exit_experience_pipe->get_went_to_next_item_event_name());
            }

            if (exit_experience_pipe->get_rank_increased_event_name() != k_string_id_invalid_local &&
                c_input_event_component::create_or_update(&m_rank_increased_event, &input_event))
            {
                m_rank_increased_event->set_event_name(exit_experience_pipe->get_rank_increased_event_name());
            }

            if (exit_experience_pipe->get_subrank_increased_event_name() != k_string_id_invalid_local &&
                c_input_event_component::create_or_update(&m_subrank_increased_event, &input_event))
            {
                m_subrank_increased_event->set_event_name(exit_experience_pipe->get_subrank_increased_event_name());
            }
        }
    }
}
