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

/* ---------- prototypes */

extern long levels_get_campaign_level_index(e_campaign_id campaign_id, e_map_id map_id);

extern bool levels_is_dlc_ready(void);
extern unsigned __int64 levels_get_available_map_mask(void);
extern long levels_get_map_index(e_map_id map_id);
extern bool levels_try_and_get_firefight_map(e_map_id map_id, s_level_datum * level_datum);
extern bool levels_try_and_get_campaign_map(e_map_id map_id, s_level_datum * level_datum);
extern char * levels_get_path(e_campaign_id campaign_id, e_map_id map_id, char * path, long path_length);

extern bool levels_try_and_get_multiplayer_map(e_map_id map_id, s_level_datum * level);
extern e_language levels_get_disk_language(void);

/* ---------- globals */

extern e_map_id const k_main_menu_map_id;
extern e_map_id const _map_id_first;

/* ---------- public code */

#endif // __LEVELS_H__
