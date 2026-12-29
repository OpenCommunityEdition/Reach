#pragma once
#ifndef __SAVED_FILM_H__
#define __SAVED_FILM_H__

/* ---------- headers */

#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

/* ---------- definitions */

class c_saved_film_director
{
public:
    static bool player_is_film_recorder(long player_index);
    static bool unit_is_film_recorder(long unit_index);
};

struct s_game_options;

#pragma pack(push, 1)
struct s_blf_saved_film : public s_blffile_saved_game_file
{
public:
    s_blf_saved_film(void);

    bool copy_to_and_validate(
        s_game_options * out_game_options,
        long * out_length_in_ticks,
        long * out_start_tick,
        bool * out_was_valid) const;

    unsigned char author[0x50]; // 0x2F0
    unsigned char film_header[0x1F018]; // 0x340
    unsigned char server_signature[0x38]; // 0x1F358
    unsigned char end_of_file[0xC]; // 0x1F390
}; // 0x1F39C
#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_FILM_H__
