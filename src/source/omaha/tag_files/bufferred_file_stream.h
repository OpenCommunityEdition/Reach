#pragma once
#ifndef __BUFFERRED_FILE_STREAM_H__
#define __BUFFERRED_FILE_STREAM_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\toolbox\simple_persist_streams.h"

/* ---------- constants */

/* ---------- definitions */

enum e_dont_initialize_yet
{
    _dont_initialize_yet = 0,
};

class c_buffered_read_stream :
    public c_simple_persist_stream_base
{
public:
    c_buffered_read_stream(c_persist_stream * stream, unsigned __int64 * in_out_bytes_read_counter);
    virtual ~c_buffered_read_stream(void);

    float get_blocking_time(void) const;

    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long position);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_size);

protected:
    c_buffered_read_stream(e_dont_initialize_yet);
    void initialize(c_persist_stream * stream, unsigned __int64 * in_out_bytes_read_counter);

private:
    bool refill_buffer_from_stream(void);
    void flush_buffer(void);
    bool update_buffer_position(long offset);
    long consume_buffer(void * destination, long requested_bytes);
    long buffer_bytes_left(void) const;
    unsigned long current_buffer_stream_position(void) const;

    enum
    {
        k_buffer_size = 16384,
    };

    c_persist_stream * m_stream;
    unsigned long m_stream_size;
    s_static_array<unsigned char, k_buffer_size> m_buffer;
    unsigned long m_buffer_valid_bytes;
    unsigned long m_buffer_position;
    unsigned long m_buffer_stream_position;
    unsigned __int64 * m_bytes_read_counter;
    __int64 m_blocking_ticks;
};

class c_buffered_file_stream :
    public c_buffered_read_stream
{
public:
    c_buffered_file_stream(s_file_reference const * reference, unsigned long flags, unsigned __int64 * in_out_bytes_read_counter);
    virtual ~c_buffered_file_stream(void);

    bool is_open(void) const;
    s_file_reference const * get_file_reference_const(void) const;

private:
    c_simple_file_persist_stream m_file_stream;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BUFFERRED_FILE_STREAM_H__
