/* ---------- headers */

#include "interfacelib\forge_pipe_reader_component.h"

#include "omaha\interface\components\forge_menus.h"
#include "omaha\interface\components\forge_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_forge_pipe_reader_component_type_name = 0x0010007E,
    k_forge_pipe_reader_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_forge_pipe_reader_component_properties[] =
{
    {
        { 0x000E01AB, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_option_index>,
        cui_set_scalar_property_by_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::set_option_index>,
    },
    {
        { 0x000E0252, _cui_property_type_long, 2, &g_forge_menu_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_enum<c_forge_pipe::e_forge_menu_type, unsigned char, 0, c_forge_pipe::k_forge_menu_type_count>,
            &c_forge_pipe_reader_writer_component::get_menu_type>,
        NULL,
    },
    {
        { 0x000E01A9, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_cui_string_id,
            &c_forge_pipe_reader_writer_component::get_current_menu_name>,
        NULL,
    },
    {
        { 0x000E0251, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::get_menu_has_stats>,
        NULL,
    },
    {
        { 0x000E0309, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::is_holding_item>,
        NULL,
    },
    {
        { 0x000E0308, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::is_highlighting_item>,
        NULL,
    },
    {
        { 0x000E02CA, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_cui_string_id,
            &c_forge_pipe_reader_writer_component::get_highlighted_item_name>,
        NULL,
    },
    {
        { 0x000E02E7, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_initial_item_index>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_cui_string_id,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_name>,
        NULL,
    },
    {
        { 0x000E0336, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_cui_string_id,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_description>,
        NULL,
    },
    {
        { 0x000E033E, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_enabled>,
        NULL,
    },
    {
        { 0x000E03A1, _cui_property_type_long, 2, &g_forge_menu_item_type_enum_table },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_enum<c_forge_menu_item_base::e_forge_menu_item_type, unsigned char, 0, c_forge_menu_item_base::k_forge_menu_item_type_count>,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_type>,
        NULL,
    },
    {
        { 0x000E031E, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_action_requires_confirmation>,
        NULL,
    },
    {
        { 0x000E0346, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_has_stats>,
        NULL,
    },
    {
        { 0x000E0394, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_stat_cost>,
        NULL,
    },
    {
        { 0x000E0395, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_stat_count_current>,
        NULL,
    },
    {
        { 0x000E0396, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_stat_count_min>,
        NULL,
    },
    {
        { 0x000E0397, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_stat_count_max>,
        NULL,
    },
    {
        { 0x000E0398, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_item_stat_count_remaining>,
        NULL,
    },
    {
        { 0x000E0388, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_current_item_spinner_count>,
        NULL,
    },
    {
        { 0x000E038C, _cui_property_type_long, 2, &g_forge_menu_value_type_enum_table },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count>,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_current_item_spinner_type>,
        NULL,
    },
    {
        { 0x000E0389, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            char const *,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_current_item_spinner_name_string>,
        NULL,
    },
    {
        { 0x000E038A, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_cui_string_id,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_current_item_spinner_name_string_id>,
        NULL,
    },
    {
        { 0x000E038D, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_current_item_spinner_value>,
        NULL,
    },
    {
        { 0x000E038B, _cui_property_type_real, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            float,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_current_item_spinner_real>,
        NULL,
    },
    {
        { 0x000E02E8, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_initial_item_spinner_index>,
        NULL,
    },
    {
        { 0x000E053D, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_count>,
        cui_try_get_array_property_element_by_out_reference<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_count,
            &c_forge_pipe_reader_writer_component::get_reset_item_spinner_index>,
        NULL,
    },
    {
        { 0x000E038E, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_spinner_index>,
        NULL,
    },
    {
        { 0x000E0392, _cui_property_type_long, 2, &g_forge_menu_value_type_enum_table },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count>,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count,
            &c_forge_pipe_reader_writer_component::get_item_spinner_type>,
        NULL,
    },
    {
        { 0x000E038F, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            char const *,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count,
            &c_forge_pipe_reader_writer_component::get_item_spinner_name_string>,
        NULL,
    },
    {
        { 0x000E0390, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_cui_string_id,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count,
            &c_forge_pipe_reader_writer_component::get_item_spinner_name_string_id>,
        NULL,
    },
    {
        { 0x000E0393, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            long,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count,
            &c_forge_pipe_reader_writer_component::get_item_spinner_value>,
        NULL,
    },
    {
        { 0x000E0391, _cui_property_type_real, 2, NULL },
        cui_object_component_get_property_element_count<
            c_forge_pipe_reader_writer_component,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count>,
        cui_get_array_property_element_by_return_value<
            c_forge_pipe_reader_writer_component,
            float,
            &c_forge_pipe_reader_writer_component::get_item_spinner_count,
            &c_forge_pipe_reader_writer_component::get_item_spinner_real>,
        NULL,
    },
    {
        { 0x000E031B, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            bool,
            &c_forge_pipe_reader_writer_component::is_top_level_menu>,
        NULL,
    },
    {
        { 0x000E00EF, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_reader_writer_component,
            c_input_event_component *,
            &c_forge_pipe_reader_writer_component::get_close_screen_event>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_forge_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_forge_pipe_reader_component_type_name,
    k_forge_pipe_reader_component_category,
    cui_component_create<c_forge_pipe_reader_component>,
    cui_component_clone<c_forge_pipe_reader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_forge_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_forge_pipe_reader_component_properties,
    sizeof(g_forge_pipe_reader_component_properties) / sizeof(g_forge_pipe_reader_component_properties[0]));

/* ---------- public code */

c_forge_pipe_reader_component::c_forge_pipe_reader_component(void) :
    c_forge_pipe_reader_writer_component(
        c_cui_class_component_description<c_forge_pipe_reader_component>::get(),
        c_cui_class_property_table<c_forge_pipe_reader_component>::get_instance())
{
}

/* ---------- private code */
