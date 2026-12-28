#ifndef __ONLINE_FILE_SUMMARY_LISTING_H__
#define __ONLINE_FILE_SUMMARY_LISTING_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\files\online_file_request.h"

/* ---------- constants */

/* ---------- definitions */

#pragma pack(push, 4)

struct s_online_file_summary_listing_entry
{
    union
    {
    unsigned char unknown0[8]; // 0x0
        unsigned __int64 share_id;
    };
    long screenshot_count; // 0x8
    long film_count; // 0xC
    long game_variant_count; // 0x10
    long map_variant_count; // 0x14
    union
    {
    unsigned char unknown18[12]; // 0x18
        unsigned __int64 timestamp;
    };
}; // 0x24

struct s_online_file_summary_listing
{
    unsigned short entry_count; // 0x0
    unsigned short unknown2; // 0x2
}; // 0x4, followed by the entries

#pragma pack(pop)

class c_online_file_summary_listing
{
public:
    c_online_file_summary_listing(char * response_buffer, long response_buffer_size);
    ~c_online_file_summary_listing(void);

    bool start_download(c_network_http_request_description const * description)
    {
        m_listing = NULL;
        return m_request.start(description, _online_lsp_service_type_mass_storage);
    }
    void update(void);
    void reset(void);
    bool is_busy(void) const;
    bool is_complete(void) const;
    bool succeeded(void) const;
    long get_entry_count(void) const;
    s_online_file_summary_listing_entry const * get_entry(long entry_index) const;

private:
    bool process_response(long response_size);
    s_online_file_summary_listing const * process_fileshare_info(char const * response_buffer, long response_size);

    c_online_files_transient_request m_request; // 0x0
    s_online_file_summary_listing const * m_listing; // 0x10
}; // 0x14

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_SUMMARY_LISTING_H__


