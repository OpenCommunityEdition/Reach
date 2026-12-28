/* ---------- headers */

#include "interfacelib\trigger_event_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_trigger_event_component_type_name = 0x00100167,
    k_trigger_event_component_type_category = 13,

    k_trigger_event_component_property_controller_index = 0x000E017E,
    k_trigger_event_component_property_trigger_value = 0x000E0650,
    k_trigger_event_component_property_enabled = 0x000E01FF,
    k_trigger_event_component_property_trigger_on_true_only = 0x000E065C,
    k_trigger_event_component_property_trigger_on_initialize = 0x000E065B,
    k_trigger_event_component_property_event_name = 0x000E0207,
    k_trigger_event_component_property_input_event_component = 0x000E02FA,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_trigger_event_component>::g_instance =
{
    0,
    k_trigger_event_component_type_name,
    k_trigger_event_component_type_category,
    cui_component_create<c_trigger_event_component>,
    cui_component_clone<c_trigger_event_component>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_trigger_event_component_properties[] =
{
    {
        {
            k_trigger_event_component_property_controller_index,
            _cui_property_type_long,
            3,
            &g_controller_index_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            c_trigger_event_component::t_controller_index_enum,
            &c_trigger_event_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_trigger_event_component,
            c_trigger_event_component::t_controller_index_enum,
            &c_trigger_event_component::set_controller_index>,
    },
    {
        {
            k_trigger_event_component_property_trigger_value,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::get_trigger_value>,
        cui_set_scalar_property_by_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::set_trigger_value>,
    },
    {
        {
            k_trigger_event_component_property_enabled,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::is_enabled>,
        cui_set_scalar_property_by_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::set_enabled>,
    },
    {
        {
            k_trigger_event_component_property_trigger_on_true_only,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::get_trigger_on_true_only>,
        cui_set_scalar_property_by_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::set_trigger_on_true_only>,
    },
    {
        {
            k_trigger_event_component_property_trigger_on_initialize,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::get_trigger_on_initialize>,
        cui_set_scalar_property_by_value<
            c_trigger_event_component,
            bool,
            &c_trigger_event_component::set_trigger_on_initialize>,
    },
    {
        {
            k_trigger_event_component_property_event_name,
            _cui_property_type_string_id,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            c_cui_string_id,
            &c_trigger_event_component::get_event_name>,
        cui_set_scalar_property_by_value<
            c_trigger_event_component,
            c_cui_string_id,
            &c_trigger_event_component::set_event_name>,
    },
    {
        {
            k_trigger_event_component_property_input_event_component,
            _cui_property_type_component_ptr,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_trigger_event_component,
            c_input_event_component *,
            &c_trigger_event_component::get_input_event_component>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_trigger_event_component>::g_instance(
    g_trigger_event_component_properties,
    7);

/* ---------- public code */

c_trigger_event_component::c_trigger_event_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_trigger_event_component>::get(),
        c_cui_class_property_table<c_trigger_event_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_trigger_value(false),
    m_enabled(true),
    m_trigger_on_true_only(true),
    m_trigger_on_initialize(false),
    m_event_name(k_string_id_invalid),
    m_pending_trigger(false),
    m_input_event_component()
{
}

c_trigger_event_component::c_trigger_event_component(c_trigger_event_component const & other) :
    c_cui_object_component(other),
    m_controller_index(other.m_controller_index),
    m_trigger_value(other.m_trigger_value),
    m_enabled(other.m_enabled),
    m_trigger_on_true_only(other.m_trigger_on_true_only),
    m_trigger_on_initialize(other.m_trigger_on_initialize),
    m_event_name(other.m_event_name),
    m_pending_trigger(other.m_pending_trigger),
    m_input_event_component(other.m_input_event_component)
{
}

c_trigger_event_component::t_controller_index_enum c_trigger_event_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_trigger_event_component::set_controller_index(t_controller_index_enum controller_index)
{
    m_controller_index = controller_index;
}

bool c_trigger_event_component::get_trigger_value(void) const
{
    return m_trigger_value;
}

void c_trigger_event_component::set_trigger_value(bool trigger_value)
{
    if (trigger_value != m_trigger_value)
    {
        m_pending_trigger = m_trigger_on_true_only ? trigger_value : true;
        m_trigger_value = trigger_value;
        generate_event(_event_status, "cui:trigger_event_component: trigger value changed; trigger is now %d", m_pending_trigger);
    }
}

bool c_trigger_event_component::is_enabled(void) const
{
    return m_enabled;
}

void c_trigger_event_component::set_enabled(bool enabled)
{
    m_enabled = enabled;
}

bool c_trigger_event_component::get_trigger_on_true_only(void) const
{
    return m_trigger_on_true_only;
}

void c_trigger_event_component::set_trigger_on_true_only(bool trigger_on_true_only)
{
    m_trigger_on_true_only = trigger_on_true_only;
}

bool c_trigger_event_component::get_trigger_on_initialize(void) const
{
    return m_trigger_on_initialize;
}

void c_trigger_event_component::set_trigger_on_initialize(bool trigger_on_initialize)
{
    m_trigger_on_initialize = trigger_on_initialize;
}

c_cui_string_id c_trigger_event_component::get_event_name(void) const
{
    return m_event_name;
}

void c_trigger_event_component::set_event_name(c_cui_string_id event_name)
{
    m_event_name = event_name;
}

c_input_event_component * c_trigger_event_component::get_input_event_component(void) const
{
    return (m_input_event_component.get_event_name() != k_string_id_invalid)
        ? const_cast<c_input_event_component *>(&m_input_event_component)
        : 0;
}

/* ---------- private code */

void c_trigger_event_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (is_initialized() && m_pending_trigger)
    {
        if (!m_enabled)
        {
            generate_event(_event_status, "cui:trigger_event_component: triggered, but disabled");
        }
        else if (m_controller_index < 0 || m_controller_index >= k_number_of_controllers)
        {
            generate_event(_event_warning, "cui:trigger_event_component: invalid controller index");
        }
        else
        {
            c_cui_input_event input_event;
            input_event.set_controller_index(m_controller_index);
            m_input_event_component.set_input_event(&input_event);
            m_input_event_component.set_event_name(m_event_name);
        }

        m_pending_trigger = false;
    }
    else
    {
        m_input_event_component.set_event_name(k_string_id_invalid);
    }
}

void c_trigger_event_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);

    if (m_trigger_on_initialize)
    {
        m_pending_trigger = m_trigger_on_true_only ? m_trigger_value : true;
        generate_event(_event_status, "cui:trigger_event_component: initialization; trigger is now %d", m_pending_trigger);
    }
}
