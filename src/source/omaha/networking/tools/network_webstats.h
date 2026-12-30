#pragma once
#ifndef __NETWORK_WEBSTATS_H__
#define __NETWORK_WEBSTATS_H__

/* ---------- headers */

#include "omaha\physics\havok_memory.h"
#include "omaha\tag_files\files.h"
#include "omaha\zlib\zip.h"
#include "omaha\networking\tools\http_stream.h"
#include "omaha\networking\tools\http_client.h"

/* ---------- constants */

enum e_online_lsp_service_type;

enum e_webstats_submission_results
{
    _webstats_submission_result_busy = 0,
    _webstats_submission_result_success = 1,
    _webstats_submission_result_not_initialized = 2,
};

enum e_webstats_upload_state
{
    _webstats_upload_state_none = 0,
    _webstats_upload_state_uploading_buffer = 1,
    _webstats_upload_state_compressing_start = 2,
    _webstats_upload_state_compressing_in_progress = 3,
    _webstats_upload_state_uploading_file = 4,
};

enum
{
    k_webstats_upload_buffer_size = 0x1B800,
    k_webstats_compression_scratch_size = 0x4B000,
    k_webstats_file_read_buffer_size = 10240,
    k_webstats_max_retries = 3,
    k_webstats_content_type_length = 32,
    k_webstats_response_buffer_size = 1024,
    k_webstats_network_heap_type = 22,
};

/* ---------- definitions */

struct s_webstats_globals
{
    bool disabled;                                        // 0x00000
    bool log_uploads;                                     // 0x00001
    c_http_post_stream post_stream;                       // 0x00004
    c_http_client upload_client;                          // 0x00DD8
    char upload_buffer[k_webstats_upload_buffer_size];    // 0x01E60
    unsigned long upload_buffer_length;                   // 0x1D660
    s_file_reference uncompressed_source_file;            // 0x1D664
    bool uncompressed_source_file_open;                   // 0x1D774
    s_file_reference compressed_zip_file;                 // 0x1D775
    char content_type[k_webstats_content_type_length];    // 0x1D885
    void (*callback)(bool);                               // 0x1D8A8
    zipFile zip_file;                                     // 0x1D8AC
    bool file_in_zip_open;                                // 0x1D8B0
    unsigned long compression_bytes_remaining_to_read;    // 0x1D8B4
    e_webstats_upload_state upload_state;                 // 0x1D8B8
    e_online_lsp_service_type service_type;               // 0x1D8BC
    long connection_token;                                // 0x1D8C0
    long retry_count;                                     // 0x1D8C4
    unsigned long timeout_seconds;                        // 0x1D8C8
    unsigned long timeout_time_ms;                        // 0x1D8CC
};

class c_network_webstats_allocator
{
public:
    enum e_memory_source
    {
        _memory_source_none = 0,
        _memory_source_havok = 1,
        _memory_source_networking = 2,
        k_memory_source_count
    };

    c_network_webstats_allocator(void);
    ~c_network_webstats_allocator(void);

    void * get_buffer(long * out_size);

private:
    void * allocate_havok(void);
    void free_havok(void);
    void * allocate_networking(void);
    void free_networking(void);

    e_memory_source m_memory_source;
    void * m_buffer;
    c_havok_overflow_memory_borrower m_havok_borrower;
};

/* ---------- prototypes */

extern void network_webstats_force_reset(void);
extern void network_webstats_update(void);
extern bool network_webstats_submit_buffer(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long priority,
    void (*callback)(bool));

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_WEBSTATS_H__

