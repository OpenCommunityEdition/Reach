#ifndef __CONTENT_ITEM_METADATA_H__
#define __CONTENT_ITEM_METADATA_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_content_item_type
{
    k_content_item_type_none = -1,
    k_content_item_type_count = 8,
};

enum e_content_item_author_flag
{
    _content_item_author_signed_in_to_live_bit = 0,
    k_content_item_author_flag_count = 1
};

enum e_gui_game_mode;
enum e_game_mode;
enum e_game_engine_type;
enum e_campaign_difficulty_level;
enum e_campaign_metagame_scoring;

enum
{
    k_content_item_author_name_length = 16,
    k_content_item_display_string_length = 128
};

/* ---------- definitions */

#pragma pack(push, 4)

struct s_content_item_general_metadata
{
    c_enum_no_init<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> type;
    unsigned long file_size;
    unsigned __int64 uid;
    unsigned __int64 parent_uid;
    unsigned __int64 root_uid;
    unsigned __int64 game_id;
    c_enum_no_init<e_gui_game_mode, char, -1, 7> gui_game_mode;
    c_enum_no_init<e_game_mode, char, 0, 6> game_mode;
    c_enum_no_init<e_game_engine_type, char, 0, 5> game_engine_type;
    long map_id;
    char megalo_category_index;
    unsigned char m_pad_31[7];
};

struct s_content_item_history
{
    unsigned __int64 timestamp;
    unsigned __int64 author_xuid;
    char author_name[k_content_item_author_name_length];
    c_flags_no_init<e_content_item_author_flag, unsigned char, k_content_item_author_flag_count> author_flags;
};

struct s_content_item_display_metadata
{
    wchar_t name[k_content_item_display_string_length];
    wchar_t description[k_content_item_display_string_length];
};

struct s_content_item_matchmaking_metadata
{
    unsigned short hopper_identifier;
};

struct s_content_item_campaign_metadata
{
    char campaign_id;
    c_enum_no_init<e_campaign_difficulty_level, char, 0, 4> difficulty;
    c_enum_no_init<e_campaign_metagame_scoring, char, 0, 3> metagame_scoring;
    char insertion_point;
    unsigned long active_skulls;
};

struct s_content_item_firefight_metadata
{
    c_enum_no_init<e_campaign_difficulty_level, char, 0, 4> difficulty;
    unsigned long active_skulls;
};

struct s_content_item_metadata
{
    s_content_item_general_metadata general;
    s_content_item_history creation_history;
    s_content_item_history modification_history;
    s_content_item_display_metadata display;
    unsigned char type_specific_data[16];
    union
    {
        s_content_item_matchmaking_metadata matchmaking;
        unsigned char gui_game_mode_specific_data[16];
    };
    union
    {
        s_content_item_campaign_metadata campaign;
        s_content_item_firefight_metadata firefight;
        unsigned char game_mode_specific_data[16];
    };
};

#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_ITEM_METADATA_H__
