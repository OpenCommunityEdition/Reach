#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_url.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_url.h"

#include <stdlib.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\language.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\storage\network_storage_cache.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

char const * k_url_start_parameter_list_token = "?";
char const * k_url_next_parameter_token = "&";
char const * k_url_equals_parameter_token = "=";
char const * k_url_string_parameter_token = "%s";
char const * k_url_qword_parameter_token = "%016I64x";
char const * k_url_long_parameter_token = "%d";
char const * k_url_dword_parameter_token = "%08X";
char const * k_url_parameter_machine_id = "machineId";
char const * k_url_parameter_user_id = "userId";
char const * k_url_parameter_consumable_id = "consumableId";
char const * k_url_parameter_share_id = "shareId";
char const * k_url_parameter_share_ids = "shareIDs";
char const * k_url_parameter_server_id = "serverId";
char const * k_url_parameter_unique_id = "uniqueId";
char const * k_url_parameter_slot = "slot";
char const * k_url_parameter_file_type = "fileType";
char const * k_url_parameter_locale = "locale";
char const * k_url_parameter_start_position = "startPosition";
char const * k_url_parameter_from_auto_queue = "fromAutoQueue";
char const * k_url_parameter_compressed_size = "compressedSize";
char const * k_url_parameter_uncompressed_size = "uncompressedSize";
char const * k_url_parameter_preview = "preview";
char const * k_url_parameter_sort_criteria = "sortBy";
char const * k_url_parameter_author_filter = "authortaghex";
char const * k_url_parameter_gamertag = "gamertaghex";
char const * k_url_parameter_tag = "taghex";
char const * k_url_parameter_map_id = "mapId";
char const * k_url_parameter_page = "page";
char const * k_url_parameter_file_age = "fileAge";
char const * k_url_parameter_game_engine_type = "gameEngine";
char const * k_url_parameter_megalo_category = "megaloCategoryIndex";
char const * k_url_parameter_search_id = "searchID";
char const * k_url_parameter_arena_players_id = "players";
char const * k_url_parameter_xuid_list_id = "xuids";
char const * k_url_parameter_arena_season_id = "seasonID";
char const * k_url_parameter_arena_version = "version";
char const * k_url_parameter_game_region = "gameRegion";
char const * k_url_parameter_debug = "isDebug";

