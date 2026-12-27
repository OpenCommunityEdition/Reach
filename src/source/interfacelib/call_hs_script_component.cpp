/* ---------- headers */

#include "interfacelib\cui_bool_property.h"
#include "interfacelib\call_hs_script_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_call_hs_script_component_type_name = 0x00100016,
    k_call_hs_script_component_category = 9,
    k_call_hs_script_property_restart_script = 0x000E0543,
    k_call_hs_script_property_fire_and_forget = 0x000E0228,
    k_call_hs_script_property_script_name = 0x000E056C,
    k_string_id_empty_string = 0
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_call_hs_script_component_properties[] =
{
    {
        { k_call_hs_script_property_restart_script, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_call_hs_script_component, bool, &c_call_hs_script_component::get_restart_script>,
        cui_set_scalar_property_by_value<c_call_hs_script_component, bool, &c_call_hs_script_component::set_restart_script>
    },
    {
        { k_call_hs_script_property_fire_and_forget, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_call_hs_script_component, bool, &c_call_hs_script_component::get_fire_and_forget>,
        cui_set_scalar_property_by_value<c_call_hs_script_component, bool, &c_call_hs_script_component::set_fire_and_forget>
    },
    {
        { k_call_hs_script_property_script_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_call_hs_script_component, c_cui_string_id, &c_call_hs_script_component::get_script_name>,
        cui_set_scalar_property_by_value<c_call_hs_script_component, c_cui_string_id, &c_call_hs_script_component::set_script_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_call_hs_script_component>::g_instance =
{
    NULL,
    k_call_hs_script_component_type_name,
    k_call_hs_script_component_category,
    cui_component_create<c_call_hs_script_component>,
    cui_component_clone<c_call_hs_script_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_call_hs_script_component>::g_instance(
    g_call_hs_script_component_properties,
    sizeof(g_call_hs_script_component_properties) / sizeof(g_call_hs_script_component_properties[0]));

/* ---------- public code */

c_call_hs_script_component::c_call_hs_script_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_call_hs_script_component>::get(),
        c_cui_class_property_table<c_call_hs_script_component>::get_instance()),
    m_restart_script(false),
    m_fire_and_forget(false),
    m_script_name(k_string_id_invalid),
    m_thread_handle()
{
}

c_call_hs_script_component::c_call_hs_script_component(c_call_hs_script_component const & other) :
    c_cui_object_component(other),
    m_restart_script(other.m_restart_script),
    m_fire_and_forget(other.m_fire_and_forget),
    m_script_name(other.m_restart_script),
    m_thread_handle()
{
}

bool c_call_hs_script_component::get_restart_script(void) const
{
    return m_restart_script;
}

void c_call_hs_script_component::set_restart_script(bool restart_script)
{
    m_restart_script = restart_script;
}

bool c_call_hs_script_component::get_fire_and_forget(void) const
{
    return m_fire_and_forget;
}

void c_call_hs_script_component::set_fire_and_forget(bool fire_and_forget)
{
    m_fire_and_forget = fire_and_forget;
}

c_cui_string_id c_call_hs_script_component::get_script_name(void) const
{
    return c_cui_string_id(m_script_name);
}

void c_call_hs_script_component::set_script_name(c_cui_string_id script_name)
{
    if (script_name != m_script_name)
    {
        m_script_name = script_name;
        start();
    }
}

/* ---------- private code */

void c_call_hs_script_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);
    start();
}

void c_call_hs_script_component::start(void)
{
    if (get_mode() == _cui_component_mode_running &&
        m_script_name != k_string_id_invalid &&
        m_script_name != k_string_id_empty_string)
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
