#pragma once
#ifndef __BUFFERED_PERSIST_STREAMS_H__
#define __BUFFERED_PERSIST_STREAMS_H__

/* ---------- headers */

#include "omaha\memory\persist.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_buffered_write_stream_stats
{
    unsigned long flush_count;
    unsigned long forward_seek_count;
    unsigned long forward_seek_bytes;
    unsigned long backward_seek_count;
    unsigned long backward_seek_bytes;
    float write_time_seconds;
};

class c_buffered_write_stream :
    public c_persist_stream
{
public:
    c_buffered_write_stream(
        c_persist_stream * stream,
        c_basic_buffer<void> buffer_storage,
        s_buffered_write_stream_stats * stats);
    virtual ~c_buffered_write_stream(void);

    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool reserve_write(unsigned long position, unsigned long size);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long position);
    virtual bool get_absolute_position(unsigned long * position);
    virtual bool get_total_size(unsigned long * size);
    virtual bool needs_byteswapping(void);
    virtual void set_needs_byteswapping(bool needs_byteswapping);

    bool flush(void);

private:
    bool write_internal(unsigned long write_position, c_basic_buffer<void const> data);
    bool fill_buffer(unsigned long write_offset, void const * buffer, unsigned long size);
    unsigned long buffer_bytes_left(unsigned long next_write_position) const;
    bool is_buffer_window_wholly_uncommitted(void) const;

    c_persist_stream * m_stream;
    c_basic_buffer<void> m_buffer_storage;
    unsigned long m_write_position;
    c_basic_buffer<void> m_write_buffer;
    unsigned long m_highest_written_position;
    unsigned long m_position;
    unsigned long m_flush_count;
    unsigned long m_forward_seek_count;
    unsigned long m_forward_seek_bytes;
    unsigned long m_backward_seek_count;
    unsigned long m_backward_seek_bytes;
    unsigned long m_underlying_position;
    __int64 m_write_time_ticks;
    s_buffered_write_stream_stats * m_stats;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BUFFERED_PERSIST_STREAMS_H__
