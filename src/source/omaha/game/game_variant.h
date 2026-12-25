#ifndef __GAME_VARIANT_H__
#define __GAME_VARIANT_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;

#pragma pack(push, 1)
struct s_blf_chunk_game_variant
{
    enum
    {
        k_chunk_type = 'mpvr',
        k_version_major = 54,
        k_version_minor = 1,
    };

    s_blf_chunk_game_variant(void)
    {
        header.setup(k_chunk_type, sizeof(s_blf_chunk_game_variant), k_version_major, k_version_minor);
    }

    void encode_from(c_game_variant const * variant);

    s_blf_header header; // 0x0
    unsigned char m_encoded_variant[20508]; // 0xC
}; // 0x5028

struct s_blffile_game_variant : public s_blffile_saved_game_file
{
    s_blffile_game_variant(void)
    {
    }

    s_blf_chunk_game_variant variant; // 0x2F0
    s_blf_chunk_end_of_file end_of_file; // 0x5318
}; // 0x5329
#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_VARIANT_H__

