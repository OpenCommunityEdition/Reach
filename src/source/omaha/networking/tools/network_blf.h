#ifndef __NETWORK_BLF_H__
#define __NETWORK_BLF_H__
#pragma once

/* ---------- headers */

#include <new>

#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum e_blf_file_authentication_type
{
    _blf_file_authentication_type_none = 0,
    _blf_file_authentication_type_crc = 1,
    _blf_file_authentication_type_sha1 = 2,
    _blf_file_authentication_type_rsa = 3,
    k_blf_file_authentication_type_count = 4,
};

enum e_blf_file_compression_type
{
    _blf_file_compression_type_lzw = 0,
    k_blf_file_compression_type_count = 1,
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
    enum
    {
        k_chunk_type = '_blf',
        k_version_major = 1,
        k_version_minor = 2,
    };

    s_blf_chunk_start_of_file(void);

    s_blf_header header; // 0x0
    unsigned short byte_order_mark; // 0xC
    char file_type[32]; // 0xE
    char alignment_padding_unused[2]; // 0x2E

    void initialize(void);
    void initialize_BE(void);
}; // 0x30

struct s_blf_chunk_author
{
    enum
    {
        k_chunk_type = 'athr',
        k_version_major = 3,
        k_version_minor = 1,
    };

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
    enum
    {
        k_chunk_type = 'chdr',
        k_version_major = 10,
        k_version_minor = 2,
    };

    s_blf_chunk_content_header(void);

    s_blf_header header; // 0x0
    short build_major; // 0xC
    short build_minor; // 0xE
    s_content_item_metadata metadata; // 0x10

    void initialize(void);
}; // 0x2C0

struct s_blf_chunk_end_of_file
{
    enum
    {
        k_chunk_type = '_eof',
        k_version_major = 1,
        k_version_minor = 1,
    };

    s_blf_chunk_end_of_file(void);

    s_blf_header header; // 0x0
    long authentication_data_size; // 0xC
    c_enum<e_blf_file_authentication_type, unsigned char, 0, 4> authentication_type; // 0x10

    void initialize(void);
}; // 0x11

struct s_blf_chunk_end_of_file_with_crc
{
    enum
    {
        k_chunk_type = '_eof',
        k_version_major = 1,
        k_version_minor = 1,
    };

    s_blf_chunk_end_of_file_with_crc(void);

    s_blf_header header; // 0x0
    long authentication_data_size; // 0xC
    c_enum<e_blf_file_authentication_type, unsigned char, 0, 4> authentication_type; // 0x10
    unsigned long authenticator_crc; // 0x11

    void initialize(void);
}; // 0x15

struct s_blf_chunk_end_of_file_with_sha1
{
    enum
    {
        k_chunk_type = '_eof',
        k_version_major = 1,
        k_version_minor = 1,
    };

    s_blf_chunk_end_of_file_with_sha1(void);

    s_blf_header header; // 0x0
    long authentication_data_size; // 0xC
    c_enum<e_blf_file_authentication_type, unsigned char, 0, 4> authentication_type; // 0x10
    unsigned char hash[256]; // 0x11

    void initialize(void);
}; // 0x111

struct s_blf_chunk_end_of_file_with_rsa
{
    enum
    {
        k_chunk_type = '_eof',
        k_version_major = 1,
        k_version_minor = 1,
    };

    s_blf_chunk_end_of_file_with_rsa(void);

    s_blf_header header; // 0x0
    long authentication_data_size; // 0xC
    c_enum<e_blf_file_authentication_type, unsigned char, 0, 4> authentication_type; // 0x10
    unsigned char signature[256]; // 0x11

    void initialize(void);
}; // 0x111

struct s_blf_chunk_parent
{
    enum
    {
        k_chunk_type = '_par',
        k_version_major = 2,
        k_version_minor = 1,
    };

    s_blf_chunk_parent(void);

    s_blf_header header; // 0x0
    long number_of_children; // 0xC

    void initialize(void);
}; // 0x10

struct s_blf_chunk_compressed_data
{
    enum
    {
        k_chunk_type = '_cmp',
        k_version_major = 1,
        k_version_minor = 1,
    };

    s_blf_chunk_compressed_data(void);

    s_blf_header header; // 0x0
    c_enum<e_blf_file_compression_type, unsigned char, 0, 1> compression_type; // 0xC
    long uncompressed_size; // 0xD

    void initialize(void);
}; // 0x11
#pragma pack(pop)

class c_network_blf_buffer_reader
{
public:
    static char const * find_chunk(char const * buffer, long buffer_count, long desired_chunk_type, short desired_version_major, e_blf_file_authentication_type authentication_type, long * out_data_length);
};

class c_network_blf_writer
{
public:
    c_network_blf_writer(unsigned char * buffer, long buffer_bytes);
    void start(void);
    long finish(void);

    template<typename t_chunk>
    t_chunk * add_chunk(void)
    {
        long bytes_remaining;
        t_chunk * result = NULL;
        bytes_remaining = m_buffer_bytes - m_current_buffer_byte;
        long chunk_size = sizeof(t_chunk);
        long eof_size = sizeof(s_blf_chunk_end_of_file);
        assert_decomp(m_current_buffer_byte != 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/tools/network_blf.h", 318);
        if (bytes_remaining - chunk_size >= eof_size)
        {
            result = add_chunk_internal<t_chunk>();
        }
        return result;
    }

private:
    template<typename t_chunk>
    t_chunk * add_chunk_internal(void)
    {
        t_chunk * chunk = reinterpret_cast<t_chunk *>(m_buffer + m_current_buffer_byte);
        new (chunk) t_chunk();
        m_current_buffer_byte += sizeof(t_chunk);
        return chunk;
    }

    unsigned char * m_buffer; // 0x0
    long m_buffer_bytes; // 0x4
    long m_current_buffer_byte; // 0x8
}; // 0xC

/* ---------- prototypes */

extern bool network_blf_verify_start_of_file(char const * buffer, long buffer_size, bool * out_byte_swapped, long * out_file_size);
extern bool network_blf_read_for_known_chunk(char const * buffer, long buffer_count, bool must_byte_swap, long desired_chunk_type, short desired_version_major, long * out_chunk_size, char const ** out_found_chunk_data, long * out_found_chunk_data_size, short * out_version_minor, bool * out_eof_found);
extern bool network_blf_verify_end_of_file(char const * buffer, long buffer_count, bool must_byte_swap, char const * eof_chunk_buffer, e_blf_file_authentication_type expected_authentication_type);
extern bool network_blf_find_chunk(char const * buffer, long buffer_size, bool byte_swapped, long chunk_type, short major_version, long * out_chunk_size, char const ** out_chunk, long * out_chunk_offset, short * out_minor_version, bool * out_end_of_file);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BLF_H__
