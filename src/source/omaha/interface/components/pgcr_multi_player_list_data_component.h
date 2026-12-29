#pragma once
#ifndef __PGCR_MULTI_PLAYER_LIST_DATA_COMPONENT_H__
#define __PGCR_MULTI_PLAYER_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_emblem_info;
struct s_player_identifier;
enum e_game_results_statistic;

class c_pgcr_multi_player_list_data_component :
    public c_cui_object_component
{
public:
    struct s_player_info
    {
        s_player_info(void);

        long most_killed_player_index;
        long most_killed_by_player_index;
        argb_color base_text_tint_color;
        argb_color base_bitmap_tint_color;
        argb_color team_text_tint_color;
        argb_color team_bitmap_tint_color;
        s_player_configuration player_configuration;
        bool left_game;
        long ringspeak_bitmap_frame;
        rgb_color model_tint_colors[4];
        wchar_t custom_stats_values[4][10];
    };

    c_pgcr_multi_player_list_data_component(void);

    long get_item_count(void) const { return m_item_count; }
    long get_results_place(long item_index) const;
    long get_results_score(long item_index) const;
    long get_kill_stats_kills(long item_index) const;
    long get_kill_stats_assists(long item_index) const;
    long get_kill_stats_deaths(long item_index) const;
    long get_kill_stats_kdspread(long item_index) const;
    long get_kill_stats_weapon(long item_index) const;
    long get_kill_stats_grenade(long item_index) const;
    long get_kill_stats_melee(long item_index) const;
    long get_kill_stats_other(long item_index) const;
    long get_field_stats_headshots(long item_index) const;
    long get_field_stats_best_spree(long item_index) const;
    long get_field_stats_average_life(long item_index) const;
    long get_field_stats_medals(long item_index) const;
    long get_mode_stats_ctf_scores(long item_index) const;
    long get_mode_stats_slayer_kills(long item_index) const;
    long get_mode_stats_vip_takedowns(long item_index) const;
    long get_mode_stats_territories_captured(long item_index) const;
    long get_mode_stats_assault_bomb_detonations(long item_index) const;
    long get_mode_stats_juggernaut_juggernaut_kills(long item_index) const;
    long get_mode_stats_ctf_flag_grabs(long item_index) const;
    long get_mode_stats_slayer_suicides(long item_index) const;
    long get_mode_stats_oddball_kills_with_ball(long item_index) const;
    long get_mode_stats_vip_kills_as_vip(long item_index) const;
    long get_mode_stats_territories_ousts(long item_index) const;
    long get_mode_stats_assault_bomb_arms(long item_index) const;
    long get_mode_stats_infection_zombie_kills(long item_index) const;
    long get_mode_stats_juggernaut_kills_as_juggernaut(long item_index) const;
    long get_mode_stats_ctf_flag_returns(long item_index) const;
    long get_mode_stats_slayer_betrayals(long item_index) const;
    long get_mode_stats_oddball_ball_carrier_kills(long item_index) const;
    long get_mode_stats_assault_bomb_disarms(long item_index) const;
    long get_mode_stats_infection_infections(long item_index) const;
    long get_mode_stats_ctf_flag_carrier_kills(long item_index) const;
    long get_most_killed_player_index(long item_index) const;
    long get_most_killed_player_kills(long item_index) const;
    long get_most_killed_by_player_index(long item_index) const;
    long get_most_killed_by_player_kills(long item_index) const;
    long get_custom_stats_count(void) const { return m_custom_stats_count; }
    wchar_t const * get_custom_stats_value_1(long item_index) const;
    wchar_t const * get_custom_stats_value_2(long item_index) const;
    wchar_t const * get_custom_stats_value_3(long item_index) const;
    wchar_t const * get_custom_stats_value_4(long item_index) const;
    wchar_t const * get_custom_stats_name_1(void) const { return m_custom_stats_names[0]; }
    wchar_t const * get_custom_stats_name_2(void) const { return m_custom_stats_names[1]; }
    wchar_t const * get_custom_stats_name_3(void) const { return m_custom_stats_names[2]; }
    wchar_t const * get_custom_stats_name_4(void) const { return m_custom_stats_names[3]; }
    s_player_configuration const * get_player_configuration(long item_index) const;
    bool get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const;
    bool get_player_identifier(long item_index, s_player_identifier * out_player_identifier) const;
    bool get_player_left_game(long item_index) const;
    long get_player_ringspeak_bitmap_frame(long item_index) const;
    long get_player_background_bitmap_frame(long item_index) const;
    void get_player_base_text_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_base_bitmap_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_team_text_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_team_bitmap_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_text_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_bitmap_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_primary_model_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_secondary_model_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_tertiary_model_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_quaternary_model_tint_color(long item_index, argb_color * out_tint_color) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    long get_player_stat(long item_index, e_game_results_statistic statistic) const;

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(long player_index);

    s_static_array<long, k_maximum_players> m_player_indices;
    s_static_array<s_player_info, k_maximum_players> m_player_infos;
    long m_item_count;
    long m_custom_stats_count;
    s_static_array<wchar_t[16], 4> m_custom_stats_names;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_MULTI_PLAYER_LIST_DATA_COMPONENT_H__

