#ifndef __CONTENT_ITEM_METADATA_H__
#define __CONTENT_ITEM_METADATA_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_content_item_type
{
    k_content_item_type_none = -1,
    _content_item_type_dlc = 0,
    _content_item_type_campaign_save = 1,
    _content_item_type_screenshot = 2,
    _content_item_type_film = 3,
    _content_item_type_film_clip = 4,
    _content_item_type_map_variant = 5,
    _content_item_type_game_variant = 6,
    _content_item_type_playlist = 7,
    k_content_item_type_count = 8,
};

enum e_content_item_category
{
    k_content_item_category_none = -1,
    _content_item_category_screenshot = 0,
    _content_item_category_film = 1,
    _content_item_category_films = 1,
    _content_item_category_map_variant = 2,
    _content_item_category_game_variant = 3,
    _content_item_category_playlist = 4,
    k_content_item_category_count = 5,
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

class c_bitstream;

typedef c_enum_no_init<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> c_content_item_type;
typedef c_enum_no_init<e_gui_game_mode, char, -1, 7> c_content_item_activity;
typedef c_enum_no_init<e_game_engine_type, char, 0, 5> c_content_item_game_engine_type;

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

struct s_content_item_film_metadata
{
    unsigned long length_seconds;
    unsigned long m_pad_4[3];
};

struct s_content_item_game_variant_metadata
{
    char icon_index;
    unsigned char m_pad_1[3];
    unsigned long m_pad_4[3];
};

struct s_content_item_matchmaking_metadata
{
    unsigned short hopper_identifier;
    unsigned char m_pad_2[2];
    unsigned long m_pad_4[3];
};

struct s_content_item_forge_metadata
{
    unsigned long m_pad_0[4];
};

struct s_content_item_campaign_metadata
{
    char campaign_id;
    c_enum_no_init<e_campaign_difficulty_level, char, 0, 4> difficulty;
    c_enum_no_init<e_campaign_metagame_scoring, char, 0, 3> metagame_scoring;
    char insertion_point;
    unsigned long active_skulls;
    unsigned long m_pad_8[2];
};

struct s_content_item_firefight_metadata
{
    c_enum_no_init<e_campaign_difficulty_level, char, 0, 4> difficulty;
    unsigned long active_skulls;
    unsigned long m_pad_8[2];
};

struct s_content_item_multiplayer_metadata
{
};

struct s_content_item_metadata
{
    s_content_item_general_metadata general;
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

class c_content_item_metadata :
    public s_content_item_metadata
{
public:
    c_content_item_metadata(void);
    c_content_item_metadata(s_content_item_metadata const & metadata);
    c_content_item_metadata & operator=(s_content_item_metadata const & rhs);
};

#pragma pack(pop)

/* ---------- prototypes */

extern bool operator==(s_content_item_general_metadata const & lhs, s_content_item_general_metadata const & rhs);
extern bool operator==(s_content_item_history const & lhs, s_content_item_history const & rhs);
extern bool operator==(s_content_item_display_metadata const & lhs, s_content_item_display_metadata const & rhs);
extern bool operator==(s_content_item_campaign_metadata const & lhs, s_content_item_campaign_metadata const & rhs);
extern bool operator==(s_content_item_firefight_metadata const & lhs, s_content_item_firefight_metadata const & rhs);
extern bool operator==(s_content_item_metadata const & lhs, s_content_item_metadata const & rhs);
inline bool operator!=(s_content_item_metadata const & lhs, s_content_item_metadata const & rhs)
{
    return !(lhs == rhs);
}

extern void content_item_metadata_initialize(s_content_item_metadata * metadata, e_content_item_type type, unsigned long file_size, wchar_t const * display_name, wchar_t const * display_description);
extern void content_item_metadata_create(s_content_item_metadata * metadata, e_controller_index controller_index);
extern void content_item_metadata_modify(s_content_item_metadata * metadata, e_controller_index controller_index);
extern void content_item_metadata_create_or_modify(s_content_item_metadata * metadata, bool force_create, e_controller_index controller_index);
extern unsigned __int64 content_item_metadata_get_built_in_timestamp(void);
extern void content_item_metadata_initialize_built_in_history(s_content_item_metadata * metadata, unsigned __int64 timestamp);
extern e_content_item_category content_item_metadata_get_category(e_content_item_type type);
extern void content_item_metadata_set_display_name(s_content_item_metadata * metadata, wchar_t const * display_name);
extern void content_item_metadata_set_display_description(s_content_item_metadata * metadata, wchar_t const * display_description);
extern void content_item_metadata_set_display_information(s_content_item_metadata * metadata, wchar_t const * name, wchar_t const * description);
extern void content_item_metadata_set_creation_author_name(s_content_item_metadata * metadata, char const * author_name);
extern void content_item_metadata_clean_strings(s_content_item_metadata * in_out_metadata);
extern void content_item_metadata_set_defaults(s_content_item_metadata * metadata);
extern bool content_item_general_metadata_valid(s_content_item_general_metadata const * general);
extern bool content_item_campaign_metadata_valid(s_content_item_campaign_metadata const * campaign);
extern bool content_item_firefight_metadata_valid(s_content_item_firefight_metadata const * firefight);
extern bool content_item_metadata_valid(s_content_item_metadata const * metadata);
extern void content_item_metadata_encode(s_content_item_metadata const * metadata, c_bitstream * packet);
extern void content_item_metadata_decode(c_bitstream * packet, s_content_item_metadata * out_metadata);
extern void content_item_metadata_set_file_information(s_content_item_metadata * metadata, e_content_item_type type, unsigned long file_size);
extern void content_item_metadata_set_film_information(s_content_item_metadata * metadata, unsigned long length_seconds);
extern long content_item_metadata_get_game_engine_icon_index(s_content_item_metadata const * metadata);
extern void clean_history_strings(s_content_item_history * history);
extern void encode_history(s_content_item_history const * history, c_bitstream * packet);
extern void decode_history(c_bitstream * packet, s_content_item_history * history);
extern bool content_item_metadata_get_current_built_in_author(char * out_author_name, long author_buffer_size);

/* ---------- globals */

/* ---------- public code */

inline e_content_item_type operator++(e_content_item_type & type, int)
{
    e_content_item_type previous_type = type;
    type = static_cast<e_content_item_type>(type + 1);
    return previous_type;
}

inline bool operator==(s_content_item_film_metadata const & lhs, s_content_item_film_metadata const & rhs)
{
    return lhs.length_seconds == rhs.length_seconds;
}

inline bool operator==(s_content_item_game_variant_metadata const & lhs, s_content_item_game_variant_metadata const & rhs)
{
    return lhs.icon_index == rhs.icon_index;
}

inline bool operator==(s_content_item_matchmaking_metadata const & lhs, s_content_item_matchmaking_metadata const & rhs)
{
    return lhs.hopper_identifier == rhs.hopper_identifier;
}

inline bool operator==(s_content_item_multiplayer_metadata const & lhs, s_content_item_multiplayer_metadata const & rhs)
{
    return true;
}

inline bool operator==(s_content_item_forge_metadata const & lhs, s_content_item_forge_metadata const & rhs)
{
    return true;
}

inline c_content_item_metadata & c_content_item_metadata::operator=(s_content_item_metadata const & rhs)
{
    *static_cast<s_content_item_metadata *>(this) = rhs;
    return *this;
}

inline e_content_item_category content_item_metadata_get_category(s_content_item_metadata const * metadata)
{
    assert_decomp(metadata, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/content/content_item_metadata.h", 385);
    return content_item_metadata_get_category(metadata->general.type);
}


inline c_content_item_metadata::c_content_item_metadata(s_content_item_metadata const & metadata) :
    s_content_item_metadata(metadata)
{
}

#endif // __CONTENT_ITEM_METADATA_H__
