#pragma once
#ifndef __GAME_ALLEGIANCE_H__
#define __GAME_ALLEGIANCE_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_configuration.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_campaign_team
{
    k_campaign_team_none = -1,
    _campaign_team_first = 0,
    _campaign_team_player = 1,
    _campaign_team_covenant_player = 7,
    k_campaign_team_count = 8
};

/* ---------- definitions */

class c_game_team
{
public:
    c_game_team(void);
    c_game_team build_from_campaign_team(e_campaign_team campaign_team);
    void clear(void);
    bool operator==(c_game_team other) const;
    bool is_valid(void) const;
    bool multiplayer_team_valid(void) const;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum, s_default_enum_string_resolver> get_multiplayer_team(void) const;
    c_game_team build_from_multiplayer_team(e_multiplayer_team multiplayer_team);
    c_enum_no_init<e_campaign_team, char, k_campaign_team_none, k_campaign_team_count, s_default_enum_string_resolver> get_campaign_team(void) const;

    c_enum_no_init<e_campaign_team, char, k_campaign_team_none, k_campaign_team_count, s_default_enum_string_resolver> m_campaign_team;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum, s_default_enum_string_resolver> m_multiplayer_team;
};

/* ---------- prototypes */

extern c_game_team game_get_player_team(long player_index);
extern bool game_player_is_enemy(long player_index, long other_player_index);
extern bool game_campaign_team_is_enemy(e_campaign_team team_a, e_campaign_team team_b);
extern bool game_team_is_enemy(c_game_team const & a, c_game_team const & b);
extern bool game_team_is_not_enemy(c_game_team const & a, c_game_team const & b);
extern bool game_team_is_traitor(c_game_team const & a, c_game_team const & b);
extern bool game_team_is_friendly(c_game_team const & a, c_game_team const & b);
extern c_game_team game_get_object_team(long object_index);

extern bool game_allegiance_betrayal_exists(void);

/* ---------- globals */

/* ---------- public code */

// the target compiles this accessor from game_constants.h
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_constants.h"

inline c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum, s_default_enum_string_resolver> c_game_team::get_multiplayer_team(void) const
{
    assert_tag_debug_untracked_jul_11_2011(279, m_multiplayer_team.in_range());
    return m_multiplayer_team;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

inline e_campaign_team & operator++(e_campaign_team & campaign_team)
{
    campaign_team = static_cast<e_campaign_team>(campaign_team + 1);
    return campaign_team;
}

#endif // __GAME_ALLEGIANCE_H__
