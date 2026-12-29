#pragma once
#ifndef __PGCR_CAMPAIGN_LIST_DATA_READER_COMPONENT_H__
#define __PGCR_CAMPAIGN_LIST_DATA_READER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\mixed_grid_list_data_base.h"
#include "interfacelib\pgcr_campaign_data_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_pgcr_campaign_list_data_reader_component :
    public c_mixed_grid_list_data_base
{
public:
    c_pgcr_campaign_list_data_reader_component(void);
    c_pgcr_campaign_list_data_reader_component(c_pgcr_campaign_list_data_reader_component const & other);

    virtual long get_element_selectable(long element_index) const;
    virtual long get_element_width_units(long element_index) const;

    c_cui_component * get_data_component(void) const;
    void set_data_component(c_cui_component * component);

    long get_page_index(void) const;
    void set_page_index(long page_index);
    long get_display_page_index(void) const;

    long get_row_index(void) const;
    void set_row_index(long row_index);

    long get_game_score(void) const;
    long get_game_par_score(void) const;
    long get_game_map_id(void) const;
    wchar_t const * get_game_map_variant_name(void) const;
    wchar_t const * get_game_game_variant_name(void) const;
    wchar_t const * get_game_game_variant_description(void) const;
    long get_game_time(void) const;
    c_enum<e_campaign_difficulty_level, char, -1, 4> get_game_difficulty(void) const;
    bool get_game_is_team_game(void) const;
    long get_game_round(void) const;
    long get_game_set(void) const;
    long get_game_wave(void) const;
    float get_game_difficulty_multiplier(void) const;
    float get_game_time_multiplier(void) const;
    float get_game_skull_multiplier(void) const;

    long get_skull_count(void) const;
    c_enum<e_game_skulls, char, -1, 17> get_skull_type(long skull_index) const;
    float get_skull_multiplier(long skull_index) const;

    long get_row_count(void) const;
    c_enum<c_pgcr_campaign_data_component::e_pgcr_row_type, unsigned char, c_pgcr_campaign_data_component::_pgcr_row_type_team, c_pgcr_campaign_data_component::k_pgcr_row_type_count> get_row_type(void) const;
    bool get_row_is_team(void) const;
    bool get_row_is_player(void) const;
    bool get_row_is_empty(void) const;
    bool get_row_has_stats(void) const;

    long get_team_count(void) const;
    long get_team_index(void) const;
    long get_team_index(long row_index) const;
    wchar_t const * get_team_name(void) const;
    long get_team_score(void) const;
    long get_team_deaths(void) const;

    long get_player_count(void) const;
    long get_player_index(void) const;
    long get_player_index(long row_index) const;
    s_player_configuration const * get_player_configuration(void) const;
    c_enum<e_ringspeak_bitmap_frame, char, -1, 11> get_player_ringspeak_bitmap_frame(void) const;
    long get_player_background_bitmap_frame(void) const;
    s_player_identifier get_player_identifier(void) const;
    bool get_player_left_game(void) const;
    long get_player_score(void) const;
    long get_player_kills(void) const;
    long get_player_deaths(void) const;
    long get_player_kill_death_spread(void) const;
    long get_player_spree(void) const;
    long get_player_headshots(void) const;
    long get_player_points_gained(void) const;
    long get_player_points_lost(void) const;
    void get_player_base_text_tint_color(argb_color * out_tint_color) const;
    void get_player_base_bitmap_tint_color(argb_color * out_tint_color) const;
    void get_player_team_text_tint_color(argb_color * out_tint_color) const;
    void get_player_team_bitmap_tint_color(argb_color * out_tint_color) const;
    void get_player_text_tint_color(argb_color * out_tint_color) const;
    void get_player_bitmap_tint_color(argb_color * out_tint_color) const;
    void get_player_primary_model_tint_color(argb_color * out_tint_color) const;
    void get_player_secondary_model_tint_color(argb_color * out_tint_color) const;
    void get_player_tertiary_model_tint_color(argb_color * out_tint_color) const;
    void get_player_quaternary_model_tint_color(argb_color * out_tint_color) const;

    c_cui_string_id get_best_kill_name(void) const;
    long get_best_kill_sprite_index(void) const;
    long get_best_kill_points(void) const;
    c_cui_string_id get_best_weapon_name(void) const;
    long get_best_weapon_sprite_index(void) const;
    long get_best_weapon_kills(void) const;

    long get_medal_count(void) const;
    c_enum<c_pgcr_campaign_data_component::e_pgcr_award_type, unsigned char, c_pgcr_campaign_data_component::_pgcr_award_type_commendation, c_pgcr_campaign_data_component::k_pgcr_award_type_count> get_medal_type(long medal_index) const;
    bool get_medal_is_commendation(long medal_index) const;
    bool get_medal_is_medal(long medal_index) const;
    c_cui_string_id get_medal_name(long medal_index) const;
    c_cui_string_id get_medal_description(long medal_index) const;
    long get_medal_awarded_count(long medal_index) const;
    c_enum<e_commendation_progression_level, char, -1, 7> get_medal_commendation_level(long medal_index) const;
    short get_medal_commendation_medal_sprite_index(long medal_index) const;
    short get_medal_commendation_game_type_sprite_index(long medal_index) const;

    long get_page_count(void) const;
    c_cui_string_id get_page_name(long page_index) const;

    long get_column_count(void) const;
    c_cui_string_id get_column_name(long column_index) const;
    long get_column_sprite_index(long column_index) const;
    bool get_column_is_player_column(long column_index) const;
    long get_column_stat(long column_index) const;

protected:
    c_pgcr_campaign_data_component::s_pgcr_data const * get_pgcr_data(void) const;
    c_pgcr_campaign_data_component::s_pgcr_game_details const * get_game_details_data(void) const;
    c_pgcr_campaign_data_component::s_pgcr_player const * get_player_data(void) const;
    c_pgcr_campaign_data_component::s_pgcr_team const * get_team_data(void) const;
    c_pgcr_campaign_data_component::s_pgcr_page const * get_page_data(void) const;
    c_pgcr_campaign_data_component::s_pgcr_column const * get_column_data(long column_index) const;

private:
    c_pgcr_campaign_data_component * m_data_component; // 0x38
    long m_page_index; // 0x3C
    long m_row_index; // 0x40
}; // 0x44

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_CAMPAIGN_LIST_DATA_READER_COMPONENT_H__

