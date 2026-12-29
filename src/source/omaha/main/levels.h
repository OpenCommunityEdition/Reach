#pragma once
#ifndef __LEVELS_H__
#define __LEVELS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\cseries\language.h"
#include "omaha\tag_files\files.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\threadlib\async\async.h"

/* ---------- constants */

enum e_campaign_id;

enum e_level_flags
{
    _level_visible_in_ui = 2,
    k_level_flags_count = 12
    ,
    _level_from_dlc_bit = 0,
    _level_unlockable_bit = 1,
    _level_allows_saved_films = 3,
    _level_is_main_menu_bit = 4,
    _level_is_campaign_bit = 5,
    _level_is_multiplayer_bit = 6,
    _level_in_dlc_directory_bit = 7,
    _level_in_test_directory_bit = 8,
    _level_in_temp_directory_bit = 9,
    _level_is_firefight_bit = 10,
    _level_is_survival_bit = 11
};

enum e_level_insertion_flag
{
    _level_insertion_flag_visible = 0,
    k_level_insertion_flag_count = 1
};

enum e_language;

enum e_campaign_flags
{
    _campaign_from_dlc_bit = 0,
    _campaign_unlockable_bit = 1,
    k_campaign_flags_count = 2
};

enum e_level_device_location
{
    _level_device_location_hdd = 0,
    _level_device_location_dvd = 1,
    k_level_device_location_count = 2
};

#ifndef __E_MAP_TYPE_DEFINED__
#define __E_MAP_TYPE_DEFINED__
enum e_map_type
{
    _map_type_none = 0,
    _map_type_campaign = 1,
    _map_type_multiplayer = 2,
    _map_type_firefight = 3,
    k_map_type_count = 4
};
#endif

enum e_dvd_find_files_stage
{
    _dvd_find_files_read_language_stage = 0,
    _dvd_find_files_start_stage = 1,
    _dvd_find_files_next_file_stage = 2,
    k_dvd_find_files_stage_count = 3
};

enum
{
    k_maximum_number_of_campaigns = 4,
    k_maximum_number_of_campaign_maps = 64,
    k_maximum_number_of_campaign_insertions = 64,
    k_maximum_number_of_multiplayer_maps = 50,
    k_maximum_number_of_firefight_maps = 64,
    k_maximum_campaign_name_length = 64,
    k_maximum_campaign_description_length = 128,
    k_maximum_map_name_length = 32,
    k_maximum_map_description_length = 128,
    k_maximum_campaign_insertion_points = 12,
    k_maximum_campaign_insertion_zone_set_length = 128,
    k_maximum_map_teams_count = 5,
    k_maximum_map_build_string_length = 16
};

/* ---------- definitions */

enum e_map_id;

struct s_level_datum
{
    unsigned char m_data_000[2];
    c_flags_no_init<e_level_flags, unsigned short, k_level_flags_count> flags; // 0x002
    e_map_id map_id; // 0x004
    wchar_t name[32]; // 0x008
    union
    {
        wchar_t description[128];
    unsigned char m_data_048[0x35C - 0x48];
        struct
        {
            unsigned char m_reserved_048[0x148 - 0x48];
            char scenario_file[256];
        };
        struct
        {
            unsigned char m_reserved_layout_048[0x148 - 0x48];
            s_static_string<256> scenario_path; // 0x148
            char image_file_base[256]; // 0x248
            long presence_context_id; // 0x348
            long sort_order; // 0x34C
            char minimum_desired_players; // 0x350
            char maximum_desired_players; // 0x351
            char maximum_teams[k_maximum_map_teams_count]; // 0x352
            char device_location; // 0x357
        };
    };
    c_big_flags_typed_no_init<long, 2048> multiplayer_object_types; // 0x35C
    unsigned char m_data_45C[0x46C - 0x45C];
};

struct s_level_insertion_datum
{
    unsigned char m_data_000[2];
    short insertion_point_count; // 0x002
    unsigned char m_data_004[4];
    wchar_t names[12][32]; // 0x008
    wchar_t descriptions[12][128]; // 0x308
    unsigned char m_data_F08[0x1508 - 0xF08];
    c_flags_no_init<e_level_insertion_flag, unsigned char, k_level_insertion_flag_count> flags[12]; // 0x1508
};

