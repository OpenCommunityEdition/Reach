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

class c_downloader_url;

class c_http_buffer_downloader
{
public:
    c_http_buffer_downloader(void);
    c_http_buffer_downloader(char * buffer, long buffer_length);
    virtual ~c_http_buffer_downloader(void);
    void set_download_buffer(char * buffer, long buffer_length);
    bool set_url(c_downloader_url const * url);
    e_download_status get_download_status(void) const;
    void reset(void);
    void update(void);
    e_download_status get_data(char const ** out_data, long * out_data_length);

private:
    unsigned char m_data[0x68C];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_HTTP_BUFFER_DOWNLOADER_H__
