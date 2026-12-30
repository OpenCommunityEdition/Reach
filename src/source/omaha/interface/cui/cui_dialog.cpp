/* ---------- headers */

#include "omaha\interface\cui\cui_dialog.h"

#include <new>
#include <stddef.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_dialog.cpp"

/* ---------- constants */

static long const k_string_id_empty_string = 0;

/* ---------- definitions */

/* ---------- prototypes */

static void dialog_parameters_load(s_gui_dialog_description const * gui_dialog_description, s_cui_dialog_parameters * out_parameters);

/* ---------- globals */

/* ---------- public code */

c_cui_dialog_parameters::c_cui_dialog_parameters(void)
{
    cui_dialog_parameters_set_defaults(this);
}

c_cui_dialog_result::c_cui_dialog_result(void) :
    s_cui_dialog_result()
{
    cui_dialog_result_set_defaults(this);
}

s_cui_dialog_result::s_cui_dialog_result(void) :
    selection_event()
{
}

c_cui_input_event::c_cui_input_event(void) :
    m_flags()
{
    m_event_record.type = _event_type_none;
    m_event_record.controller = k_no_controller;
    m_event_record.component = static_cast<e_controller_component>(0);
    m_event_record.event_value = 0;
}

bool c_cui_dialog_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long screen_tag_index,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_dialog_parameters const * dialog_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(56, dialog_parameters);
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        screen_tag_index,
        screen_parameters,
        k_cui_dialog_pipe_type,
        k_cui_dialog_pipe_type,
        dialog_parameters);
}

bool c_cui_dialog_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long screen_name,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_dialog_parameters const * dialog_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(68, dialog_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        screen_name,
        screen_parameters,
        k_cui_dialog_pipe_type,
        k_cui_dialog_pipe_type,
        dialog_parameters);
}

bool c_cui_dialog_reference::create(
    c_cui_screen_manager * screen_manager,
    s_cui_screen_parameters const * screen_parameters,
    s_cui_dialog_parameters const * dialog_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(79, dialog_parameters);
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        k_cui_dialog_screen_name,
        screen_parameters,
        k_cui_dialog_pipe_type,
        k_cui_dialog_pipe_type,
        dialog_parameters);
}

bool c_cui_dialog_reference::get_result(s_cui_dialog_result * out_result)
{
    assert_tag_debug_untracked_jul_11_2011(88, out_result);
    c_cui_dialog_pipe * dialog_pipe = get_pipe();
    bool result = false;
    if (dialog_pipe != NULL)
    {
        c_cui_input_event const * input_event = reinterpret_cast<c_cui_input_event const *>(
            reinterpret_cast<unsigned char const *>(&dialog_pipe->m_result) - (-0x04));
        long option_string = dialog_pipe->m_result.selection_value;
        if (input_event->get_event_type() != _event_type_none &&
            option_string != k_string_id_invalid &&
            option_string != k_string_id_empty_string)
        {
            *out_result = dialog_pipe->m_result;
            out_result->dialog_name = reinterpret_cast<long const &>(dialog_pipe->m_parameters.m_data_00);
            destroy();
            result = true;
        }
    }
    return result;
}

c_cui_screen_pipe * c_cui_dialog_reference::do_create_pipe(void const * data)
{
    s_cui_dialog_parameters const * dialog_parameters = static_cast<s_cui_dialog_parameters const *>(data);
    return new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 116, _ui_allocation_marker) c_cui_dialog_pipe(*dialog_parameters);
}

c_cui_dialog_pipe::c_cui_dialog_pipe(s_cui_dialog_parameters const & parameters) :
    c_cui_screen_pipe(),
    m_parameters(parameters),
    m_result()
{
}

c_cui_dialog_parameters::c_cui_dialog_parameters(s_cui_dialog_parameters const & parameters)
{
    *static_cast<s_cui_dialog_parameters *>(this) = parameters;
}

void cui_dialog_parameters_set_defaults(s_cui_dialog_parameters * parameters)
{
    assert_tag_debug_untracked_jul_11_2011(124, parameters);
    reinterpret_cast<long *>(parameters->m_data_00)[0] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[1] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[2] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[3] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[4] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[5] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[6] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[7] = 0;
    reinterpret_cast<long *>(parameters->m_data_00)[8] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[9] = NONE;
    reinterpret_cast<long *>(parameters->m_data_00)[10] = _event_type_button_press;
    reinterpret_cast<long *>(parameters->m_data_00)[11] = NONE;
    parameters->user_data = 0;
    parameters->dialog_result_callback = NULL;
}

void cui_dialog_result_set_defaults(s_cui_dialog_result * result)
{
    assert_tag_debug_untracked_jul_11_2011(145, result);
    result->dialog_name = NONE;
    result->selection_index = NONE;
    result->selection_value = NONE;
}

long cui_dialog_parameters_get_option_index(s_cui_dialog_parameters const * parameters, long option_string)
{
    assert_tag_debug_untracked_jul_11_2011(156, parameters);
    long option_index = NONE;
    for (long index = 0; index < reinterpret_cast<long const *>(parameters->m_data_00)[7]; ++index)
    {
        if (reinterpret_cast<long const *>(parameters->m_data_00 + 0x0C)[index] == option_string)
        {
            option_index = index;
            break;
        }
    }
    return option_index;
}

