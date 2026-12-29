/* ---------- headers */

#include "omaha\interface\components\alert_data_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_alert.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_error_manager.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_gui_error_category, unsigned char, _gui_error_category_default, k_gui_error_category_count> t_gui_error_category_enum;
typedef c_enum<e_gui_error_icon, unsigned char, _gui_error_icon_default, k_gui_error_icon_count> t_gui_error_icon_enum;

/* ---------- prototypes */

/* ---------- globals */

template bool cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, c_cui_string_id, &c_alert_pipe_client_component::get_name>(void const *, long, s_cui_property_value *);
template bool cui_try_get_scalar_property_by_out_pointer<c_alert_data_component, c_cui_string_id, &c_alert_data_component::get_title_text_id>(void const *, long, s_cui_property_value *);
template bool cui_try_get_scalar_property_by_out_pointer<c_alert_data_component, c_cui_string_id, &c_alert_data_component::get_message_text_id>(void const *, long, s_cui_property_value *);
template bool cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, t_gui_error_category_enum, &c_alert_pipe_client_component::get_category>(void const *, long, s_cui_property_value *);
template bool cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, t_gui_error_icon_enum, &c_alert_pipe_client_component::get_icon>(void const *, long, s_cui_property_value *);
template bool cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, bool, &c_alert_pipe_client_component::get_auto_dismiss_enabled>(void const *, long, s_cui_property_value *);
template bool cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, bool, &c_alert_pipe_client_component::get_show_spinner>(void const *, long, s_cui_property_value *);
template bool cui_get_scalar_property_by_return_value<c_alert_pipe_client_component, wchar_t const *, &c_alert_pipe_client_component::get_title_text>(void const *, long, s_cui_property_value *);
template bool cui_get_scalar_property_by_return_value<c_alert_pipe_client_component, wchar_t const *, &c_alert_pipe_client_component::get_message_text>(void const *, long, s_cui_property_value *);

static s_cui_object_property_table_entry g_alert_data_component_properties[] =
{
    {
        { 0x000E0013, _cui_property_type_string_id, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, c_cui_string_id, &c_alert_pipe_client_component::get_name>,
        0
    },
    {
        { 0x000E0643, _cui_property_type_string_id, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_data_component, c_cui_string_id, &c_alert_data_component::get_title_text_id>,
        0
    },
    {
        { 0x000E043C, _cui_property_type_string_id, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_data_component, c_cui_string_id, &c_alert_data_component::get_message_text_id>,
        0
    },
    {
        { 0x000E00A6, _cui_property_type_long, 2, &g_gui_error_category_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, t_gui_error_category_enum, &c_alert_pipe_client_component::get_category>,
        0
    },
    {
        { 0x000E02D8, _cui_property_type_long, 2, &g_gui_error_icon_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, t_gui_error_icon_enum, &c_alert_pipe_client_component::get_icon>,
        0
    },
    {
        { 0x000E0031, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, bool, &c_alert_pipe_client_component::get_auto_dismiss_enabled>,
        0
    },
    {
        { 0x000E05B5, _cui_property_type_bool, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_alert_pipe_client_component, bool, &c_alert_pipe_client_component::get_show_spinner>,
        0
    },
    {
        { 0x000E0642, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_alert_pipe_client_component, wchar_t const *, &c_alert_pipe_client_component::get_title_text>,
        0
    },
    {
        { 0x000E043B, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_alert_pipe_client_component, wchar_t const *, &c_alert_pipe_client_component::get_message_text>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_alert_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    0x00100008,
    13,
    &cui_component_create<c_alert_data_component>,
    &cui_component_clone<c_alert_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_alert_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_alert_data_component_properties,
    sizeof(g_alert_data_component_properties) / sizeof(g_alert_data_component_properties[0]));

/* ---------- public code */

c_alert_data_component::c_alert_data_component(void) :
    c_alert_pipe_client_component(
        c_cui_class_component_description<c_alert_data_component>::get(),
        c_cui_class_property_table<c_alert_data_component>::get_instance())
{
}

/* ---------- private code */

void c_alert_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        c_cui_alert_pipe * alert_pipe = get_pipe();
        if (alert_pipe != 0)
        {
            c_cui_screen_widget * screen = update_context->get_screen();
            e_controller_index controller_index = (screen != 0) ? screen->get_controller_index() : k_no_controller;
            s_cui_alert_parameters const * alert_parameters = &alert_pipe->m_parameters;
            c_gui_error_manager * error_manager = user_interface_error_manager_get();
            c_gui_queued_error const * queued_error = error_manager->get_error(controller_index, alert_parameters);
            if (queued_error == 0)
            {
                update_context->close_screen();
            }
        }
    }
}
