#pragma once
#ifndef __ONLINE_FILE_PREDEFINED_SEARCH_LISTING_H__
#define __ONLINE_FILE_PREDEFINED_SEARCH_LISTING_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_listing.h"

/* ---------- constants */

/* ---------- definitions */

enum e_content_item_category;

class c_online_file_predefined_search_listing : public c_online_file_listing
{
public:
    c_online_file_predefined_search_listing(void);
    ~c_online_file_predefined_search_listing(void);

    void set_user_xuid(unsigned __int64 user_xuid);
    void set_search_id(long search_id);
    void set_content_item_category(e_content_item_category content_item_category);
    void set_page_index(long page_index);
    bool start_download(void);

    unsigned __int64 get_user_xuid(void) const;
    long get_search_id(void) const;
    e_content_item_category get_content_item_category(void) const;
    long get_page_index(void) const;

private:
    static unsigned int const k_response_buffer_size = 34029;

    unsigned __int64 m_user_xuid;                       // 0x18
    long m_search_id;                                   // 0x20
    e_content_item_category m_content_item_category;    // 0x24
    long m_page_index;                                  // 0x28
    char m_response_buffer[k_response_buffer_size];     // 0x2C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_PREDEFINED_SEARCH_LISTING_H__

