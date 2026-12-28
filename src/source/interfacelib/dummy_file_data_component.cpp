/* ---------- headers */

#include "interfacelib\dummy_file_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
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
    k_dummy_file_data_component_type_name = 0x00100041,
    k_dummy_file_data_component_category = 9,
    k_cui_property_flag_read_only = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_dummy_file_data_component_properties[] =
{
    {
        { 0x000E02FE, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::is_busy>,
        NULL
    },
    {
        { 0x000E032F, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dummy_file_data_component, long, &c_dummy_file_data_component::get_item_count>,
        NULL
    },
    {
        { 0x000E0327, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::is_item_built_in>,
        NULL
    },
    {
        { 0x000E033B, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::is_item_dlc>,
        NULL
    },
    {
        { 0x000E0364, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::is_item_metadata_valid>,
        NULL
    },
    {
        { 0x000E032D, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::is_item_corrupt>,
        NULL
    },
    {
        { 0x000E03A1, _cui_property_type_long, k_cui_property_flag_read_only, &g_content_item_type_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, c_dummy_file_data_component::t_content_item_type_enum, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_type>,
        NULL
    },
    {
        { 0x000E032C, _cui_property_type_long, k_cui_property_flag_read_only, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, c_dummy_file_data_component::t_content_item_category_enum, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_category>,
        NULL
    },
    {
        { 0x000E0341, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, unsigned long, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_file_size>,
        NULL
    },
    {
        { 0x000E0345, _cui_property_type_long, k_cui_property_flag_read_only, &g_game_engine_type_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, c_dummy_file_data_component::t_game_engine_type_enum, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_game_engine_type>,
        NULL
    },
    {
        { 0x000E0361, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, long, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_map_id>,
        NULL
    },
    {
        { 0x000E0333, _cui_property_type_qword, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, unsigned __int64, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_creation_timestamp>,
        NULL
    },
    {
        { 0x000E0332, _cui_property_type_qword, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, unsigned __int64, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_creation_author_xuid>,
        NULL
    },
    {
        { 0x000E0330, _cui_property_type_const_char_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, char const *, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_creation_author_gamertag>,
        NULL
    },
    {
        { 0x000E0331, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_creation_author_signed_into_live>,
        NULL
    },
    {
        { 0x000E0369, _cui_property_type_qword, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, unsigned __int64, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_modification_timestamp>,
        NULL
    },
    {
        { 0x000E0368, _cui_property_type_qword, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, unsigned __int64, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_modification_author_xuid>,
        NULL
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, char const *, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_modification_author_gamertag>,
        NULL
    },
    {
        { 0x000E0367, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, bool, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_modification_author_signed_into_live>,
        NULL
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, wchar_t const *, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_name>,
        NULL
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, wchar_t const *, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_description>,
        NULL
    },
    {
        { 0x000E0348, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, char, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_game_engine_icon_index>,
        NULL
    },
    {
        { 0x000E0343, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, unsigned long, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_film_seconds>,
        NULL
    },
    {
        { 0x000E0329, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, long, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_campaign_id>,
        NULL
    },
    {
        { 0x000E032B, _cui_property_type_long, k_cui_property_flag_read_only, &g_campaign_metagame_scoring_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, c_dummy_file_data_component::t_campaign_metagame_scoring_enum, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_campaign_metagame_scoring>,
        NULL
    },
    {
        { 0x000E032A, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, short, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_campaign_insertion_point>,
        NULL
    },
    {
        { 0x000E0337, _cui_property_type_long, k_cui_property_flag_read_only, &g_campaign_difficulty_level_enum_table },
        cui_object_component_get_property_element_count<c_dummy_file_data_component, &c_dummy_file_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_dummy_file_data_component, c_dummy_file_data_component::t_campaign_difficulty_level_enum, &c_dummy_file_data_component::get_item_count, &c_dummy_file_data_component::get_item_difficulty_level>,
        NULL
    },
};

c_cui_object_property_table c_cui_class_property_table<c_dummy_file_data_component>::g_instance(
    g_dummy_file_data_component_properties,
    sizeof(g_dummy_file_data_component_properties) / sizeof(g_dummy_file_data_component_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_dummy_file_data_component>::g_instance =
{
    NULL,
    k_dummy_file_data_component_type_name,
    k_dummy_file_data_component_category,
    cui_component_create<c_dummy_file_data_component>,
    cui_component_clone<c_dummy_file_data_component>,
    cui_component_destroy
};

/* ---------- public code */

c_dummy_file_data_component::c_dummy_file_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_dummy_file_data_component>::get(),
        c_cui_class_property_table<c_dummy_file_data_component>::get_instance())
{
}

c_dummy_file_data_component::c_dummy_file_data_component(c_dummy_file_data_component const & other) :
    c_cui_object_component(other)
{
}

bool c_dummy_file_data_component::is_busy(void) const
{
    return false;
}

long c_dummy_file_data_component::get_item_count(void) const
{
    return 0;
}

bool c_dummy_file_data_component::is_item_built_in(long item_index) const
{
    return false;
}

bool c_dummy_file_data_component::is_item_dlc(long item_index) const
{
    return false;
}

bool c_dummy_file_data_component::is_item_metadata_valid(long item_index) const
{
    return false;
}

bool c_dummy_file_data_component::is_item_corrupt(long item_index) const
{
    return false;
}

c_dummy_file_data_component::t_content_item_type_enum c_dummy_file_data_component::get_item_type(long item_index) const
{
    return t_content_item_type_enum(k_content_item_type_none);
}

c_dummy_file_data_component::t_content_item_category_enum c_dummy_file_data_component::get_item_category(long item_index) const
{
    return t_content_item_category_enum(k_content_item_category_none);
}

unsigned long c_dummy_file_data_component::get_item_file_size(long item_index) const
{
    return 0;
}

c_dummy_file_data_component::t_game_engine_type_enum c_dummy_file_data_component::get_item_game_engine_type(long item_index) const
{
    return t_game_engine_type_enum(_game_engine_type_none);
}

long c_dummy_file_data_component::get_item_map_id(long item_index) const
{
    return -1;
}

unsigned __int64 c_dummy_file_data_component::get_item_creation_timestamp(long item_index) const
{
    return 0;
}

unsigned __int64 c_dummy_file_data_component::get_item_creation_author_xuid(long item_index) const
{
    return 0;
}

char const * c_dummy_file_data_component::get_item_creation_author_gamertag(long item_index) const
{
    return NULL;
}

bool c_dummy_file_data_component::get_item_creation_author_signed_into_live(long item_index) const
{
    return false;
}

unsigned __int64 c_dummy_file_data_component::get_item_modification_timestamp(long item_index) const
{
    return 0;
}

unsigned __int64 c_dummy_file_data_component::get_item_modification_author_xuid(long item_index) const
{
    return 0;
}

char const * c_dummy_file_data_component::get_item_modification_author_gamertag(long item_index) const
{
    return NULL;
}

bool c_dummy_file_data_component::get_item_modification_author_signed_into_live(long item_index) const
{
    return false;
}

wchar_t const * c_dummy_file_data_component::get_item_name(long item_index) const
{
    return NULL;
}

wchar_t const * c_dummy_file_data_component::get_item_description(long item_index) const
{
    return NULL;
}

char c_dummy_file_data_component::get_item_game_engine_icon_index(long item_index) const
{
    return -1;
}

unsigned long c_dummy_file_data_component::get_item_film_seconds(long item_index) const
{
    return 0;
}

long c_dummy_file_data_component::get_item_campaign_id(long item_index) const
{
    return -1;
}

c_dummy_file_data_component::t_campaign_metagame_scoring_enum c_dummy_file_data_component::get_item_campaign_metagame_scoring(long item_index) const
{
    return t_campaign_metagame_scoring_enum(_campaign_metagame_scoring_none);
}

short c_dummy_file_data_component::get_item_campaign_insertion_point(long item_index) const
{
    return 0;
}

c_dummy_file_data_component::t_campaign_difficulty_level_enum c_dummy_file_data_component::get_item_difficulty_level(long item_index) const
{
    return t_campaign_difficulty_level_enum(_campaign_difficulty_level_easy);
}

/* ---------- private code */
