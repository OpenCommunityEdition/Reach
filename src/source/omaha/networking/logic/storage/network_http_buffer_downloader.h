#pragma once
#ifndef __NETWORK_HTTP_BUFFER_DOWNLOADER_H__
#define __NETWORK_HTTP_BUFFER_DOWNLOADER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\text\static_wchar_string.h"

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
    c_http_buffer_downloader(c_http_buffer_downloader const & other)
    {
        struct s_copy_280 { unsigned char bytes[280]; };
        struct s_copy_20 { unsigned char bytes[20]; };
        struct s_copy_312 { unsigned char bytes[312]; };
        struct s_copy_1024 { unsigned char bytes[1024]; };
        struct s_copy_flag { bool value; };
        *reinterpret_cast<s_copy_flag *>(m_data) = *reinterpret_cast<s_copy_flag const *>(other.m_data);
        *reinterpret_cast<s_copy_280 *>(m_data + 0x004) = *reinterpret_cast<s_copy_280 const *>(other.m_data + 0x004);
        *reinterpret_cast<s_copy_20 *>(m_data + 0x11C) = *reinterpret_cast<s_copy_20 const *>(other.m_data + 0x11C);
        *reinterpret_cast<s_copy_312 *>(m_data + 0x130) = *reinterpret_cast<s_copy_312 const *>(other.m_data + 0x130);
        *reinterpret_cast<s_copy_1024 *>(m_data + 0x268) = *reinterpret_cast<s_copy_1024 const *>(other.m_data + 0x268);
        *reinterpret_cast<unsigned long *>(m_data + 0x668) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x668);
        *reinterpret_cast<unsigned long *>(m_data + 0x66C) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x66C);
        *reinterpret_cast<unsigned long *>(m_data + 0x670) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x670);
        *reinterpret_cast<unsigned long *>(m_data + 0x674) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x674);
        *reinterpret_cast<unsigned long *>(m_data + 0x678) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x678);
        *reinterpret_cast<unsigned long *>(m_data + 0x67C) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x67C);
        *reinterpret_cast<unsigned long *>(m_data + 0x680) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x680);
        *reinterpret_cast<unsigned long *>(m_data + 0x684) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x684);
        *reinterpret_cast<unsigned long *>(m_data + 0x688) = *reinterpret_cast<unsigned long const *>(other.m_data + 0x688);
    }
    virtual ~c_http_buffer_downloader(void);
    void set_download_buffer(char * buffer, long buffer_length);
    bool set_url(c_downloader_url const * url);
    void set_http_post_source(class c_http_post_source const * post_source);
    e_download_status get_download_status(void) const;
    c_downloader_url const * get_url(void) const;
    void reset(void);
    void update(void);
    e_download_status get_data(char const ** out_data, long * out_data_length);
    long get_attempt_index(void) const;

private:
    unsigned char m_data[0x68C];
};

template<long k_buffer_size>
class c_http_stored_buffer_downloader :
    public c_http_buffer_downloader
{
public:
    c_http_stored_buffer_downloader(void);

private:
    char m_download_buffer[k_buffer_size]; // 0x690
};

template<typename t_type>
class c_http_blf_simple_downloader
{
public:
    c_http_blf_simple_downloader(void);
    ~c_http_blf_simple_downloader(void);

    bool set_url(c_downloader_url const * url);
    e_download_status get_download_status(void) const;
    void update(void);
    void reset(void);
    long get_attempt_index(void) const;
    e_download_status get_data(t_type const ** out_data, long * out_data_length);

private:
    c_http_stored_buffer_downloader<sizeof(t_type) + 2205> m_downloader;
};

class c_http_game_api_parser
{
public:
    c_http_game_api_parser(char const * data, long data_count);

    bool read_dword(char const * key, unsigned long * out_value);
    bool read_long(char const * key, long * out_value);
    bool read_qword(char const * key, unsigned __int64 * out_value);
    bool read_string(char const * key, char * out_value, long max_length);
    bool read_string_utf8(char const * key, wchar_t * out_value, long max_length);

    template<long k_maximum_count>
    bool read_string(char const * key, c_static_string<k_maximum_count> * out_value)
    {
        char string[k_maximum_count];
        bool result = false;
        if (read_string(key, string, k_maximum_count))
        {
            out_value->set(string);
            result = true;
        }
        return result;
    }

    template<long k_maximum_count>
    bool read_string_utf8(char const * key, c_static_wchar_string<k_maximum_count> * out_value)
    {
        wchar_t string[k_maximum_count];
        bool result = false;
        if (read_string_utf8(key, string, k_maximum_count))
        {
            out_value->set(string);
            result = true;
        }
        return result;
    }

private:
    char const * m_data;
    char const * m_current;
    long m_data_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<long k_buffer_size>
c_http_stored_buffer_downloader<k_buffer_size>::c_http_stored_buffer_downloader(void) :
    c_http_buffer_downloader(m_download_buffer, k_buffer_size)
{
}

template<typename t_type>
c_http_blf_simple_downloader<t_type>::c_http_blf_simple_downloader(void) :
    m_downloader()
{
}

template<typename t_type>
c_http_blf_simple_downloader<t_type>::~c_http_blf_simple_downloader(void)
{
}

template<typename t_type>
bool c_http_blf_simple_downloader<t_type>::set_url(c_downloader_url const * url)
{
    return m_downloader.set_url(url);
}

inline long c_http_buffer_downloader::get_attempt_index(void) const
{
    return *reinterpret_cast<long const *>(m_data + 0x688);
}

template<typename t_type>
void c_http_blf_simple_downloader<t_type>::reset(void)
{
    m_downloader.reset();
}

template<typename t_type>
long c_http_blf_simple_downloader<t_type>::get_attempt_index(void) const
{
    return m_downloader.get_attempt_index();
}

template<typename t_type>
e_download_status c_http_blf_simple_downloader<t_type>::get_download_status(void) const
{
    return m_downloader.get_download_status();
}

template<typename t_type>
void c_http_blf_simple_downloader<t_type>::update(void)
{
    m_downloader.update();
}

template<typename t_type>
e_download_status c_http_blf_simple_downloader<t_type>::get_data(t_type const ** out_data, long * out_data_length)
{
    t_type const * chunk_data = 0;
    long data_length = 0;
    long buffer_length = 0;
    char const * buffer = 0;
    e_download_status result = m_downloader.get_data(&buffer, &buffer_length);
    if (result == _http_download_status_succeeded && buffer != 0)
    {
        chunk_data = reinterpret_cast<t_type const *>(c_network_blf_buffer_reader::find_chunk(
            buffer,
            buffer_length,
            t_type::k_chunk_type,
            t_type::k_chunk_major_version,
            _blf_file_authentication_type_none,
            &data_length));
    }
    if (out_data != 0)
    {
        *out_data = chunk_data;
    }
    if (out_data_length != 0)
    {
        *out_data_length = chunk_data != 0 ? data_length : 0;
    }
    return result;
}

#endif // __NETWORK_HTTP_BUFFER_DOWNLOADER_H__
