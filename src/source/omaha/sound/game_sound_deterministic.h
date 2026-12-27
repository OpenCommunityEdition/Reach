#pragma once
#ifndef __GAME_SOUND_DETERMINISTIC_H__
#define __GAME_SOUND_DETERMINISTIC_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_game_sound_deterministic_permutation;

/* ---------- prototypes */

extern void game_sound_deterministic_handle_tag_reload(void);
extern bool game_sound_deterministic_sound_delayed(long sound_definition_index);
extern bool game_sound_deterministic_permutation_valid(long sound_definition_index, s_game_sound_deterministic_permutation const * deterministic_permutation);
extern float game_sound_deterministic_get_permutation_playing_time(long sound_definition_index, s_game_sound_deterministic_permutation const * deterministic_permutation);
extern void game_sound_deterministic_make_permutation_invalid(s_game_sound_deterministic_permutation * deterministic_permutation);
extern void game_sound_deterministic_pick_permutation(long sound_definition_index, bool allow_skip, s_game_sound_deterministic_permutation * out_permutation, bool * out_succeeded);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SOUND_DETERMINISTIC_H__

