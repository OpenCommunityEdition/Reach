#pragma once
#ifndef __ENGINE_GAME_OPTIONS_READER_COMPONENT_H__
#define __ENGINE_GAME_OPTIONS_READER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_engine.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_playback_type
{
    _game_playback_none = 0,
    _game_playback_local = 1,
    _game_playback_network_server = 2,
    _game_playback_network_client = 3,
    k_game_playback_count = 4
};

/* ---------- definitions */

struct s_game_engine_type_string_resolver;

class c_engine_game_options_reader_component :
    public c_cui_object_component
{
public:
    c_engine_game_options_reader_component(void);
    c_engine_game_options_reader_component(c_engine_game_options_reader_component const & other);

    c_enum<e_game_mode, char, 0, 6, s_default_enum_string_resolver> get_game_mode(void) const;
    c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> get_game_engine_type(void) const;
    long get_map_id(void) const;
    long get_campaign_id(void) const;
    c_enum<e_campaign_difficulty_level, char, -1, 4, s_default_enum_string_resolver> get_campaign_difficulty_level(void) const;
    short get_campaign_insertion_point(void) const;
    bool is_campaign_metagame_enabled(void) const;
    c_enum<e_campaign_metagame_scoring, char, 0, 3, s_default_enum_string_resolver> get_campaign_metagame_scoring(void) const;
    c_enum<e_game_playback_type, char, 0, 4, s_default_enum_string_resolver> get_game_playback_type(void) const;
    bool is_matchmade_game(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ENGINE_GAME_OPTIONS_READER_COMPONENT_H__

