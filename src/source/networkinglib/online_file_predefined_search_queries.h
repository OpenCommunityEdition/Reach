#pragma once
#ifndef __ONLINE_FILE_PREDEFINED_SEARCH_QUERIES_H__
#define __ONLINE_FILE_PREDEFINED_SEARCH_QUERIES_H__

/* ---------- headers */

#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

enum
{
    k_online_file_predefined_search_query_maximum_count = 10,
    k_online_file_predefined_search_query_entry_size = 588,
    k_online_file_predefined_search_query_buffer_size = 5961,
};

/* ---------- definitions */

#pragma pack(push, 4)
struct s_online_file_predefined_search_query
{
    long predefined_search_id; // 0x0
    unsigned __int64 share_id; // 0x4
};
#pragma pack(pop)

struct s_online_file_predefined_search_query_entry
{
    unsigned char data[k_online_file_predefined_search_query_entry_size];
};

struct s_online_file_predefined_search_queries_chunk
{
    enum
    {
        k_chunk_type = 'fpre',
        k_chunk_major_version = 1,
    };

    unsigned long count;
    s_online_file_predefined_search_query_entry queries[k_online_file_predefined_search_query_maximum_count];
};

class c_online_files_predefined_search_queries
{
public:
    c_online_files_predefined_search_queries(void);
    void update(void);

private:
    bool process_response(char const * buffer, long buffer_length);

    c_http_stored_buffer_downloader<k_online_file_predefined_search_query_buffer_size> m_downloader; // 0x0
    s_online_file_predefined_search_queries_chunk const * m_queries; // 0x1DDC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_PREDEFINED_SEARCH_QUERIES_H__
