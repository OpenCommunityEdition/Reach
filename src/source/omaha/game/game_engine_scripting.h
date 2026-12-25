#pragma once
#ifndef __GAME_ENGINE_SCRIPTING_H__
#define __GAME_ENGINE_SCRIPTING_H__

/* ---------- headers */

#include "omaha\game\game_allegiance.h"
#include "omaha\game\player_configuration.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void game_engine_scripting_initialize(void);
extern void game_engine_scripting_dispose(void);
extern void game_engine_scripting_initialize_for_new_map(void);
extern void game_engine_scripting_dispose_from_old_map(void);
extern long game_engine_player_count_by_team(e_multiplayer_team team_index);
extern long game_engine_players_by_team(e_multiplayer_team team_index);
extern long game_engine_active_player_count_by_team(e_multiplayer_team team_index);
extern void game_engine_finish_game(void);
extern void game_engine_game_won(e_multiplayer_team team_index);
extern void game_engine_respawn_override_timers(e_multiplayer_team team_index);
extern void game_engine_form_team_allegiance(e_campaign_team campaign_team, e_multiplayer_team multiplayer_team);
extern void game_engine_ai_scripting_allegiance(e_campaign_team campaign_team, e_multiplayer_team multiplayer_team);
extern void game_engine_mp_team_allegiance(e_multiplayer_team team1_index, e_multiplayer_team team2_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_SCRIPTING_H__
