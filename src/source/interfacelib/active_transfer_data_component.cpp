/* ---------- headers */

#include "interfacelib\active_transfer_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_active_transfer_data_component_type_name = 0x00100104,
    k_active_transfer_data_component_category = 13
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_active_transfer_data_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_transfer_data_component, c_active_transfer_data_component::t_controller_index_enum, &c_active_transfer_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_active_transfer_data_component, c_active_transfer_data_component::t_controller_index_enum, &c_active_transfer_data_component::set_controller_index>
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_transfer_data_component, bool, &c_active_transfer_data_component::is_busy>,
        NULL
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_transfer_data_component, long, &c_active_transfer_data_component::get_item_count>,
        NULL
    },
    {
        { 0x000E032C, _cui_property_type_long, 2, &g_content_item_type_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, c_active_transfer_data_component::t_content_item_type_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_type>,
        NULL
    },
    {
        { 0x000E032C, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, c_active_transfer_data_component::t_content_item_category_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_category>,
        NULL
    },
    {
        { 0x000E0341, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, unsigned long, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_file_size>,
        NULL
    },
    {
        { 0x000E0345, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, c_active_transfer_data_component::t_game_engine_type_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_game_engine_type>,
        NULL
    },
    {
        { 0x000E0361, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, long, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_map_id>,
        NULL
    },
    {
        { 0x000E0348, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_transfer_data_component, char, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_game_engine_icon_index>,
        NULL
    },
    {
        { 0x000E0333, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, unsigned __int64, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_creation_timestamp>,
        NULL
    },
    {
        { 0x000E0332, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, unsigned __int64, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_creation_author_xuid>,
        NULL
    },
    {
        { 0x000E0330, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, char const *, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_creation_author_gamertag>,
        NULL
    },
    {
        { 0x000E0331, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, bool, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_creation_author_signed_into_live>,
        NULL
    },
    {
        { 0x000E0369, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, unsigned __int64, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_modification_timestamp>,
        NULL
    },
    {
        { 0x000E0368, _cui_property_type_qword, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, unsigned __int64, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_modification_author_xuid>,
        NULL
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, char const *, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_modification_author_gamertag>,
        NULL
    },
    {
        { 0x000E0367, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, bool, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_modification_author_signed_into_live>,
        NULL
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, wchar_t const *, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_name>,
        NULL
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, wchar_t const *, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_description>,
        NULL
    },
    {
        { 0x000E0343, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_transfer_data_component, unsigned long, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_film_seconds>,
        NULL
    },
    {
        { 0x000E0329, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_transfer_data_component, long, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_campaign_id>,
        NULL
    },
    {
        { 0x000E032B, _cui_property_type_long, 2, &g_campaign_metagame_scoring_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_transfer_data_component, c_active_transfer_data_component::t_campaign_metagame_scoring_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_campaign_metagame_scoring>,
        NULL
    },
    {
        { 0x000E032A, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_transfer_data_component, short, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_campaign_insertion_point>,
        NULL
    },
    {
        { 0x000E0337, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_transfer_data_component, c_active_transfer_data_component::t_campaign_difficulty_level_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_difficulty_level>,
        NULL
    },
    {
        { 0x000E03A0, _cui_property_type_long, 2, &g_online_file_transfer_type_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, c_active_transfer_data_component::t_transfer_type_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_transfer_type>,
        NULL
    },
    {
        { 0x000E039F, _cui_property_type_long, 2, &g_online_file_transfer_status_enum_table },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, c_active_transfer_data_component::t_transfer_status_enum, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_transfer_status>,
        NULL
    },
    {
        { 0x000E039E, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_active_transfer_data_component, &c_active_transfer_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_transfer_data_component, long, &c_active_transfer_data_component::get_item_count, &c_active_transfer_data_component::get_item_transfer_progress>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_active_transfer_data_component>::g_instance =
{
    NULL,
    k_active_transfer_data_component_type_name,
    k_active_transfer_data_component_category,
    cui_component_create<c_active_transfer_data_component>,
    cui_component_clone<c_active_transfer_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_active_transfer_data_component>::g_instance(
    g_active_transfer_data_component_properties,
    sizeof(g_active_transfer_data_component_properties) / sizeof(g_active_transfer_data_component_properties[0]));

/* ---------- public code */

c_active_transfer_data_component::c_active_transfer_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_active_transfer_data_component>::get(),
        c_cui_class_property_table<c_active_transfer_data_component>::get_instance()),
    m_transfer_enumerator()
{
}

c_active_transfer_data_component::c_active_transfer_data_component(c_active_transfer_data_component const & other) :
    c_cui_object_component(other),
    m_transfer_enumerator(other.m_transfer_enumerator)
{
}

/* ---------- private code */

void c_active_transfer_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        m_transfer_enumerator.update();
    }
}
