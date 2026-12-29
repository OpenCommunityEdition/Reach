#pragma once
#ifndef __PGCR_CAMPAIGN_DATA_COMPONENT_H__
#define __PGCR_CAMPAIGN_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_pgcr_enemy_to_category_entry_flag
{
    _pgcr_enemy_to_category_entry_flag_0 = 0,
    k_pgcr_enemy_to_category_entry_flag_count = 1,
};

enum e_pgcr_player_type
{
    _pgcr_player_type_spartan = 0,
    _pgcr_player_type_elite = 1,
    k_pgcr_player_type_count = 2,
};

/* ---------- definitions */

class c_game_results;
struct s_tag_block;

struct s_pgcr_enemy_to_category_list
{
    long name; // 0x00
    short sprite_index; // 0x04
    c_flags_no_init<e_pgcr_enemy_to_category_entry_flag, unsigned char, k_pgcr_enemy_to_category_entry_flag_count> flags; // 0x06
    unsigned char pad_07;
    s_tag_block player_types; // 0x08 (elem size 4)
    s_tag_block enemy_types; // 0x14 (elem size 4)
}; // 0x20

struct s_pgcr_enemy_to_category_mapping
{
    s_tag_block enemy_categories; // 0x00 (elem size 32)
    s_tag_block vehicle_categories; // 0x0C (elem size 32)
};

