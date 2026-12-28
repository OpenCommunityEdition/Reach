#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\player_select_pipe_reader_component.cpp"

/* ---------- headers */

#include "interfacelib\player_select_pipe_reader_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\player_select_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_player_select_pipe_reader_component_type_name = 0x00100106,
    k_player_select_pipe_reader_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_select_pipe_reader_component_properties[] =
{
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, s_player_identifier, &c_player_select_pipe_reader_component::get_player_identifier>,
        NULL,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, s_player_configuration const *, &c_player_select_pipe_reader_component::get_player_configuration>,
        NULL,
    },
    {
        { 0x000E0504, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, unsigned __int64, &c_player_select_pipe_reader_component::get_player_xuid>,
        NULL,
    },
    {
        { 0x000E04B6, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, long, &c_player_select_pipe_reader_component::get_player_index>,
        NULL,
    },
    {
        { 0x000E04A2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, long, &c_player_select_pipe_reader_component::get_player_count>,
        NULL,
    },
    {
        { 0x000E02FA, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_select_pipe_reader_component, c_input_event_component *, &c_player_select_pipe_reader_component::get_input_event_component>,
        NULL,
    },
    {
        { 0x000E0618, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, long, &c_player_select_pipe_reader_component::get_system_link_available_squad_index>,
        NULL,
    },
    {
        { 0x000E0458, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_player_select_pipe_reader_component, long, &c_player_select_pipe_reader_component::get_network_active_roster_absolute_player_index>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_player_select_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_player_select_pipe_reader_component_type_name,
    k_player_select_pipe_reader_component_category,
    &cui_component_create<c_player_select_pipe_reader_component>,
    &cui_component_clone<c_player_select_pipe_reader_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_player_select_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_player_select_pipe_reader_component_properties,
    sizeof(g_player_select_pipe_reader_component_properties) / sizeof(g_player_select_pipe_reader_component_properties[0]));

/* ---------- public code */

c_player_select_pipe_reader_component::c_player_select_pipe_reader_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_player_select_pipe_reader_component>::get(),
        c_cui_class_property_table<c_player_select_pipe_reader_component>::get_instance()),
    m_input_event_component(NULL)
{
}

c_player_select_pipe_reader_component::c_player_select_pipe_reader_component(
    c_player_select_pipe_reader_component const & other) :
    c_screen_pipe_client_component(other),
    m_input_event_component(NULL)
{
}

c_player_select_pipe_reader_component::~c_player_select_pipe_reader_component(void)
{
    destroy_input_event_component();
}

c_player_select_pipe * c_player_select_pipe_reader_component::get_pipe(void) const
{
    c_player_select_pipe_component const * pipe_component = cui_dynamic_cast<c_player_select_pipe_component const *>(get_pipe_component());
    return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_select_pipe_reader_component.h"

bool c_player_select_pipe_reader_component::get_player_identifier(s_player_identifier * out_player_identifier) const
{
    assert_tag_debug_untracked_jul_11_2011(57, out_player_identifier);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_identifier = pipe->get_player_identifier(), 1) : 0;
}

bool c_player_select_pipe_reader_component::get_player_configuration(s_player_configuration const ** out_player_configuration) const
{
    assert_tag_debug_untracked_jul_11_2011(65, out_player_configuration);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_configuration = pipe->get_player_configuration(), 1) : 0;
}

bool c_player_select_pipe_reader_component::get_player_xuid(unsigned __int64 * out_xuid) const
{
    assert_tag_debug_untracked_jul_11_2011(73, out_xuid);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_xuid = pipe->get_player_configuration()->client.player_xuid, 1) : 0;
}

bool c_player_select_pipe_reader_component::get_player_index(long * out_player_index) const
{
    assert_tag_debug_untracked_jul_11_2011(81, out_player_index);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_index = pipe->get_player_index(), 1) : 0;
}

bool c_player_select_pipe_reader_component::get_player_count(long * out_player_count) const
{
    assert_tag_debug_untracked_jul_11_2011(89, out_player_count);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_player_count = pipe->get_player_count(), 1) : 0;
}

c_input_event_component * c_player_select_pipe_reader_component::get_input_event_component(void) const
{
    return m_input_event_component;
}

bool c_player_select_pipe_reader_component::get_system_link_available_squad_index(long * out_system_link_available_squad_index) const
{
    assert_tag_debug_untracked_jul_11_2011(97, out_system_link_available_squad_index);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_system_link_available_squad_index = pipe->get_system_link_available_squad_index(), 1) : 0;
}

bool c_player_select_pipe_reader_component::get_network_active_roster_absolute_player_index(long * out_network_active_roster_absolute_player_index) const
{
    assert_tag_debug_untracked_jul_11_2011(105, out_network_active_roster_absolute_player_index);
    c_player_select_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_network_active_roster_absolute_player_index = pipe->get_network_active_roster_absolute_player_index(), 1) : 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */

void c_player_select_pipe_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    c_player_select_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        c_cui_input_event * input_event = pipe->get_input_event();
        if (input_event->get_event_type() != 0)
        {
            c_input_event_component::create_or_update(&m_input_event_component, input_event);
        }
        else
        {
            destroy_input_event_component();
        }
    }
}

void c_player_select_pipe_reader_component::destroy_input_event_component(void)
{
    if (m_input_event_component != NULL)
    {
        ui_track_delete<c_input_event_component>(m_input_event_component);
    }
    m_input_event_component = NULL;
}
