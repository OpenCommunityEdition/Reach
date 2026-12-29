#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_details_pipe_component.cpp"

/* ---------- headers */

#include "omaha\interface\components\file_details_pipe_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_file_details_pipe_component_name = 0x00100056,
    k_cui_file_details_pipe_reader_component_name = 0x00100057,
    k_cui_file_details_pipe_writer_component_name = 0x00100058,
    k_cui_component_category_pipes = 9,
    k_cui_component_category_pipe_clients = 13,
};

enum
{
    k_property_activity = 0x000E000C,
    k_property_auxiliary_input_event = 0x000E0035,
    k_property_campaign_id = 0x000E007A,
    k_property_campaign_insertion_point = 0x000E007C,
    k_property_campaign_metagame_scoring = 0x000E0086,
    k_property_category = 0x000E00A6,
    k_property_controller_index = 0x000E017E,
    k_property_corrupt = 0x000E018C,
    k_property_creation_author_gamertag = 0x000E0194,
    k_property_creation_author_signed_into_live = 0x000E0195,
    k_property_creation_author_xuid = 0x000E0196,
    k_property_creation_timestamp = 0x000E0197,
    k_property_difficulty_level = 0x000E01E5,
    k_property_display_description = 0x000E01EA,
    k_property_display_name = 0x000E01EC,
    k_property_file_browser_pipe = 0x000E0211,
    k_property_file_count = 0x000E0213,
    k_property_file_index = 0x000E0214,
    k_property_file_size = 0x000E021B,
    k_property_film_seconds = 0x000E021F,
    k_property_game_engine_icon_index = 0x000E025A,
    k_property_game_engine_type = 0x000E025B,
    k_property_game_mode = 0x000E025E,
    k_property_input_event = 0x000E02FA,
    k_property_busy = 0x000E02FE,
    k_property_built_in = 0x000E0327,
    k_property_map_id = 0x000E03CC,
    k_property_modification_author_gamertag = 0x000E0441,
    k_property_modification_author_signed_into_live = 0x000E0442,
    k_property_modification_author_xuid = 0x000E0443,
    k_property_modification_timestamp = 0x000E0444,
    k_property_share_quota_byte_count = 0x000E0535,
    k_property_share_byte_count = 0x000E0536,
    k_property_share_quota_slot_count = 0x000E05C5,
    k_property_share_file_count = 0x000E05C6,
    k_property_type = 0x000E065D,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_file_details_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_cui_file_details_pipe_component_name,
    k_cui_component_category_pipes,
    &cui_component_create<c_file_details_pipe_component>,
    &cui_component_clone<c_file_details_pipe_component>,
    &cui_component_destroy,
};

s_cui_component_description const c_cui_class_component_description<c_file_details_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_cui_file_details_pipe_writer_component_name,
    k_cui_component_category_pipe_clients,
    &cui_component_create<c_file_details_pipe_writer_component>,
    &cui_component_clone<c_file_details_pipe_writer_component>,
    &cui_component_destroy,
};

