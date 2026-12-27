#pragma once
#ifndef __ONLINE_URL_H__
#define __ONLINE_URL_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\language.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\logic\storage\network_http_request_queue.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum e_online_lsp_service_type;

enum e_download_success_condition
{
    _download_success_condition_none = 0,
    _download_success_condition_succeeded,
    _download_success_condition_succeeded_or_file_not_found,
    k_download_success_condition_count
};

enum e_url_type
{
    _url_type_network_manifest = 0,
    _url_type_dlc_map_manifest,
    _url_type_network_map_signatures,
    _url_type_network_configuration,
    _url_type_message_of_the_day,
    _url_type_message_of_the_day_image,
    _url_type_global_nag_message,
    _url_type_global_nag_message_image,
    _url_type_user_nag_message,
    _url_type_user_nag_message_image,
    _url_type_matchmaking_hopper,
    _url_type_matchmaking_descriptions,
    _url_type_matchmaking_tips,
    _url_type_matchmaking_statistics,
    _url_type_matchmaking_nightmap,
    _url_type_matchmaking_histogram,
    _url_type_matchmaking_gameset,
    _url_type_matchmaking_game_variant,
    _url_type_matchmaking_map_variant,
    _url_type_machine_file,
    _url_type_matchmaking_banhammer_message,
    _url_type_user_file,
    _url_type_matchmaking_user_recent_players,
    _url_type_user_service_record,
    _url_type_update_machine_network_stats,
    _url_type_upload_saved_screenshot,
    _url_type_bnet_subscription_get_details,
    _url_type_bnet_consume_begin,
    _url_type_bnet_consume_complete,
    _url_type_shared_files_stage_for_download,
    _url_type_presence_heartbeat,
    _url_type_presence_query,
    _url_type_user_reward_sync,
    _url_type_predefined_queries_file,
    _url_type_megalo_categories_file,
    _url_type_arena_game_results,
    _url_type_arena_current_season_statistics,
    _url_type_arena_previous_season_statistics,
    _url_type_whitelist,
    _url_type_matchmaking_hopper_bitmap_file,
    _url_type_dlc_map_bitmap_file,
    _url_type_signing_request,
    k_url_type_count
};

enum
{
    k_online_title_id = 0x4D53085B,
    k_network_manifest_version = 1,
    k_network_configuration_file_version = 241,
    k_matchmaking_hopper_file_version = 27,
    k_matchmaking_descriptions_file_version = 3,
    k_matchmaking_gameset_file_version = 15,
    k_matchmaking_game_variant_file_version = 54,
    k_matchmaking_map_variant_file_version = 31,
    k_seconds_per_hour = 3600,
    k_seconds_per_day = 86400,
    k_default_untracked_cache_lifetime_seconds = 600
};

/* ---------- definitions */

struct s_network_storage_cache_key;

class c_url_string :
    public c_static_string<256>
{
public:
    c_url_string(void);
    c_url_string(char const * string);
    void append_parameter_string(char const * name, char const * value);
    void append_parameter_string_as_hex(char const * name, char const * value);
    void append_parameter_qword(char const * name, unsigned __int64 value);
    void append_parameter_long(char const * name, long value);
    void append_parameter_dword(char const * name, unsigned long value);
    void append_parameter_name(char const * name);

private:
    void append_start_parameter_list_token_if_needed(void);
    bool start_parameter_list_token_exists(void);
    void append_start_parameter_list_token(void);
    void append_next_parameter_token(void);
};

class c_omaha_url_string_builder
{
public:
    static void append_parameter_machine_id(c_url_string * url_string, unsigned __int64 machine_id);
    static void append_parameter_user_id(c_url_string * url_string, unsigned __int64 user_id);
    static void append_parameter_share_id(c_url_string * url_string, unsigned __int64 share_id);
    static void append_parameter_share_ids(c_url_string * url_string, char const * share_ids);
    static void append_parameter_unique_id(c_url_string * url_string, unsigned __int64 unique_id);
    static void append_parameter_server_id(c_url_string * url_string, unsigned __int64 server_id);
    static void append_parameter_consumable_id(c_url_string * url_string, unsigned long consumable_id);
    static void append_parameter_locale(c_url_string * url_string, char const * locale);
    static void append_parameter_file_type(c_url_string * url_string, e_content_item_type file_type);
    static void append_parameter_compressed_size(c_url_string * url_string, long compressed_size);
    static void append_parameter_uncompressed_size(c_url_string * url_string, long uncompressed_size);
    static void append_parameter_start_position(c_url_string * url_string, long start_position);
    static void append_parameter_from_auto_queue(c_url_string * url_string, long from_auto_queue);
    static void append_parameter_preview(c_url_string * url_string, long preview);
    static void append_parameter_sort_criteria(c_url_string * url_string, s_online_file_search_query::e_sort_criteria sort_criteria);
    static void append_parameter_author_filter(c_url_string * url_string, char const * author_filter);
    static void append_parameter_gamertag(c_url_string * url_string, char const * gamertag);
    static void append_parameter_tag(c_url_string * url_string, long tag_index, char const * tag_string);
    static void append_parameter_tag(c_url_string * url_string, char const * tag_string);
    static void append_parameter_map_id(c_url_string * url_string, long map_id);
    static void append_parameter_page(c_url_string * url_string, long page);
    static void append_parameter_game_engine_type(c_url_string * url_string, long game_engine_type);
    static void append_parameter_megalo_category(c_url_string * url_string, long megalo_category);
    static void append_parameter_file_age(c_url_string * url_string, long file_age);
    static void append_parameter_search_id(c_url_string * url_string, long search_id);
    static void append_parameter_xuid_list(c_url_string * url_string, long xuid_count, unsigned __int64 const * xuids);
    static void append_parameter_arena_players(c_url_string * url_string, long xuid_count, unsigned __int64 const * xuids);
    static void append_parameter_arena_season(c_url_string * url_string, long arena_season);
    static void append_parameter_arena_version(c_url_string * url_string, long arena_version);
    static void append_parameter_game_region(c_url_string * url_string, e_region game_region);
    static void append_parameter_debug(c_url_string * url_string, bool debug);

private:
    static void append_parameter_xuid_list_internal(c_url_string * url_string, long xuid_count, unsigned __int64 const * xuids);
};

