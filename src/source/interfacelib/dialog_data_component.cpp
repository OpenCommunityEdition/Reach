/* ---------- headers */

#include "interfacelib\dialog_data_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

enum
{
    k_dialog_data_component_type_name = 0x0010003A,
    k_dialog_data_component_category = 13,

    k_property_dialog_name = 0x000E01DF,
    k_property_title_text_id = 0x000E0643,
    k_property_message_text_id = 0x000E043C,
    k_property_option_count = 0x000E0470,
    k_property_option_name = 0x000E0475,
    k_property_help_text_id = 0x000E02C8,
    k_property_default_option_name = 0x000E01D5,
    k_property_default_option_index = 0x000E01D4,
    k_property_abort_input_event_id = 0x000E0001,
    k_property_abort_input_event_name = 0x000E0002,
    k_property_abort_option_name = 0x000E0003,
    k_property_user_long = 0x000E0670,
    k_property_selected_option_index = 0x000E0593,
    k_property_selected_option_name = 0x000E0594
};

/* ---------- definitions */

/* ---------- prototypes */

template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_dialog_name>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_title_text_id>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_message_text_id>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_help_text_id>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_default_option_name>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_abort_input_event_name>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_abort_option_name>(void const * object, long element_index, s_cui_property_value * out_value);
template<>
bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_selected_option_name>(void const * object, long element_index, s_cui_property_value * out_value);

/* ---------- globals */

static s_cui_object_property_table_entry g_dialog_data_component_properties[] =
{
    {
        { k_property_dialog_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_dialog_name>,
        NULL
    },
    {
        { k_property_title_text_id, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_title_text_id>,
        NULL
    },
    {
        { k_property_message_text_id, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_message_text_id>,
        NULL
    },
    {
        { k_property_option_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_option_count>,
        NULL
    },
    {
        { k_property_option_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_dialog_pipe_client_component, &c_dialog_pipe_client_component::get_option_count>,
        cui_try_get_array_property_element_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_option_count, &c_dialog_pipe_client_component::get_option_name>,
        NULL
    },
    {
        { k_property_help_text_id, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_help_text_id>,
        NULL
    },
    {
        { k_property_default_option_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_default_option_name>,
        NULL
    },
    {
        { k_property_default_option_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_default_option_index>,
        NULL
    },
    {
        { k_property_abort_input_event_id, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_abort_input_event_id>,
        NULL
    },
    {
        { k_property_abort_input_event_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_abort_input_event_name>,
        NULL
    },
    {
        { k_property_abort_option_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_abort_option_name>,
        NULL
    },
    {
        { k_property_user_long, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_user_long>,
        NULL
    },
    {
        { k_property_selected_option_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, long, &c_dialog_pipe_client_component::get_selected_option_index>,
        NULL
    },
    {
        { k_property_selected_option_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::get_selected_option_name>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_dialog_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_dialog_data_component_type_name,
    k_dialog_data_component_category,
    &cui_component_create<c_dialog_data_component>,
    &cui_component_clone<c_dialog_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_dialog_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_dialog_data_component_properties,
    sizeof(g_dialog_data_component_properties) / sizeof(g_dialog_data_component_properties[0]));

/* ---------- public code */

c_dialog_data_component::c_dialog_data_component(void) :
    c_dialog_pipe_client_component(
        c_cui_class_component_description<c_dialog_data_component>::get(),
        c_cui_class_property_table<c_dialog_data_component>::get_instance())
{
}

/* ---------- private code */

// Retail cui_object_component.h declares t_value typed_value before bool result = false;
// keeping live cui_object_component.h strictly additive (+N -0) by specializing here.
#define DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(getter_name) \
    template<> \
    bool cui_try_get_scalar_property_by_out_pointer<c_dialog_pipe_client_component, c_cui_string_id, &c_dialog_pipe_client_component::getter_name>( \
        void const * object, \
        long element_index, \
        s_cui_property_value * out_value) \
    { \
        c_dialog_pipe_client_component const * typed_object = static_cast<c_dialog_pipe_client_component const *>(object); \
        c_cui_string_id typed_value; \
        bool result = false; \
        if (typed_object->getter_name(&typed_value)) \
        { \
            cui_property_value_set(out_value, typed_value); \
            result = true; \
        } \
        return result; \
    }

DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_dialog_name)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_title_text_id)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_message_text_id)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_help_text_id)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_default_option_name)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_abort_input_event_name)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_abort_option_name)
DEFINE_CUI_TRY_GET_STRING_ID_SCALAR(get_selected_option_name)

#undef DEFINE_CUI_TRY_GET_STRING_ID_SCALAR
