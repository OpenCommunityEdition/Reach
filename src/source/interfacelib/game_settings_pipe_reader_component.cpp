/* ---------- headers */

#include "interfacelib\game_settings_pipe_reader_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_game_settings_pipe_reader_component_type_name = 0x00100088,
    k_game_settings_pipe_reader_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_settings_pipe_reader_component_properties[] =
{
    {
        { 0x000E01BB, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_reader_component, long, &c_game_settings_pipe_reader_component::get_current_submenu_category>,
        NULL,
    },
    {
        { 0x000E01BC, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_reader_component, long, &c_game_settings_pipe_reader_component::get_current_template_category>,
        NULL,
    },
    {
        { 0x000E01AB, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_reader_component, long, &c_game_settings_pipe_reader_component::get_current_option_index>,
        NULL,
    },
    {
        { 0x000E031B, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_reader_component, bool, &c_game_settings_pipe_reader_component::is_top_level_menu>,
        NULL,
    },
    {
        { 0x000E0284, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_reader_component, wchar_t const *, &c_game_settings_pipe_reader_component::get_game_variant_name>,
        NULL,
    },
    {
        { 0x000E027F, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_pipe_reader_component, wchar_t const *, &c_game_settings_pipe_reader_component::get_game_variant_description>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_game_settings_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_game_settings_pipe_reader_component_type_name,
    k_game_settings_pipe_reader_component_category,
    cui_component_create<c_game_settings_pipe_reader_component>,
    cui_component_clone<c_game_settings_pipe_reader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_game_settings_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_game_settings_pipe_reader_component_properties,
    sizeof(g_game_settings_pipe_reader_component_properties) / sizeof(g_game_settings_pipe_reader_component_properties[0]));

/* ---------- public code */

c_game_settings_pipe_reader_component::c_game_settings_pipe_reader_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_game_settings_pipe_reader_component>::get(),
        c_cui_class_property_table<c_game_settings_pipe_reader_component>::get_instance()),
    m_stack_index(NONE)
{
}

c_game_settings_pipe_reader_component::c_game_settings_pipe_reader_component(
    c_game_settings_pipe_reader_component const & other) :
    c_screen_pipe_client_component(other),
    m_stack_index(other.m_stack_index)
{
}

long c_game_settings_pipe_reader_component::get_current_submenu_category(void) const
{
    long result = 0;
    c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
    if (game_settings_pipe != NULL && m_stack_index != NONE)
    {
        result = game_settings_pipe->get_submenu_category(m_stack_index);
    }
    return result;
}

long c_game_settings_pipe_reader_component::get_current_template_category(void) const
{
    long result = 0;
    c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
    if (game_settings_pipe != NULL && m_stack_index != NONE)
    {
        result = game_settings_pipe->get_template_category(m_stack_index);
    }
    return result;
}

long c_game_settings_pipe_reader_component::get_current_option_index(void) const
{
    long result = 0;
    c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
    if (game_settings_pipe != NULL && m_stack_index != NONE)
    {
        result = game_settings_pipe->get_option_index(m_stack_index);
    }
    return result;
}

bool c_game_settings_pipe_reader_component::is_top_level_menu(void) const
{
    bool result = false;
    c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
    if (game_settings_pipe != NULL)
    {
        result = game_settings_pipe->get_stack_index(0) <= 0;
    }
    return result;
}

wchar_t const * c_game_settings_pipe_reader_component::get_game_variant_name(void) const
{
    c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
    return game_settings_pipe != NULL ? game_settings_pipe->get_edited_game_variant()->get_active_variant()->get_name() : NULL;
}

wchar_t const * c_game_settings_pipe_reader_component::get_game_variant_description(void) const
{
    c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
    return game_settings_pipe != NULL ? game_settings_pipe->get_edited_game_variant()->get_active_variant()->get_description() : NULL;
}

/* ---------- private code */

void c_game_settings_pipe_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running && m_stack_index == NONE)
    {
        c_game_settings_pipe const * game_settings_pipe = get_game_settings_pipe();
        if (game_settings_pipe != NULL)
        {
            m_stack_index = game_settings_pipe->get_stack_index(0);
        }
    }
}

c_game_settings_pipe const * c_game_settings_pipe_reader_component::get_game_settings_pipe(void) const
{
    c_game_settings_pipe_component * pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(get_pipe_component());
    c_game_settings_pipe const * game_settings_pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    return game_settings_pipe;
}