static s_url_type_description const k_url_type_descriptions[k_url_type_count] =
{
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed_or_file_not_found, _download_success_condition_succeeded }, // _url_type_network_manifest
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed, _download_success_condition_succeeded_or_file_not_found }, // _url_type_dlc_map_manifest
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed_or_file_not_found, _download_success_condition_succeeded }, // _url_type_network_map_signatures
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed_or_file_not_found, _download_success_condition_succeeded }, // _url_type_network_configuration
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_message_of_the_day
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_message_of_the_day_image
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_global_nag_message
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_global_nag_message_image
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_user_nag_message
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_user_nag_message_image
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed_or_file_not_found, _download_success_condition_succeeded }, // _url_type_matchmaking_hopper
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_failed_or_file_not_found, _download_success_condition_succeeded }, // _url_type_matchmaking_descriptions
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_tips
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_statistics
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_nightmap
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_histogram
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed_or_file_not_found, _download_success_condition_succeeded }, // _url_type_matchmaking_gameset
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_game_variant
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_map_variant
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed, _download_success_condition_succeeded_or_file_not_found }, // _url_type_machine_file
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_failed, _download_success_condition_succeeded_or_file_not_found }, // _url_type_matchmaking_banhammer_message
    { _online_lsp_service_type_user_files, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed, _download_success_condition_succeeded_or_file_not_found }, // _url_type_user_file
    { _online_lsp_service_type_user_files, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_failed, _download_success_condition_succeeded_or_file_not_found }, // _url_type_matchmaking_user_recent_players
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_user_service_record
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_update_machine_network_stats
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_upload_saved_screenshot
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_bnet_subscription_get_details
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_bnet_consume_begin
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_bnet_consume_complete
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_shared_files_stage_for_download
    { _online_lsp_service_type_5, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_presence, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_presence_heartbeat
    { _online_lsp_service_type_5, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_presence, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_presence_query
    { _online_lsp_service_type_6, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_user_reward_sync
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_predefined_queries_file
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success, k_seconds_per_day, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_megalo_categories_file
    { _online_lsp_service_type_6, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_arena_game_results
    { _online_lsp_service_type_6, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_arena_current_season_statistics
    { _online_lsp_service_type_6, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_arena_previous_season_statistics
    { _online_lsp_service_type_6, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_whitelist
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, 6 * k_seconds_per_hour, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_matchmaking_hopper_bitmap_file
    { _online_lsp_service_type_title_files, c_downloader_url::_cachable_type_on_success_and_failure, k_seconds_per_day, _network_http_request_queue_type_optional, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_dlc_map_bitmap_file
    { _online_lsp_service_type_mass_storage, c_downloader_url::_cachable_type_no, k_default_untracked_cache_lifetime_seconds, _network_http_request_queue_type_required, _automatic_retry_mode_none, _download_success_condition_succeeded }, // _url_type_signing_request
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_online_url_globals g_online_url;

/* ---------- public code */

c_url_string::c_url_string(void)
{
}

c_url_string::c_url_string(char const * string) :
    c_static_string<256>(string)
{
}

void c_url_string::append_parameter_string(char const * name, char const * value)
{
    append_parameter_name(name);
    append_print(k_url_string_parameter_token, value);
}

void c_url_string::append_parameter_string_as_hex(char const * name, char const * value)
{
    long string_length_not_including_null = strlen(value);
    append_parameter_name(name);
    assert_tag_debug_untracked_jul_11_2011(722, value[string_length_not_including_null]==NULL);
    for (long character_index = 0; character_index < string_length_not_including_null; character_index++)
    {
        long character_code = value[character_index];
        append_print("%2x", character_code);
    }
}

void c_url_string::append_parameter_qword(char const * name, unsigned __int64 value)
{
    append_parameter_name(name);
    append_print(k_url_qword_parameter_token, value);
}

void c_url_string::append_parameter_long(char const * name, long value)
{
    append_parameter_name(name);
    append_print(k_url_long_parameter_token, value);
}

void c_url_string::append_parameter_dword(char const * name, unsigned long value)
{
    append_parameter_name(name);
    append_print(k_url_dword_parameter_token, value);
}

void c_url_string::append_parameter_name(char const * name)
{
    append_start_parameter_list_token_if_needed();
    append_next_parameter_token();
    append(name);
    append(k_url_equals_parameter_token);
}

void c_url_string::append_start_parameter_list_token_if_needed(void)
{
    if (!start_parameter_list_token_exists())
    {
        append_start_parameter_list_token();
    }
}

bool c_url_string::start_parameter_list_token_exists(void)
{
    bool exists = false;
    exists = index_of(k_url_start_parameter_list_token) >= 0;
    return exists;
}

void c_url_string::append_start_parameter_list_token(void)
{
    append(k_url_start_parameter_list_token);
}

void c_url_string::append_next_parameter_token(void)
{
    append(k_url_next_parameter_token);
}

void c_omaha_url_string_builder::append_parameter_machine_id(c_url_string * url_string, unsigned __int64 machine_id)
{
    url_string->append_parameter_qword(k_url_parameter_machine_id, machine_id);
}

void c_omaha_url_string_builder::append_parameter_user_id(c_url_string * url_string, unsigned __int64 user_id)
{
    url_string->append_parameter_qword(k_url_parameter_user_id, user_id);
}

void c_omaha_url_string_builder::append_parameter_share_id(c_url_string * url_string, unsigned __int64 share_id)
{
    url_string->append_parameter_qword(k_url_parameter_share_id, share_id);
}

void c_omaha_url_string_builder::append_parameter_share_ids(c_url_string * url_string, char const * share_ids)
{
    assert_tag_debug_untracked_jul_11_2011(845, url_string);
    assert_tag_debug_untracked_jul_11_2011(846, share_ids);
    url_string->append_parameter_string(k_url_parameter_share_ids, share_ids);
}

void c_omaha_url_string_builder::append_parameter_unique_id(c_url_string * url_string, unsigned __int64 unique_id)
{
    url_string->append_parameter_qword(k_url_parameter_unique_id, unique_id);
}

void c_omaha_url_string_builder::append_parameter_server_id(c_url_string * url_string, unsigned __int64 server_id)
{
    char server_id_string[65];
    _i64toa_s(server_id, server_id_string, NUMBEROF(server_id_string), 16);
    url_string->append_parameter_string(k_url_parameter_server_id, server_id_string);
}

void c_omaha_url_string_builder::append_parameter_consumable_id(c_url_string * url_string, unsigned long consumable_id)
{
    url_string->append_parameter_dword(k_url_parameter_consumable_id, consumable_id);
}

void c_omaha_url_string_builder::append_parameter_locale(c_url_string * url_string, char const * locale)
{
    url_string->append_parameter_string(k_url_parameter_locale, locale);
}

void c_omaha_url_string_builder::append_parameter_file_type(c_url_string * url_string, e_content_item_type file_type)
{
    url_string->append_parameter_long(k_url_parameter_file_type, file_type);
}

void c_omaha_url_string_builder::append_parameter_compressed_size(c_url_string * url_string, long compressed_size)
{
    url_string->append_parameter_long(k_url_parameter_compressed_size, compressed_size);
}

void c_omaha_url_string_builder::append_parameter_uncompressed_size(c_url_string * url_string, long uncompressed_size)
{
    url_string->append_parameter_long(k_url_parameter_uncompressed_size, uncompressed_size);
}

void c_omaha_url_string_builder::append_parameter_start_position(c_url_string * url_string, long start_position)
{
    url_string->append_parameter_long(k_url_parameter_start_position, start_position);
}

void c_omaha_url_string_builder::append_parameter_from_auto_queue(c_url_string * url_string, long from_auto_queue)
{
    url_string->append_parameter_long(k_url_parameter_from_auto_queue, from_auto_queue);
}

void c_omaha_url_string_builder::append_parameter_preview(c_url_string * url_string, long preview)
{
    url_string->append_parameter_long(k_url_parameter_preview, preview);
}

void c_omaha_url_string_builder::append_parameter_sort_criteria(c_url_string * url_string, s_online_file_search_query::e_sort_criteria sort_criteria)
{
    url_string->append_parameter_long(k_url_parameter_sort_criteria, sort_criteria);
}

void c_omaha_url_string_builder::append_parameter_author_filter(c_url_string * url_string, char const * author_filter)
{
    url_string->append_parameter_string_as_hex(k_url_parameter_author_filter, author_filter);
}

void c_omaha_url_string_builder::append_parameter_gamertag(c_url_string * url_string, char const * gamertag)
{
    url_string->append_parameter_string_as_hex(k_url_parameter_gamertag, gamertag);
}

void c_omaha_url_string_builder::append_parameter_tag(c_url_string * url_string, long tag_index, char const * tag_string)
{
    assert_tag_debug_untracked_jul_11_2011(971, url_string);
    assert_tag_debug_untracked_jul_11_2011(972, VALID_INDEX(tag_index, 10));
    assert_tag_debug_untracked_jul_11_2011(973, tag_string);
    char parameter_name[] = "taghex0";
    parameter_name[strlen(parameter_name) - 1] = static_cast<char>('0' + tag_index);
    url_string->append_parameter_string_as_hex(parameter_name, tag_string);
}

void c_omaha_url_string_builder::append_parameter_tag(c_url_string * url_string, char const * tag_string)
{
    assert_tag_debug_untracked_jul_11_2011(986, url_string);
    assert_tag_debug_untracked_jul_11_2011(987, tag_string);
    url_string->append_parameter_string_as_hex(k_url_parameter_tag, tag_string);
}

void c_omaha_url_string_builder::append_parameter_map_id(c_url_string * url_string, long map_id)
{
    url_string->append_parameter_long(k_url_parameter_map_id, map_id);
}

void c_omaha_url_string_builder::append_parameter_page(c_url_string * url_string, long page)
{
    url_string->append_parameter_long(k_url_parameter_page, page);
}

void c_omaha_url_string_builder::append_parameter_game_engine_type(c_url_string * url_string, long game_engine_type)
{
    url_string->append_parameter_long(k_url_parameter_game_engine_type, game_engine_type);
}

void c_omaha_url_string_builder::append_parameter_megalo_category(c_url_string * url_string, long megalo_category)
{
    url_string->append_parameter_long(k_url_parameter_megalo_category, megalo_category);
}

void c_omaha_url_string_builder::append_parameter_file_age(c_url_string * url_string, long file_age)
{
    url_string->append_parameter_long(k_url_parameter_file_age, file_age);
}

void c_omaha_url_string_builder::append_parameter_search_id(c_url_string * url_string, long search_id)
{
    url_string->append_parameter_long(k_url_parameter_search_id, search_id);
}

void c_omaha_url_string_builder::append_parameter_xuid_list_internal(c_url_string * url_string, long xuid_count, unsigned __int64 const * xuids)
{
    assert_tag_debug_untracked_jul_11_2011(1039, VALID_COUNT(xuid_count, k_number_of_controllers));
    for (long xuid_index = 0; xuid_index < xuid_count; xuid_index++)
    {
        if (xuid_index != 0)
        {
            url_string->append(",");
        }
        url_string->append_print(k_url_qword_parameter_token, xuids[xuid_index]);
    }
}

void c_omaha_url_string_builder::append_parameter_xuid_list(c_url_string * url_string, long xuid_count, unsigned __int64 const * xuids)
{
    url_string->append_parameter_name(k_url_parameter_xuid_list_id);
    append_parameter_xuid_list_internal(url_string, xuid_count, xuids);
}

void c_omaha_url_string_builder::append_parameter_arena_players(c_url_string * url_string, long xuid_count, unsigned __int64 const * xuids)
{
    assert_tag_debug_untracked_jul_11_2011(1070, VALID_COUNT(xuid_count, k_number_of_controllers));
    url_string->append_parameter_name(k_url_parameter_arena_players_id);
    append_parameter_xuid_list_internal(url_string, xuid_count, xuids);
}

void c_omaha_url_string_builder::append_parameter_arena_season(c_url_string * url_string, long arena_season)
{
    url_string->append_parameter_long(k_url_parameter_arena_season_id, arena_season);
}

void c_omaha_url_string_builder::append_parameter_arena_version(c_url_string * url_string, long arena_version)
{
    url_string->append_parameter_long(k_url_parameter_arena_version, arena_version);
}

void c_omaha_url_string_builder::append_parameter_game_region(c_url_string * url_string, e_region game_region)
{
    url_string->append_parameter_long(k_url_parameter_game_region, game_region);
}

void c_omaha_url_string_builder::append_parameter_debug(c_url_string * url_string, bool debug)
{
    url_string->append_parameter_string(k_url_parameter_debug, debug ? "1" : "0");
}

c_downloader_url::c_downloader_url(void) :
    m_service_type(_online_lsp_service_type_title_files),
    m_cachable_type(_cachable_type_no),
    m_untracked_cache_lifetime_seconds(k_default_untracked_cache_lifetime_seconds),
    m_request_type(_network_http_request_queue_type_required),
    m_automatic_retry_mode(_automatic_retry_mode_none)
{
}

c_downloader_url::c_downloader_url(char const * url) :
    m_url(url),
    m_service_type(_online_lsp_service_type_title_files),
    m_cachable_type(_cachable_type_no),
    m_untracked_cache_lifetime_seconds(k_default_untracked_cache_lifetime_seconds),
    m_request_type(_network_http_request_queue_type_required),
    m_automatic_retry_mode(_automatic_retry_mode_none)
{
}

void c_downloader_url::set(c_downloader_url const * url)
{
    m_url.set(url->get_string());
    m_cachable_type = url->m_cachable_type;
    m_untracked_cache_lifetime_seconds = url->get_untracked_cache_lifetime_seconds();
    m_service_type = url->get_service_type();
    m_request_type = url->get_request_type();
    m_automatic_retry_mode = url->get_automatic_retry_mode();
}

char const * c_downloader_url::get_string(void) const
{
    return m_url.get_string();
}

long c_downloader_url::get_untracked_cache_lifetime_seconds(void) const
{
    return m_untracked_cache_lifetime_seconds;
}

e_online_lsp_service_type c_downloader_url::get_service_type(void) const
{
    return m_service_type;
}

e_network_http_request_queue_type c_downloader_url::get_request_type(void) const
{
    return m_request_type;
}

e_automatic_retry_mode c_downloader_url::get_automatic_retry_mode(void) const
{
    return m_automatic_retry_mode;
}

bool c_downloader_url::download_status_is_success(e_download_status status) const
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1149, m_download_success_condition != _download_success_condition_none);
    switch (m_download_success_condition)
    {
    case _download_success_condition_succeeded:
        success = status == _http_download_status_succeeded;
        break;
    case _download_success_condition_succeeded_or_file_not_found:
        success = status == _http_download_status_succeeded || status == _http_download_status_failed_file_not_found;
        break;
    }
    return success;
}

void online_url_initialize(void)
{
    memset(&g_online_url, 0, sizeof(g_online_url));
}

void online_url_dispose(void)
{
    memset(&g_online_url, 0, sizeof(g_online_url));
}

void online_url_use_hopper_directory(char const * hopper_directory)
{
    c_static_string<64> new_hopper_directory(hopper_directory);
    if (!new_hopper_directory.is_equal(g_online_url.current_hopper_directory))
    {
        new_hopper_directory.copy_to(g_online_url.current_hopper_directory, NUMBEROF(g_online_url.current_hopper_directory));
    }
}

void online_url_use_user_override_hopper_directory(char const * hopper_directory)
{
    c_static_string<64> new_hopper_directory(hopper_directory);
    if (!new_hopper_directory.is_equal(g_online_url.current_user_override_hopper_directory))
    {
        new_hopper_directory.copy_to(g_online_url.current_user_override_hopper_directory, NUMBEROF(g_online_url.current_user_override_hopper_directory));
    }
}

void online_url_make_cache_key(c_downloader_url const * url, s_network_storage_cache_key * out_cache_key)
{
    c_static_string<256> url_string(url->get_string());
    c_url_string title_url_base;
    create_title_url_base(&title_url_base);
    if (url_string.starts_with(title_url_base.get_string()))
    {
        c_static_string<256> full_url(url->get_string());
        long title_url_base_length = strlen(title_url_base.get_string()) - 1;
        full_url.substring(title_url_base_length, url_string.length() - title_url_base_length, &url_string);
    }
    out_cache_key->set(url_string, c_static_string<256>::k_element_count);
}

void online_url_make_network_manifest(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("manifest_%03u.bin", k_network_manifest_version);
    initialize_downloader_url(url, _url_type_network_manifest);
}

c_url_string * c_downloader_url::get_url(void)
{
    return &m_url;
}

void online_url_make_dlc_map_manifest(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("dlc_map_manifest.bin");
    initialize_downloader_url(url, _url_type_dlc_map_manifest);
}

void online_url_make_network_map_signatures(c_downloader_url * url)
{
    e_language language = levels_get_disk_language();
    assert_tag_debug_untracked_jul_11_2011(1256, language != _language_invalid);
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/rsa_manifest.bin", get_language_suffix(language, false));
    initialize_downloader_url(url, _url_type_network_map_signatures);
}

void online_url_make_network_configuration(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("network_configuration_%03u.bin", k_network_configuration_file_version);
    initialize_downloader_url(url, _url_type_network_configuration);
}

void online_url_make_message_of_the_day(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/motd.bin", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_message_of_the_day);
}

void online_url_make_message_of_the_day_image(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/motd_image.jpg", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_message_of_the_day_image);
}

void online_url_make_global_nag_message(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/dynamic_global_nag.bin", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_global_nag_message);
}

void online_url_make_global_nag_message_image(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/dynamic_global_nag_image.jpg", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_global_nag_message_image);
}

void online_url_make_user_nag_message(c_downloader_url * url, long nag_message_index)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/user_nag_%05d.bin", get_current_language_suffix(false), nag_message_index);
    initialize_downloader_url(url, _url_type_user_nag_message);
}

void online_url_make_user_nag_message_image(c_downloader_url * url, long nag_message_index)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/user_nag_image_%05d.jpg", get_current_language_suffix(false), nag_message_index);
    initialize_downloader_url(url, _url_type_user_nag_message_image);
}

void online_url_make_predefined_queries_file(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/file_predefined_queries.bin", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_predefined_queries_file);
}

void online_url_make_megalo_categories_file(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/file_megalo_categories.bin", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_megalo_categories_file);
}

void online_url_make_matchmaking_hopper(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("matchmaking_hopper_%03u.bin", k_matchmaking_hopper_file_version);
    initialize_downloader_url(url, _url_type_matchmaking_hopper);
}

void online_url_make_matchmaking_hopper_bitmap_file(c_downloader_url * url, unsigned short hopper_identifier)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%05u/images/hopper.jpg", hopper_identifier & 0xFFFF);
    initialize_downloader_url(url, _url_type_matchmaking_hopper_bitmap_file);
}

void online_url_make_matchmaking_histogram(c_downloader_url * url, unsigned short hopper_identifier)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%05u/images/hopper_histogram.jpg", hopper_identifier & 0xFFFF);
    initialize_downloader_url(url, _url_type_matchmaking_histogram);
}

void online_url_make_matchmaking_descriptions(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/matchmaking_hopper_descriptions_%03u.bin", get_current_language_suffix(false), k_matchmaking_descriptions_file_version);
    initialize_downloader_url(url, _url_type_matchmaking_descriptions);
}

void online_url_make_matchmaking_tips(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/matchmaking_tips.bin", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_matchmaking_tips);
}

void online_url_make_matchmaking_statistics(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("dynamic_pres_hopper_statistics.bin");
    initialize_downloader_url(url, _url_type_matchmaking_statistics);
}

void online_url_make_matchmaking_nightmap(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("dynamic_matchmaking_nightmap.jpg");
    initialize_downloader_url(url, _url_type_matchmaking_nightmap);
}

void online_url_make_matchmaking_gameset(c_downloader_url * url, unsigned short hopper_identifier)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%05u/game_set_%03u.bin", hopper_identifier & 0xFFFF, k_matchmaking_gameset_file_version);
    initialize_downloader_url(url, _url_type_matchmaking_gameset);
}

void online_url_make_matchmaking_game_variant(c_downloader_url * url, unsigned short hopper_identifier, char const * variant_name)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%05u/%s_%03u.bin", hopper_identifier & 0xFFFF, variant_name, k_matchmaking_game_variant_file_version);
    initialize_downloader_url(url, _url_type_matchmaking_game_variant);
}