class c_downloader_url
{
public:
    enum e_cachable_type
    {
        _cachable_type_no = 0,
        _cachable_type_on_success,
        _cachable_type_on_success_and_failure
    };

    c_downloader_url(void);
    c_downloader_url(char const * url);
    void set(c_downloader_url const * url);
    bool is_equal(c_downloader_url const * other) const;
    char const * get_string(void) const;
    long get_untracked_cache_lifetime_seconds(void) const;
    e_online_lsp_service_type get_service_type(void) const;
    e_network_http_request_queue_type get_request_type(void) const;
    e_automatic_retry_mode get_automatic_retry_mode(void) const;
    bool download_status_is_success(e_download_status status) const;
    c_url_string * get_url(void);
    void set_cachable(e_cachable_type value);
    void set_untracked_cache_lifetime_seconds(long value);
    void set_service_type(e_online_lsp_service_type value);
    void set_request_type(e_network_http_request_queue_type value);
    void set_automatic_retry_mode(e_automatic_retry_mode value);
    void set_download_success_condition(e_download_success_condition value);

private:
    c_url_string m_url; // 0x000
    e_online_lsp_service_type m_service_type; // 0x100
    e_cachable_type m_cachable_type; // 0x104
    long m_untracked_cache_lifetime_seconds; // 0x108
    e_network_http_request_queue_type m_request_type; // 0x10C
    e_automatic_retry_mode m_automatic_retry_mode; // 0x110
    e_download_success_condition m_download_success_condition; // 0x114
};

struct s_url_type_description
{
    e_online_lsp_service_type service_type; // 0x00
    c_downloader_url::e_cachable_type cachable_type; // 0x04
    long untracked_cache_lifetime_seconds; // 0x08
    e_network_http_request_queue_type request_type; // 0x0C
    e_automatic_retry_mode automatic_retry_mode; // 0x10
    e_download_success_condition download_success_condition; // 0x14
};

struct s_online_url_globals
{
    char current_hopper_directory[64]; // 0x00
    char current_user_override_hopper_directory[64]; // 0x40
};

/* ---------- prototypes */

extern void online_url_use_user_override_hopper_directory(char const * override_directory);

