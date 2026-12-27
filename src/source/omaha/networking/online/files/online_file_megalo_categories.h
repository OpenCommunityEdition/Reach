#ifndef __ONLINE_FILE_MEGALO_CATEGORIES_H__
#define __ONLINE_FILE_MEGALO_CATEGORIES_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_megalo_category
{
    long category_id;
    char name[64];
}; // 0x44

struct s_online_file_megalo_categories
{
    unsigned int count;
    s_online_file_megalo_category categories[0];
};

class c_online_file_megalo_categories
{
public:
    static unsigned int const k_max_count = 31;

    c_online_file_megalo_categories(void);
    void update(void);
    e_download_status get_download_status(void);
    unsigned int get_count(void) const;
    s_online_file_megalo_category const * get(unsigned int index) const;

private:
    static unsigned int const k_response_buffer_size = 2189;

    bool process_response(char const * response, long response_length);

    c_http_stored_buffer_downloader<k_response_buffer_size> m_downloader; // 0x0
    s_online_file_megalo_categories const * m_categories; // 0xF20
}; // 0xF24

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_MEGALO_CATEGORIES_H__

