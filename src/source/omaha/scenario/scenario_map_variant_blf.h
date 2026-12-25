#ifndef __SCENARIO_MAP_VARIANT_BLF_H__
#define __SCENARIO_MAP_VARIANT_BLF_H__
#pragma once

/* ---------- headers */

#include "omaha\cache\security_functions.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

/* ---------- definitions */

class c_map_variant;

#pragma pack(push, 1)
struct s_blf_chunk_map_variant
{
    s_blf_chunk_map_variant(void);

    void serialize(unsigned char * buffer, long * buffer_size) const;
    void deserialize(unsigned char const * buffer, long buffer_size);
    void encode_from(c_map_variant const * variant);
    bool decode_to(c_map_variant * variant) const;

    s_blf_header header; // 0x0
    s_network_http_request_hash hash; // 0xC
    long encoded_size; // 0x20
    unsigned char bitstream_encoded_map_variant[0x7000]; // 0x24
    unsigned char pad[4]; // 0x7024
}; // 0x7028

struct s_blffile_map_variant : public s_blffile_saved_game_file
{
    s_blffile_map_variant(void)
    {
        start_of_file.initialize();
        content_header.initialize();
        end_of_file.initialize();
    }

    bool copy_to_and_validate(c_map_variant * map_variant, bool * out_valid) const;

    s_blf_chunk_map_variant variant; // 0x2F0
    s_blf_chunk_end_of_file end_of_file; // 0x7318
}; // 0x7329

struct s_blffile_hopper_map_variant
{
    s_blffile_hopper_map_variant(void);

    bool copy_to_and_validate(c_map_variant * map_variant, bool * out_valid) const;
    void serialize(unsigned char * buffer, long * buffer_size) const;
    bool deserialize(unsigned char const * buffer, long buffer_size);

    s_blf_chunk_start_of_file start_of_file; // 0x0
    s_blf_chunk_map_variant variant; // 0x30
    s_blf_chunk_end_of_file end_of_file; // 0x7058
    unsigned char pad[3]; // 0x7069
}; // 0x706C
#pragma pack(pop)

/* ---------- prototypes */

extern bool read_map_variant_blf_from_buffer(unsigned char * buffer, long buffer_size, s_blffile_hopper_map_variant * out_blf);
extern bool read_map_variant_from_blf(s_blffile_hopper_map_variant const * blf, c_map_variant * out_variant);
extern bool extract_map_variant_from_blf_buffer(char const * buffer, long buffer_size, c_map_variant * map_variant, bool * out_valid);

/* ---------- globals */

extern bool g_require_secure_variants;

#endif // __SCENARIO_MAP_VARIANT_BLF_H__
