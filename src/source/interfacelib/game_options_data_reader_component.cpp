/* ---------- headers */

#include "interfacelib\game_options_data_reader_component.h"

#include "interfacelib\cui_bool_property.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_game_options_data_reader_component_type_name = 0x00100084,
    k_game_options_data_reader_component_category = 9,
    k_game_options_property_pipe_component = 0x000E0568,
    k_game_options_property_teams_enabled = 0x000E0027,
    k_game_options_property_score_to_win = 0x000E0563,
    k_game_options_property_item_count = 0x000E032F,
    k_game_options_property_item_option_id = 0x000E0372,
    k_game_options_property_item_enabled = 0x000E0473,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_options_data_reader_component_properties[] =
{
    {
        { k_game_options_property_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_options_component_base, c_screen_pipe_component *, &c_game_options_component_base::get_pipe_component>,
        cui_set_scalar_property_by_value<c_game_options_component_base, c_screen_pipe_component *, &c_game_options_component_base::set_pipe_component>,
    },
    {
        { k_game_options_property_teams_enabled, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_options_component_base, bool, &c_game_options_component_base::are_teams_enabled>,
        NULL,
    },
    {
        { k_game_options_property_score_to_win, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_options_component_base, long, &c_game_options_component_base::get_score_to_win>,
        NULL,
    },
    {
        { k_game_options_property_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_options_component_base, long, &c_game_options_component_base::get_item_count>,
        NULL,
    },
    {
        { k_game_options_property_item_option_id, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_game_options_component_base, &c_game_options_component_base::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_options_component_base, long, &c_game_options_component_base::get_item_count, &c_game_options_component_base::get_item_option_id>,
        NULL,
    },
    {
        { k_game_options_property_item_enabled, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_game_options_component_base, &c_game_options_component_base::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_options_component_base, bool, &c_game_options_component_base::get_item_count, &c_game_options_component_base::get_item_enabled>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_game_options_data_reader_component>::g_instance =
{
    NULL,
    k_game_options_data_reader_component_type_name,
    k_game_options_data_reader_component_category,
    cui_component_create<c_game_options_data_reader_component>,
    cui_component_clone<c_game_options_data_reader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_game_options_data_reader_component>::g_instance(
    g_game_options_data_reader_component_properties,
    sizeof(g_game_options_data_reader_component_properties) / sizeof(g_game_options_data_reader_component_properties[0]));

/* ---------- public code */

c_game_options_data_reader_component::c_game_options_data_reader_component(void) :
    c_game_options_component_base(
        c_cui_class_component_description<c_game_options_data_reader_component>::get(),
        c_cui_class_property_table<c_game_options_data_reader_component>::get_instance())
{
}

/* ---------- private code */
