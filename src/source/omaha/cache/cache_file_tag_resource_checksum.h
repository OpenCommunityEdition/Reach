#pragma once
#ifndef __CACHE_FILE_TAG_RESOURCE_CHECKSUM_H__
#define __CACHE_FILE_TAG_RESOURCE_CHECKSUM_H__

/* ---------- headers */

#include "omaha\cache\security_functions.h"

/* ---------- constants */

enum e_cache_file_resource_hash
{
    _cache_file_resource_hash_entire = 0,
    _cache_file_resource_hash_head_chunk,
    _cache_file_resource_hash_tail_chunk,
    k_cache_file_resource_hash_count,
};

/* ---------- definitions */

struct s_cache_file_resource_checksum
{
    unsigned long crc;
    union
    {
    unsigned char hash_data[60];
    s_network_http_request_hash hashes[k_cache_file_resource_hash_count];
    };
};

class c_cache_file_resource_checksum_incremental
{
public:
    c_cache_file_resource_checksum_incremental(void) : m_active(false) {}
    bool begin(void);
    void update(void const * buffer, unsigned long buffer_size);
    bool finish(s_cache_file_resource_checksum * checksum);

private:
    static long const k_working_memory_size = 88;
    static long const k_chunk_size = 1024;

    bool m_active;
    unsigned __int64 m_bytes_processed;
    unsigned long m_crc_value;
    unsigned char m_hash_working_memory[k_working_memory_size];
    unsigned char m_head_chunk[k_chunk_size];
    unsigned char m_tail_chunk[k_chunk_size];
};

/* ---------- prototypes */

extern bool cache_file_resource_checksum_compute(void const * buffer, unsigned long buffer_size, s_cache_file_resource_checksum * checksum);
extern bool cache_file_resource_checksum_validate(void const * buffer, unsigned long size, struct s_cache_file_resource_checksum const * checksum);
extern bool cache_file_resource_checksum_validate_fast(void const * buffer, unsigned long size, struct s_cache_file_resource_checksum const * checksum);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_TAG_RESOURCE_CHECKSUM_H__
