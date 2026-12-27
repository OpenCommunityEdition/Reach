/* ---------- headers */

#include "interfacelib\call_hs_script_event_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_hs.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_cui_component_type_call_hs_script_event = 0x00100017,
    k_cui_component_category_event_handler = 13,
    k_string_id_empty_string_local = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_call_hs_script_event_component_properties[] =
{
    {
        { 0x000E056C, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_call_hs_script_event_component, c_cui_string_id, &c_call_hs_script_event_component::get_script_name>,
        cui_set_scalar_property_by_value<c_call_hs_script_event_component, c_cui_string_id, &c_call_hs_script_event_component::set_script_name>,
    },
    {
        { 0x000E0543, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_call_hs_script_event_component, bool, &c_call_hs_script_event_component::get_restart_script>,
        cui_set_scalar_property_by_value<c_call_hs_script_event_component, bool, &c_call_hs_script_event_component::set_restart_script>,
    },
    {
        { 0x000E0228, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_call_hs_script_event_component, bool, &c_call_hs_script_event_component::get_fire_and_forget>,
        cui_set_scalar_property_by_value<c_call_hs_script_event_component, bool, &c_call_hs_script_event_component::set_fire_and_forget>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_call_hs_script_event_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_call_hs_script_event_component_properties,
    NUMBEROF(g_call_hs_script_event_component_properties));

s_cui_component_description const c_cui_class_component_description<c_call_hs_script_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_call_hs_script_event,
    k_cui_component_category_event_handler,
    &cui_component_create<c_call_hs_script_event_component>,
    &cui_component_clone<c_call_hs_script_event_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_call_hs_script_event_component::c_call_hs_script_event_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_call_hs_script_event_component>::get(),
        c_cui_class_property_table<c_call_hs_script_event_component>::get_instance()),
    m_restart_script(false),
    m_fire_and_forget(false),
    m_script_name(NONE),
    m_thread_handle()
{
}

c_call_hs_script_event_component::c_call_hs_script_event_component(
    c_call_hs_script_event_component const & other) :
    c_event_handler_component(other),
    m_restart_script(other.m_restart_script),
    m_fire_and_forget(other.m_fire_and_forget),
    m_script_name(other.m_script_name),
    m_thread_handle()
{
}

/* ---------- private code */

void c_call_hs_script_event_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running
        && m_script_name != -1
        && m_script_name != k_string_id_empty_string_local)
    {
        if (!m_thread_handle || m_thread_handle.get_name() != m_script_name || m_restart_script)
        {
            c_hs_thread_handle(user_interface_start_hs_script_by_name(m_script_name)).swap(m_thread_handle);
            if (m_fire_and_forget)
            {
                m_thread_handle.release();
            }
        }
    }
}
