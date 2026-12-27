/* ---------- headers */

#include "interfacelib\event_gate_component.h"
#include "interfacelib\cui_bool_property.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface.h"

/* ---------- constants */

enum
{
    k_event_gate_component_type_name = 0x0010004A,
    k_event_gate_component_category = 13,
    k_event_gate_property_component = 0x000E0111,
    k_event_gate_property_event = 0x000E0206,
    k_event_gate_property_open = 0x000E046F,
    k_event_gate_property_test_event_name = 0x000E062E,
};

enum e_event_gate_property_flags
{
    _event_gate_property_flag_input = 0,
    _event_gate_property_flag_output = 1,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_component * value);

/* ---------- globals */

static s_cui_object_property_table_entry g_event_gate_component_properties[] =
{
    {
        { k_event_gate_property_component, _cui_property_type_component_ptr, (1 << _event_gate_property_flag_input), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_gate_component, c_cui_component *, &c_gate_component::get_component>,
        cui_set_scalar_property_by_value<c_gate_component, c_cui_component *, &c_gate_component::set_component>
    },
    {
        { k_event_gate_property_event, _cui_property_type_component_ptr, (1 << _event_gate_property_flag_input) | (1 << _event_gate_property_flag_output), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_gate_component, c_event_component *, &c_event_gate_component::get_event>,
        cui_set_scalar_property_by_value<c_event_gate_component, c_event_component *, &c_event_gate_component::set_event>
    },
    {
        { k_event_gate_property_open, _cui_property_type_bool, (1 << _event_gate_property_flag_output), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_gate_component, bool, &c_gate_component::is_open>,
        cui_set_scalar_property_by_value<c_gate_component, bool, &c_gate_component::set_open>
    },
    {
        { k_event_gate_property_test_event_name, _cui_property_type_string_id, (1 << _event_gate_property_flag_input) | (1 << _event_gate_property_flag_output), NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_gate_component, c_cui_string_id, &c_event_gate_component::get_test_event_name>,
        cui_set_scalar_property_by_value<c_event_gate_component, c_cui_string_id, &c_event_gate_component::set_test_event_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_event_gate_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_gate_component>::get()),
    k_event_gate_component_type_name,
    k_event_gate_component_category,
    cui_component_create<c_event_gate_component>,
    cui_component_clone<c_event_gate_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_event_gate_component>::g_instance(
    g_event_gate_component_properties,
    sizeof(g_event_gate_component_properties) / sizeof(g_event_gate_component_properties[0]));

/* ---------- public code */

c_event_gate_component::c_event_gate_component(void) :
    c_gate_component(
        c_cui_class_component_description<c_event_gate_component>::get(),
        c_cui_class_property_table<c_event_gate_component>::get_instance()),
    m_event(NULL),
    m_test_event_name(k_string_id_invalid)
{
}

/* ---------- private code */

void c_event_gate_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    bool open = false;
    if (test_event())
    {
        open = true;
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(m_event);
        if (input_event != NULL && !input_event->is_consumed())
        {
            user_interface_play_input_event_sound(
                input_event->get_event_type(),
                input_event->get_controller_component(),
                NONE);
            input_event->set_consumed(true);
        }
    }
    set_open(open);
}

bool c_event_gate_component::test_event(void) const
{
    return m_event != NULL
        && (m_event->get_event_name() == m_test_event_name
            || m_test_event_name == k_string_id_invalid
            || m_test_event_name == _string_id_empty_string);
}