bool cui_dialog_parameters_load(long dialog_id, s_cui_dialog_parameters * out_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(176, out_parameters);
    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
    bool result = false;
    if (ui_shared_globals != NULL)
    {
        for (long index = 0; index < ui_shared_globals->dialog_descriptions.count; index++)
        {
            s_gui_dialog_description const * dialog_description = static_cast<s_gui_dialog_description const *>(
                tag_block_get_element_with_size(&ui_shared_globals->dialog_descriptions, index, sizeof(s_gui_dialog_description)));
            if (dialog_description->dialog_name == dialog_id)
            {
                dialog_parameters_load(dialog_description, out_parameters);
                result = true;
            }
        }
    }
    return result;
}

bool cui_dialog_reference_create(
    c_cui_dialog_reference * dialog_reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    long dialog_id)
{
    assert_tag_debug_untracked_jul_11_2011(206, dialog_reference);
    assert_tag_debug_untracked_jul_11_2011(207, update_context);
    c_cui_screen_parameters screen_parameters(update_context->get_window_index(), controller_index);
    c_cui_dialog_parameters dialog_parameters;
    cui_dialog_parameters_load(dialog_id, &dialog_parameters);
    return dialog_reference->create(update_context->get_screen_manager(), &screen_parameters, &dialog_parameters);
}

c_dialog_result_message cui_dialog_result_make_message(s_cui_dialog_result const * result)
{
    assert_tag_debug_untracked_jul_11_2011(220, result);
    return c_dialog_result_message(
        k_string_id_invalid,
        result->selection_event.get_controller_index(),
        k_no_window,
        result->dialog_name,
        static_cast<e_gui_dialog_choice>(result->selection_index));
}

/* ---------- private code */

static void dialog_parameters_load(s_gui_dialog_description const * gui_dialog_description, s_cui_dialog_parameters * out_parameters)
{
    static unsigned long const k_option_offsets[k_cui_dialog_option_count_max] =
    {
        0x10,
        0x14,
        0x18,
        0x1C
    };

    reinterpret_cast<long *>(out_parameters->m_data_00)[0] = gui_dialog_description->dialog_name;
    reinterpret_cast<long *>(out_parameters->m_data_00)[1] = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(gui_dialog_description) + 0x08);
    reinterpret_cast<long *>(out_parameters->m_data_00)[2] = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(gui_dialog_description) + 0x0C);
    reinterpret_cast<long *>(out_parameters->m_data_00)[7] = 0;

    for (unsigned long option_index = 0; option_index < NUMBEROF(k_option_offsets); ++option_index)
    {
        long option_string = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(gui_dialog_description) + k_option_offsets[option_index]);
        if (option_string != k_string_id_empty_string)
        {
            reinterpret_cast<long *>(out_parameters->m_data_00 + 0x0C)[option_index] = option_string;
            ++reinterpret_cast<long *>(out_parameters->m_data_00)[7];
            if (static_cast<long>(option_index) == static_cast<e_gui_dialog_choice>(
                *reinterpret_cast<c_enum_no_init<e_gui_dialog_choice, short, 0, 4, s_default_enum_string_resolver> const *>(
                    reinterpret_cast<char const *>(gui_dialog_description) + 0x24)))
            {
                reinterpret_cast<long *>(out_parameters->m_data_00)[9] = option_string;
            }
        }
        else
        {
            break;
        }
    }

    reinterpret_cast<long *>(out_parameters->m_data_00)[8] =
        (*reinterpret_cast<long const *>(reinterpret_cast<char const *>(gui_dialog_description) + 0x20) == k_string_id_empty_string)
        ? k_cui_dialog_default_key_legend_string
        : *reinterpret_cast<long const *>(reinterpret_cast<char const *>(gui_dialog_description) + 0x20);

    switch (static_cast<e_gui_dialog_b_button_action>(
        *reinterpret_cast<c_enum_no_init<e_gui_dialog_b_button_action, short, 0, 6, s_default_enum_string_resolver> const *>(
            reinterpret_cast<char const *>(gui_dialog_description) + 0x26)))
    {
    case _gui_dialog_b_button_action_disabled:
        reinterpret_cast<long *>(out_parameters->m_data_00)[10] = NONE;
        reinterpret_cast<long *>(out_parameters->m_data_00)[11] = NONE;
        break;
    case _gui_dialog_b_button_action_dismisses:
        reinterpret_cast<long *>(out_parameters->m_data_00)[10] = _event_type_button_press;
        reinterpret_cast<long *>(out_parameters->m_data_00)[11] = NONE;
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(
            278,
            IN_RANGE_INCLUSIVE(
                static_cast<e_gui_dialog_b_button_action>(
                    *reinterpret_cast<c_enum_no_init<e_gui_dialog_b_button_action, short, 0, 6, s_default_enum_string_resolver> const *>(
                        reinterpret_cast<char const *>(gui_dialog_description) + 0x26)),
                _gui_dialog_b_button_action_first_activates,
                _gui_dialog_b_button_action_fourth_activates),
            "IN_RANGE_INCLUSIVE( gui_dialog_description->b_button_action, _gui_dialog_b_button_action_first_activates, _gui_dialog_b_button_action_fourth_activates)");
        reinterpret_cast<long *>(out_parameters->m_data_00)[10] = _event_type_button_press;
        reinterpret_cast<long *>(out_parameters->m_data_00)[11] = *reinterpret_cast<long const *>(
            reinterpret_cast<char const *>(gui_dialog_description) +
            k_option_offsets[static_cast<e_gui_dialog_b_button_action>(
                *reinterpret_cast<c_enum_no_init<e_gui_dialog_b_button_action, short, 0, 6, s_default_enum_string_resolver> const *>(
                    reinterpret_cast<char const *>(gui_dialog_description) + 0x26)) - _gui_dialog_b_button_action_first_activates]);
        break;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
