/* ---------- headers */

#include "interfacelib\game_option_data_writer_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_game_option_data_writer_component_type_name = 0x00100083,
    k_game_option_data_writer_component_category = 9,

    k_property_pipe_component = 0x000E0568,
    k_property_option_id = 0x000E0474,
    k_property_is_numeric_option = 0x000E030F,
    k_property_option_name = 0x000E0475,
    k_property_option_current_value_index = 0x000E0471,
    k_property_item_count = 0x000E032F,
    k_property_item_display_text = 0x000E0339,
    k_property_item_display_value = 0x000E033A,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_option_data_writer_component_properties[] =
{
    {
        { k_property_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_option_component_base, c_screen_pipe_component *, &c_game_option_component_base::get_pipe_component>,
        cui_set_scalar_property_by_value<c_game_option_component_base, c_screen_pipe_component *, &c_game_option_component_base::set_pipe_component>
    },
    {
        { k_property_option_id, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_option_component_base, long, &c_game_option_component_base::get_option_id>,
        cui_set_scalar_property_by_value<c_game_option_component_base, long, &c_game_option_component_base::set_option_id>
    },
    {
        { k_property_is_numeric_option, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_option_component_base, bool, &c_game_option_component_base::is_numeric_option>,
        NULL
    },
    {
        { k_property_option_name, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_option_component_base, wchar_t const *, &c_game_option_component_base::get_option_name>,
        NULL
    },
    {
        { k_property_option_current_value_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_option_component_base, long, &c_game_option_component_base::get_option_current_value_index>,
        cui_set_scalar_property_by_value<c_game_option_component_base, long, &c_game_option_component_base::set_option_current_value_index>
    },
    {
        { k_property_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_option_component_base, long, &c_game_option_component_base::get_item_count>,
        NULL
    },
    {
        { k_property_item_display_text, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_game_option_component_base, &c_game_option_component_base::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_option_component_base, wchar_t const *, &c_game_option_component_base::get_item_count, &c_game_option_component_base::get_item_display_text>,
        NULL
    },
    {
        { k_property_item_display_value, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_game_option_component_base, &c_game_option_component_base::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_option_component_base, long, &c_game_option_component_base::get_item_count, &c_game_option_component_base::get_item_display_value>,
        NULL
    },
};

s_cui_component_description const c_cui_class_component_description<c_game_option_data_writer_component>::g_instance =
{
    NULL,
    k_game_option_data_writer_component_type_name,
    k_game_option_data_writer_component_category,
    cui_component_create<c_game_option_data_writer_component>,
    cui_component_clone<c_game_option_data_writer_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_game_option_data_writer_component>::g_instance(
    g_game_option_data_writer_component_properties,
    sizeof(g_game_option_data_writer_component_properties) / sizeof(g_game_option_data_writer_component_properties[0]));

/* ---------- public code */

c_game_option_data_writer_component::c_game_option_data_writer_component(void) :
    c_game_option_component_base(
        c_cui_class_component_description<c_game_option_data_writer_component>::get(),
        c_cui_class_property_table<c_game_option_data_writer_component>::get_instance())
{
}

/* ---------- private code */
