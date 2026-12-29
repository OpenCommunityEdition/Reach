/* ---------- headers */

#include "interfacelib\dialog_pipe_writer_component.h"

#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

enum
{
    k_dialog_pipe_writer_component_type_name = 0x0010003D,
    k_dialog_pipe_writer_component_category = 13,

    k_property_dialog_name = 0x000E01DF,
    k_property_title_text_id = 0x000E0643,
    k_property_message_text_id = 0x000E043C,
    k_property_option_count = 0x000E0470,
    k_property_option_name = 0x000E0475,
    k_property_help_text_id = 0x000E02C8,
    k_property_default_option_name = 0x000E01D5,
    k_property_abort_option_name = 0x000E0003,
    k_property_input_event_component = 0x000E02FA,
    k_property_selected_option_index = 0x000E0593,
    k_property_selected_option_name = 0x000E0594,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_dialog_pipe_writer_component_properties[] =
{
    {
        { k_property_dialog_name, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_dialog_name>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_dialog_name>
    },
    {
        { k_property_title_text_id, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_title_text_id>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_title_text_id>
    },
    {
        { k_property_message_text_id, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_message_text_id>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_message_text_id>
    },
    {
        { k_property_option_count, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_option_count>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::set_option_count>
    },
    {
        { k_property_option_name, _cui_property_type_string_id, 1, NULL },
        cui_object_component_get_property_element_count<c_dialog_pipe_client_component, &c_dialog_pipe_client_component::get_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_option_count, &c_dialog_pipe_client_component::get_option_name>,
        cui_try_set_array_property_element_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_option_count, &c_dialog_pipe_client_component::set_option_name>
    },
    {
        { k_property_help_text_id, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_help_text_id>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_help_text_id>
    },
    {
        { k_property_default_option_name, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_default_option_name>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_default_option_name>
    },
    {
        { k_property_abort_option_name, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_abort_option_name>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_abort_option_name>
    },
    {
        { k_property_input_event_component, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dialog_pipe_writer_component, c_input_event_component *, &c_dialog_pipe_writer_component::get_input_event_component>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_writer_component, c_input_event_component *, &c_dialog_pipe_writer_component::set_input_event_component>
    },
    {
        { k_property_selected_option_index, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_selected_option_index>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::set_selected_option_index>
    },
    {
        { k_property_selected_option_name, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_selected_option_name>,
        cui_try_set_scalar_property_by_value<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::set_selected_option_name>
    },
};

s_cui_component_description const c_cui_class_component_description<c_dialog_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_dialog_pipe_writer_component_type_name,
    k_dialog_pipe_writer_component_category,
    cui_component_create<c_dialog_pipe_writer_component>,
    cui_component_clone<c_dialog_pipe_writer_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_dialog_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_dialog_pipe_writer_component_properties,
    sizeof(g_dialog_pipe_writer_component_properties) / sizeof(g_dialog_pipe_writer_component_properties[0]));

/* ---------- public code */

c_dialog_pipe_writer_component::c_dialog_pipe_writer_component(void) :
    c_dialog_pipe_client_component(
        c_cui_class_component_description<c_dialog_pipe_writer_component>::get(),
        c_cui_class_property_table<c_dialog_pipe_writer_component>::get_instance())
{
}

c_dialog_pipe_writer_component::c_dialog_pipe_writer_component(c_dialog_pipe_writer_component const & other) :
    c_dialog_pipe_client_component(other)
{
}

c_input_event_component * c_dialog_pipe_writer_component::get_input_event_component(void) const
{
    return NULL;
}

bool c_dialog_pipe_writer_component::set_input_event_component(c_input_event_component * input_event_component)
{
    c_cui_dialog_pipe * dialog_pipe = get_pipe();
    bool result = false;
    if (dialog_pipe != NULL)
    {
        // Preserve retail XDK 9328 /Od two-step address calculation (&dialog_pipe->m_result, then +0x04 for selection_event).
        c_cui_input_event * selection_event = reinterpret_cast<c_cui_input_event *>(reinterpret_cast<unsigned char *>(&dialog_pipe->m_result) - (-0x04));
        if (input_event_component != NULL)
        {
            selection_event->set_event_type(input_event_component->get_event_type());
            selection_event->set_controller_index(input_event_component->get_controller_index());
            selection_event->set_controller_component(input_event_component->get_controller_component());
            selection_event->set_input_value(input_event_component->get_input_value());
        }
        else
        {
            selection_event->set_event_type(_event_type_none);
        }
        result = true;
    }
    return result;
}

/* ---------- private code */
