#pragma once
#ifndef __HTTP_STREAM_H__
#define __HTTP_STREAM_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;

class c_http_stream
{
public:
    enum
    {
        _extra_headers_size = 1024,
    };

protected:
    virtual void build_headers(void) = 0;
    virtual bool verify_nescessary_state_is_set(void) = 0;

public:
    c_http_stream(void);

    virtual bool read(char * buffer, long buffer_length, long * out_bytes_read) = 0;
    virtual long get_length(void) = 0;
    virtual bool at_end(void) = 0;
    virtual bool reset(void);

    void set_url(char const * url);
    char const * get_url(void) const
    {
        return m_url.get_string();
    }
    void clear_headers(void);
    void add_header(char const * key, char const * value);
    void set_headers(char const * headers);
    long get_position(void) const;
    void set_position(long position);

protected:
    c_static_string<256> m_url;
    c_static_string<1536> m_http_header;
    long m_http_header_length;
    c_static_string<_extra_headers_size> m_extra_headers;
    long m_overall_position;
};

class c_http_get_stream : public c_http_stream
{
public:
    c_http_get_stream(void);

    static bool unit_test(void);

    virtual bool read(char * buffer, long buffer_length, long * out_bytes_read);
    virtual long get_length(void);
    virtual bool at_end(void);

protected:
    virtual void build_headers(void);
    virtual bool verify_nescessary_state_is_set(void);
};

class c_http_post_source
{
public:
    enum e_contents_source
    {
        _contents_source_not_set_yet = 0,
        _contents_source_buffer,
        _contents_source_file,
        k_contents_sources,
    };

    c_http_post_source(void);

    void set_source_as_buffer(char const * contents_buffer, long contents_buffer_length);
    bool set_source_as_file(s_file_reference * contents_file);
    void set_content_type(char const * content_type);
    void set_filename(char const * filename);
    void set_start_position(long start_position);

    e_contents_source get_source_type(void) const
    {
        return m_source_type;
    }
    char const * get_content_type(void) const
    {
        return m_content_type.get_string();
    }
    char const * get_filename(void) const
    {
        return m_filename.get_string();
    }
    char const * get_contents_buffer(void) const
    {
        return m_contents_buffer;
    }
    s_file_reference * get_contents_file(void) const
    {
        return m_contents_file;
    }
    long get_contents_length(void) const
    {
        return m_contents_length - m_start_position;
    }
    long get_start_position(void) const
    {
        return m_start_position;
    }

private:
    static long const k_content_type_length = 32;

    e_contents_source m_source_type;
    c_static_string<k_content_type_length> m_content_type;
    c_static_string<260> m_filename;
    char const * m_contents_buffer;
    s_file_reference * m_contents_file;
    long m_contents_length;
    long m_start_position;
};

class c_http_post_stream : public c_http_stream
{
public:
    c_http_post_stream(void);

    static bool unit_test(void);

    virtual bool read(char * buffer, long buffer_length, long * out_bytes_read);
    virtual long get_length(void);
    virtual bool at_end(void);
    virtual bool reset(void);

    void set_source(c_http_post_source const * source);

protected:
    virtual void build_headers(void);
    virtual bool verify_nescessary_state_is_set(void);

private:
    c_http_post_source m_http_post_source;
    c_static_string<256> m_mime_header;
    c_static_string<128> m_mime_footer;
    long m_http_header_length;
    long m_mime_header_length;
    long m_mime_footer_length;
};

class c_http_post_stream_unit_tester
{
public:
    c_http_post_stream_unit_tester(void);
};

class c_http_get_stream_unit_tester
{
public:
    c_http_get_stream_unit_tester(void);
};

/* ---------- prototypes */

/* ---------- globals */

extern c_http_post_stream_unit_tester http_post_stream_unit_tester;
extern c_http_get_stream_unit_tester http_get_stream_unit_tester;

/* ---------- public code */

#endif // __HTTP_STREAM_H__
