#pragma once
#ifndef __TAG_GROUP_STREAM_RUNTIME_H__
#define __TAG_GROUP_STREAM_RUNTIME_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_tag_stream_headers = 20000,
    k_maximum_tag_streams = 65535,
    k_maximum_tag_streams_per_tag = 16,
};

/* ---------- definitions */

template<typename t_data_array>
class c_typed_datum_index
{
    friend t_data_array;

public:
    bool valid(void) const
    {
        return m_index != NONE;
    }

    void clear(void)
    {
        m_index = NONE;
    }

private:
    c_typed_datum_index(long index)
    {
        m_index = index;
    }

    long m_index;
};

template<typename t_datum>
class c_typed_data_array
{
public:
    typedef c_typed_datum_index<c_typed_data_array<t_datum> > t_datum_index;

    void initialize(char const * name, long maximum_count, c_allocation_interface * allocation)
    {
        m_data = data_new(name, maximum_count, sizeof(t_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 68, allocation);
        vassert_tag_debug_untracked_jul_11_2011(69, m_data, c_string_builder("could not allocate data array '%s'", name));
        data_make_valid(m_data);
    }

    void dispose(void)
    {
        data_dispose(m_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 78);
    }

    t_datum_index new_datum(void)
    {
        t_datum_index result(datum_new(m_data));
        return result;
    }

    void delete_datum(t_datum_index const & index)
    {
        datum_delete(m_data, index.m_index);
    }

    t_datum * get(t_datum_index const & index)
    {
        return static_cast<t_datum *>(datum_get(m_data, index.m_index));
    }

    s_data_array * get_data(void) const
    {
        return m_data;
    }

private:
    s_data_array * m_data;
};

struct s_tag_stream_datum
{
    short identifier;
    short flags;
    c_typed_datum_index<c_typed_data_array<s_tag_stream_datum> > next_stream_index;
    unsigned long stream_tag;
    s_tag_block stream_block;
};

typedef c_typed_datum_index<c_typed_data_array<s_tag_stream_datum> > c_tag_stream_index;

struct s_tag_stream_header_datum
{
    short identifier;
    short flags;
    c_tag_stream_index first_stream_index;
};

struct s_tag_group_stream
{
    unsigned long stream_tag;
    s_tag_block * stream_block;
};

class c_tag_alternate_stream_iterator
{
public:
    c_tag_alternate_stream_iterator(void)
    {
    }

    virtual bool next(void) = 0;
    virtual unsigned long get_stream_tag(void) = 0;
    virtual s_tag_block * get_stream_block(void) = 0;
};

class c_tag_group_stream_iterator :
    public c_tag_alternate_stream_iterator
{
public:
    c_tag_group_stream_iterator(s_tag_group_stream * streams, long stream_count);
    virtual bool next(void);
    virtual unsigned long get_stream_tag(void);
    virtual s_tag_block * get_stream_block(void);

private:
    c_wrapped_array<s_tag_group_stream> m_streams;
    long m_stream_index;
};

class c_tag_alternate_stream_consumer
{
public:
    c_tag_alternate_stream_consumer(void)
    {
    }

    virtual bool can_keep_consuming_streams(void) = 0;
    virtual s_tag_block * get_stream_block_destination(unsigned long stream_tag, s_tag_block_definition const ** out_block_definition) = 0;
};

class c_tag_group_stream_consumer :
    public c_tag_alternate_stream_consumer
{
public:
    c_tag_group_stream_consumer(s_tag_group_stream * streams, long stream_count, unsigned long stream_mask, unsigned long stream_flags);
    virtual bool can_keep_consuming_streams(void);
    virtual s_tag_block * get_stream_block_destination(unsigned long stream_tag, s_tag_block_definition const ** out_block_definition);

private:
    c_wrapped_array<s_tag_group_stream> m_streams;
    c_flags<long, unsigned long, k_maximum_tag_streams_per_tag> m_unconsumed_streams;
};

/* ---------- prototypes */

extern void tag_group_streams_initialize(void);
extern void tag_group_streams_dispose(void);
extern void tag_group_streams_reset(void);
extern long create_tag_stream_list(c_wrapped_array<s_tag_stream_definition const *> const & stream_definitions, c_wrapped_array<s_tag_group_stream> & out_streams);
extern void extract_tag_stream_list(long stream_list_index, c_wrapped_array<s_tag_group_stream> & out_streams, long * out_stream_count);
extern void dispose_tag_stream_list(long stream_list_index);
extern long duplicate_tag_stream_list(long stream_list_index);
extern s_tag_block * find_tag_stream(long stream_list_index, unsigned long stream_tag);
extern s_tag_block * find_or_create_tag_stream(long stream_list_index, unsigned long stream_tag);

/* ---------- globals */

extern s_data_array * g_tag_stream_header_data;
extern c_typed_data_array<s_tag_stream_datum> g_tag_stream_data;

/* ---------- public code */

#endif // __TAG_GROUP_STREAM_RUNTIME_H__

