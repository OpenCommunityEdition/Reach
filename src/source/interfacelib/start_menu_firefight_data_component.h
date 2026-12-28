#pragma once
#ifndef __START_MENU_FIREFIGHT_DATA_COMPONENT_H__
#define __START_MENU_FIREFIGHT_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_menu_firefight_data_component : public c_cui_object_component
{
public:
    c_start_menu_firefight_data_component(void);

    void update_once(void);
    long get_firefight_map_id(void) const;
    wchar_t const * get_firefight_map_name(void) const;
    wchar_t const * get_firefight_map_description(void) const;
    wchar_t const * get_game_variant_display_name(void) const;
    wchar_t const * get_game_variant_display_description(void) const;
    c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> get_firefight_difficulty_level(void) const;
    c_cui_string_id get_firefight_difficulty_level_string(void) const;
    c_enum<e_campaign_metagame_scoring, char, 0, k_metagame_scoring_count> get_firefight_metagame_scoring(void) const;
    c_cui_string_id get_firefight_metagame_scoring_string(void) const;
    long get_firefight_skull_count(void) const;
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> get_firefight_skulls(void) const;
    bool is_paused(void) const;
    c_cui_string_id get_pause_state(void) const;

private:
    e_map_id m_map_id;
    wchar_t m_map_name[32];
    wchar_t m_map_description[128];
    c_static_wchar_string<128> m_game_variant_display_name;
    c_static_wchar_string<128> m_game_variant_display_description;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_MENU_FIREFIGHT_DATA_COMPONENT_H__

