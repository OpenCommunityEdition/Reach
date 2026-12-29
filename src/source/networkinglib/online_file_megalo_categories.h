#pragma once
#ifndef __ONLINE_FILE_MEGALO_CATEGORIES_H__
#define __ONLINE_FILE_MEGALO_CATEGORIES_H__

/* ---------- headers */

#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

enum
{
    k_online_file_megalo_categories_maximum_count = 31,
};

/* ---------- definitions */

struct s_online_file_megalo_category
{
    unsigned char data[68];
};

struct s_online_file_megalo_categories_chunk
{
    enum
    {
        k_chunk_type = 'fmca',
        k_chunk_major_version = 1,
    };

    long count; // 0x000
    s_online_file_megalo_category categories[k_online_file_megalo_categories_maximum_count]; // 0x004
}; // 0x844 (2116 bytes)

class c_online_file_megalo_categories
{
public:
    c_online_file_megalo_categories(void);
    void update(void);

private:
    bool process_response(char const * buffer, long buffer_length);

    c_http_stored_buffer_downloader<2189> m_downloader; // 0x000
    s_online_file_megalo_categories_chunk const * m_categories; // 0xF20
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_MEGALO_CATEGORIES_H__

