#ifndef __ONLINE_FILE_PREDEFINED_SEARCH_QUERIES_H__
#define __ONLINE_FILE_PREDEFINED_SEARCH_QUERIES_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

/* ---------- definitions */

#pragma pack(push, 4)
struct s_online_file_predefined_search_query
{
    long predefined_search_id; // 0x000
    unsigned __int64 share_id; // 0x004
    unsigned char query_payload[576]; // 0x00C
}; // 0x24C (588 bytes)

struct s_online_file_predefined_search_queries
{
    unsigned int query_count; // 0x000
    s_online_file_predefined_search_query queries[0]; // 0x004
};
#pragma pack(pop)

class c_online_files_predefined_search_queries
{
public:
    c_online_files_predefined_search_queries(void);
    void update(void);
    e_download_status get_download_status(void);
    unsigned int get_count(void) const;
    s_online_file_predefined_search_query const * get(unsigned int index) const;

private:
    bool process_response(char const * response_buffer, long response_size);

    c_http_stored_buffer_downloader<5961> m_downloader; // 0x0000
    s_online_file_predefined_search_queries const * m_queries; // 0x1DDC
}; // 0x1DE0 (7648 bytes)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_PREDEFINED_SEARCH_QUERIES_H__

