/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_in_progress.cpp"

#include "omaha\interface\cui\cui_in_progress.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_memory.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_in_progress_parameters::c_cui_in_progress_parameters(void)
{
    cui_in_progress_parameters_set_defaults(this);
}

c_cui_in_progress_parameters::c_cui_in_progress_parameters(long title_string_id, long message_string_id)
{
    cui_in_progress_parameters_set_defaults(this);
    title = title_string_id;
    message = message_string_id;
}

bool c_cui_in_progress_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_in_progress_parameters const * in_progress_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(37, in_progress_parameters);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        tag_index,
        screen_parameters,
        k_cui_in_progress_pipe_name,
        k_cui_in_progress_pipe_name,
        in_progress_parameters);
}

bool c_cui_in_progress_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long screen_name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_in_progress_parameters const * in_progress_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(49, in_progress_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        screen_name,
        screen_parameters,
        k_cui_in_progress_pipe_name,
        k_cui_in_progress_pipe_name,
        in_progress_parameters);
}

bool c_cui_in_progress_reference::create(
    c_cui_screen_manager * screen_manager,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_in_progress_parameters const * in_progress_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(60, in_progress_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        k_cui_in_progress_screen_name,
        screen_parameters,
        k_cui_in_progress_pipe_name,
        k_cui_in_progress_pipe_name,
        in_progress_parameters);
}

c_cui_screen_pipe * c_cui_in_progress_reference::do_create_pipe(void const * data)
{
    s_cui_in_progress_parameters const * parameters = static_cast<s_cui_in_progress_parameters const *>(data);
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 70, _ui_allocation_marker) c_cui_in_progress_pipe(*parameters);
}

void cui_in_progress_parameters_set_defaults(s_cui_in_progress_parameters * parameters)
{
    assert_tag_debug_untracked_jul_11_2011(78, parameters);
    parameters->title = -1;
    parameters->message = -1;
    memset(parameters->title_text, 0, sizeof(parameters->title_text));
    memset(parameters->message_text, 0, sizeof(parameters->message_text));
}

bool cui_in_progress_reference_create(
    c_cui_in_progress_reference * reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    long title_string_id,
    long message_string_id)
{
    assert_tag_debug_untracked_jul_11_2011(93, reference);
    assert_tag_debug_untracked_jul_11_2011(94, update_context);
    c_cui_screen_parameters screen_parameters(update_context->get_window_index(), controller_index);
    c_cui_in_progress_parameters in_progress_parameters;
    in_progress_parameters.title = title_string_id;
    in_progress_parameters.message = message_string_id;
    return reference->create(update_context->get_screen_manager(), &screen_parameters, &in_progress_parameters);
}

bool cui_in_progress_reference_create(
    c_cui_in_progress_reference * reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_cui_in_progress_parameters const * in_progress_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(111, reference);
    assert_tag_debug_untracked_jul_11_2011(112, update_context);
    assert_tag_debug_untracked_jul_11_2011(113, in_progress_parameters);
    c_cui_screen_parameters screen_parameters(update_context->get_window_index(), controller_index);
    return reference->create(update_context->get_screen_manager(), &screen_parameters, in_progress_parameters);
}

bool cui_in_progress_reference_create(
    c_cui_in_progress_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    long screen_name,
    s_cui_in_progress_parameters const * in_progress_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(128, reference);
    c_cui_screen_parameters screen_parameters(window_index, controller_index);
    return reference->create_by_name(screen_manager, screen_name, &screen_parameters, in_progress_parameters);
}

bool cui_in_progress_reference_create(
    c_cui_in_progress_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    s_cui_in_progress_parameters const * in_progress_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(142, reference);
    c_cui_screen_parameters screen_parameters(window_index, controller_index);
    return reference->create(screen_manager, &screen_parameters, in_progress_parameters);
}

/* ---------- private code */
