#ifndef __ONLINE_FILE_LISTING_H__
#define __ONLINE_FILE_LISTING_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\online\files\online_file_request.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

#pragma pack(push, 4)

struct s_online_file_listing_entry
{
    s_online_file_metadata metadata; // 0x0
    unsigned long screenshot_size; // 0x298
}; // 0x29C

struct s_online_file_listing
{
    static unsigned int const k_max_entry_count = 100;

    unsigned __int64 player_xuid; // 0x0
    char player_gamertag[20]; // 0x8
    unsigned long quota_byte_count; // 0x1C
    unsigned char quota_slot_count; // 0x20
    unsigned short entry_count; // 0x22
    unsigned char message_length; // 0x24
    s_online_file_listing_entry entries[0]; // 0x28
}; // 0x28, followed by the entries and then the message characters

#pragma pack(pop)

class c_online_file_listing
{
public:
    c_online_file_listing(char * response_buffer, long response_buffer_size);
    ~c_online_file_listing(void);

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
    bool get_message(c_static_wchar_string<256> * out_message) const;
    long get_entry_count(void) const;
    s_online_file_metadata const * get_entry_metadata(long entry_index) const;
    char const * get_player_gamertag(void) const;
    unsigned long get_quota_byte_count(void) const;
    unsigned char get_quota_slot_count(void) const;

private:
    bool process_response(long response_size);
    s_online_file_listing const * process_fileshare_items(char const * chunk_data, long chunk_data_size);

    c_online_files_transient_request m_request; // 0x0
    s_online_file_listing const * m_listing; // 0x10
}; // 0x14

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_LISTING_H__

