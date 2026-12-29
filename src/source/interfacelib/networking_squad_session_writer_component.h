#pragma once
#ifndef __NETWORKING_SQUAD_SESSION_WRITER_COMPONENT_H__
#define __NETWORKING_SQUAD_SESSION_WRITER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\available_rosters_list_data_component.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\components\networking_squad_session_reader_component.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant_component;
class c_map_variant_component;
class c_film_description_component;

class c_networking_squad_session_writer_component :
    public c_networking_squad_session_reader_component
{
public:
    c_networking_squad_session_writer_component(void);
    c_networking_squad_session_writer_component(c_networking_squad_session_writer_component const & other);

    bool set_campaign_difficulty_level(c_enum<e_campaign_difficulty_level, char, -1, 4> difficulty_level);
    long get_campaign_id(void) const
    {
        return m_campaign_id;
    }
    bool set_campaign_id(long campaign_id);
    bool set_campaign_insertion_point(short insertion_point);
    long get_map_id(void) const
    {
        return m_map_id;
    }
    bool set_campaign_map_id(long map_id);
    bool set_campaign_metagame_scoring(c_enum<e_campaign_metagame_scoring, char, 0, 3> metagame_scoring);
    bool set_game_skulls(c_flags<e_game_skulls, unsigned long, 17> skulls);
    void set_advertisement_mode(c_enum<e_gui_network_session_advertisement_mode, char, 0, 5> advertisement_mode);
    void set_closed(bool closed);
    void set_max_player_count(long max_player_count);
    bool set_hopper_id(unsigned short hopper_id);
    bool set_firefight_map_id(long map_id);
    bool set_multiplayer_map_id(long map_id);
    bool set_game_variant(c_game_variant_component * game_variant_component);
    bool set_multiplayer_map_variant(c_map_variant_component * map_variant_component);
    bool set_film_description(c_film_description_component * film_description_component);
    bool set_privacy(c_enum<e_network_session_privacy, char, 0, 4> privacy);

private:
    e_campaign_id m_campaign_id; // 0xB18
    e_map_id m_map_id; // 0xB1C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORKING_SQUAD_SESSION_WRITER_COMPONENT_H__

