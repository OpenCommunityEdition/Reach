#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\player_select_pipe_writer_component.cpp"

/* ---------- headers */

#include "interfacelib\player_select_pipe_writer_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\player_select_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_player_select_pipe_writer_component_type_name = 0x00100107,
    k_player_select_pipe_writer_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_select_pipe_writer_component_properties[] =
{
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_writer_component, s_player_identifier, &c_player_select_pipe_writer_component::get_player_identifier>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, s_player_identifier, &c_player_select_pipe_writer_component::set_player_identifier>,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_writer_component, s_player_configuration const *, &c_player_select_pipe_writer_component::get_player_configuration>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, s_player_configuration const *, &c_player_select_pipe_writer_component::set_player_configuration>,
    },
    {
        { 0x000E04B6, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::get_player_index>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::set_player_index>,
    },
    {
        { 0x000E04A2, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::get_player_count>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::set_player_count>,
    },
    {
        { 0x000E02FA, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_select_pipe_writer_component, c_input_event_component *, &c_player_select_pipe_writer_component::get_input_event_component>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, c_input_event_component *, &c_player_select_pipe_writer_component::set_input_event_component>,
    },
    {
        { 0x000E0618, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::get_system_link_available_squad_index>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::set_system_link_available_squad_index>,
    },
    {
        { 0x000E0458, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::get_network_active_roster_absolute_player_index>,
        cui_try_set_scalar_property_by_value<c_player_select_pipe_writer_component, long, &c_player_select_pipe_writer_component::set_network_active_roster_absolute_player_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_player_select_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_player_select_pipe_writer_component_type_name,
    k_player_select_pipe_writer_component_category,
    cui_component_create<c_player_select_pipe_writer_component>,
    cui_component_clone<c_player_select_pipe_writer_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_player_select_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_player_select_pipe_writer_component_properties,
    sizeof(g_player_select_pipe_writer_component_properties) / sizeof(g_player_select_pipe_writer_component_properties[0]));

/* ---------- public code */

c_player_select_pipe_writer_component::c_player_select_pipe_writer_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_player_select_pipe_writer_component>::get(),
        c_cui_class_property_table<c_player_select_pipe_writer_component>::get_instance())
{
}

c_player_select_pipe_writer_component::c_player_select_pipe_writer_component(
    c_player_select_pipe_writer_component const & other) :
    c_screen_pipe_client_component(other)
{
}

c_player_select_pipe * c_player_select_pipe_writer_component::get_pipe(void) const
{
    c_player_select_pipe_component const * pipe_component = cui_dynamic_cast<c_player_select_pipe_component const *>(get_pipe_component());
    return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_select_pipe_writer_component.h"

bool c_player_select_pipe_writer_component::get_player_identifier(s_player_identifier * out_player_identifier) const
{
    assert_tag_debug_untracked_jul_11_2011(53, out_player_identifier);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_identifier = pipe->get_player_identifier(), 1) : 0;
}

bool c_player_select_pipe_writer_component::set_player_identifier(s_player_identifier player_identifier)
{
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (pipe->set_player_identifier(player_identifier), 1) : 0;
}

bool c_player_select_pipe_writer_component::get_player_configuration(s_player_configuration const ** out_player_configuration) const
{
    assert_tag_debug_untracked_jul_11_2011(68, out_player_configuration);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_configuration = pipe->get_player_configuration(), 1) : 0;
}

bool c_player_select_pipe_writer_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (pipe->set_player_configuration(player_configuration), 1) : 0;
}

bool c_player_select_pipe_writer_component::get_player_index(long * out_player_index) const
{
    assert_tag_debug_untracked_jul_11_2011(83, out_player_index);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_index = pipe->get_player_index(), 1) : 0;
}

bool c_player_select_pipe_writer_component::set_player_index(long player_index)
{
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (pipe->set_player_index(player_index), 1) : 0;
}

bool c_player_select_pipe_writer_component::get_player_count(long * out_player_count) const
{
    assert_tag_debug_untracked_jul_11_2011(98, out_player_count);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_count = pipe->get_player_count(), 1) : 0;
}

bool c_player_select_pipe_writer_component::set_player_count(long player_count)
{
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (pipe->set_player_count(player_count), 1) : 0;
}

c_input_event_component * c_player_select_pipe_writer_component::get_input_event_component(void) const
{
    return NULL;
}

bool c_player_select_pipe_writer_component::set_input_event_component(c_input_event_component * input_event_component)
{
    c_player_select_pipe * pipe = get_pipe();
    bool result = false;
    if (pipe != NULL)
    {
        c_cui_input_event * input_event = pipe->get_input_event();
        if (input_event_component != NULL)
        {
            input_event->set_event_type(input_event_component->get_event_type());
            input_event->set_controller_index(input_event_component->get_controller_index());
            input_event->set_controller_component(input_event_component->get_controller_component());
            input_event->set_input_value(input_event_component->get_input_value());
        }
        else
        {
            input_event->set_event_type(_event_type_none);
        }
        result = true;
    }
    return result;
}

bool c_player_select_pipe_writer_component::get_system_link_available_squad_index(long * out_system_link_available_squad_index) const
{
    return false;
}

bool c_player_select_pipe_writer_component::set_system_link_available_squad_index(long system_link_available_squad_index)
{
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (pipe->set_system_link_available_squad_index(system_link_available_squad_index), 1) : 0;
}

bool c_player_select_pipe_writer_component::get_network_active_roster_absolute_player_index(long * out_network_active_roster_absolute_player_index) const
{
    return false;
}

bool c_player_select_pipe_writer_component::set_network_active_roster_absolute_player_index(long network_active_roster_absolute_player_index)
{
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (pipe->set_network_active_roster_absolute_player_index(network_active_roster_absolute_player_index), 1) : 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
