#ifndef __CONTENT_ITEM_MINI_METADATA_H__
#define __CONTENT_ITEM_MINI_METADATA_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum
{
    k_content_item_mini_metadata_timestamp_bits = 36,
    k_content_item_mini_metadata_session_salt_bits = 8,
    k_content_item_mini_metadata_game_engine_type_bits = 3,
    k_content_item_mini_metadata_map_id_bits = 32,
    k_content_item_mini_metadata_megalo_category_index_valid_bits = 5,
    k_content_item_mini_metadata_game_engine_icon_index_valid_bits = 5,
    k_content_item_mini_metadata_author_gamertag_length = 13,
    k_content_item_mini_metadata_author_gamertag_bits = k_content_item_mini_metadata_author_gamertag_length * 8,
    k_content_item_mini_metadata_maximum_encoded_size = 128,
};

/* ---------- definitions */

class c_bitstream;

struct s_content_item_mini_metadata_input
{
    void initialize_to_defaults(void);

    c_content_item_type type; // 0x0
    c_content_item_activity activity; // 0x1
    c_content_item_game_engine_type game_engine_type; // 0x2
    long map_id; // 0x4
    char megalo_category_index; // 0x8
    char game_engine_icon_index; // 0x9
    bool bound_to_profile; // 0xA
    bool author_gamertag_truncated; // 0xB
    c_static_string<16> author_gamertag; // 0xC
};

struct s_content_item_mini_metadata :
    public s_content_item_mini_metadata_input
{
    void initialize_to_defaults(void);

    unsigned __int64 timestamp; // 0x20
    unsigned char session_salt; // 0x28
};

/* ---------- prototypes */

extern void content_item_build_mini_metadata_from_metadata(s_content_item_mini_metadata * out_mini_metadata, s_content_item_metadata const * metadata);
extern void content_item_build_metadata_from_mini_metadata(s_content_item_metadata * out_metadata, s_content_item_mini_metadata const * mini_metadata);
extern bool content_item_build_mini_metadata_from_container_name(s_content_item_mini_metadata * out_mini_metadata, c_static_string<43> const * container_name);
extern bool content_item_build_mini_metadata_from_raw_container_name(s_content_item_mini_metadata * out_mini_metadata, char const * const raw_container_name);
extern void content_item_build_container_name_from_mini_metadata(c_static_string<43> * out_container_name, s_content_item_mini_metadata const * mini_metadata);
extern void mini_metadata_encode(c_bitstream * packet, s_content_item_mini_metadata const * const mini_metadata);
extern void mini_metadata_decode(c_bitstream * packet, s_content_item_mini_metadata * const mini_metadata);

/* ---------- globals */

/* ---------- public code */

extern char content_item_mini_metadata_get_game_engine_icon_index(s_content_item_mini_metadata const * mini_metadata);

inline char content_item_mini_metadata_get_game_engine_icon_index(
    s_content_item_mini_metadata const * mini_metadata)
{
    assert_decomp(
        mini_metadata,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/content/content_item_mini_metadata.h",
        107);
    return mini_metadata->game_engine_type == _game_engine_type_survival ? 37 : mini_metadata->game_engine_icon_index;
}

#endif // __CONTENT_ITEM_MINI_METADATA_H__
