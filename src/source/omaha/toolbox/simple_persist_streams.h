#pragma once
#ifndef __SIMPLE_PERSIST_STREAMS_H__
#define __SIMPLE_PERSIST_STREAMS_H__

/* ---------- headers */

#include "omaha\memory\persist.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

class c_simple_persist_stream_base :
    public c_persist_stream
{
public:
    c_simple_persist_stream_base(void);
    c_simple_persist_stream_base(bool needs_byteswapping);
    virtual bool needs_byteswapping(void);
    virtual void set_needs_byteswapping(bool needs_byteswapping);

private:
    bool m_needs_byteswapping;
};

class c_used_size_only_stream :
    public c_simple_persist_stream_base
{
public:
    c_used_size_only_stream(void);
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long position);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);
    unsigned long get_used_size(void) const;

private:
    unsigned long m_write_count;
    unsigned long m_total_size;
    unsigned long m_position;
};

class c_simple_file_persist_stream :
    public c_simple_persist_stream_base
{
public:
    c_simple_file_persist_stream(s_file_reference const * reference, unsigned long flags);
    c_simple_file_persist_stream(s_file_reference const * reference, unsigned long flags, unsigned __int64 * position_out);
    c_simple_file_persist_stream(char const * filename, unsigned long flags);
    c_simple_file_persist_stream(unsigned long flags);
    c_simple_file_persist_stream(s_file_reference const * reference, char const * filename, unsigned long flags);
    c_simple_file_persist_stream(s_file_reference const * reference, char const * filename, unsigned long flags, unsigned __int64 * position_out);
    virtual ~c_simple_file_persist_stream(void);

    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long position);
    virtual bool get_absolute_position(unsigned long * position_out);
    virtual bool get_total_size(unsigned long * size_out);

    bool is_open(void) const;
    bool close(void);
    bool open(unsigned long flags);
    unsigned long get_position(void) const;
    bool set_eof(unsigned long position);
    void get_file_reference(s_file_reference * reference);
    s_file_reference const * get_file_reference_const(void) const;

    unsigned char m_stream_storage[0x120 - 8];
    bool m_open;
    unsigned char m_tail[3];
};

class c_positional_stream_base :
    public c_simple_persist_stream_base
{
public:
    c_positional_stream_base(void);
    c_positional_stream_base(unsigned long position);
    virtual ~c_positional_stream_base(void);
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long position);
    virtual bool get_absolute_position(unsigned long * out_position);

private:
    virtual bool read_from_position(c_basic_buffer<void> buffer, unsigned long position) = 0;
    virtual bool write_to_position(c_basic_buffer<void const> buffer, unsigned long position) = 0;
    virtual bool write_extend_to_position(unsigned long position) = 0;

    unsigned long m_position;
};

class c_read_only_memory_stream :
    public c_positional_stream_base
{
public:
    c_read_only_memory_stream(c_basic_buffer<void const> buffer);
    virtual ~c_read_only_memory_stream(void);
    virtual bool get_total_size(unsigned long * out_total_size);

private:
    virtual bool read_from_position(c_basic_buffer<void> buffer, unsigned long position);
    virtual bool write_to_position(c_basic_buffer<void const> buffer, unsigned long position);
    virtual bool write_extend_to_position(unsigned long position);

    c_basic_buffer<void const> m_buffer;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMPLE_PERSIST_STREAMS_H__
