#pragma once
#ifndef __ATTRACT_MODE_H__
#define __ATTRACT_MODE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum e_movie_type
{
    _bink_attract1_movie = 0,
    _bink_attract2_movie = 1,
    _bink_attract3_movie = 2,
    k_attract_mode_movie_count = 3,
    _bink_intro_movie = 3,
    _bink_outro_movie = 4,
    _bink_story_movie = 5,
    k_bink_movie_count = 6,
    k_no_movie = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool attract_mode_should_music_be_playing(void);
extern bool attract_mode_should_start(void);
extern void attract_mode_set_countdown_length(long countdown_length);
extern void attract_mode_start(void);
extern void game_end_credits_start(void);
extern void attract_mode_reset_timer(void);
extern bool attract_mode_get_built_in_movie_path(e_movie_type movie, c_static_string<256> * out_fullpath);
extern bool attract_mode_get_movie_path(char const * movie_name, c_static_string<256> * out_fullpath);

/* ---------- globals */

/* ---------- public code */

#endif // __ATTRACT_MODE_H__
