#ifndef __CHUNK_PERSIST_STREAM_HELPERS_H__
#define __CHUNK_PERSIST_STREAM_HELPERS_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\persist.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

enum e_chunk_archive_action
{
    _chunk_archive_action_restore = 0,
    _chunk_archive_action_save,
    k_number_of_chunk_archive_actions
};

/* ---------- definitions */

struct s_persist_chunk_header;
class c_persist_archiver_visitor;

class c_typed_pointer_holder
{
public:
    template<typename t_type> c_typed_pointer_holder(t_type * pointer);
    template<typename t_type> operator t_type *(void);

private:
    void * m_pointer;
    unsigned long m_type_size;
};

class c_persist_archiver
{
public:
    c_persist_archiver(void);
    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * persist_stream) const = 0;
    virtual bool restore(s_persist_chunk_header const * chunk_header, c_typed_pointer_holder & object, c_persist_stream * persist_stream) const = 0;
    virtual bool visit(c_typed_pointer_holder & object) const;
    virtual bool traverse(c_persist_archiver_visitor * visitor) const;
    virtual char const * get_description(void) const = 0;
    virtual unsigned long get_chunk_tag(void) const = 0;
    virtual long get_chunk_version(void) const = 0;
    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const = 0;
};

class c_simple_chunk_archiver_base :
    public c_persist_archiver
{
public:
    c_simple_chunk_archiver_base(char const * description, unsigned long chunk_tag, long chunk_version);
    virtual char const * get_description(void) const;
    virtual unsigned long get_chunk_tag(void) const;
    virtual long get_chunk_version(void) const;
    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const;

private:
    char const * m_description;
    unsigned long m_chunk_tag;
    long m_chunk_version;
};

class c_raw_buffer_chunk_section_archiver :
    public c_simple_chunk_archiver_base
{
public:
    c_raw_buffer_chunk_section_archiver(char const * description, unsigned long chunk_tag, long chunk_version, c_basic_buffer<void> buffer);
    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * persist_stream) const;
    virtual bool restore(s_persist_chunk_header const * chunk_header, c_typed_pointer_holder & object, c_persist_stream * persist_stream) const;

private:
    c_basic_buffer<void> m_buffer;
};

struct s_persist_archiver_holder
{
    s_persist_archiver_holder(void);
    s_persist_archiver_holder(s_persist_archiver_holder const & other);

    template<typename t_archiver>
    static s_persist_archiver_holder make(t_archiver archiver);

    long archiver_size;
    unsigned char archiver_storage[64];
};

class c_chunk_with_sections_archiver :
    public c_persist_archiver
{
public:
    c_chunk_with_sections_archiver(char const * description, unsigned long chunk_tag, long chunk_version, c_wrapped_array<s_persist_archiver_holder> section_archivers);
    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * persist_stream) const;
    virtual bool restore(s_persist_chunk_header const * chunk_header, c_typed_pointer_holder & object, c_persist_stream * persist_stream) const;
    virtual bool traverse(c_persist_archiver_visitor * visitor) const;
    virtual char const * get_description(void) const;
    virtual unsigned long get_chunk_tag(void) const;
    virtual long get_chunk_version(void) const;
    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const;

private:
    char const * m_description;
    unsigned long m_chunk_tag;
    long m_chunk_version;
    c_wrapped_array<s_persist_archiver_holder> m_section_archivers;
};

/* ---------- prototypes */

extern c_raw_buffer_chunk_section_archiver make_raw_buffer_archiver(char const * description, unsigned long chunk_tag, long chunk_version, c_basic_buffer<void> buffer);
extern bool save_or_restore_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_stream * persist_stream, e_chunk_archive_action action);

/* ---------- globals */

/* ---------- public code */

template<typename t_section>
c_raw_buffer_chunk_section_archiver make_raw_section_archiver(char const * description, unsigned long chunk_tag, long chunk_version, t_section * section)
{
    return c_raw_buffer_chunk_section_archiver(description, chunk_tag, chunk_version, c_basic_buffer<void>(section, sizeof(t_section)));
}

#endif // __CHUNK_PERSIST_STREAM_HELPERS_H__

