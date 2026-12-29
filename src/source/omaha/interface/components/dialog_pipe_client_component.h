#ifndef __DIALOG_PIPE_CLIENT_COMPONENT_H__
#define __DIALOG_PIPE_CLIENT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\components\dialog_pipe_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_dialog_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_cui_dialog_pipe * get_pipe(void) const;

    bool get_dialog_name(c_cui_string_id * out_dialog_name) const;
    bool set_dialog_name(c_cui_string_id dialog_name);
    bool get_title_text_id(c_cui_string_id * out_title_text_id) const;
    bool set_title_text_id(c_cui_string_id title_text_id);
    bool get_message_text_id(c_cui_string_id * out_message_text_id) const;
    bool set_message_text_id(c_cui_string_id message_text_id);
    bool get_option_count(long * out_option_count) const;
    long get_option_count(void) const;
    bool set_option_count(long option_count);
    bool get_option_name(long index, c_cui_string_id * out_option_name) const;
    bool set_option_name(long index, c_cui_string_id option_name);
    bool get_help_text_id(c_cui_string_id * out_help_text_id) const;
    bool set_help_text_id(c_cui_string_id help_text_id);
    bool get_default_option_name(c_cui_string_id * out_default_option_name) const;
    bool set_default_option_name(c_cui_string_id default_option_name);
    bool get_default_option_index(long * out_default_option_index) const;
    bool get_abort_input_event_id(long * out_abort_input_event_id) const;
    bool get_abort_input_event_name(c_cui_string_id * out_abort_input_event_name) const;
    bool get_abort_option_name(c_cui_string_id * out_abort_option_name) const;
    bool set_abort_option_name(c_cui_string_id abort_option_name);
    bool get_user_long(long * out_user_long) const;
    bool get_selected_option_index(long * out_selected_option_index) const;
    bool set_selected_option_index(long selected_option_index);
    bool get_selected_option_name(c_cui_string_id * out_selected_option_name) const;
    bool set_selected_option_name(c_cui_string_id selected_option_name);

protected:
    c_dialog_pipe_client_component(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);
};

/* ---------- prototypes */

extern long cui_dialog_parameters_get_option_index(s_cui_dialog_parameters const * parameters, long option_name);

/* ---------- globals */

/* ---------- public code */

inline long cui_dialog_parameters_get_default_option_index(s_cui_dialog_parameters const * parameters)
{
    assert_decomp(parameters, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_dialog.h", 135);
    return cui_dialog_parameters_get_option_index(
        parameters,
        *reinterpret_cast<long const *>(parameters->m_data_00 + 0x24));
}

inline c_cui_dialog_pipe * c_dialog_pipe_client_component::get_pipe(void) const
{
    c_dialog_pipe_component const * pipe_component =
        cui_dynamic_cast<c_dialog_pipe_component const *>(get_pipe_component());
    return (pipe_component != NULL) ? pipe_component->get_pipe() : NULL;
}

inline bool c_dialog_pipe_client_component::get_dialog_name(c_cui_string_id * out_dialog_name) const
{
    assert_decomp(out_dialog_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 80);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_dialog_name = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x00), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_title_text_id(c_cui_string_id * out_title_text_id) const
{
    assert_decomp(out_title_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 95);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_title_text_id = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x04), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_message_text_id(c_cui_string_id * out_message_text_id) const
{
    assert_decomp(out_message_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 110);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_message_text_id = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x08), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_option_count(long * out_option_count) const
{
    assert_decomp(out_option_count, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 132);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_option_count = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x1C), 1) : 0;
}

inline long c_dialog_pipe_client_component::get_option_count(void) const
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x1C) : 0;
}

inline bool c_dialog_pipe_client_component::get_option_name(long index, c_cui_string_id * out_option_name) const
{
    assert_decomp(VALID_INDEX(index, s_cui_dialog_parameters::k_max_option_count), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 148);
    assert_decomp(out_option_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 149);
    c_cui_dialog_pipe * pipe = get_pipe();
    // Preserve retail XDK 9328 /Od two-step address calculation (&pipe->m_parameters, then +0x0C for option_names).
    return (pipe != NULL) ? (*out_option_name = reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&pipe->m_parameters) - (-0x0C))[index], 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_help_text_id(c_cui_string_id * out_help_text_id) const
{
    assert_decomp(out_help_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 166);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_help_text_id = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x20), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_default_option_name(c_cui_string_id * out_default_option_name) const
{
    assert_decomp(out_default_option_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 181);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_default_option_name = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x24), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_default_option_index(long * out_default_option_index) const
{
    assert_decomp(out_default_option_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 196);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_default_option_index = cui_dialog_parameters_get_default_option_index(&pipe->m_parameters), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_abort_input_event_id(long * out_abort_input_event_id) const
{
    assert_decomp(out_abort_input_event_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 205);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_abort_input_event_id = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x28), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_abort_input_event_name(c_cui_string_id * out_abort_input_event_name) const
{
    assert_decomp(out_abort_input_event_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 214);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_abort_input_event_name = cui_input_event_get_name(static_cast<e_cui_input_event_id>(*reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x28))), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_abort_option_name(c_cui_string_id * out_abort_option_name) const
{
    assert_decomp(out_abort_option_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 223);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_abort_option_name = *reinterpret_cast<long const *>(pipe->m_parameters.m_data_00 + 0x2C), 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_user_long(long * out_user_long) const
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_user_long = pipe->m_parameters.user_data, 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_selected_option_index(long * out_selected_option_index) const
{
    assert_decomp(out_selected_option_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 252);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_selected_option_index = pipe->m_result.selection_index, 1) : 0;
}

inline bool c_dialog_pipe_client_component::get_selected_option_name(c_cui_string_id * out_selected_option_name) const
{
    assert_decomp(out_selected_option_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 267);
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_selected_option_name = pipe->m_result.selection_value, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_dialog_name(c_cui_string_id dialog_name)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x00) = dialog_name, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_title_text_id(c_cui_string_id title_text_id)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x04) = title_text_id, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_message_text_id(c_cui_string_id message_text_id)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x08) = message_text_id, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_option_count(long option_count)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x1C) = option_count, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_option_name(long index, c_cui_string_id option_name)
{
    assert_decomp(VALID_INDEX(index, s_cui_dialog_parameters::k_max_option_count), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/dialog_pipe_client_component.h", 158);
    c_cui_dialog_pipe * pipe = get_pipe();
    // Preserve retail XDK 9328 /Od two-step address calculation (&pipe->m_parameters, then +0x0C for option_names).
    return (pipe != NULL) ? (reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&pipe->m_parameters) - (-0x0C))[index] = option_name, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_help_text_id(c_cui_string_id help_text_id)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x20) = help_text_id, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_default_option_name(c_cui_string_id default_option_name)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x24) = default_option_name, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_abort_option_name(c_cui_string_id abort_option_name)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*reinterpret_cast<long *>(pipe->m_parameters.m_data_00 + 0x2C) = abort_option_name, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_selected_option_index(long selected_option_index)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (pipe->m_result.selection_index = selected_option_index, 1) : 0;
}

inline bool c_dialog_pipe_client_component::set_selected_option_name(c_cui_string_id selected_option_name)
{
    c_cui_dialog_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (pipe->m_result.selection_value = selected_option_name, 1) : 0;
}

#endif // __DIALOG_PIPE_CLIENT_COMPONENT_H__