s_cui_component_description const c_cui_class_component_description<c_file_details_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_cui_file_details_pipe_reader_component_name,
    k_cui_component_category_pipe_clients,
    &cui_component_create<c_file_details_pipe_reader_component>,
    &cui_component_clone<c_file_details_pipe_reader_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_file_details_pipe_writer_component_property_entries[] =
{
    {
        { k_property_file_count, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::get_file_count>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::set_file_count>,
    },
    {
        { k_property_file_index, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::get_file_index>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::set_file_index>,
    },
    {
        { k_property_busy, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::is_busy>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::set_busy>,
    },
    {
        { k_property_corrupt, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::is_corrupt>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::set_corrupt>,
    },
    {
        { k_property_input_event, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_writer_component,
            c_input_event_component *,
            &c_file_details_pipe_writer_component::get_input_event_component>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_writer_component,
            c_input_event_component *,
            &c_file_details_pipe_writer_component::set_input_event_component>,
    },
    {
        { k_property_auxiliary_input_event, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_writer_component,
            c_input_event_component *,
            &c_file_details_pipe_writer_component::get_auxiliary_input_event_component>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_writer_component,
            c_input_event_component *,
            &c_file_details_pipe_writer_component::set_auxiliary_input_event_component>,
    },
    {
        { k_property_share_quota_slot_count, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_quota_slot_count>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::set_share_quota_slot_count>,
    },
    {
        { k_property_share_file_count, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_file_count>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::set_share_file_count>,
    },
    {
        { k_property_share_quota_byte_count, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_quota_byte_count>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::set_share_quota_byte_count>,
    },
    {
        { k_property_share_byte_count, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_byte_count>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::set_share_byte_count>,
    },
    {
        { k_property_controller_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_writer_component,
            c_enum<e_controller_index, short, -1, 255>,
            &c_file_details_pipe_writer_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_file_details_pipe_writer_component,
            c_enum<e_controller_index, short, -1, 255>,
            &c_file_details_pipe_writer_component::set_controller_index>,
    },
    {
        { k_property_file_browser_pipe, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_writer_component,
            c_file_browser_pipe_component *,
            &c_file_details_pipe_writer_component::get_file_browser_pipe_component>,
        cui_set_scalar_property_by_value<
            c_file_details_pipe_writer_component,
            c_file_browser_pipe_component *,
            &c_file_details_pipe_writer_component::set_file_browser_pipe_component>,
    },
    {
        { k_property_built_in, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::is_built_in>,
        cui_try_set_scalar_property_by_value<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::set_built_in>,
    },
};

static s_cui_object_property_table_entry g_file_details_pipe_reader_component_property_entries[] =
{
    {
        { k_property_file_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::get_file_count>,
        NULL,
    },
    {
        { k_property_file_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::get_file_index>,
        NULL,
    },
    {
        { k_property_busy, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::is_busy>,
        NULL,
    },
    {
        { k_property_corrupt, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::is_corrupt>,
        NULL,
    },
    {
        { k_property_built_in, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::is_built_in>,
        NULL,
    },
    {
        { k_property_input_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_reader_component,
            c_input_event_component *,
            &c_file_details_pipe_reader_component::get_input_event_component>,
        NULL,
    },
    {
        { k_property_auxiliary_input_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_reader_component,
            c_input_event_component *,
            &c_file_details_pipe_reader_component::get_auxiliary_input_event_component>,
        NULL,
    },
    {
        { k_property_type, _cui_property_type_long, 2, &g_content_item_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count>,
            &c_file_details_pipe_client_component::get_type>,
        NULL,
    },
    {
        { k_property_category, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_details_pipe_client_component::get_category>,
        NULL,
    },
    {
        { k_property_file_size, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_file_size>,
        NULL,
    },
    {
        { k_property_activity, _cui_property_type_long, 2, &g_gui_game_mode_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_gui_game_mode, char, -1, 7>,
            &c_file_details_pipe_client_component::get_activity>,
        NULL,
    },
    {
        { k_property_game_mode, _cui_property_type_long, 2, &g_game_mode_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_game_mode, char, 0, 6>,
            &c_file_details_pipe_client_component::get_game_mode>,
        NULL,
    },
    {
        { k_property_game_engine_type, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver>,
            &c_file_details_pipe_client_component::get_game_engine_type>,
        NULL,
    },
    {
        { k_property_map_id, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::get_map_id>,
        NULL,
    },
    {
        { k_property_creation_timestamp, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned __int64,
            &c_file_details_pipe_client_component::get_creation_timestamp>,
        NULL,
    },
    {
        { k_property_creation_author_xuid, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned __int64,
            &c_file_details_pipe_client_component::get_creation_author_xuid>,
        NULL,
    },
    {
        { k_property_creation_author_gamertag, _cui_property_type_const_char_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_client_component,
            char const *,
            &c_file_details_pipe_client_component::get_creation_author_gamertag>,
        NULL,
    },
    {
        { k_property_creation_author_signed_into_live, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::get_creation_author_signed_into_live>,
        NULL,
    },
    {
        { k_property_modification_timestamp, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned __int64,
            &c_file_details_pipe_client_component::get_modification_timestamp>,
        NULL,
    },
    {
        { k_property_modification_author_xuid, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned __int64,
            &c_file_details_pipe_client_component::get_modification_author_xuid>,
        NULL,
    },
    {
        { k_property_modification_author_gamertag, _cui_property_type_const_char_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_client_component,
            char const *,
            &c_file_details_pipe_client_component::get_modification_author_gamertag>,
        NULL,
    },
    {
        { k_property_modification_author_signed_into_live, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            bool,
            &c_file_details_pipe_client_component::get_modification_author_signed_into_live>,
        NULL,
    },
    {
        { k_property_display_name, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_client_component,
            wchar_t const *,
            &c_file_details_pipe_client_component::get_display_name>,
        NULL,
    },
    {
        { k_property_display_description, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_details_pipe_client_component,
            wchar_t const *,
            &c_file_details_pipe_client_component::get_display_description>,
        NULL,
    },
    {
        { k_property_film_seconds, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_film_seconds>,
        NULL,
    },
    {
        { k_property_game_engine_icon_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            char,
            &c_file_details_pipe_client_component::get_game_engine_icon_index>,
        NULL,
    },
    {
        { k_property_campaign_id, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            long,
            &c_file_details_pipe_client_component::get_campaign_id>,
        NULL,
    },
    {
        { k_property_campaign_metagame_scoring, _cui_property_type_long, 2, &g_campaign_metagame_scoring_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_campaign_metagame_scoring, char, 0, 3>,
            &c_file_details_pipe_client_component::get_campaign_metagame_scoring>,
        NULL,
    },
    {
        { k_property_campaign_insertion_point, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            short,
            &c_file_details_pipe_client_component::get_campaign_insertion_point>,
        NULL,
    },
    {
        { k_property_difficulty_level, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            c_enum<e_campaign_difficulty_level, char, -1, 4>,
            &c_file_details_pipe_client_component::get_difficulty_level>,
        NULL,
    },
    {
        { k_property_share_quota_slot_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_quota_slot_count>,
        NULL,
    },
    {
        { k_property_share_file_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_file_count>,
        NULL,
    },
    {
        { k_property_share_quota_byte_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_quota_byte_count>,
        NULL,
    },
    {
        { k_property_share_byte_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_details_pipe_client_component,
            unsigned long,
            &c_file_details_pipe_client_component::get_share_byte_count>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_file_details_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_file_details_pipe_writer_component_property_entries,
    NUMBEROF(g_file_details_pipe_writer_component_property_entries));

c_cui_object_property_table c_cui_class_property_table<c_file_details_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_file_details_pipe_reader_component_property_entries,
    NUMBEROF(g_file_details_pipe_reader_component_property_entries));

/* ---------- public code */

c_file_details_pipe::c_file_details_pipe(void) :
    c_cui_screen_pipe(),
    m_metadata(),
    m_input_event(),
    m_event_name(k_string_id_invalid),
    m_auxiliary_input_event(),
    m_auxiliary_event_name(k_string_id_invalid),
    m_file_count(0),
    m_file_index(0),
    m_busy(false),
    m_corrupt(false),
    m_share_quota_slot_count(0),
    m_share_quota_file_count(0),
    m_share_file_count(0),
    m_share_quota_byte_count(0),
    m_share_byte_count(0)
{
}

c_file_details_pipe::c_file_details_pipe(s_content_item_metadata const & metadata) :
    c_cui_screen_pipe(),
    m_metadata(metadata),
    m_input_event(),
    m_event_name(k_string_id_invalid),
    m_auxiliary_input_event(),
    m_auxiliary_event_name(k_string_id_invalid),
    m_file_count(0),
    m_file_index(0),
    m_busy(false),
    m_corrupt(false),
    m_share_quota_slot_count(0),
    m_share_quota_file_count(0),
    m_share_file_count(0),
    m_share_quota_byte_count(0),
    m_share_byte_count(0)
{
}

bool c_file_details_pipe::get_difficulty_level(e_campaign_difficulty_level * out_difficulty_level) const
{
    assert_tag_debug_untracked_jul_11_2011(789, out_difficulty_level);
    bool valid = true;
    switch (m_metadata.general.game_mode)
    {
    case _game_mode_campaign:
        *out_difficulty_level = m_metadata.campaign.difficulty;
        break;
    case _game_mode_survival:
        *out_difficulty_level = m_metadata.firefight.difficulty;
        break;
    default:
        valid = false;
        break;
    }
    return valid;
}

c_file_details_pipe_component::c_file_details_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_file_details_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_file_details_pipe_component::c_file_details_pipe_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_component(description, property_table)
{
}

c_cui_screen_pipe * c_file_details_pipe_component::do_create_pipe(void)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 829, _ui_allocation_marker) c_file_details_pipe();
}

c_file_details_pipe_client_component::c_file_details_pipe_client_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table)
{
}

c_file_details_pipe_writer_component::c_file_details_pipe_writer_component(void) :
    c_file_details_pipe_client_component(
        c_cui_class_component_description<c_file_details_pipe_writer_component>::get(),
        c_cui_class_property_table<c_file_details_pipe_writer_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_file_browser_pipe_component(NULL)
{
}

c_file_details_pipe_writer_component::c_file_details_pipe_writer_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_file_details_pipe_client_component(description, property_table),
    m_controller_index(k_no_controller),
    m_file_browser_pipe_component(NULL)
{
}

bool c_file_details_pipe_writer_component::set_input_event_component(c_input_event_component * input_event_component)
{
    c_file_details_pipe * pipe = get_pipe();
    bool success = false;
    if (pipe != NULL)
    {
        if (input_event_component != NULL)
        {
            pipe->set_input_event(input_event_component->get_input_event());
            pipe->set_event_name(input_event_component->get_event_name());
        }
        else
        {
            pipe->get_input_event()->set_event_type(_event_type_none);
        }
        success = true;
    }
    return success;
}

bool c_file_details_pipe_writer_component::set_auxiliary_input_event_component(c_input_event_component * auxiliary_input_event_component)
{
    c_file_details_pipe * pipe = get_pipe();
    bool success = false;
    if (pipe != NULL)
    {
        if (auxiliary_input_event_component != NULL)
        {
            pipe->set_auxiliary_input_event(auxiliary_input_event_component->get_input_event());
            pipe->set_auxiliary_event_name(auxiliary_input_event_component->get_event_name());
        }
        else
        {
            pipe->get_auxiliary_input_event()->set_event_type(_event_type_none);
        }
        success = true;
    }
    return success;
}

void c_file_details_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_file_details_pipe_client_component::do_update(update_context);

    if (m_controller_index >= _controller_0 && m_controller_index < k_number_of_controllers)
    {
        c_controller_interface const * controller = controller_get(m_controller_index);
        if (controller->is_signed_in_to_live() && !controller->is_guest())
        {
            c_file_browser_pipe * file_browser_pipe = m_file_browser_pipe_component != NULL
                ? m_file_browser_pipe_component->get_pipe()
                : NULL;
            if (file_browser_pipe != NULL)
            {
                c_file_browser_catalog_data * catalog_data = file_browser_pipe->get_catalog_data();
                if (catalog_data != NULL)
                {
                    unsigned __int64 player_xuid = controller->get_player_xuid();
                    c_file_browser_catalog_data::s_catalog_quota_data const * quota_data = NULL;
                    e_file_browser_result result = catalog_data->get_catalog_listing_quota(player_xuid, player_xuid, &quota_data);
                    if (result == _file_browser_result_success || result == _file_browser_result_success_cached)
                    {
                        assert_tag_debug_untracked_jul_11_2011(937, quota_data);
                        set_share_quota_slot_count(quota_data->slots_total);
                        set_share_file_count(quota_data->slots_used);
                        set_share_quota_byte_count(quota_data->bytes_total);
                        set_share_byte_count(quota_data->bytes_used);
                    }
                }
            }
        }
    }
}

c_file_details_pipe_reader_component::c_file_details_pipe_reader_component(void) :
    c_file_details_pipe_client_component(
        c_cui_class_component_description<c_file_details_pipe_reader_component>::get(),
        c_cui_class_property_table<c_file_details_pipe_reader_component>::get_instance()),
    m_input_event_component(),
    m_auxiliary_input_event_component()
{
}

c_file_details_pipe_reader_component::c_file_details_pipe_reader_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_file_details_pipe_client_component(description, property_table),
    m_input_event_component(),
    m_auxiliary_input_event_component()
{
}

void c_file_details_pipe_reader_component::do_update(c_cui_update_context * update_context)
{
    c_file_details_pipe_client_component::do_update(update_context);

    c_file_details_pipe * pipe = get_pipe();
    c_cui_input_event input_event;
    long event_name = k_string_id_invalid;
    c_cui_input_event auxiliary_input_event;
    long auxiliary_event_name = k_string_id_invalid;

    if (pipe != NULL)
    {
        input_event = *pipe->get_input_event();
        event_name = pipe->get_event_name();
        auxiliary_input_event = *pipe->get_auxiliary_input_event();
        auxiliary_event_name = pipe->get_auxiliary_event_name();
    }

    m_input_event_component.set_input_event(&input_event);
    m_input_event_component.set_event_name(event_name);
    m_auxiliary_input_event_component.set_input_event(&auxiliary_input_event);
    m_auxiliary_input_event_component.set_event_name(auxiliary_event_name);
}

c_file_browser_catalog_data * c_file_browser_pipe::get_catalog_data(void)
{
    return reinterpret_cast<c_file_browser_catalog_data *>(reinterpret_cast<unsigned char *>(this) + 0x3F0);
}

/* ---------- private code */