class c_pgcr_campaign_data_component :
    public c_cui_object_component
{
public:
    enum e_pgcr_award_type
    {
        _pgcr_award_type_commendation = 0,
        _pgcr_award_type_medal = 1,
        k_pgcr_award_type_count = 2,
    };

    enum e_pgcr_row_type
    {
        _pgcr_row_type_team = 0,
        _pgcr_row_type_player = 1,
        _pgcr_row_type_empty = 2,
        k_pgcr_row_type_count = 3,
    };

    enum e_pgcr_stat_type
    {
        _pgcr_stat_type_kills = 0,
        _pgcr_stat_type_deaths = 1,
        k_pgcr_stat_type_count = 2,
    };

    typedef c_enum<e_pgcr_award_type, unsigned char, _pgcr_award_type_commendation, k_pgcr_award_type_count> t_award_type_enum;

    struct s_pgcr_player_commendation_or_medal
    {
        e_pgcr_award_type type; // 0x00
        long name; // 0x04
        long description; // 0x08
        long awarded_count; // 0x0C
        e_commendation_progression_level commendation_level; // 0x10
        short commendation_medal_sprite_index; // 0x14
        short commendation_game_type_sprite_index; // 0x16
    }; // 0x18

    struct s_pgcr_skull
    {
        e_game_skulls skull; // 0x00
        float multiplier; // 0x04
    }; // 0x08

    struct s_pgcr_player_identifier_view
    {
        s_player_configuration const * configuration; // 0x00
        unsigned __int64 identifier; // 0x04
    };

    struct s_pgcr_player
    {
        s_pgcr_player(void);

        s_player_configuration configuration; // 0x000
        s_player_configuration const * configuration_ptr; // 0x0E8
        s_player_identifier identifier; // 0x0EC
        rgb_color model_tint_colors[4]; // 0x0F4
        long team_index; // 0x124
        e_ringspeak_bitmap_frame ringspeak_frame; // 0x128
        long background_bitmap_frame; // 0x12C
        bool left_game; // 0x130
        unsigned char pad_131[3];
        long score; // 0x134
        long kills; // 0x138
        long deaths; // 0x13C
        long kill_death_spread; // 0x140
        long assists; // 0x144
        long betrayals; // 0x148
        long stat_14c; // 0x14C
        long spree; // 0x150
        long stat_154; // 0x154
        long headshots; // 0x158
        long points_gained; // 0x15C
        long points_lost; // 0x160
        argb_color base_text_tint_color; // 0x164
        argb_color base_bitmap_tint_color; // 0x174
        argb_color team_text_tint_color; // 0x184
        argb_color team_bitmap_tint_color; // 0x194
        long best_kill_name; // 0x1A4
        short best_kill_sprite_index; // 0x1A8
        unsigned char pad_1AA[2];
        long best_kill_points; // 0x1AC
        long best_weapon_name; // 0x1B0
        short best_weapon_sprite_index; // 0x1B4
        unsigned char pad_1B6[2];
        long best_weapon_kills; // 0x1B8
        long medal_count; // 0x1BC
        s_pgcr_player_commendation_or_medal medals[256]; // 0x1C0
    }; // 0x19C0

    struct s_pgcr_team
    {
        s_pgcr_team(void);

        c_static_wchar_string<256> name; // 0x000
        long team_index; // 0x200
        long score; // 0x204
        long kills; // 0x208
        long deaths; // 0x20C
    }; // 0x210

    struct s_pgcr_row
    {
        short player_index; // 0x00
        short team_index; // 0x02
    }; // 0x04

    struct s_pgcr_column
    {
        long name; // 0x00
        short sprite_index; // 0x04
        bool is_player_column; // 0x06
        unsigned char pad_07;
        long stats[16]; // 0x08
    }; // 0x48

    struct s_pgcr_page
    {
        long name; // 0x00
        bool has_stat[16]; // 0x04
        long column_count; // 0x14
        s_pgcr_column columns[128]; // 0x18
        long column_order_count; // 0x2418
        long column_order[128]; // 0x241C
    }; // 0x261C

    struct s_pgcr_game_details
    {
        long time; // 0x00
        e_map_id map_id; // 0x04
        wchar_t map_variant_name[32]; // 0x08
        e_campaign_difficulty_level difficulty; // 0x48
        long score; // 0x4C
        long par_score; // 0x50
        bool is_team_game; // 0x54
        unsigned char pad_55[3];
        long round; // 0x58
        long set; // 0x5C
        long wave; // 0x60
        float difficulty_multiplier; // 0x64
        float time_multiplier; // 0x68
        float skull_multiplier; // 0x6C
        long skull_count; // 0x70
        s_pgcr_skull skulls[8]; // 0x74
    }; // 0xB4

    struct s_pgcr_data
    {
        s_pgcr_data(void);

        s_pgcr_game_details game_details; // 0x00000
        long player_count; // 0x000B4
        s_pgcr_player players[16]; // 0x000B8
        long team_count; // 0x19CB8
        s_pgcr_team teams[16]; // 0x19CBC
        long row_count; // 0x1BDBC
        s_pgcr_row rows[32]; // 0x1BDC0
        s_pgcr_page pages[3]; // 0x1BE40
        long page_order_count; // 0x23094
        long page_order[3]; // 0x23098
        long pad_230A4; // 0x230A4
    }; // 0x230A8

    c_pgcr_campaign_data_component(void);
    c_pgcr_campaign_data_component(c_pgcr_campaign_data_component const & other);

    s_pgcr_data const * get_pgcr_data(void) const;
    s_pgcr_game_details const * get_game_details(void) const;
    long get_row_count(void) const;
    long get_player_index(long row_index) const;
    s_pgcr_player const * get_player_row(long row_index) const;
    long get_team_index(long row_index) const;
    s_pgcr_team const * get_team_row(long row_index) const;
    long get_page_count(void) const;
    s_pgcr_page const * get_page(long page_index) const;
    long get_column_count(long page_index) const;
    s_pgcr_column const * get_column(long page_index, long column_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void fill_data(s_pgcr_data * data, s_pgcr_enemy_to_category_mapping const * mapping, c_game_results const * game_results);
    void fill_page(s_pgcr_page * page, e_pgcr_stat_type stat_type, c_game_results const * game_results, s_tag_block const * categories);
    void fill_column(s_pgcr_page * page, long column_index, e_pgcr_stat_type stat_type, c_game_results const * game_results, s_pgcr_enemy_to_category_list const * category);
    void fill_cell(s_pgcr_page * page, long player_index, long column_index, long row_index, e_pgcr_stat_type stat_type, c_game_results const * game_results, s_pgcr_enemy_to_category_list const * category);
    void initialise_data(s_pgcr_data * data);
    void initialise_page(s_pgcr_page * page, long title);
    void add_column(s_pgcr_page * page, s_pgcr_enemy_to_category_list const * category);
    void add_team(s_pgcr_data * data, long team_index, c_game_results const * game_results);
    void add_player(s_pgcr_data * data, long player_index, s_pgcr_enemy_to_category_mapping const * mapping, c_game_results const * game_results);
    void add_player_commendations(s_pgcr_player * player, long player_index, c_game_results const * game_results);
    void add_player_medals(s_pgcr_player * player, long player_index, c_game_results const * game_results);
    void add_player_best_kill(s_pgcr_player * player, long player_index, s_pgcr_enemy_to_category_mapping const * mapping, c_game_results const * game_results);
    void add_player_best_weapon(s_pgcr_player * player, long player_index, c_game_results const * game_results);
    void sort_pages(s_pgcr_data * data);
    void sort_columns(s_pgcr_page * page);
    void sort_rows(s_pgcr_data * data, c_game_results const * game_results);

    c_multiplayer_team_names m_team_names; // 0x00038
    s_pgcr_data m_pgcr_data; // 0x01058
}; // 0x24100

/* ---------- prototypes */

extern s_pgcr_enemy_to_category_mapping const * pgcr_enemy_to_category_mapping_try_and_get(void);
extern int __cdecl commendation_compare(void const * a, void const * b);
extern int __cdecl medal_compare(void const * a, void const * b);

/* ---------- globals */

/* ---------- public code */

inline c_pgcr_campaign_data_component::s_pgcr_data const * c_pgcr_campaign_data_component::get_pgcr_data(void) const
{
    return &m_pgcr_data;
}

inline c_pgcr_campaign_data_component::s_pgcr_game_details const * c_pgcr_campaign_data_component::get_game_details(void) const
{
    return &m_pgcr_data.game_details;
}

inline long c_pgcr_campaign_data_component::get_row_count(void) const
{
    return m_pgcr_data.row_count;
}

inline long c_pgcr_campaign_data_component::get_player_index(long row_index) const
{
    long result;
    if (row_index >= 0 && row_index < m_pgcr_data.row_count)
    {
        result = m_pgcr_data.rows[row_index].player_index;
    }
    else
    {
        result = NONE;
    }
    return result;
}

inline c_pgcr_campaign_data_component::s_pgcr_player const * c_pgcr_campaign_data_component::get_player_row(long row_index) const
{
    return (row_index >= 0 && row_index < m_pgcr_data.row_count && m_pgcr_data.rows[row_index].player_index != NONE)
        ? &m_pgcr_data.players[m_pgcr_data.rows[row_index].player_index]
        : 0;
}

inline long c_pgcr_campaign_data_component::get_team_index(long row_index) const
{
    long result;
    if (row_index >= 0 && row_index < m_pgcr_data.row_count)
    {
        result = m_pgcr_data.rows[row_index].team_index;
    }
    else
    {
        result = NONE;
    }
    return result;
}

inline c_pgcr_campaign_data_component::s_pgcr_team const * c_pgcr_campaign_data_component::get_team_row(long row_index) const
{
    return (row_index >= 0 && row_index < m_pgcr_data.row_count && m_pgcr_data.rows[row_index].team_index != NONE)
        ? &m_pgcr_data.teams[m_pgcr_data.rows[row_index].team_index]
        : 0;
}

inline long c_pgcr_campaign_data_component::get_page_count(void) const
{
    return m_pgcr_data.page_order_count;
}

inline c_pgcr_campaign_data_component::s_pgcr_page const * c_pgcr_campaign_data_component::get_page(long page_index) const
{
    s_pgcr_page const * result;
    if (page_index >= 0 && page_index < m_pgcr_data.page_order_count)
    {
        result = &m_pgcr_data.pages[m_pgcr_data.page_order[page_index]];
    }
    else
    {
        result = 0;
    }
    return result;
}

inline long c_pgcr_campaign_data_component::get_column_count(long page_index) const
{
    s_pgcr_page const * page = get_page(page_index);
    long result;
    if (page != 0)
    {
        result = page->column_order_count;
    }
    else
    {
        result = 0;
    }
    return result;
}

inline c_pgcr_campaign_data_component::s_pgcr_column const * c_pgcr_campaign_data_component::get_column(long page_index, long column_index) const
{
    s_pgcr_page const * page = get_page(page_index);
    s_pgcr_column const * column = &page->columns[page->column_order[column_index]];
    return column;
}

#endif // __PGCR_CAMPAIGN_DATA_COMPONENT_H__

