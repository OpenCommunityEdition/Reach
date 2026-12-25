#pragma once
#ifndef __ONLINE_FILE_METADATA_H__
#define __ONLINE_FILE_METADATA_H__

/* ---------- headers */

#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

#pragma pack(push, 4)

struct s_online_file_general_metadata
{
    unsigned __int64 unique_id;
    c_enum_no_init<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> type;
    unsigned char tag_count;
    char megalo_category_index;
    unsigned char m_pad_b;
    unsigned long file_size;
    c_enum_no_init<e_gui_game_mode, char, -1, 7> gui_game_mode;
    c_enum_no_init<e_game_mode, char, 0, 6> game_mode;
    c_enum_no_init<e_game_engine_type, char, 0, 5> game_engine_type;
    unsigned char m_pad_13[9];
    long map_id;
};

struct s_online_file_metadata
{
    s_online_file_general_metadata general;
    s_content_item_history creation_history;
    s_content_item_history modification_history;
    s_content_item_display_metadata display;
    union
    {
        s_content_item_film_metadata film;
        s_content_item_game_variant_metadata game_variant;
        unsigned char type_specific_data[16];
    };
    union
    {
        s_content_item_matchmaking_metadata matchmaking;
        s_content_item_forge_metadata forge;
        unsigned char gui_game_mode_specific_data[16];
    };
    union
    {
        s_content_item_campaign_metadata campaign;
        s_content_item_firefight_metadata firefight;
        s_content_item_multiplayer_metadata multiplayer;
        unsigned char game_mode_specific_data[16];
    };
};

#pragma pack(pop)

/* ---------- prototypes */

extern bool operator==(s_online_file_general_metadata const & lhs, s_online_file_general_metadata const & rhs);
extern bool operator==(s_online_file_metadata const & lhs, s_online_file_metadata const & rhs);

extern void online_file_metadata_set_defaults(s_online_file_metadata * metadata);
extern bool online_file_general_metadata_valid(s_online_file_general_metadata const * general);
extern bool online_file_metadata_valid(s_online_file_metadata const * metadata);
extern void online_file_metadata_to_content_item_metadata(s_online_file_metadata const * in_metadata, s_content_item_metadata * out_metadata);
extern long online_file_metadata_get_game_engine_icon_index(s_online_file_metadata const * metadata);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_METADATA_H__
