/* ---------- headers */

#include "interfacelib\close_dialog_component.h"

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\interface\components\dialog_pipe_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_close_dialog_component_type_name = 0x00100024,
    k_close_dialog_component_category = 13,
    k_close_dialog_property_screen_pipe_component = 0x000E01E0,
    k_close_dialog_property_result_option_name = 0x000E0544,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_close_dialog_component,
    c_screen_pipe_component *,
    &c_close_dialog_component::get_screen_pipe_component>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_close_dialog_component,
    c_screen_pipe_component *,
    &c_close_dialog_component::set_screen_pipe_component>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_close_dialog_component,
    c_cui_string_id,
    &c_close_dialog_component::get_result_option_name>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_close_dialog_component,
    c_cui_string_id,
    &c_close_dialog_component::set_result_option_name>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_close_dialog_component_properties[] =
{
    {
        {
            k_close_dialog_property_screen_pipe_component,
            _cui_property_type_component_ptr,
            3,
            0
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_close_dialog_component,
            c_screen_pipe_component *,
            &c_close_dialog_component::get_screen_pipe_component>,
        cui_set_scalar_property_by_value<
            c_close_dialog_component,
            c_screen_pipe_component *,
            &c_close_dialog_component::set_screen_pipe_component>
    },
    {
        {
            k_close_dialog_property_result_option_name,
            _cui_property_type_string_id,
            3,
            0
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_close_dialog_component,
            c_cui_string_id,
            &c_close_dialog_component::get_result_option_name>,
        cui_set_scalar_property_by_value<
            c_close_dialog_component,
            c_cui_string_id,
            &c_close_dialog_component::set_result_option_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_close_dialog_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_close_dialog_component_type_name,
    k_close_dialog_component_category,
    &cui_component_create<c_close_dialog_component>,
    &cui_component_clone<c_close_dialog_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_close_dialog_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_close_dialog_component_properties,
    sizeof(g_close_dialog_component_properties) / sizeof(g_close_dialog_component_properties[0]));

/* ---------- public code */

c_close_dialog_component::c_close_dialog_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_close_dialog_component>::get(),
        c_cui_class_property_table<c_close_dialog_component>::get_instance()),
    m_screen_pipe_component(0),
    m_result_option_name(k_string_id_invalid)
{
}

c_close_dialog_component::c_close_dialog_component(c_close_dialog_component const & other) :
    c_event_handler_component(other),
    m_screen_pipe_component(other.m_screen_pipe_component),
    m_result_option_name(other.m_result_option_name)
{
}

/* ---------- private code */

void c_close_dialog_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_cui_dialog_pipe * dialog_pipe = get_dialog_pipe();
        c_input_event_component * input_event_component = cui_dynamic_cast<c_input_event_component *>(event);
        if (dialog_pipe != 0 && input_event_component != 0)
        {
            s_cui_dialog_parameters * parameters = &dialog_pipe->m_parameters;
            s_cui_dialog_result * result = &dialog_pipe->m_result;
            result->dialog_name = *reinterpret_cast<long const *>(parameters->m_data_00);
            result->selection_event = *input_event_component->get_input_event();
            result->selection_index = cui_dialog_parameters_get_option_index(parameters, m_result_option_name);
            result->selection_value = m_result_option_name;
            if (parameters->dialog_result_callback != 0)
            {
                c_dialog_result_message message = cui_dialog_result_make_message(result);
                parameters->dialog_result_callback(&message);
            }
        }
        update_context->close_screen();
    }
}

c_cui_dialog_pipe * c_close_dialog_component::get_dialog_pipe(void) const
{
    c_dialog_pipe_component const * dialog_pipe_component = cui_dynamic_cast<c_dialog_pipe_component const *>(m_screen_pipe_component);
    return (dialog_pipe_component != 0) ? dialog_pipe_component->get_pipe() : 0;
}
