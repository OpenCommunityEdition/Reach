#pragma once
#ifndef __SAVED_FILM_H__
#define __SAVED_FILM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_saved_film_director
{
public:
    static bool player_is_film_recorder(long player_index);
    static bool unit_is_film_recorder(long unit_index);
};

struct s_game_options;

struct s_blf_saved_film
{
public:
    bool copy_to_and_validate(
        s_game_options * out_game_options,
        long * out_length_in_ticks,
        long * out_start_tick,
        bool * out_was_valid) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_FILM_H__
