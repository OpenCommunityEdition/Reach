/* ---------- headers */

#include "omaha\interface\cui\cui_alert.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_alert.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void load_alert_parameters(s_gui_alert_description const * alert_description, s_cui_alert_parameters * out_parameters);

/* ---------- globals */

/* ---------- public code */

c_cui_alert_parameters::c_cui_alert_parameters(void) :
    s_cui_alert_parameters()
{
    cui_alert_parameters_set_defaults(this);
}

s_cui_alert_parameters::s_cui_alert_parameters(void)
{
}

bool c_cui_alert_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long screen_tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_alert_parameters const * alert_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(34, alert_parameters);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        screen_tag_index,
        screen_parameters,
        k_cui_alert_pipe_id,
        k_cui_alert_pipe_version,
        alert_parameters);
}

bool c_cui_alert_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long screen_name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_alert_parameters const * alert_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(46, alert_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        screen_name,
        screen_parameters,
        k_cui_alert_pipe_id,
        k_cui_alert_pipe_version,
        alert_parameters);
}

bool c_cui_alert_reference::create(
    c_cui_screen_manager * screen_manager,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_alert_parameters const * alert_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(57, alert_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        k_cui_alert_screen_name,
        screen_parameters,
        k_cui_alert_pipe_id,
        k_cui_alert_pipe_version,
        alert_parameters);
}

c_cui_screen_pipe * c_cui_alert_reference::do_create_pipe(void const * data)
{
    s_cui_alert_parameters const * parameters = static_cast<s_cui_alert_parameters const *>(data);
    return new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 67, _ui_allocation_marker) c_cui_alert_pipe(*parameters);
}

void cui_alert_parameters_set_defaults(s_cui_alert_parameters * parameters)
{
    assert_tag_debug_untracked_jul_11_2011(75, parameters);
    parameters->error_name = NONE;
    parameters->title_string = NONE;
    parameters->message_string = NONE;
    parameters->error_category = _gui_error_category_default;
    parameters->error_icon = _gui_error_icon_default;
    parameters->allow_auto_dismissal = false;
    parameters->uses_spinner = false;
    memset(parameters->custom_title, 0, sizeof(parameters->custom_title));
    memset(parameters->custom_message, 0, sizeof(parameters->custom_message));
}

bool cui_alert_parameters_load(long alert_name, s_cui_alert_parameters * out_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(92, out_parameters);
    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
    bool result = false;
    if (ui_shared_globals != NULL)
    {
        for (long index = 0; index < ui_shared_globals->alert_descriptions.count; index++)
        {
            s_gui_alert_description const * alert_description = static_cast<s_gui_alert_description const *>(
                tag_block_get_element_with_size(&ui_shared_globals->alert_descriptions, index, sizeof(s_gui_alert_description)));
            if (alert_description->error_name == alert_name)
            {
                load_alert_parameters(alert_description, out_parameters);
                result = true;
            }
        }
    }
    return result;
}

bool cui_alert_reference_create(
    c_cui_alert_reference * alert_reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    long alert_name)
{
    assert_tag_debug_untracked_jul_11_2011(122, alert_reference);
    assert_tag_debug_untracked_jul_11_2011(123, update_context);
    c_cui_screen_parameters screen_parameters(update_context->get_window_index(), controller_index);
    c_cui_alert_parameters alert_parameters;
    cui_alert_parameters_load(alert_name, &alert_parameters);
    return alert_reference->create(update_context->get_screen_manager(), &screen_parameters, &alert_parameters);
}

bool cui_alert_reference_create(
    c_cui_alert_reference * alert_reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_cui_alert_parameters const * alert_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(139, alert_reference);
    assert_tag_debug_untracked_jul_11_2011(140, update_context);
    assert_tag_debug_untracked_jul_11_2011(141, alert_parameters);
    c_cui_screen_parameters screen_parameters(update_context->get_window_index(), controller_index);
    return alert_reference->create(update_context->get_screen_manager(), &screen_parameters, alert_parameters);
}

/* ---------- private code */

static void load_alert_parameters(s_gui_alert_description const * alert_description, s_cui_alert_parameters * out_parameters)
{
    out_parameters->error_name = alert_description->error_name;
    out_parameters->title_string = alert_description->title_string;
    out_parameters->message_string = alert_description->message_string;
    out_parameters->error_category = *reinterpret_cast<c_enum<e_gui_error_category, unsigned char, _gui_error_category_default, k_gui_error_category_count> const *>(&alert_description->error_category);
    out_parameters->error_icon = *reinterpret_cast<c_enum<e_gui_error_icon, unsigned char, _gui_error_icon_default, k_gui_error_icon_count> const *>(&alert_description->error_icon);
    out_parameters->allow_auto_dismissal = TEST_BIT(alert_description->flags, _gui_alert_description_flag_allow_auto_dismissal) != 0;
    out_parameters->uses_spinner = TEST_BIT(alert_description->flags, _gui_alert_description_flag_show_spinner) != 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
