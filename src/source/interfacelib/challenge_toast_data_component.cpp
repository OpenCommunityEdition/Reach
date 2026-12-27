/* ---------- headers */

#include "interfacelib\challenge_toast_data_component.h"

#include "omaha\game\challenges\challenges.h"
#include "omaha\interface\components\challenge_toast_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_challenge_toast_data_component_type_name = 0x0010001D,
    k_challenge_toast_data_component_category = 13,

    k_property_is_daily_challenge = 0x000E0300,
    k_property_is_weekly_challenge = 0x000E031C,
    k_property_challenge_name = 0x000E00E0,
    k_property_challenge_current_progress = 0x000E00B7,
    k_property_challenge_required_progress = 0x000E00E3,
    k_property_challenge_cookie_reward = 0x000E00B5,
    k_property_challenge_category = 0x000E00B3
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_challenge_toast_data_component_properties[] =
{
    {
        { k_property_is_daily_challenge, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, bool, &c_challenge_toast_data_component::get_is_daily_challenge>,
        NULL
    },
    {
        { k_property_is_weekly_challenge, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, bool, &c_challenge_toast_data_component::get_is_weekly_challenge>,
        NULL
    },
    {
        { k_property_challenge_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, c_cui_string_id, &c_challenge_toast_data_component::get_challenge_name>,
        NULL
    },
    {
        { k_property_challenge_current_progress, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, long, &c_challenge_toast_data_component::get_current_progress>,
        NULL
    },
    {
        { k_property_challenge_required_progress, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, long, &c_challenge_toast_data_component::get_required_progress>,
        NULL
    },
    {
        { k_property_challenge_cookie_reward, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, long, &c_challenge_toast_data_component::get_cookie_reward>,
        NULL
    },
    {
        { k_property_challenge_category, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_challenge_toast_data_component, c_enum<e_challenge_category, char, _challenge_category_bounties, k_challenge_category_count>, &c_challenge_toast_data_component::get_challenge_category>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_challenge_toast_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_challenge_toast_data_component_type_name,
    k_challenge_toast_data_component_category,
    &cui_component_create<c_challenge_toast_data_component>,
    &cui_component_clone<c_challenge_toast_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_challenge_toast_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_challenge_toast_data_component_properties,
    sizeof(g_challenge_toast_data_component_properties) / sizeof(g_challenge_toast_data_component_properties[0]));

/* ---------- public code */

c_challenge_toast_data_component::c_challenge_toast_data_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_challenge_toast_data_component>::get(),
        c_cui_class_property_table<c_challenge_toast_data_component>::get_instance())
{
}

c_challenge_toast_data_component::c_challenge_toast_data_component(c_challenge_toast_data_component const & other) :
    c_screen_pipe_client_component(other)
{
}

c_cui_challenge_toast_pipe * c_challenge_toast_data_component::get_pipe(void) const
{
    c_challenge_toast_pipe_component const * pipe_component = cui_dynamic_cast<c_challenge_toast_pipe_component const *>(get_pipe_component());
    return (pipe_component != NULL) ? pipe_component->get_pipe() : NULL;
}

bool c_challenge_toast_data_component::get_is_daily_challenge(void) const
{
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (pipe->m_parameters.challenge_set == _challenge_set_daily) : false;
}

bool c_challenge_toast_data_component::get_is_weekly_challenge(void) const
{
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (pipe->m_parameters.challenge_set == _challenge_set_weekly) : false;
}

c_cui_string_id c_challenge_toast_data_component::get_challenge_name(void) const
{
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    return c_cui_string_id((pipe != NULL) ? pipe->m_parameters.challenge_name : 0);
}

long c_challenge_toast_data_component::get_current_progress(void) const
{
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    return (pipe != NULL) ? pipe->m_parameters.current_progress : 0;
}

long c_challenge_toast_data_component::get_required_progress(void) const
{
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    return (pipe != NULL) ? pipe->m_parameters.required_progress : 0;
}

long c_challenge_toast_data_component::get_cookie_reward(void) const
{
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    return (pipe != NULL) ? pipe->m_parameters.cookie_reward : 0;
}

c_enum<e_challenge_category, char, _challenge_category_bounties, k_challenge_category_count> c_challenge_toast_data_component::get_challenge_category(void) const
{
    typedef c_enum<e_challenge_category, char, _challenge_category_bounties, k_challenge_category_count> t_challenge_category;
    c_cui_challenge_toast_pipe * pipe = get_pipe();
    t_challenge_category category(_challenge_category_bounties);
    if (pipe != NULL)
    {
        s_challenge_category_definition const * category_definition = challenge_category_definition_try_and_get(pipe->m_parameters.category_index);
        if (category_definition != NULL)
        {
            // s_challenge_category_definition::challenge_category is c_enum<e_challenge_category, char, 0, 5> in retail (confirmed by 0x84A2C588);
            // live header types it as char so keep header strictly additive (+N -0).
            category = *reinterpret_cast<t_challenge_category const *>(&category_definition->challenge_category);
        }
    }
    return category;
}