struct s_campaign_datum
{
    short identifier; // 0x000
    c_flags_no_init<e_campaign_flags, unsigned short, k_campaign_flags_count> flags; // 0x002
    e_campaign_id campaign_id; // 0x004
    wchar_t name[k_maximum_campaign_name_length]; // 0x008
    wchar_t description[k_maximum_campaign_description_length]; // 0x088
    e_map_id map_ids[k_maximum_number_of_campaign_maps]; // 0x188
};

struct s_blf_chunk_campaign
{
    enum
    {
        k_chunk_type = 'cmpn',
        k_version_major = 1,
        k_version_minor = 1
    };

    s_blf_header header; // 0x0000
    e_campaign_id campaign_id; // 0x000C
    c_flags_no_init<e_campaign_flags, unsigned long, k_campaign_flags_count> flags; // 0x0010
    wchar_t name[k_language_count][k_maximum_campaign_name_length]; // 0x0014
    wchar_t description[k_language_count][k_maximum_campaign_description_length]; // 0x0614
    e_map_id scenarios[k_maximum_number_of_campaign_maps]; // 0x1214
    unsigned long pad; // 0x1314

    void initialize(void);
};

struct s_scenario_insertion_point
{
    bool valid; // 0x0000
    unsigned char flags; // 0x0001
    unsigned char pad0[2]; // 0x0002
    char zone_set_name[k_maximum_campaign_insertion_zone_set_length]; // 0x0004
    unsigned char pad1[4]; // 0x0084
    wchar_t name[k_language_count][k_maximum_map_name_length]; // 0x0088
    wchar_t description[k_language_count][k_maximum_map_description_length]; // 0x0388
};

struct s_blf_chunk_scenario
{
    enum
    {
        k_chunk_type = 'levl',
        k_version_major = 7,
        k_version_minor = 1
    };

    s_blf_header header; // 0x0000
    e_map_id map_id; // 0x000C
    c_flags_no_init<e_level_flags, unsigned long, k_level_flags_count> flags; // 0x0010
    wchar_t name[k_language_count][k_maximum_map_name_length]; // 0x0014
    wchar_t description[k_language_count][k_maximum_map_description_length]; // 0x0314
    char image_file_base[256]; // 0x0F14
    char scenario_file[256]; // 0x1014
    long presence_context_id; // 0x1114
    long sort_order; // 0x1118
    char mp_minimum_desired_players; // 0x111C
    char mp_maximum_desired_players; // 0x111D
    char maximum_teams[k_maximum_map_teams_count]; // 0x111E
    unsigned char pad[5]; // 0x1123
    c_big_flags_typed_no_init<long, 2048> multiplayer_object_types; // 0x1128
    s_scenario_insertion_point insertion_points[k_maximum_campaign_insertion_points]; // 0x1228
    char build_string[k_maximum_map_build_string_length]; // 0xCC88

    void initialize(void);
};

struct s_configuration_enumeration_task
{
    e_dvd_find_files_stage stage; // 0x0000
    s_find_file_data * enumeration_data; // 0x0004
};

struct s_data_array;

struct s_level_globals
{
    s_data_array * campaigns; // 0x0000
    s_data_array * campaign_levels; // 0x0004
    s_data_array * campaign_insertions; // 0x0008
    s_data_array * multiplayer_levels; // 0x000C
    s_data_array * firefight_levels; // 0x0010
    union
    {
        unsigned char main_menu_storage[sizeof(s_level_datum)];
        s_level_datum main_menu;
    }; // 0x0014
    s_async_task_id enumeration_task; // 0x0480
    s_find_file_data find_files_data; // 0x0484
    c_async_completion_flag finished; // 0x080C
    bool need_to_enumerate_dvd; // 0x0814
    e_language disk_language; // 0x0818
    bool initialized; // 0x081C

    bool enumeration_in_progress(void) const;
};

struct s_campaign_id_string_resolver;

/* ---------- prototypes */

extern long levels_get_campaign_level_index(e_campaign_id campaign_id, e_map_id map_id);
extern long levels_get_campaign_level_count(e_campaign_id campaign_id);
extern void levels_get_campaign_map_ids(e_campaign_id campaign_id, e_map_id * map_ids, long * count);
extern void levels_get_campaign_map_ids(e_campaign_id campaign_id, e_map_id * out_map_ids, long * in_out_count);
extern void levels_get_firefight_map_ids(e_map_id * out_map_ids, long * in_out_count);
extern void levels_get_multiplayer_map_ids(e_map_id * out_map_ids, long * in_out_count);