void online_url_make_matchmaking_map_variant(c_downloader_url * url, unsigned short hopper_identifier, char const * variant_name)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%05u/map_variants/%s_%03u.bin", hopper_identifier & 0xFFFF, variant_name, k_matchmaking_map_variant_file_version);
    initialize_downloader_url(url, _url_type_matchmaking_map_variant);
}

void online_url_make_matchmaking_banhammer_message(c_downloader_url * url)
{
    create_title_url_base(url->get_url());
    url->get_url()->append_print("%s/matchmaking_banhammer_messages.bin", get_current_language_suffix(false));
    initialize_downloader_url(url, _url_type_matchmaking_banhammer_message);
}

void online_url_make_machine_file(c_downloader_url * url, unsigned __int64 machine_id)
{
    create_machine_url_base(url->get_url(), machine_id);
    url->get_url()->append("machine.bin");
    initialize_downloader_url(url, _url_type_machine_file);
}

void online_url_make_user_file(c_downloader_url * url, unsigned __int64 user_id)
{
    create_user_url_base(url->get_url(), user_id);
    url->get_url()->append("user.bin");
    initialize_downloader_url(url, _url_type_user_file);
}

void online_url_make_matchmaking_user_recent_players(c_downloader_url * url, unsigned __int64 user_id)
{
    create_user_url_base(url->get_url(), user_id);
    url->get_url()->append_print("recent_players.bin");
    initialize_downloader_url(url, _url_type_matchmaking_user_recent_players);
}

