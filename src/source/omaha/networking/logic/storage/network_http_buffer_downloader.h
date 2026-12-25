#pragma once
#ifndef __NETWORK_HTTP_BUFFER_DOWNLOADER_H__
#define __NETWORK_HTTP_BUFFER_DOWNLOADER_H__

/* ---------- headers */

/* ---------- constants */

enum e_download_status
{
    _http_download_status_none = 0,
    _http_download_status_pending,
    _http_download_status_succeeded,
    _http_download_status_failed,
    _http_download_status_failed_file_not_found
};

enum e_automatic_retry_mode
{
    _automatic_retry_mode_none = 0,
    _automatic_retry_mode_failed,
    _automatic_retry_mode_failed_or_file_not_found
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_HTTP_BUFFER_DOWNLOADER_H__

