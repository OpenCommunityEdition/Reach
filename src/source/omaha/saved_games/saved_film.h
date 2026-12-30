#pragma once
#ifndef __SAVED_FILM_H__
#define __SAVED_FILM_H__

/* ---------- headers */

#include <string.h>
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_options.h"
#include "omaha\networking\tools\network_blf.h"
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
struct s_blf_chunk_server_signature
{
    s_blf_chunk_server_signature(void)
    {
        memset(this, 0, sizeof(*this));
        header.setup('ssig', sizeof(*this), 1, 1);
    }
    s_blf_header header;
    unsigned char m_data[56 - sizeof(s_blf_header)];
};

struct s_saved_film_marker
{
    s_saved_film_marker(void) : name() {}
    long m_tick;
    c_static_string<32> name;
};

struct s_blf_saved_film : public s_blffile_saved_game_file
{
public:
    struct s_blf_chunk_saved_film_header
    {
        s_blf_chunk_saved_film_header(void)
        {
            header.setup('flmh', sizeof(*this), get_major_version(), 1);
        }
        static long get_major_version(void)
        {
            long const k_build_number = 14;
            long const k_major_bits = 8;
            long const k_minor_bits = 16;
            long major_version = 0;
            major_version |= 0x1F;
            major_version <<= k_major_bits;
            major_version |= 0x36;
            major_version <<= k_minor_bits - k_major_bits;
            major_version |= k_build_number;
            return major_version;
        }
        s_blf_header header;
        unsigned char m_data_00C[0x92 - sizeof(s_blf_header)];
        bool m_is_film_clip;
        unsigned char m_data_093[292 - 0x93];
        s_saved_film_marker markers[32];
        unsigned char m_data_5A4[1448 - 292 - sizeof(s_saved_film_marker) * 32];
        s_game_options game_options;
        unsigned char m_tail[127000 - 1448 - sizeof(s_game_options)];
    };

    struct s_blf_chunk_saved_film_data
    {
        s_blf_chunk_saved_film_data(void)
        {
            header.setup('flmd', sizeof(*this), 1, 1);
        }
        s_blf_header header;
    };

    s_blf_saved_film(void);

    bool copy_to_and_validate(
        s_game_options * out_game_options,
        long * out_length_in_ticks,
        long * out_start_tick,
        bool * out_was_valid) const;

    s_blf_chunk_author author; // 0x2F0
    s_blf_chunk_saved_film_header film_header; // 0x340
    s_blf_chunk_server_signature server_signature; // 0x1F358
    s_blf_chunk_saved_film_data end_of_file; // 0x1F390
}; // 0x1F39C

inline s_blf_saved_film::s_blf_saved_film(void)
{
}

#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_FILM_H__
