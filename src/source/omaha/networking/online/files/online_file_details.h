#pragma once
#ifndef __ONLINE_FILE_DETAILS_H__
#define __ONLINE_FILE_DETAILS_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_listing.h"
#include "omaha\networking\online\files\online_file_request.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_tag;

#pragma pack(push, 1)
struct s_online_file_details_tag
{
    char tag_string[23]; // 0x0
    unsigned char unknown17[4]; // 0x17
}; // 0x1B
#pragma pack(pop)

class c_online_file_details
{
public:
    static unsigned int const k_max_screenshot_size = 20480;
    static unsigned int const k_max_tag_count = 7;

    c_online_file_details(void);

    bool start_download(void);
    void update(void);
    void reset(void);

    void set_user_xuid(unsigned __int64 user_xuid);
    void set_share_id(unsigned __int64 share_id);
    void set_server_file_id(unsigned __int64 server_file_id);
    unsigned __int64 get_user_xuid(void) const;
    unsigned __int64 get_share_id(void) const;

    bool is_busy(void) const;
    bool is_complete(void) const;
    bool succeeded(void) const;

    unsigned int get_tag_count(void) const;
    void get_tag(unsigned int tag_index, s_online_file_tag * out_tag) const;
    unsigned int get_screenshot_size(void) const;
    unsigned char const * get_screenshot(void) const;

private:
    static unsigned int const k_response_buffer_size =
        sizeof(s_blf_chunk_start_of_file) +
        sizeof(s_blf_header) + sizeof(s_online_file_listing) + sizeof(s_online_file_listing_entry) +
        k_max_screenshot_size + k_max_tag_count * sizeof(((s_online_file_details_tag *)0)->tag_string) +
        sizeof(s_blf_chunk_end_of_file);

    bool process_response(long response_size);
    s_online_file_listing const * process_fileshare_items(char const * chunk_data, long chunk_data_size);

    char m_response_buffer[k_response_buffer_size]; // 0x0
    c_online_files_transient_request m_request; // 0x53B4
    unsigned __int64 m_user_xuid; // 0x53C8
    unsigned __int64 m_share_id; // 0x53D0
    unsigned __int64 m_server_file_id; // 0x53D8
    s_online_file_listing const * m_listing; // 0x53E0
}; // 0x53E8

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_DETAILS_H__

