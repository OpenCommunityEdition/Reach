#pragma once
#ifndef __GAME_ENGINE_TEAM_H__
#define __GAME_ENGINE_TEAM_H__

/* ---------- headers */

/* ---------- constants */

enum e_map_id;

/* ---------- definitions */

class c_game_variant;

/* ---------- prototypes */

extern long game_engine_variant_get_maximum_team_count(c_game_variant const * variant, e_map_id map_id);

extern bool game_engine_variant_uses_fireteams(c_game_variant const * variant);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_TEAM_H__
