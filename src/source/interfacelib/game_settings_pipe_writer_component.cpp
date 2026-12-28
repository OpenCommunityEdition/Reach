/* ---------- headers */

#include "interfacelib\game_settings_pipe_writer_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_game_settings_pipe_writer_component_type_name = 0x00100089,
    k_game_settings_pipe_writer_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_settings_pipe_writer_component_properties[] =
{
    {
        { 0x000E01BB, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::get_current_submenu_category>,
        cui_set_scalar_property_by_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::set_current_submenu_category>,
    },
    {
        { 0x000E01BC, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::get_current_template_category>,
        cui_set_scalar_property_by_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::set_current_template_category>,
    },
    {
        { 0x000E01AB, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::get_current_option_index>,
        cui_set_scalar_property_by_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::set_current_option_index>,
    },
    {
        { 0x000E0466, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::get_next_submenu_category>,
        cui_set_scalar_property_by_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::set_next_submenu_category>,
    },
    {
        { 0x000E0467, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::get_next_template_category>,
        cui_set_scalar_property_by_value<c_game_settings_pipe_writer_component, long, &c_game_settings_pipe_writer_component::set_next_template_category>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_game_settings_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_game_settings_pipe_writer_component_type_name,
    k_game_settings_pipe_writer_component_category,
    cui_component_create<c_game_settings_pipe_writer_component>,
    cui_component_clone<c_game_settings_pipe_writer_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_game_settings_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_game_settings_pipe_writer_component_properties,
    sizeof(g_game_settings_pipe_writer_component_properties) / sizeof(g_game_settings_pipe_writer_component_properties[0]));

/* ---------- public code */

c_game_settings_pipe_writer_component::c_game_settings_pipe_writer_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_game_settings_pipe_writer_component>::get(),
        c_cui_class_property_table<c_game_settings_pipe_writer_component>::get_instance()),
    m_current_stack_index(NONE),
    m_next_stack_index(NONE)
{
}

long c_game_settings_pipe_writer_component::get_current_submenu_category(void) const
{
    long submenu_category = 0;
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_current_stack_index != NONE)
    {
        submenu_category = pipe->get_submenu_category(m_current_stack_index);
    }
    return submenu_category;
}

void c_game_settings_pipe_writer_component::set_current_submenu_category(long submenu_category)
{
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_current_stack_index != NONE && m_current_stack_index == pipe->get_stack_index(0))
    {
        pipe->set_submenu_category(m_current_stack_index, submenu_category);
    }
}

long c_game_settings_pipe_writer_component::get_current_template_category(void) const
{
    long template_category = 0;
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_current_stack_index != NONE)
    {
        template_category = pipe->get_template_category(m_current_stack_index);
    }
    return template_category;
}

void c_game_settings_pipe_writer_component::set_current_template_category(long template_category)
{
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_current_stack_index != NONE && m_current_stack_index == pipe->get_stack_index(0))
    {
        pipe->set_template_category(m_current_stack_index, template_category);
    }
}

long c_game_settings_pipe_writer_component::get_current_option_index(void) const
{
    long option_index = 0;
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_current_stack_index != NONE)
    {
        option_index = pipe->get_option_index(m_current_stack_index);
    }
    return option_index;
}

void c_game_settings_pipe_writer_component::set_current_option_index(long option_index)
{
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_current_stack_index != NONE && m_current_stack_index == pipe->get_stack_index(0))
    {
        pipe->set_option_index(m_current_stack_index, option_index);
    }
}

long c_game_settings_pipe_writer_component::get_next_submenu_category(void) const
{
    long submenu_category = 0;
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_next_stack_index != NONE)
    {
        submenu_category = pipe->get_submenu_category(m_next_stack_index);
    }
    return submenu_category;
}

void c_game_settings_pipe_writer_component::set_next_submenu_category(long submenu_category)
{
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_next_stack_index != NONE && m_next_stack_index == pipe->get_stack_index(1))
    {
        pipe->set_submenu_category(m_next_stack_index, submenu_category);
    }
}

long c_game_settings_pipe_writer_component::get_next_template_category(void) const
{
    long template_category = 0;
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_next_stack_index != NONE)
    {
        template_category = pipe->get_template_category(m_next_stack_index);
    }
    return template_category;
}

void c_game_settings_pipe_writer_component::set_next_template_category(long template_category)
{
    c_game_settings_pipe * pipe = get_game_settings_pipe();
    if (pipe != NULL && m_next_stack_index != NONE && m_next_stack_index == pipe->get_stack_index(1))
    {
        pipe->set_template_category(m_next_stack_index, template_category);
    }
}

/* ---------- private code */

void c_game_settings_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running && (m_current_stack_index == NONE || m_next_stack_index == NONE))
    {
        c_game_settings_pipe * pipe = get_game_settings_pipe();
        if (pipe != NULL && m_current_stack_index == NONE)
        {
            m_current_stack_index = pipe->get_stack_index(0);
        }
        if (pipe != NULL && m_next_stack_index == NONE)
        {
            m_next_stack_index = pipe->get_stack_index(1);
        }
    }
}

c_game_settings_pipe * c_game_settings_pipe_writer_component::get_game_settings_pipe(void) const
{
    c_game_settings_pipe_component * pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(get_pipe_component());
    {
        c_game_settings_pipe * pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
        return pipe;
    }
}
