#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\dummy_file_bucket_data_component.cpp"

/* ---------- headers */

#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\dummy_file_bucket_data_component.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_dummy_file_bucket_data_component_properties[] =
{
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_bucket_data_component, bool, &c_dummy_file_bucket_data_component::is_busy>,
        NULL
    },
    {
        { 0x000E0059, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_bucket_data_component, long, &c_dummy_file_bucket_data_component::get_bucket_count>,
        NULL
    },
    {
        { 0x000E0057, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver>,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_category>,
        NULL
    },
    {
        { 0x000E005C, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_game_engine_type>,
        NULL
    },
    {
        { 0x000E0060, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            long,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_map_id>,
        NULL
    },
    {
        { 0x000E005B, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            bool,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::is_bucket_dlc>,
        NULL
    },
    {
        { 0x000E0058, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            char,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_category_index>,
        NULL
    },
    {
        { 0x000E005E, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            char,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_icon_index>,
        NULL
    },
    {
        { 0x000E0061, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            wchar_t const *,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_name>,
        NULL
    },
    {
        { 0x000E005A, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            wchar_t const *,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_description>,
        NULL
    },
    {
        { 0x000E005F, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_bucket_data_component, &c_dummy_file_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_dummy_file_bucket_data_component,
            unsigned long,
            &c_dummy_file_bucket_data_component::get_bucket_count,
            &c_dummy_file_bucket_data_component::get_bucket_item_count>,
        NULL
    },
    {
        { 0x000E056A, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_bucket_data_component, unsigned long, &c_dummy_file_bucket_data_component::get_screenshot_count>,
        NULL
    },
    {
        { 0x000E021D, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_bucket_data_component, unsigned long, &c_dummy_file_bucket_data_component::get_film_count>,
        NULL
    },
    {
        { 0x000E03CF, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_bucket_data_component, unsigned long, &c_dummy_file_bucket_data_component::get_map_variant_count>,
        NULL
    },
    {
        { 0x000E027C, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_bucket_data_component, unsigned long, &c_dummy_file_bucket_data_component::get_game_variant_count>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_dummy_file_bucket_data_component>::g_instance =
{
    NULL,
    0x00100040,
    9,
    cui_component_create<c_dummy_file_bucket_data_component>,
    cui_component_clone<c_dummy_file_bucket_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_dummy_file_bucket_data_component>::g_instance(
    g_dummy_file_bucket_data_component_properties,
    sizeof(g_dummy_file_bucket_data_component_properties) / sizeof(g_dummy_file_bucket_data_component_properties[0]));

/* ---------- public code */

c_dummy_file_bucket_data_component::c_dummy_file_bucket_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_dummy_file_bucket_data_component>::get(),
        c_cui_class_property_table<c_dummy_file_bucket_data_component>::get_instance())
{
}

/* ---------- private code */
