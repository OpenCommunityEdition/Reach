#ifndef __CHUNK_PERSIST_STREAM_HELPERS_H__
#define __CHUNK_PERSIST_STREAM_HELPERS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\persist.h"
#include "omaha\memory\wrapped_arrays.h"

#include "omaha\toolbox\chunk_persist_streams.h"
#include <string.h>
#include <typeinfo>

/* ---------- constants */

enum e_chunk_archive_action
{
    _chunk_archive_action_restore = 0,
    _chunk_archive_action_save,
    k_number_of_chunk_archive_actions
};

/* ---------- definitions */

struct s_persist_chunk_header;
class c_persist_archiver;
class c_persist_chunk_iterator;
class c_persist_chunk_writer;

class c_typed_pointer_holder
{
public:
    template<typename t_type> c_typed_pointer_holder(t_type * pointer) :
        m_pointer(pointer),
        m_type_info(typeid(t_type))
    {
    }

    template<typename U> operator U *(void);

private:
    void * m_pointer;
    type_info const & m_type_info;
};

class c_persist_archiver_visitor
{
public:
    virtual bool traverse_leaf(c_persist_archiver const * archiver) = 0;
    virtual bool traverse_node(c_persist_archiver const * archiver) = 0;
    virtual bool traverse(c_persist_archiver const * archiver) = 0;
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
    enum
    {
        k_archiver_storage_size = 64
    };

    s_persist_archiver_holder(void);
    s_persist_archiver_holder(s_persist_archiver_holder const & other);

    template<typename t_archiver>
    static s_persist_archiver_holder make(t_archiver source_archiver)
    {
        s_persist_archiver_holder holder;
        memset(holder.archiver_storage, 0, sizeof(holder.archiver_storage));
        memcpy(holder.archiver_storage, &source_archiver, sizeof(source_archiver));
        return holder;
    }

    c_persist_archiver * archiver;
    unsigned char archiver_storage[k_archiver_storage_size];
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

extern bool restore_chunk_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_chunk_iterator * chunk_iterator);
extern c_raw_buffer_chunk_section_archiver make_raw_buffer_archiver(char const * description, unsigned long chunk_tag, long chunk_version, c_basic_buffer<void> buffer);
extern bool save_or_restore_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_stream * persist_stream, e_chunk_archive_action action);
extern bool persist_chunk_with_archiver(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_chunk_writer * chunk_writer);
extern bool persist_chunk_with_archiver_explicit(c_persist_archiver const * archiver, c_typed_pointer_holder & object, c_persist_stream * persist_stream);
extern bool restore_chunk_with_archiver_explicit(c_persist_archiver const * archiver, c_typed_pointer_holder & object, s_persist_chunk_header const * chunk_header, c_persist_stream * persist_stream);

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\chunk_persist_stream_helpers.h"

template<typename U>
c_typed_pointer_holder::operator U *(void)
{
#line 26
    assert_tag_debug_untracked_jul_11_2011(26, &m_type_info==&typeid(U) || m_type_info==typeid(U));
    return static_cast<U *>(m_pointer);
}

class c_versioned_chunk_archiver :
    public c_persist_archiver
{
public:
    c_versioned_chunk_archiver(char const * description, c_wrapped_array<s_persist_archiver_holder> versions, long current_version);
    virtual char const * get_description(void) const;
    virtual unsigned long get_chunk_tag(void) const;
    virtual long get_chunk_version(void) const;
    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const;
    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * stream) const;
    virtual bool restore(s_persist_chunk_header const * header, c_typed_pointer_holder & object, c_persist_stream * stream) const;
    virtual bool traverse(c_persist_archiver_visitor * visitor) const;

private:
    char const * m_description;
    long m_current_version;
    c_wrapped_array<s_persist_archiver_holder> m_versions;
};

template<typename t_object>
class c_simple_chunk_section_archiver :
    public c_persist_archiver
{
public:
    typedef bool (t_object::*t_section_proc)(c_persist_stream *);

    c_simple_chunk_section_archiver(char const * description, unsigned long chunk_tag,
        long chunk_version, t_section_proc persist_proc, t_section_proc restore_proc) :
        m_description(description),
        m_chunk_tag(chunk_tag),
        m_chunk_version(chunk_version),
        m_persist_section_proc(persist_proc),
        m_restore_section_proc(restore_proc)
    {
    }

    virtual char const * get_description(void) const { return m_description; }
    virtual unsigned long get_chunk_tag(void) const { return m_chunk_tag; }
    virtual long get_chunk_version(void) const { return m_chunk_version; }

    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const
    {
        return chunk_tag == m_chunk_tag && chunk_version == m_chunk_version;
    }

    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(426, m_persist_section_proc);
        t_object * instance = object;
        return (instance->*m_persist_section_proc)(chunk_stream);
    }

    virtual bool restore(s_persist_chunk_header const * header, c_typed_pointer_holder & object, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(436, m_restore_section_proc);
        assert_tag_debug_untracked_jul_11_2011(437, chunk_stream);
        assert_tag_debug_untracked_jul_11_2011(438, header);
        assert_tag_debug_untracked_jul_11_2011(439, can_handle_chunk(header->chunk_tag, header->chunk_version));
        t_object * instance = object;
        return (instance->*m_restore_section_proc)(chunk_stream);
    }

private:
    char const * m_description;
    unsigned long m_chunk_tag;
    long m_chunk_version;
    t_section_proc m_persist_section_proc;
    t_section_proc m_restore_section_proc;
};

