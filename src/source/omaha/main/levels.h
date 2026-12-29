#pragma once
#ifndef __LEVELS_H__
#define __LEVELS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_campaign_id;

enum e_level_flags
{
    _level_visible_in_ui = 2,
    k_level_flags_count = 12
};

enum e_level_insertion_flag
{
    _level_insertion_flag_visible = 0,
    k_level_insertion_flag_count = 1
};

enum e_language;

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

/* ---------- globals */

extern char const * k_main_menu_scenario_tag;

extern e_map_id const k_main_menu_map_id;
extern e_map_id const _map_id_first;

/* ---------- public code */

#endif // __LEVELS_H__