void online_url_make_user_service_record(c_downloader_url * url, unsigned __int64 user_id)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/UserGetServiceRecord.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_share_id(url->get_url(), user_id);
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    initialize_downloader_url(url, _url_type_user_service_record);
}

void online_url_make_update_machine_network_stats(c_downloader_url * url)
{
    url->get_url()->print("/gameapi_omaha/MachineUpdateNetworkStats.ashx");
    initialize_downloader_url(url, _url_type_update_machine_network_stats);
}

void online_url_make_upload_saved_screenshot(c_downloader_url * url)
{
    url->get_url()->print("/gameapi_omaha/FilesUploadBlind.ashx");
    initialize_downloader_url(url, _url_type_upload_saved_screenshot);
}

void online_url_make_bnet_subscription_get_details(c_downloader_url * url, unsigned __int64 user_id, e_region region, char const * locale, bool debug)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/UserGetBnetSubscription.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    c_omaha_url_string_builder::append_parameter_locale(url->get_url(), locale);
    c_omaha_url_string_builder::append_parameter_game_region(url->get_url(), region);
    c_omaha_url_string_builder::append_parameter_debug(url->get_url(), debug);
    initialize_downloader_url(url, _url_type_bnet_subscription_get_details);
}

void online_url_make_bnet_consume_begin(c_downloader_url * url, unsigned __int64 user_id, unsigned long consumable_id)
{
    url->get_url()->print("/gameapi_omaha/UserBeginConsume.ashx");
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    c_omaha_url_string_builder::append_parameter_consumable_id(url->get_url(), consumable_id);
    initialize_downloader_url(url, _url_type_bnet_consume_begin);
}

