#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\game_type_data_writer_component.cpp"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "interfacelib\game_type_data_writer_component.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_type_data_writer_component_properties[] =
{
    {
        { 0x000E019D, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_type_component_base, long, &c_game_type_component_base::get_current_game_type_index>,
        cui_set_scalar_property_by_value<c_game_type_component_base, long, &c_game_type_component_base::set_current_game_type_index>
    },
    {
        { 0x000E019E, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_type_component_base, wchar_t const *, &c_game_type_component_base::get_current_game_type_name>,
        NULL
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_type_component_base, long, &c_game_type_component_base::get_item_count>,
        NULL
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_game_type_component_base, &c_game_type_component_base::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_type_component_base, wchar_t const *, &c_game_type_component_base::get_item_count, &c_game_type_component_base::get_item_name>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_game_type_data_writer_component>::g_instance =
{
    NULL,
    0x0010008E,
    9,
    cui_component_create<c_game_type_data_writer_component>,
    cui_component_clone<c_game_type_data_writer_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_game_type_data_writer_component>::g_instance(
    g_game_type_data_writer_component_properties,
    sizeof(g_game_type_data_writer_component_properties) / sizeof(g_game_type_data_writer_component_properties[0]));

/* ---------- public code */

c_game_type_data_writer_component::c_game_type_data_writer_component(void) :
    c_game_type_component_base(
        c_cui_class_component_description<c_game_type_data_writer_component>::get(),
        c_cui_class_property_table<c_game_type_data_writer_component>::get_instance())
{
}

/* ---------- private code */
