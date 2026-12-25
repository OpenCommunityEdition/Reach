#ifndef __SCENARIO_MAP_VARIANT_BLF_H__
#define __SCENARIO_MAP_VARIANT_BLF_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

/* ---------- definitions */

class c_map_variant;

#pragma pack(push, 1)
struct s_blf_chunk_map_variant
{
    s_blf_chunk_map_variant(void);

    void encode_from(c_map_variant const * variant);

    s_blf_header header; // 0x0
    unsigned char m_encoded_variant[28700]; // 0xC
}; // 0x7028

struct s_blffile_map_variant : public s_blffile_saved_game_file
{
    s_blffile_map_variant(void)
    {
        start_of_file.initialize();
        content_header.initialize();
        end_of_file.initialize();
    }

    s_blf_chunk_map_variant variant; // 0x2F0
    s_blf_chunk_end_of_file end_of_file; // 0x7318
}; // 0x7329
#pragma pack(pop)

struct s_blffile_hopper_map_variant
{
    s_blffile_hopper_map_variant(void);

    unsigned char m_data[0x7070]; // 0xE5F0 - 30080 = 28784 = 0x7070
};

/* ---------- prototypes */

extern bool read_map_variant_blf_from_buffer(unsigned char * buffer, long buffer_size, s_blffile_hopper_map_variant * out_blf);
extern bool read_map_variant_from_blf(s_blffile_hopper_map_variant const * blf, c_map_variant * out_variant);

#endif // __SCENARIO_MAP_VARIANT_BLF_H__
