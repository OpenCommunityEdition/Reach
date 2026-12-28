/* ---------- headers */

#include "interfacelib\start_menu_cancel_screenshot_upload_event_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_start_menu_cancel_screenshot_upload_dialog_name = 0x00060034,
    k_start_menu_cancel_screenshot_upload_event_component_type_name = 0x00100142,
    k_start_menu_cancel_screenshot_upload_event_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_start_menu_cancel_screenshot_upload_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_start_menu_cancel_screenshot_upload_event_component_type_name,
    k_start_menu_cancel_screenshot_upload_event_component_category,
    &cui_component_create<c_start_menu_cancel_screenshot_upload_event_component>,
    &cui_component_clone<c_start_menu_cancel_screenshot_upload_event_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_start_menu_cancel_screenshot_upload_event_component::c_start_menu_cancel_screenshot_upload_event_component(void) :
    c_dialog_event_handler_component(
        k_start_menu_cancel_screenshot_upload_dialog_name,
        c_cui_class_component_description<c_start_menu_cancel_screenshot_upload_event_component>::get(),
        c_cui_class_property_table<c_dialog_event_handler_component>::get_instance())
{
}

c_start_menu_cancel_screenshot_upload_event_component::c_start_menu_cancel_screenshot_upload_event_component(
    c_start_menu_cancel_screenshot_upload_event_component const & other) :
    c_dialog_event_handler_component(other)
{
}

/* ---------- private code */

void c_start_menu_cancel_screenshot_upload_event_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
}
