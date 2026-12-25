#ifndef __NETWORK_BLF_H__
#define __NETWORK_BLF_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum e_blf_file_authentication_type
{
    _blf_file_authentication_type_none = 0,
    k_blf_file_authentication_type_count = 4,
};

/* ---------- definitions */

struct s_blf_header
{
    long chunk_type; // 0x0
    long chunk_size; // 0x4
    short major_version; // 0x8
    short minor_version; // 0xA

    void setup(long type, long size, long major, long minor);
}; // 0xC

#pragma pack(push, 1)
struct s_blf_chunk_start_of_file
{
    s_blf_chunk_start_of_file(void);

    s_blf_header header; // 0x0
    short byte_order_mark; // 0xC
    char file_type[32]; // 0xE
    short padding2E; // 0x2E

    void initialize(void);
    void initialize_BE(void);
}; // 0x30

struct s_blf_chunk_author
{
    s_blf_chunk_author(void);

    s_blf_header header; // 0x0
    char build_name[16]; // 0xC
    unsigned __int64 build_identifier; // 0x1C
    char build_string[28]; // 0x24
    unsigned char padding[16]; // 0x40

    void initialize(void);
}; // 0x50

struct s_blf_chunk_content_header
{
    s_blf_chunk_content_header(void);

    s_blf_header header; // 0x0
    short build_major; // 0xC
    short build_minor; // 0xE
    s_content_item_metadata metadata; // 0x10

    void initialize(void);
}; // 0x2C0

struct s_blf_chunk_end_of_file
{
    s_blf_chunk_end_of_file(void);

    s_blf_header header; // 0x0
    long authentication_data_size; // 0xC
    c_enum<e_blf_file_authentication_type, unsigned char, 0, 4> authentication_type; // 0x10

    void initialize(void);
}; // 0x11
#pragma pack(pop)

struct s_blf_chunk_end_of_file_with_crc
    : public s_blf_chunk_end_of_file
{
    s_blf_chunk_end_of_file_with_crc(void);

    unsigned long crc; // 0x14
}; // 0x18

/* ---------- prototypes */

extern bool network_blf_verify_start_of_file(char const * buffer, long buffer_size, bool * out_byte_swapped, long * out_file_size);
extern bool network_blf_read_for_known_chunk(char const * buffer, long buffer_count, bool must_byte_swap, long desired_chunk_type, short desired_version_major, long * out_chunk_size, char const ** out_found_chunk_data, long * out_found_chunk_data_size, short * out_version_minor, bool * out_eof_found);
extern bool network_blf_verify_end_of_file(char const * buffer, long buffer_count, bool must_byte_swap, char const * eof_chunk_buffer, e_blf_file_authentication_type expected_authentication_type);
extern bool network_blf_find_chunk(char const * buffer, long buffer_size, bool byte_swapped, long chunk_type, short major_version, long * out_chunk_size, char const ** out_chunk, long * out_chunk_offset, short * out_minor_version, bool * out_end_of_file);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BLF_H__