void online_url_make_bnet_consume_complete(c_downloader_url * url, unsigned __int64 user_id, unsigned long consumable_id)
{
    url->get_url()->print("/gameapi_omaha/UserCompleteConsume.ashx");
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    c_omaha_url_string_builder::append_parameter_consumable_id(url->get_url(), consumable_id);
    initialize_downloader_url(url, _url_type_bnet_consume_complete);
}

void online_url_make_shared_files_stage_for_download(c_downloader_url * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, long start_position, long from_auto_queue, long preview)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/FilesStageForDownload.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url->get_url(), share_id);
    c_omaha_url_string_builder::append_parameter_server_id(url->get_url(), server_id);
    c_omaha_url_string_builder::append_parameter_start_position(url->get_url(), start_position);
    c_omaha_url_string_builder::append_parameter_from_auto_queue(url->get_url(), from_auto_queue);
    c_omaha_url_string_builder::append_parameter_preview(url->get_url(), preview);
    initialize_downloader_url(url, _url_type_shared_files_stage_for_download);
}

void online_url_make_presence_heartbeat(c_downloader_url * url)
{
    url->get_url()->print("/ReachPresenceApi/heartbeat.ashx");
    initialize_downloader_url(url, _url_type_presence_heartbeat);
}

void online_url_make_presence_query(c_downloader_url * url)
{
    url->get_url()->print("/ReachPresenceApi/query.ashx");
    initialize_downloader_url(url, _url_type_presence_query);
}

