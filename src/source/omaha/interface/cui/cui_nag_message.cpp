/* ---------- headers */

#include "omaha\interface\cui\cui_nag_message.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_update_context.h"

#include <string.h>

/* ---------- constants */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_nag_message.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_nag_message_parameters::c_cui_nag_message_parameters(void)
{
    cui_nag_message_parameters_set_defaults(this);
}

bool c_cui_nag_message_screen_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_nag_message_parameters const * nag_message_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(32, nag_message_parameters);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        tag_index,
        screen_parameters,
        k_cui_nag_message_pipe_type,
        k_cui_nag_message_pipe_type,
        nag_message_parameters);
}

bool c_cui_nag_message_screen_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long screen_name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_nag_message_parameters const * nag_message_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(44, nag_message_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        screen_name,
        screen_parameters,
        k_cui_nag_message_pipe_type,
        k_cui_nag_message_pipe_type,
        nag_message_parameters);
}

bool c_cui_nag_message_screen_reference::create(
    c_cui_screen_manager * screen_manager,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_nag_message_parameters const * nag_message_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(55, nag_message_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        k_cui_nag_message_screen_name,
        screen_parameters,
        k_cui_nag_message_pipe_type,
        k_cui_nag_message_pipe_type,
        nag_message_parameters);
}

c_cui_screen_pipe * c_cui_nag_message_screen_reference::do_create_pipe(void const * pipe_parameters)
{
    s_cui_nag_message_parameters const * nag_message_parameters =
        static_cast<s_cui_nag_message_parameters const *>(pipe_parameters);
    return new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 66, _ui_allocation_marker)
        c_cui_nag_message_pipe(*nag_message_parameters);
}

c_cui_nag_message_pipe::c_cui_nag_message_pipe(s_cui_nag_message_parameters const & parameters) :
    c_cui_screen_pipe(),
    m_parameters(parameters)
{
}

c_cui_nag_message_parameters::c_cui_nag_message_parameters(s_cui_nag_message_parameters const & parameters)
{
    *static_cast<s_cui_nag_message_parameters *>(this) = parameters;
}

void cui_nag_message_parameters_set_defaults(s_cui_nag_message_parameters * parameters)
{
    assert_tag_debug_untracked_jul_11_2011(74, parameters);
    memset(parameters->header, 0, sizeof(parameters->header));
    memset(parameters->subheader, 0, sizeof(parameters->subheader));
    memset(parameters->option_a, 0, sizeof(parameters->option_a));
    memset(parameters->option_b, 0, sizeof(parameters->option_b));
    memset(parameters->message, 0, sizeof(parameters->message));
    parameters->unknown_980 = NONE;
    parameters->unknown_984 = 0;
    parameters->unknown_988 = 0;
    parameters->unknown_990 = false;
}

bool cui_nag_message_reference_create(
    c_cui_nag_message_screen_reference * reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_cui_nag_message_parameters const * nag_message_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(94, reference);
    assert_tag_debug_untracked_jul_11_2011(95, update_context);
    assert_tag_debug_untracked_jul_11_2011(96, nag_message_parameters);
    c_cui_screen_parameters screen_parameters(update_context->get_window_index(), controller_index);
    return reference->create(update_context->get_screen_manager(), &screen_parameters, nag_message_parameters);
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