extern bool levels_is_dlc_ready(void);
extern unsigned __int64 levels_get_available_map_mask(void);
extern long levels_get_map_index(e_map_id map_id);
extern bool levels_try_and_get_firefight_map(e_map_id map_id, s_level_datum * level_datum);
extern bool levels_try_and_get_campaign_map(e_map_id map_id, s_level_datum * level_datum);
extern bool levels_try_and_get_campaign_insertion(e_map_id map_id, s_level_insertion_datum * insertion_datum);
extern char * levels_get_path(e_campaign_id campaign_id, e_map_id map_id, char * path, long path_length);
extern wchar_t * levels_get_map_name(e_campaign_id campaign_id, e_map_id map_id, wchar_t * buffer, unsigned int buffer_size);

extern bool levels_try_and_get_multiplayer_map(e_map_id map_id, s_level_datum * level);
extern bool levels_get_multiplayer_map_is_allowed(e_map_id map_id);
extern bool levels_map_id_is_fake(e_map_id map_id);
extern e_language levels_get_disk_language(void);

extern e_campaign_id levels_get_campaign_id_from_path(char const * path);
extern e_map_id levels_get_campaign_next_map_id(e_campaign_id campaign_id, e_map_id map_id);
extern bool levels_try_and_get_main_menu_map(s_level_datum * out_level_data);
extern bool levels_path_is_dlc(char const * scenario_path);
extern void levels_open_dlc(char const * scenario_path, bool wait_for_load);

extern void levels_initialize(void);
extern void levels_dispose(void);
extern void levels_initialize_for_new_map(void);
extern void levels_dispose_from_old_map(void);
extern void levels_update(void);
extern bool levels_enumeration_in_progress(void);
extern bool levels_get_campaign_data(e_campaign_id campaign_id, s_campaign_datum * out_campaign_data);
extern void levels_get_campaign_ids(e_campaign_id * out_campaign_ids, long * in_out_count);
extern e_map_id levels_get_campaign_first_map_id(e_campaign_id campaign_id);
extern e_map_id levels_get_campaign_map_by_display_name(wchar_t * display_name);
extern e_map_id levels_get_campaign_map_id_from_index(e_campaign_id campaign_id, short map_index);
extern bool levels_try_and_get_campaign_map_by_index(e_campaign_id campaign_id, short map_index, s_level_datum * out_level);
extern e_map_id levels_get_default_multiplayer_map_id(void);
extern e_map_id levels_get_multiplayer_map_by_display_name(wchar_t * display_name);
extern bool levels_map_is_available(e_map_id map_id);
extern e_map_id levels_get_default_firefight_map_id(void);
extern bool levels_path_is_on_dvd(char const * path);
extern void levels_close_all_dlc(bool allow_exceptions);
extern wchar_t * levels_get_active_session_map_name(wchar_t * map_name_buffer, long maximum_characters);
extern void levels_add_map_from_scripting(e_map_type map_type, long map_id, char const * path);
extern void levels_add_campaign_map_from_scripting(long map_id, char const * path);
extern void levels_add_fake_campaign_map_from_scripting(char const * path);
extern void levels_add_fake_multiplayer_map_from_scripting(char const * path);
extern bool level_has_gameplay(s_game_options const * options);
extern void levels_remove_campaign_dlc(c_enum<e_campaign_id, char, _campaign_id_none, 4, s_campaign_id_string_resolver> campaign_id);
extern void levels_remove_scenario_dlc(s_static_string<256> const * scenario_path);
extern void levels_register_dlc_cache_files(void);
extern e_level_device_location levels_get_media_relative_device_location(void);
extern e_level_device_location levels_get_device_location(char const * path);

extern void levels_dlc_initialize(void);
extern void levels_dlc_dispose(void);
extern void levels_dlc_update(void);
extern bool levels_dlc_is_ready(void);
extern bool levels_dlc_open(char const * path, bool wait_for_load);
extern void levels_dlc_close_all(bool allow_exceptions);

extern void levels_find_campaign_chunk(s_file_reference * file, char buffer[], s_blf_chunk_campaign const ** out_chunk, bool * out_must_byte_swap);
extern void levels_find_scenario_chunk(s_file_reference * file, char buffer[], s_blf_chunk_scenario const ** out_chunk, bool * out_must_byte_swap);

/* ---------- globals */

extern char const * k_main_menu_scenario_tag;

extern e_map_id const k_main_menu_map_id;
extern e_map_id const _map_id_first;

/* ---------- public code */

#endif // __LEVELS_H__