void online_url_make_user_reward_sync(c_downloader_url * url, unsigned __int64 user_id, bool get_daily_challenges)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/UserUpdateRewards.ashx");
    url->get_url()->append_parameter_long("getDailyChallenges", get_daily_challenges ? 1 : 0);
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    initialize_downloader_url(url, _url_type_user_reward_sync);
}

void online_url_make_arena_game_results(c_downloader_url * url)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/ArenaUpdateGameResults.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    initialize_downloader_url(url, _url_type_arena_game_results);
}

void online_url_make_arena_current_season_statistics(c_downloader_url * url, long xuid_count, unsigned __int64 const * xuids, long arena_version)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/ArenaGetSeasonStats.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_arena_players(url->get_url(), xuid_count, xuids);
    c_omaha_url_string_builder::append_parameter_arena_version(url->get_url(), arena_version);
    initialize_downloader_url(url, _url_type_arena_current_season_statistics);
}

void online_url_make_arena_previous_season_statistics(c_downloader_url * url, long xuid_count, unsigned __int64 const * xuids, long arena_season)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/ArenaGetLastSeasonStats.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_arena_players(url->get_url(), xuid_count, xuids);
    c_omaha_url_string_builder::append_parameter_arena_season(url->get_url(), arena_season);
    initialize_downloader_url(url, _url_type_arena_previous_season_statistics);
}

void online_url_make_whitelist(c_downloader_url * url, long xuid_count, unsigned __int64 const * xuids)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/CheckWhitelist.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_xuid_list(url->get_url(), xuid_count, xuids);
    initialize_downloader_url(url, _url_type_whitelist);
}

void online_url_make_dlc_map_bitmap_file(c_downloader_url * url, char const * filename)
{
    assert_tag_debug_untracked_jul_11_2011(1722, url);
    assert_tag_debug_untracked_jul_11_2011(1723, filename);
    create_title_url_base(url->get_url());
    url->get_url()->append_print("dlc/%s", filename);
    initialize_downloader_url(url, _url_type_dlc_map_bitmap_file);
}

void online_url_make_signing_request(c_downloader_url * url, unsigned __int64 user_id)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->get_url()->print("/gameapi_omaha/SignBuffer.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url->get_url(), machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url->get_url(), user_id);
    initialize_downloader_url(url, _url_type_signing_request);
}

void online_url_make_shared_files_get_catalog(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, char const * locale)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetCatalog.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id);
    c_omaha_url_string_builder::append_parameter_locale(url, locale);
}

void online_url_make_shared_files_get_catalog_summaries(c_url_string * url, unsigned __int64 user_id, unsigned __int64 const * share_xuids, long share_xuid_count)
{
    assert_tag_debug_untracked_jul_11_2011(1773, url);
    assert_tag_debug_untracked_jul_11_2011(1774, share_xuids);
    assert_tag_debug_untracked_jul_11_2011(1775, share_xuid_count);
    c_static_string<128> share_ids;
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetCatalogInfo.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, user_id);
    for (long share_index = 0; share_index < share_xuid_count; share_index++)
    {
        share_ids.append_print("%016I64x", share_xuids[share_index]);
        if (share_index < share_xuid_count - 1)
        {
            share_ids.append(",");
        }
    }
    c_omaha_url_string_builder::append_parameter_share_ids(url, share_ids.get_string());
}

void online_url_make_shared_files_delete(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesDelete.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id);
    c_omaha_url_string_builder::append_parameter_server_id(url, server_id);
}

void online_url_make_shared_files_new_upload(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 unique_id, e_content_item_type file_type, long uncompressed_size, long compressed_size)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesNewUpload.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id);
    c_omaha_url_string_builder::append_parameter_unique_id(url, unique_id);
    c_omaha_url_string_builder::append_parameter_file_type(url, file_type);
    c_omaha_url_string_builder::append_parameter_uncompressed_size(url, uncompressed_size);
    c_omaha_url_string_builder::append_parameter_compressed_size(url, compressed_size);
}

void online_url_make_shared_files_get_upload_progress(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id)
{
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetUploadProgress.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id);
    c_omaha_url_string_builder::append_parameter_server_id(url, server_id);
}

