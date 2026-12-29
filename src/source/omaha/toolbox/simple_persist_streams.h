#pragma once
#ifndef __SIMPLE_PERSIST_STREAMS_H__
#define __SIMPLE_PERSIST_STREAMS_H__

/* ---------- headers */

#include "omaha\memory\persist.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\memory\array.h"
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
    virtual bool get_total_size(unsigned long * out_total_size);

private:
    virtual bool read_from_position(c_basic_buffer<void> buffer, unsigned long position);
    virtual bool write_to_position(c_basic_buffer<void const> buffer, unsigned long position);
    virtual bool write_extend_to_position(unsigned long position);

    c_basic_buffer<void const> m_buffer;
};

class c_relative_persist_stream_base :
    public c_simple_persist_stream_base
{
public:
    c_relative_persist_stream_base(c_persist_stream * parent_stream, unsigned long base_position);
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool reserve_write(unsigned long size, unsigned long alignment);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long offset);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_position_relative_to_stream(c_persist_stream * other, unsigned long * out_position);
    virtual bool get_absolute_position_relative_to_stream(c_persist_stream * other, unsigned long offset, unsigned long * out_position);
    virtual c_persist_stream * get_ancestor_stream(void);
    c_persist_stream * get_parent_stream(void);

protected:
    unsigned long get_local_position(void) const;
    unsigned long get_parent_relative_position(void) const;
    virtual bool validate_range(unsigned long position, long size) = 0;

private:
    c_persist_stream * m_parent_stream;
    unsigned long m_base_position;
    unsigned long m_local_position;
};

class c_bounded_relative_persist_stream :
    public c_relative_persist_stream_base
{
public:
    c_bounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position, unsigned long size);
    virtual bool get_total_size(unsigned long * out_total_size);
    virtual bool write_extend_to_position(void);

protected:
    virtual bool validate_range(unsigned long position, long size);

private:
    unsigned long m_size;
};

class c_unbounded_relative_persist_stream :
    public c_relative_persist_stream_base
{
public:
    c_unbounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position);
    virtual bool get_total_size(unsigned long * out_total_size);
    virtual bool write_extend_to_position(void);

protected:
    virtual bool validate_range(unsigned long position, long size);

private:
    unsigned long m_maximum_position;
};

class c_quantum_canary_unbounded_relative_persist_stream :
    public c_unbounded_relative_persist_stream
{
public:
    c_quantum_canary_unbounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long offset);

protected:
    virtual bool validate_range(unsigned long position, long size);

private:
    void synchronize_position(void);
};

class c_memory_persist_stream :
    public c_simple_persist_stream_base
{
public:
    c_memory_persist_stream(void * buffer, unsigned long size);
    c_memory_persist_stream(c_basic_buffer<void> buffer);
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long offset);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);
    unsigned long get_position(void) const;

private:
    c_basic_buffer<void> m_memory_stream;
    unsigned long m_position;
};

class c_write_verify_persist_stream :
    public c_simple_persist_stream_base
{
public:
    c_write_verify_persist_stream(c_basic_buffer<void const> verify_buffer);
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long offset);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);

private:
    c_basic_buffer<void const> m_verify_buffer;
    unsigned long m_position;
};

class c_dynamic_memory_persist_stream :
    public c_simple_persist_stream_base
{
public:
    c_dynamic_memory_persist_stream(array_template<unsigned char> * buffer, bool growable);
    array_template<unsigned char> const & get_buffer(void) const;
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long offset);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);

private:
    bool ensure_buffer_size(unsigned long required_size);

    array_template<unsigned char> * m_buffer;
    unsigned long m_position;
    unsigned long m_total_size;
    bool m_growable;
};

class c_simple_array_persist_stream :
    public c_dynamic_memory_persist_stream
{
public:
    c_simple_array_persist_stream(void);

private:
    array_template<unsigned char> m_array;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMPLE_PERSIST_STREAMS_H__
