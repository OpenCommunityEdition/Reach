#ifndef __NETWORKING_SQUAD_SESSION_READER_COMPONENT_H__
#define __NETWORKING_SQUAD_SESSION_READER_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "interfacelib\available_rosters_list_data_component.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant_component;
class c_map_variant_component;
class c_film_description_component;

class c_networking_squad_session_reader_component :
    public c_cui_object_component
{
public:
    c_networking_squad_session_reader_component(void);
    c_networking_squad_session_reader_component(c_networking_squad_session_reader_component const & other);
    virtual ~c_networking_squad_session_reader_component(void);

    c_enum<e_campaign_difficulty_level, char, -1, 4> get_campaign_difficulty_level(void) const;
    short get_campaign_insertion_point(void) const;
    c_enum<e_campaign_metagame_scoring, char, 0, 3> get_campaign_metagame_scoring(void) const;
    c_flags<e_game_skulls, unsigned long, 17> get_game_skulls(void) const;
    c_enum<e_gui_network_session_advertisement_mode, char, 0, 5> get_advertisement_mode(void) const;
    bool is_closed(void) const;
    long get_max_player_count(void) const;
    unsigned short get_hopper_id(void) const;
    c_game_variant_component * get_game_variant(void) const;
    c_map_variant_component * get_multiplayer_map_variant(void) const;
    c_film_description_component * get_film_description(void) const;
    c_enum<e_network_session_privacy, char, 0, 4> get_privacy(void) const;

protected:
    c_networking_squad_session_reader_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    unsigned char m_reader_data[0xB18 - sizeof(c_cui_object_component)];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_game_variant_component * c_networking_squad_session_reader_component::get_game_variant(void) const
{
    return NULL;
}

inline c_map_variant_component * c_networking_squad_session_reader_component::get_multiplayer_map_variant(void) const
{
    return NULL;
}

inline c_film_description_component * c_networking_squad_session_reader_component::get_film_description(void) const
{
    return NULL;
}

#endif // __NETWORKING_SQUAD_SESSION_READER_COMPONENT_H__

