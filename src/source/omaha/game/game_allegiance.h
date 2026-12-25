#pragma once
#ifndef __GAME_ALLEGIANCE_H__
#define __GAME_ALLEGIANCE_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_campaign_team
{
    k_campaign_team_none = -1,
    _campaign_team_first = 0,
    k_campaign_team_count = 8
};

/* ---------- definitions */

class c_game_team
{
public:
    c_game_team(void);
    void clear(void);
    bool is_valid(void) const;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum, s_default_enum_string_resolver> get_multiplayer_team(void) const;

    c_enum_no_init<e_campaign_team, char, k_campaign_team_none, k_campaign_team_count, s_default_enum_string_resolver> m_campaign_team;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum, s_default_enum_string_resolver> m_multiplayer_team;
};

/* ---------- prototypes */

extern c_game_team game_get_player_team(long player_index);
extern bool game_player_is_enemy(long player_index, long other_player_index);
extern bool game_team_is_enemy(c_game_team const & a, c_game_team const & b);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ALLEGIANCE_H__
