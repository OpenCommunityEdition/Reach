#pragma once
#ifndef __VARIANT_DEFINITIONS_H__
#define __VARIANT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_metadata;
class c_game_variant;
class c_map_variant;

struct s_single_variant_definition
{
    enum { k_maximum_data_size_bytes = 0x7800 };

    bool get_metadata(c_content_item_metadata * out_metadata) const;

    s_tag_data metadata;
    s_tag_data full_data;
    char filename[256];
};

struct s_variant_globals_definition
{
    enum { k_variant_globals_per_block_count_maximum = 1024 };

    s_tag_block map_variants;
    s_tag_block game_variants;
};

struct s_game_engine_settings_definition
{
    union
    {
    unsigned char pad_00[0x1C];
        struct
        {
            long version; // 0x00
            s_tag_block player_traits; // 0x04, s_game_engine_player_traits_list
            s_tag_block ai_traits; // 0x10, s_game_engine_ai_traits_list
        };
    };
    s_tag_block sandbox_variants; // 0x1C, s_game_engine_sandbox_variant_definition
    s_tag_block survival_variants; // 0x28, s_game_engine_survival_variant_definition
    s_tag_block campaign_variants; // 0x34, s_game_engine_campaign_variant_definition
};

/* ---------- prototypes */

extern s_game_engine_settings_definition const * game_engine_settings_try_and_get(void);
extern s_variant_globals_definition const * variant_globals_try_and_get(void);
extern bool variant_definition_decode_map_variant(s_single_variant_definition const * map_variant_definition, c_map_variant * out_map_variant);
extern bool variant_definition_decode_custom_game_variant(s_single_variant_definition const * game_variant_definition, c_game_variant * out_game_variant);

/* ---------- globals */

/* ---------- public code */

#endif // __VARIANT_DEFINITIONS_H__