void online_url_make_shared_files_upload(c_url_string * url)
{
    url->print("/gameapi_omaha/FilesUpload.ashx");
}

void online_url_make_shared_files_resume_download(c_url_string * url)
{
    url->print("/gameapi_omaha/FilesResumeDownload.ashx");
}

void online_url_make_shared_files_get_search_summary(c_url_string * url, unsigned __int64 user_id, s_online_file_search_query const * search_query)
{
    assert_tag_debug_untracked_jul_11_2011(1885, url);
    assert_tag_debug_untracked_jul_11_2011(1886, search_query);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetSearchCount.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, user_id);
    append_search_query_parameters(url, search_query);
}

void online_url_make_shared_files_get_search_results(c_url_string * url, unsigned __int64 user_id, s_online_file_search_query const * search_query, long page, char const * locale)
{
    assert_tag_debug_untracked_jul_11_2011(1906, url);
    assert_tag_debug_untracked_jul_11_2011(1907, search_query);
    assert_tag_debug_untracked_jul_11_2011(1908, page >= 0);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetSearch.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_page(url, page);
    c_omaha_url_string_builder::append_parameter_locale(url, locale);
    append_search_query_parameters(url, search_query);
}

void online_url_make_shared_files_tag(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, s_online_file_tag const * tag)
{
    assert_tag_debug_untracked_jul_11_2011(1930, url);
    assert_tag_debug_untracked_jul_11_2011(1931, tag);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesTagItem.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id != 0 ? share_id : user_id);
    c_omaha_url_string_builder::append_parameter_server_id(url, server_id);
    c_omaha_url_string_builder::append_parameter_tag(url, tag->value);
}

void online_url_make_shared_files_get_details(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, char const * locale)
{
    assert_tag_debug_untracked_jul_11_2011(1952, url);
    assert_tag_debug_untracked_jul_11_2011(1953, locale);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetDetails.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id);
    c_omaha_url_string_builder::append_parameter_server_id(url, server_id);
    c_omaha_url_string_builder::append_parameter_locale(url, locale);
}

void online_url_make_shared_files_get_predefined_search_summary(c_url_string * url, unsigned __int64 user_id, long search_id)
{
    assert_tag_debug_untracked_jul_11_2011(1972, url);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetPredefinedCount.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_search_id(url, search_id);
}

void online_url_make_shared_files_get_predefined_search_results(c_url_string * url, unsigned __int64 user_id, long search_id, e_content_item_category category, long page, char const * locale)
{
    assert_tag_debug_untracked_jul_11_2011(1993, url);
    assert_tag_debug_untracked_jul_11_2011(1994, page >= 0);
    assert_tag_debug_untracked_jul_11_2011(1995, locale);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetPredefinedQuery.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_search_id(url, search_id);
    e_content_item_type file_type = k_content_item_type_none;
    switch (category)
    {
    case _content_item_category_screenshot:
        file_type = _content_item_type_screenshot;
        break;
    case _content_item_category_film:
        file_type = _content_item_type_film;
        break;
    case _content_item_category_map_variant:
        file_type = _content_item_type_map_variant;
        break;
    case _content_item_category_game_variant:
        file_type = _content_item_type_game_variant;
        break;
    }
    if (file_type != k_content_item_type_none)
    {
        c_omaha_url_string_builder::append_parameter_file_type(url, file_type);
    }
    c_omaha_url_string_builder::append_parameter_page(url, page);
    c_omaha_url_string_builder::append_parameter_locale(url, locale);
}

void online_url_make_shared_files_post_recommendation(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id)
{
    assert_tag_debug_untracked_jul_11_2011(2042, url);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesReccomend.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id != 0 ? share_id : user_id);
    c_omaha_url_string_builder::append_parameter_server_id(url, server_id);
}

void online_url_make_shared_files_get_recommendations(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id)
{
    assert_tag_debug_untracked_jul_11_2011(2060, url);
    unsigned __int64 machine_id;
    transport_secure_address_get_local_secure_machine_id(&machine_id);
    url->print("/gameapi_omaha/FilesGetReccomendation.ashx");
    c_omaha_url_string_builder::append_parameter_machine_id(url, machine_id);
    c_omaha_url_string_builder::append_parameter_user_id(url, user_id);
    c_omaha_url_string_builder::append_parameter_share_id(url, share_id != 0 ? share_id : user_id);
}

void online_url_make_user_update_image(c_url_string * url)
{
    assert_tag_debug_untracked_jul_11_2011(2075, url);
    url->print("/gameapi_omaha/UserUpdateImage.ashx");
}

void online_url_make_title_storage(c_url_string * url)
{
    url->print("/storage/title/%08x/", k_online_title_id);
}

/* ---------- private code */

void create_title_url_base(c_url_string * url)
{
    char hopper_directory[256];
    make_hopper_network_directory(hopper_directory, NUMBEROF(hopper_directory), '/');
    url->print("/storage/title/%08x/%s/", k_online_title_id, hopper_directory);
}

void create_user_url_base(c_url_string * url, unsigned __int64 user_id)
{
    unsigned char xuid_byte0 = reinterpret_cast<unsigned char const *>(&user_id)[7];
    unsigned char xuid_byte1 = reinterpret_cast<unsigned char const *>(&user_id)[6];
    url->print("/storage/user/%08x/%1X/%1X/%02X/%016I64X/", k_online_title_id, xuid_byte0 >> 4, xuid_byte0 & 0xF, xuid_byte1, user_id);
}

