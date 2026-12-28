#pragma once
#ifndef __DUMMY_FILE_DATA_COMPONENT_H__
#define __DUMMY_FILE_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_dummy_file_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> t_content_item_type_enum;
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category_enum;
    typedef c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver> t_game_engine_type_enum;
    typedef c_enum<e_campaign_metagame_scoring, char, _campaign_metagame_scoring_none, k_metagame_scoring_count> t_campaign_metagame_scoring_enum;
    typedef c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> t_campaign_difficulty_level_enum;

    c_dummy_file_data_component(void);
    c_dummy_file_data_component(c_dummy_file_data_component const & other);

    bool is_busy(void) const;
    long get_item_count(void) const;
    bool is_item_built_in(long item_index) const;
    bool is_item_dlc(long item_index) const;
    bool is_item_metadata_valid(long item_index) const;
    bool is_item_corrupt(long item_index) const;
    t_content_item_type_enum get_item_type(long item_index) const;
    t_content_item_category_enum get_item_category(long item_index) const;
    unsigned long get_item_file_size(long item_index) const;
    t_game_engine_type_enum get_item_game_engine_type(long item_index) const;
    long get_item_map_id(long item_index) const;
    unsigned __int64 get_item_creation_timestamp(long item_index) const;
    unsigned __int64 get_item_creation_author_xuid(long item_index) const;
    char const * get_item_creation_author_gamertag(long item_index) const;
    bool get_item_creation_author_signed_into_live(long item_index) const;
    unsigned __int64 get_item_modification_timestamp(long item_index) const;
    unsigned __int64 get_item_modification_author_xuid(long item_index) const;
    char const * get_item_modification_author_gamertag(long item_index) const;
    bool get_item_modification_author_signed_into_live(long item_index) const;
    wchar_t const * get_item_name(long item_index) const;
    wchar_t const * get_item_description(long item_index) const;
    char get_item_game_engine_icon_index(long item_index) const;
    unsigned long get_item_film_seconds(long item_index) const;
    long get_item_campaign_id(long item_index) const;
    t_campaign_metagame_scoring_enum get_item_campaign_metagame_scoring(long item_index) const;
    short get_item_campaign_insertion_point(long item_index) const;
    t_campaign_difficulty_level_enum get_item_difficulty_level(long item_index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DUMMY_FILE_DATA_COMPONENT_H__