template<typename t_object, typename t_context>
class c_simple_chunk_with_context_section_archiver :
    public c_persist_archiver
{
public:
    typedef bool (t_object::*t_section_proc)(t_context, c_persist_stream *);

    c_simple_chunk_with_context_section_archiver(char const * description, unsigned long chunk_tag,
        long chunk_version, t_context context, t_section_proc persist_proc, t_section_proc restore_proc) :
        m_description(description),
        m_chunk_tag(chunk_tag),
        m_chunk_version(chunk_version),
        m_context(context),
        m_persist_section_proc(persist_proc),
        m_restore_section_proc(restore_proc)
    {
    }

    virtual char const * get_description(void) const { return m_description; }
    virtual unsigned long get_chunk_tag(void) const { return m_chunk_tag; }
    virtual long get_chunk_version(void) const { return m_chunk_version; }

    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const
    {
        return chunk_tag == m_chunk_tag && chunk_version == m_chunk_version;
    }

    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(516, m_persist_section_proc);
        t_object * instance = object;
        return (instance->*m_persist_section_proc)(m_context, chunk_stream);
    }

    virtual bool restore(s_persist_chunk_header const * header, c_typed_pointer_holder & object, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(526, m_restore_section_proc);
        assert_tag_debug_untracked_jul_11_2011(527, chunk_stream);
        assert_tag_debug_untracked_jul_11_2011(528, header);
        assert_tag_debug_untracked_jul_11_2011(529, can_handle_chunk(header->chunk_tag, header->chunk_version));
        t_object * instance = object;
        return (instance->*m_restore_section_proc)(m_context, chunk_stream);
    }

private:
    char const * m_description;
    unsigned long m_chunk_tag;
    long m_chunk_version;
    t_context m_context;
    t_section_proc m_persist_section_proc;
    t_section_proc m_restore_section_proc;
};

template<typename t_object, typename t_context>
c_simple_chunk_with_context_section_archiver<t_object, t_context> make_section_with_context_archiver(
    char const * description, unsigned long chunk_tag, long chunk_version, t_context context,
    bool (t_object::*persist_proc)(t_context, c_persist_stream *),
    bool (t_object::*restore_proc)(t_context, c_persist_stream *))
{
    return c_simple_chunk_with_context_section_archiver<t_object, t_context>(
        description, chunk_tag, chunk_version, context, persist_proc, restore_proc);
}

template<typename t_persist_object, typename t_restore_object>
class c_agnostic_handler_chunk_section_archiver :
    public c_persist_archiver
{
public:
    typedef bool (t_persist_object::*t_persist_proc)(c_persist_stream *);
    typedef bool (t_restore_object::*t_restore_proc)(c_persist_stream *);

    c_agnostic_handler_chunk_section_archiver(
        char const * description,
        unsigned long chunk_tag,
        long chunk_version,
        t_persist_proc persist_proc,
        t_restore_proc restore_proc) :
        m_description(description),
        m_chunk_tag(chunk_tag),
        m_chunk_version(chunk_version),
        m_persist_section_proc(persist_proc),
        m_restore_section_proc(restore_proc)
    {
    }

    virtual char const * get_description(void) const
    {
        return m_description;
    }

    virtual unsigned long get_chunk_tag(void) const
    {
        return m_chunk_tag;
    }

    virtual long get_chunk_version(void) const
    {
        return m_chunk_version;
    }

    virtual bool can_handle_chunk(unsigned long chunk_tag, long chunk_version) const
    {
        return m_chunk_tag == chunk_tag && m_chunk_version == chunk_version;
    }

    virtual bool persist(c_typed_pointer_holder & object, c_persist_stream * chunk_stream) const
    {
        if (!m_persist_section_proc)
        {
            vassert_tag_debug_untracked_jul_11_2011(1029, m_persist_section_proc, c_string_builder("need persist object when saving '%s'!", m_description));
        }
        t_persist_object * instance = object;
        return (instance->*m_persist_section_proc)(chunk_stream);
    }

    virtual bool restore(s_persist_chunk_header const * header, c_typed_pointer_holder & object, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(1042, chunk_stream);
        assert_tag_debug_untracked_jul_11_2011(1043, header);
        assert_tag_debug_untracked_jul_11_2011(1044, can_handle_chunk(header->chunk_tag, header->chunk_version));
        if (!m_restore_section_proc)
        {
            vassert_tag_debug_untracked_jul_11_2011(1048, m_restore_section_proc, c_string_builder("need restore proc when loading '%s'!", m_description));
        }
        t_restore_object * instance = object;
        return (instance->*m_restore_section_proc)(chunk_stream);
    }

private:
    char const * m_description;
    unsigned long m_chunk_tag;
    long m_chunk_version;
    t_persist_proc m_persist_section_proc;
    t_restore_proc m_restore_section_proc;
};

template<typename t_persist_object, typename t_restore_object>
c_agnostic_handler_chunk_section_archiver<t_persist_object, t_restore_object> create_agnostic_chunk_archiver(
    char const * description,
    unsigned long chunk_tag,
    long chunk_version,
    bool (t_persist_object::*persist_proc)(c_persist_stream *),
    bool (t_restore_object::*restore_proc)(c_persist_stream *))
{
    return c_agnostic_handler_chunk_section_archiver<t_persist_object, t_restore_object>(
        description, chunk_tag, chunk_version, persist_proc, restore_proc);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

template<typename t_section>
c_raw_buffer_chunk_section_archiver make_raw_section_archiver(char const * description, unsigned long chunk_tag, long chunk_version, t_section * section)
{
    return c_raw_buffer_chunk_section_archiver(description, chunk_tag, chunk_version, c_basic_buffer<void>(section, sizeof(t_section)));
}

#endif // __CHUNK_PERSIST_STREAM_HELPERS_H__

