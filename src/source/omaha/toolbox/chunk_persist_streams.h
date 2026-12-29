#pragma once
#ifndef __CHUNK_PERSIST_STREAMS_H__
#define __CHUNK_PERSIST_STREAMS_H__

/* ---------- headers */

#include "foundation/threadlib/multithreading/datatypes/reference_count.h"
#include "omaha/memory/wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_persist_stream;
class c_bounded_relative_persist_stream;
class c_unbounded_relative_persist_stream;

struct s_persist_chunk_header
{
    unsigned long chunk_tag;
    long chunk_version;
    unsigned long chunk_size;
};

class c_persist_chunk_writer
{
public:
    c_persist_chunk_writer(c_persist_stream * persist_stream);
    ~c_persist_chunk_writer(void);
    c_persist_stream * add_chunk(unsigned long chunk_tag, long chunk_version, unsigned long chunk_size);
    void close_chunk(c_persist_stream * chunk_stream);
    void abort_chunk(c_persist_stream * chunk_stream);
    c_persist_stream * add_variable_chunk(void);
    bool commit_variable_chunk(unsigned long chunk_tag, long chunk_version, c_persist_stream * chunk_stream);
    void abort_variable_chunk(c_persist_stream * chunk_stream);

private:
    c_persist_stream * m_persist_stream;
    unsigned long m_stream_position;
    bool m_variable_chunk_available;
    long m_unknown0C;
    c_typed_opaque_data<c_unbounded_relative_persist_stream, 24, 4> m_variable_chunk_stream;
};


class c_persist_chunk_reader
{
public:
    virtual void process_chunk(unsigned long chunk_tag, long chunk_version, c_persist_stream * chunk_stream) = 0;
    void restore(c_persist_stream * persist_stream);
};

class c_persist_chunk_iterator
{
public:
    c_persist_chunk_iterator(c_persist_stream * persist_stream);
    c_persist_chunk_iterator(c_persist_stream * parent_stream, c_persist_stream * root_stream);
    ~c_persist_chunk_iterator(void);
    bool next(void);
    bool done(void) const;
    s_persist_chunk_header const * get_chunk_header(void) const;
    c_persist_stream * acquire_chunk_stream(void);
    void release_chunk_stream(void);
    void open_chunk_stream(c_typed_opaque_data<c_bounded_relative_persist_stream, 24, 4> * out_chunk_stream);

private:
    s_persist_chunk_header m_chunk_header;
    c_persist_stream * m_root_stream;
    c_persist_stream * m_parent_stream;
    c_persist_stream * m_chunk_list_stream;
    c_typed_opaque_data<c_bounded_relative_persist_stream, 24, 4> m_chunk_stream;
    c_typed_opaque_data<c_bounded_relative_persist_stream, 24, 4> m_chunk_list_stream_storage;
    unsigned long m_chunk_list_position;
    unsigned long m_chunk_list_base_position;
    bool m_done;
    c_reference_count<unsigned char> m_chunk_stream_reference_count;
};

class c_scoped_variable_chunk
{
public:
    c_scoped_variable_chunk(c_persist_chunk_writer * chunk_writer);
    ~c_scoped_variable_chunk(void);
    bool create_chunk(void);
    c_persist_stream * get_chunk_stream(void);
    bool commit_chunk(unsigned long chunk_tag, long chunk_version);

private:
    bool m_chunk_created;
    c_persist_chunk_writer * m_chunk_writer;
    c_persist_stream * m_chunk_stream;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHUNK_PERSIST_STREAMS_H__