extern void online_url_initialize(void);
extern void online_url_dispose(void);
extern void online_url_use_hopper_directory(char const * hopper_directory);
extern void online_url_make_cache_key(c_downloader_url const * url, s_network_storage_cache_key * out_cache_key);
extern void online_url_make_network_manifest(c_downloader_url * url);
extern void online_url_make_dlc_map_manifest(c_downloader_url * url);
extern void online_url_make_network_map_signatures(c_downloader_url * url);
extern void online_url_make_network_configuration(c_downloader_url * url);
extern void online_url_make_message_of_the_day(c_downloader_url * url);
extern void online_url_make_message_of_the_day_image(c_downloader_url * url);
extern void online_url_make_global_nag_message(c_downloader_url * url);
extern void online_url_make_global_nag_message_image(c_downloader_url * url);
extern void online_url_make_user_nag_message(c_downloader_url * url, long nag_message_index);
extern void online_url_make_user_nag_message_image(c_downloader_url * url, long nag_message_index);
extern void online_url_make_predefined_queries_file(c_downloader_url * url);
extern void online_url_make_megalo_categories_file(c_downloader_url * url);
extern void online_url_make_matchmaking_hopper(c_downloader_url * url);
extern void online_url_make_matchmaking_hopper_bitmap_file(c_downloader_url * url, unsigned short hopper_identifier);
extern void online_url_make_matchmaking_histogram(c_downloader_url * url, unsigned short hopper_identifier);
extern void online_url_make_matchmaking_descriptions(c_downloader_url * url);
extern void online_url_make_matchmaking_tips(c_downloader_url * url);
extern void online_url_make_matchmaking_statistics(c_downloader_url * url);
extern void online_url_make_matchmaking_nightmap(c_downloader_url * url);
extern void online_url_make_matchmaking_gameset(c_downloader_url * url, unsigned short hopper_identifier);
extern void online_url_make_matchmaking_game_variant(c_downloader_url * url, unsigned short hopper_identifier, char const * variant_name);
extern void online_url_make_matchmaking_map_variant(c_downloader_url * url, unsigned short hopper_identifier, char const * variant_name);
extern void online_url_make_matchmaking_banhammer_message(c_downloader_url * url);
extern void online_url_make_machine_file(c_downloader_url * url, unsigned __int64 machine_id);
extern void online_url_make_user_file(c_downloader_url * url, unsigned __int64 user_id);
extern void online_url_make_matchmaking_user_recent_players(c_downloader_url * url, unsigned __int64 user_id);
extern void online_url_make_user_service_record(c_downloader_url * url, unsigned __int64 user_id);
extern void online_url_make_update_machine_network_stats(c_downloader_url * url);
extern void online_url_make_upload_saved_screenshot(c_downloader_url * url);
extern void online_url_make_bnet_subscription_get_details(c_downloader_url * url, unsigned __int64 user_id, e_region region, char const * locale, bool debug);
extern void online_url_make_bnet_consume_begin(c_downloader_url * url, unsigned __int64 user_id, unsigned long consumable_id);
extern void online_url_make_bnet_consume_complete(c_downloader_url * url, unsigned __int64 user_id, unsigned long consumable_id);
extern void online_url_make_shared_files_stage_for_download(c_downloader_url * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, long start_position, long from_auto_queue, long preview);
extern void online_url_make_presence_heartbeat(c_downloader_url * url);
extern void online_url_make_presence_query(c_downloader_url * url);
extern void online_url_make_user_reward_sync(c_downloader_url * url, unsigned __int64 user_id, bool get_daily_challenges);
extern void online_url_make_arena_game_results(c_downloader_url * url);
extern void online_url_make_arena_current_season_statistics(c_downloader_url * url, long xuid_count, unsigned __int64 const * xuids, long arena_version);
extern void online_url_make_arena_previous_season_statistics(c_downloader_url * url, long xuid_count, unsigned __int64 const * xuids, long arena_season);
extern void online_url_make_whitelist(c_downloader_url * url, long xuid_count, unsigned __int64 const * xuids);
extern void online_url_make_dlc_map_bitmap_file(c_downloader_url * url, char const * filename);
extern void online_url_make_signing_request(c_downloader_url * url, unsigned __int64 user_id);
extern void online_url_make_shared_files_get_catalog(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, char const * locale);
extern void online_url_make_shared_files_get_catalog_summaries(c_url_string * url, unsigned __int64 user_id, unsigned __int64 const * share_xuids, long share_xuid_count);
extern void online_url_make_shared_files_delete(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id);
extern void online_url_make_shared_files_new_upload(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 unique_id, e_content_item_type file_type, long uncompressed_size, long compressed_size);
extern void online_url_make_shared_files_get_upload_progress(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id);
extern void online_url_make_shared_files_upload(c_url_string * url);
extern void online_url_make_shared_files_resume_download(c_url_string * url);
extern void online_url_make_shared_files_get_search_summary(c_url_string * url, unsigned __int64 user_id, s_online_file_search_query const * search_query);
extern void online_url_make_shared_files_get_search_results(c_url_string * url, unsigned __int64 user_id, s_online_file_search_query const * search_query, long page, char const * locale);
extern void online_url_make_shared_files_tag(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, s_online_file_tag const * tag);
extern void online_url_make_shared_files_get_details(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, char const * locale);
extern void online_url_make_shared_files_get_predefined_search_summary(c_url_string * url, unsigned __int64 user_id, long search_id);
extern void online_url_make_shared_files_get_predefined_search_results(c_url_string * url, unsigned __int64 user_id, long search_id, e_content_item_category category, long page, char const * locale);
extern void online_url_make_shared_files_post_recommendation(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id);
extern void online_url_make_shared_files_get_recommendations(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id);
extern void online_url_make_user_update_image(c_url_string * url);
extern void online_url_make_title_storage(c_url_string * url);
extern void create_title_url_base(c_url_string * url);
extern void create_user_url_base(c_url_string * url, unsigned __int64 user_id);
extern void create_machine_url_base(c_url_string * url, unsigned __int64 machine_id);
extern void make_hopper_network_directory(char * hopper_network_directory, long length, char separator);
extern void initialize_downloader_url(c_downloader_url * url, e_url_type url_type);
extern void append_search_query_parameters(c_url_string * url, s_online_file_search_query const * search_query);
extern void append_tag_parameters(c_url_string * url, s_online_file_tag_set const * tag_set);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_URL_H__
