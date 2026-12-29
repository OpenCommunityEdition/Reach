/* ---------- headers */

#include "interfacelib\input_event_container_widget.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_cui_input_event_container_widget_type_name = 0x0010009B,
    k_cui_input_event_container_widget_category = 30,

    k_property_test_event_name = 0x000E062E,
    k_property_input_event = 0x000E02FA,
    k_property_component = 0x000E0253,

    k_input_event_container_widget_flag_input_event_valid = 8,
};

#define INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(property_name, event_id) \
    { \
        { property_name, _cui_property_type_bool, 3, NULL }, \
        NULL, \
        cui_get_scalar_property_by_return_value< \
            c_input_event_container_widget, \
            bool, \
            &c_input_event_container_widget::get_input_event_id_flag<event_id> >, \
        cui_set_scalar_property_by_value< \
            c_input_event_container_widget, \
            bool, \
            &c_input_event_container_widget::set_input_event_id_flag<event_id> >, \
    }

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_input_event_container_widget_properties[] =
{
    {
        { k_property_test_event_name, _cui_property_type_string_id, 3, &g_input_event_name_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_input_event_container_widget,
            c_cui_string_id,
            &c_input_event_container_widget::get_test_event_name>,
        cui_set_scalar_property_by_value<
            c_input_event_container_widget,
            c_cui_string_id,
            &c_input_event_container_widget::set_test_event_name>,
    },
    {
        { k_property_input_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_input_event_container_widget,
            c_input_event_component *,
            &c_input_event_container_widget::get_input_event>,
        NULL,
    },
    {
        { k_property_component, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_input_event_container_widget,
            c_cui_component *,
            &c_input_event_container_widget::get_component>,
        cui_set_scalar_property_by_value<
            c_input_event_container_widget,
            c_cui_component *,
            &c_input_event_container_widget::set_component>,
    },
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080000, _cui_input_event_id_tab_up),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080001, _cui_input_event_id_tab_left),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080002, _cui_input_event_id_tab_right),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080003, _cui_input_event_id_tab_down),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080004, _cui_input_event_id_alt_stick_up),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080005, _cui_input_event_id_alt_stick_left),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080006, _cui_input_event_id_alt_stick_right),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080007, _cui_input_event_id_alt_stick_down),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080008, _cui_input_event_id_alt_tab_up),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080009, _cui_input_event_id_alt_tab_left),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008000A, _cui_input_event_id_alt_tab_right),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008000B, _cui_input_event_id_alt_tab_down),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008000C, _cui_input_event_id_button_a_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008000D, _cui_input_event_id_button_b_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008000E, _cui_input_event_id_button_x_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008000F, _cui_input_event_id_button_y_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080010, _cui_input_event_id_button_left_trigger_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080011, _cui_input_event_id_button_right_trigger_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080012, _cui_input_event_id_button_dpad_up_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080014, _cui_input_event_id_button_dpad_left_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080015, _cui_input_event_id_button_dpad_right_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080013, _cui_input_event_id_button_dpad_down_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080016, _cui_input_event_id_button_start_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080017, _cui_input_event_id_button_back_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080018, _cui_input_event_id_button_left_stick_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080019, _cui_input_event_id_button_right_stick_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008001A, _cui_input_event_id_button_left_shoulder_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008001B, _cui_input_event_id_button_right_shoulder_pressed),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008002A, _cui_input_event_id_button_a_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008002B, _cui_input_event_id_button_b_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008002C, _cui_input_event_id_button_x_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008002D, _cui_input_event_id_button_y_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008002E, _cui_input_event_id_button_left_trigger_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x0008002F, _cui_input_event_id_button_right_trigger_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080030, _cui_input_event_id_button_dpad_up_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080032, _cui_input_event_id_button_dpad_left_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080033, _cui_input_event_id_button_dpad_right_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080031, _cui_input_event_id_button_dpad_down_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080034, _cui_input_event_id_button_start_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080035, _cui_input_event_id_button_back_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080036, _cui_input_event_id_button_left_stick_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080037, _cui_input_event_id_button_right_stick_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080038, _cui_input_event_id_button_left_shoulder_released),
    INPUT_EVENT_ID_FLAG_PROPERTY_ENTRY(0x00080039, _cui_input_event_id_button_right_shoulder_released),
};

s_cui_component_description const c_cui_class_component_description<c_input_event_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_cui_input_event_container_widget_type_name,
    k_cui_input_event_container_widget_category,
    &cui_component_create<c_input_event_container_widget>,
    &cui_component_clone<c_input_event_container_widget>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_input_event_container_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_input_event_container_widget_properties,
    NUMBEROF(g_input_event_container_widget_properties));

/* ---------- public code */

c_input_event_container_widget::c_input_event_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_input_event_container_widget>::get(),
        c_cui_class_property_table<c_input_event_container_widget>::get_instance()),
    m_test_event_name(k_string_id_invalid),
    m_input_event_id_flags(),
    m_input_event(NULL),
    m_component(NULL)
{
}

c_input_event_container_widget::c_input_event_container_widget(c_input_event_container_widget const & other) :
    c_cui_container_widget(other),
    m_test_event_name(other.m_test_event_name),
    m_input_event_id_flags(),
    m_input_event(NULL),
    m_component(NULL)
{
}

c_input_event_container_widget::~c_input_event_container_widget(void)
{
    if (m_input_event != NULL)
    {
        ui_track_delete(m_input_event);
    }
}

bool c_input_event_container_widget::is_input_event_valid(void) const
{
    return test_flag(k_input_event_container_widget_flag_input_event_valid);
}

/* ---------- private code */

bool c_input_event_container_widget::do_handle_input_event(
    c_cui_update_context * update_context,
    c_cui_input_event * input_event)
{
    long event_name = cui_input_event_get_name(input_event);
    e_cui_input_event_id event_id = cui_input_event_get_id(input_event);
    bool handled = false;
    if (is_enabled())
    {
        if (m_component != NULL)
        {
            handled = static_cast<c_cui_widget *>(m_component)->handle_local_input_event(update_context, input_event);
        }
        if (!handled)
        {
            if (event_name == m_test_event_name
                || (event_id != _cui_input_event_id_none && m_input_event_id_flags.test(event_id))
                || (m_input_event_id_flags.is_clear() && (m_test_event_name == k_string_id_invalid || m_test_event_name == 0)))
            {
                if (c_input_event_component::create_or_update(&m_input_event, input_event))
                {
                    input_event->set_consumed(true);
                    set_input_event_valid(true);
                    handled = true;
                }
            }
        }
    }
    if (!handled)
    {
        handled = c_cui_widget::do_handle_input_event(update_context, input_event);
    }
    return handled;
}

void c_input_event_container_widget::set_input_event_valid(bool valid)
{
    set_flag(k_input_event_container_widget_flag_input_event_valid, valid);
}

void c_input_event_container_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    if (!is_input_event_valid() && m_input_event != NULL)
    {
        ui_track_delete(m_input_event);
        m_input_event = NULL;
    }
    set_input_event_valid(false);
}