void create_machine_url_base(c_url_string * url, unsigned __int64 machine_id)
{
    unsigned char xuid_byte0 = reinterpret_cast<unsigned char const *>(&machine_id)[7];
    unsigned char xuid_byte1 = reinterpret_cast<unsigned char const *>(&machine_id)[6];
    url->print("/storage/machine/%08x/%1X/%1X/%02X/%016I64X/", k_online_title_id, xuid_byte0 >> 4, xuid_byte0 & 0xF, xuid_byte1, machine_id);
}

void make_hopper_network_directory(char * hopper_network_directory, long length, char separator)
{
    if (g_online_url.current_hopper_directory[0])
    {
        strncpy_s(hopper_network_directory, length, g_online_url.current_hopper_directory, NUMBEROF(g_online_url.current_hopper_directory));
    }
    else if (g_online_url.current_user_override_hopper_directory[0])
    {
        strncpy_s(hopper_network_directory, length, g_online_url.current_user_override_hopper_directory, NUMBEROF(g_online_url.current_user_override_hopper_directory));
    }
    else
    {
        strncpy_s(hopper_network_directory, length, "default_hoppers", strlen("default_hoppers") + 1);
    }
}

void initialize_downloader_url(c_downloader_url * url, e_url_type url_type)
{
    s_url_type_description const * description = &k_url_type_descriptions[url_type];
    url->set_cachable(description->cachable_type);
    url->set_request_type(description->request_type);
    url->set_service_type(description->service_type);
    url->set_untracked_cache_lifetime_seconds(description->untracked_cache_lifetime_seconds);
    url->set_automatic_retry_mode(description->automatic_retry_mode);
    url->set_download_success_condition(description->download_success_condition);
}

void c_downloader_url::set_cachable(e_cachable_type value)
{
    m_cachable_type = value;
}

void c_downloader_url::set_untracked_cache_lifetime_seconds(long value)
{
    m_untracked_cache_lifetime_seconds = value;
}

void c_downloader_url::set_service_type(e_online_lsp_service_type value)
{
    m_service_type = value;
}

void c_downloader_url::set_request_type(e_network_http_request_queue_type value)
{
    m_request_type = value;
}

void c_downloader_url::set_automatic_retry_mode(e_automatic_retry_mode value)
{
    m_automatic_retry_mode = value;
}

void c_downloader_url::set_download_success_condition(e_download_success_condition value)
{
    m_download_success_condition = value;
}

void append_search_query_parameters(c_url_string * url, s_online_file_search_query const * search_query)
{
    bool is_gamertag_search = csstrnlen(search_query->gamertag, NUMBEROF(search_query->gamertag)) != 0 && !search_query->filter_by_author;
    if (is_gamertag_search)
    {
        if (csstrnlen(search_query->gamertag, NUMBEROF(search_query->gamertag)) != 0)
        {
            c_omaha_url_string_builder::append_parameter_gamertag(url, search_query->gamertag);
        }
    }
    else
    {
        bool can_filter_by_engine_type = search_query->file_type != _content_item_type_map_variant;
        bool can_filter_by_megalo_category = can_filter_by_engine_type && search_query->game_engine_type == _game_engine_type_custom;
        bool can_filter_by_map_id = search_query->file_type != _content_item_type_game_variant;
        if (search_query->file_type != k_content_item_type_none)
        {
            c_omaha_url_string_builder::append_parameter_file_type(url, search_query->file_type);
        }
        if (csstrnlen(search_query->gamertag, NUMBEROF(search_query->gamertag)) != 0)
        {
            c_omaha_url_string_builder::append_parameter_author_filter(url, search_query->gamertag);
        }
        if (search_query->map_id != k_map_id_none && can_filter_by_map_id)
        {
            c_omaha_url_string_builder::append_parameter_map_id(url, search_query->map_id);
        }
        if (search_query->game_engine_type != _game_engine_type_none && can_filter_by_engine_type)
        {
            c_omaha_url_string_builder::append_parameter_game_engine_type(url, search_query->game_engine_type);
        }
        if (search_query->megalo_category_index != NONE && can_filter_by_megalo_category)
        {
            c_omaha_url_string_builder::append_parameter_megalo_category(url, search_query->megalo_category_index);
        }
        if (search_query->age != s_online_file_search_query::_age_all)
        {
            c_omaha_url_string_builder::append_parameter_file_age(url, search_query->age);
        }
        if (search_query->sort_criteria != s_online_file_search_query::_sort_criteria_default)
        {
            c_omaha_url_string_builder::append_parameter_sort_criteria(url, search_query->sort_criteria);
        }
        append_tag_parameters(url, &search_query->tag_set);
    }
}

void append_tag_parameters(c_url_string * url, s_online_file_tag_set const * tag_set)
{
    for (long tag_index = 0; tag_index < s_online_file_tag_set::k_max_tag_count; tag_index++)
    {
        char const * tag_string = tag_set->tags[tag_index].value;
        if (csstrnlen(tag_string, k_online_file_tag_length) != 0)
        {
            c_omaha_url_string_builder::append_parameter_tag(url, tag_index, tag_string);
        }
        else
        {
            break;
        }
    }
}
