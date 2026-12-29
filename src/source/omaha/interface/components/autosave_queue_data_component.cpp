/* ---------- headers */

#include "omaha\interface\components\autosave_queue_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\autosave_queue_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_autosave_queue_data_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_autosave_queue_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_autosave_queue_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_autosave_queue_data_component::set_controller_index>,
    },
    {
        { 0x000E0221, _cui_property_type_long, 3, &g_content_item_category_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_autosave_queue_data_component::get_filter_content_item_category>,
        cui_set_scalar_property_by_value<
            c_autosave_queue_data_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_autosave_queue_data_component::set_filter_content_item_category>,
    },
    {
        { 0x000E0223, _cui_property_type_long, 3, &g_game_mode_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            c_enum<e_game_mode, char, 0, 6>,
            &c_autosave_queue_data_component::get_filter_game_mode>,
        cui_set_scalar_property_by_value<
            c_autosave_queue_data_component,
            c_enum<e_game_mode, char, 0, 6>,
            &c_autosave_queue_data_component::set_filter_game_mode>,
    },
    {
        { 0x000E0222, _cui_property_type_long, 3, &g_game_engine_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver>,
            &c_autosave_queue_data_component::get_filter_game_engine_type>,
        cui_set_scalar_property_by_value<
            c_autosave_queue_data_component,
            c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver>,
            &c_autosave_queue_data_component::set_filter_game_engine_type>,
    },
    {
        { 0x000E0224, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            long,
            &c_autosave_queue_data_component::get_filter_map_id>,
        cui_set_scalar_property_by_value<
            c_autosave_queue_data_component,
            long,
            &c_autosave_queue_data_component::set_filter_map_id>,
    },
    {
        { 0x000E0225, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            char,
            &c_autosave_queue_data_component::get_filter_megalo_category_index>,
        cui_set_scalar_property_by_value<
            c_autosave_queue_data_component,
            char,
            &c_autosave_queue_data_component::set_filter_megalo_category_index>,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            bool,
            &c_autosave_queue_data_component::is_busy>,
        0,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_autosave_queue_data_component,
            long,
            &c_autosave_queue_data_component::get_item_count>,
        0,
    },
    {
        { 0x000E032C, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_category>,
        0,
    },
    {
        { 0x000E0341, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            unsigned long,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_file_size>,
        0,
    },
    {
        { 0x000E0345, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver>,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_game_engine_type>,
        0,
    },
    {
        { 0x000E0361, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            long,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_map_id>,
        0,
    },
    {
        { 0x000E0333, _cui_property_type_qword, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            unsigned __int64,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_creation_timestamp>,
        0,
    },
    {
        { 0x000E0332, _cui_property_type_qword, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            unsigned __int64,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_creation_author_xuid>,
        0,
    },
    {
        { 0x000E0330, _cui_property_type_const_char_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            char const *,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_creation_author_gamertag>,
        0,
    },
    {
        { 0x000E0331, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            bool,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_creation_author_signed_into_live>,
        0,
    },
    {
        { 0x000E0369, _cui_property_type_qword, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            unsigned __int64,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_modification_timestamp>,
        0,
    },
    {
        { 0x000E0368, _cui_property_type_qword, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            unsigned __int64,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_modification_author_xuid>,
        0,
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            char const *,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_modification_author_gamertag>,
        0,
    },
    {
        { 0x000E0367, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            bool,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_modification_author_signed_into_live>,
        0,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            wchar_t const *,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_name>,
        0,
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            wchar_t const *,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_description>,
        0,
    },
    {
        { 0x000E0343, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_autosave_queue_data_component,
            unsigned long,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_film_seconds>,
        0,
    },
    {
        { 0x000E0348, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_autosave_queue_data_component,
            char,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_game_engine_icon_index>,
        0,
    },
    {
        { 0x000E0329, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_autosave_queue_data_component,
            long,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_campaign_id>,
        0,
    },
    {
        { 0x000E032B, _cui_property_type_long, 2, &g_campaign_metagame_scoring_enum_table },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_autosave_queue_data_component,
            c_enum<e_campaign_metagame_scoring, char, 0, 3>,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_campaign_metagame_scoring>,
        0,
    },
    {
        { 0x000E032A, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_autosave_queue_data_component,
            short,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_campaign_insertion_point>,
        0,
    },
    {
        { 0x000E0337, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_autosave_queue_data_component,
            c_enum<e_campaign_difficulty_level, char, -1, 4>,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_difficulty_level>,
        0,
    },
    {
        { 0x000E03A0, _cui_property_type_long, 2, &g_online_file_transfer_type_enum_table },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count>,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_transfer_type>,
        0,
    },
    {
        { 0x000E039F, _cui_property_type_long, 2, &g_online_file_transfer_status_enum_table },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count>,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_transfer_status>,
        0,
    },
    {
        { 0x000E039E, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_autosave_queue_data_component,
            &c_autosave_queue_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_autosave_queue_data_component,
            long,
            &c_autosave_queue_data_component::get_item_count,
            &c_autosave_queue_data_component::get_item_transfer_progress>,
        0,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_autosave_queue_data_component>::g_instance =
{
    0,
    0x0010000E,
    9,
    cui_component_create<c_autosave_queue_data_component>,
    0,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_autosave_queue_data_component>::g_instance(
    g_autosave_queue_data_component_properties,
    NUMBEROF(g_autosave_queue_data_component_properties));

/* ---------- public code */

c_autosave_queue_data_component::c_autosave_queue_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_autosave_queue_data_component>::get(),
        c_cui_class_property_table<c_autosave_queue_data_component>::get_instance()),
    m_filter_content_item_category(k_content_item_category_none),
    m_filter_game_mode(static_cast<e_game_mode>(0)),
    m_filter_game_engine_type(static_cast<e_game_engine_type>(0)),
    m_filter_map_id(static_cast<e_map_id>(-1)),
    m_filter_megalo_category_index(-2),
    m_enumerated_item_count(0),
    m_cancel(0),
    m_enumerate(),
    m_enumerate_task(),
    m_item_count(0),
    m_transfer_enumerator(),
    m_item_transfer_infos()
{
    memset(m_items, 0, sizeof(m_items));
}

c_autosave_queue_data_component::~c_autosave_queue_data_component(void)
{
    if (m_enumerate_task.is_busy())
    {
        m_cancel.set(1);
        m_enumerate_task.yield_until_done();
    }
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_autosave_queue_data_component::get_controller_index(void) const
{
    return m_transfer_enumerator.get_controller_index();
}

void c_autosave_queue_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_transfer_enumerator.set_controller_index(controller_index);
}

c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_autosave_queue_data_component::get_filter_content_item_category(void) const
{
    return m_filter_content_item_category;
}

void c_autosave_queue_data_component::set_filter_content_item_category(
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category)
{
    m_filter_content_item_category = category;
}

c_enum<e_game_mode, char, 0, 6> c_autosave_queue_data_component::get_filter_game_mode(void) const
{
    return m_filter_game_mode;
}

void c_autosave_queue_data_component::set_filter_game_mode(c_enum<e_game_mode, char, 0, 6> game_mode)
{
    m_filter_game_mode = game_mode;
}

c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> c_autosave_queue_data_component::get_filter_game_engine_type(void) const
{
    return m_filter_game_engine_type;
}

void c_autosave_queue_data_component::set_filter_game_engine_type(
    c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> game_engine_type)
{
    m_filter_game_engine_type = game_engine_type;
}

long c_autosave_queue_data_component::get_filter_map_id(void) const
{
    return m_filter_map_id;
}

void c_autosave_queue_data_component::set_filter_map_id(long map_id)
{
    m_filter_map_id = static_cast<e_map_id>(map_id);
}

char c_autosave_queue_data_component::get_filter_megalo_category_index(void) const
{
    return m_filter_megalo_category_index;
}

void c_autosave_queue_data_component::set_filter_megalo_category_index(char megalo_category_index)
{
    m_filter_megalo_category_index = megalo_category_index;
}

bool c_autosave_queue_data_component::is_busy(void) const
{
    return m_enumerate_task.is_busy();
}

long c_autosave_queue_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_autosave_queue_data_component::get_item_category(long item_index) const
{
    return content_item_metadata_get_category(&get_item(item_index)->metadata);
}

unsigned long c_autosave_queue_data_component::get_item_file_size(long item_index) const
{
    return get_item(item_index)->file_size;
}

c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> c_autosave_queue_data_component::get_item_game_engine_type(long item_index) const
{
    return static_cast<e_game_engine_type>(get_item(item_index)->metadata.general.game_engine_type);
}

long c_autosave_queue_data_component::get_item_map_id(long item_index) const
{
    return get_item(item_index)->metadata.general.map_id;
}

unsigned __int64 c_autosave_queue_data_component::get_item_creation_timestamp(long item_index) const
{
    return get_item(item_index)->metadata.creation_history.timestamp;
}

unsigned __int64 c_autosave_queue_data_component::get_item_creation_author_xuid(long item_index) const
{
    return get_item(item_index)->metadata.creation_history.author_xuid;
}

char const * c_autosave_queue_data_component::get_item_creation_author_gamertag(long item_index) const
{
    return get_item(item_index)->metadata.creation_history.author_name;
}

bool c_autosave_queue_data_component::get_item_creation_author_signed_into_live(long item_index) const
{
    return get_item(item_index)->metadata.creation_history.author_flags.test(_content_item_author_signed_in_to_live_bit);
}

unsigned __int64 c_autosave_queue_data_component::get_item_modification_timestamp(long item_index) const
{
    return get_item(item_index)->metadata.modification_history.timestamp;
}

unsigned __int64 c_autosave_queue_data_component::get_item_modification_author_xuid(long item_index) const
{
    return get_item(item_index)->metadata.modification_history.author_xuid;
}

char const * c_autosave_queue_data_component::get_item_modification_author_gamertag(long item_index) const
{
    return get_item(item_index)->metadata.modification_history.author_name;
}

bool c_autosave_queue_data_component::get_item_modification_author_signed_into_live(long item_index) const
{
    return get_item(item_index)->metadata.modification_history.author_flags.test(_content_item_author_signed_in_to_live_bit);
}

wchar_t const * c_autosave_queue_data_component::get_item_name(long item_index) const
{
    return get_item(item_index)->metadata.display.name;
}

wchar_t const * c_autosave_queue_data_component::get_item_description(long item_index) const
{
    return get_item(item_index)->metadata.display.description;
}

c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> c_autosave_queue_data_component::get_item_transfer_type(long item_index) const
{
    return m_item_transfer_infos[item_index].type;
}

c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> c_autosave_queue_data_component::get_item_transfer_status(long item_index) const
{
    return m_item_transfer_infos[item_index].status;
}

long c_autosave_queue_data_component::get_item_transfer_progress(long item_index) const
{
    return m_item_transfer_infos[item_index].progress;
}

/* ---------- private code */

void c_autosave_queue_data_component::do_initialize(c_cui_update_context * update_context)
{
    e_content_item_type content_type = k_content_item_type_none;
    c_cui_component::do_initialize(update_context);
    assert_tag_debug_untracked_jul_11_2011(617, !m_enumerate.alive());
    switch (m_filter_content_item_category)
    {
    case _content_item_category_film:
        content_type = _content_item_type_film;
        break;
    case _content_item_category_game_variant:
        content_type = _content_item_type_game_variant;
        break;
    case _content_item_category_map_variant:
        content_type = _content_item_type_map_variant;
        break;
    }

    m_enumerate.construct(content_type, m_items, NUMBEROF(m_items), &m_enumerated_item_count);
    if (!c_autosave_queue_enumerate_async::submit(m_enumerate.get(), &m_cancel, &m_enumerate_task))
    {
        m_enumerate.destruct();
        generate_event(_event_error, "cui:autosave_queue_data: failed to submit enumerate task");
    }
}

void c_autosave_queue_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (m_enumerate_task.is_valid() && m_enumerate_task.is_complete())
    {
        filter_items();
        autosave_queue_sort_items_by_file_modification_date(m_items, m_items + m_enumerated_item_count);
        m_enumerate_task.reset();
        m_item_count = m_enumerated_item_count;
    }

    m_transfer_enumerator.update();
    m_item_transfer_infos.clear();
    for (unsigned int item_index = 0; item_index < m_item_count; ++item_index)
    {
        s_autosave_queue_item const * item = &m_items[item_index];
        s_static_string<256> filename;
        file_reference_get_path(&item->file, filename.get_buffer(), 256);
        c_online_file_transfer const * transfer = m_transfer_enumerator.get_by_filename(filename.get_string());
        s_item_transfer_info info;
        if (transfer != 0)
        {
            info.type = transfer->get_type();
            info.status = transfer->get_status();
            info.progress = static_cast<long>(
                transfer->get_progress() * 100.0f +
                real_sgn(transfer->get_progress() * 100.0f) * 0.5f);
        }
        else
        {
            info.type = s_online_file_transfer_types::_type_none;
            info.status = s_online_file_transfer_types::_status_none;
            info.progress = 0;
        }
        m_item_transfer_infos.push_back(info);
    }
}

bool c_autosave_queue_data_component::filter_excludes(s_autosave_queue_item const * item) const
{
    return (m_filter_game_mode != 0 && item->metadata.general.game_mode != m_filter_game_mode)
        || (m_filter_game_engine_type != 0 && item->metadata.general.game_engine_type != m_filter_game_engine_type)
        || (m_filter_map_id != -1 && item->metadata.general.map_id != m_filter_map_id)
        || (m_filter_megalo_category_index != -2 && item->metadata.general.megalo_category_index != m_filter_megalo_category_index);
}

void c_autosave_queue_data_component::filter_items(void)
{
    unsigned int item_index = 0;
    while (item_index < m_enumerated_item_count)
    {
        if (filter_excludes(&m_items[item_index]))
        {
            unsigned int last_index = m_enumerated_item_count - 1;
            s_autosave_queue_item temp = m_items[item_index];
            m_items[item_index] = m_items[last_index];
            m_items[last_index] = temp;
            --m_enumerated_item_count;
        }
        else
        {
            ++item_index;
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
