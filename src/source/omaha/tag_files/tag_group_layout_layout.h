#pragma once
#ifndef __TAG_GROUP_LAYOUT_LAYOUT_H__
#define __TAG_GROUP_LAYOUT_LAYOUT_H__

/* ---------- headers */

#include "omaha\tag_files\tag_group_layout.h"
#include "omaha\tag_files\tag_group_layout_reader.h"
#include "omaha\tag_files\tag_group_layout_writer.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"
#include "omaha\toolbox\chunk_persist_streams.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_layout_layout.cpp"

/* ---------- constants */

enum e_tag_persist_layout_traversal_type
{
    _tag_persist_layout_traversal_load = 0,
    _tag_persist_layout_traversal_calculate_sizes = 1,
    _tag_persist_layout_traversal_initialize_storage = 2,
    k_tag_persist_layout_traversal_type_count
};

/* ---------- definitions */

template<typename t_save_context, typename t_load_context, typename t_visit_context>
class c_load_or_save_chunk_section_archiver :
    public c_persist_archiver
{
public:
    typedef bool (t_save_context::*t_persist_section_proc)(c_persist_stream *);
    typedef bool (t_load_context::*t_restore_section_proc)(c_persist_stream *);
    typedef bool (t_visit_context::*t_visit_proc)(void);

    c_load_or_save_chunk_section_archiver(char const * description, unsigned long chunk_tag, long chunk_version, t_persist_section_proc persist_section_proc, t_restore_section_proc restore_section_proc, t_visit_proc visit_proc) :
        m_description(description),
        m_chunk_tag(chunk_tag),
        m_chunk_version(chunk_version),
        m_persist_section_proc(persist_section_proc),
        m_restore_section_proc(restore_section_proc),
        m_visit_proc(visit_proc)
    {
        assert_tag_debug_untracked_jul_11_2011(38, m_visit_proc);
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
        return chunk_tag == m_chunk_tag && chunk_version == m_chunk_version;
    }

    virtual bool persist(c_typed_pointer_holder & context_holder, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(69, m_persist_section_proc);
        assert_tag_debug_untracked_jul_11_2011(70, chunk_stream);
        t_save_context * context = context_holder;
        assert_tag_debug_untracked_jul_11_2011(72, context);
        return (context->*m_persist_section_proc)(chunk_stream);
    }

    virtual bool restore(s_persist_chunk_header const * header, c_typed_pointer_holder & context_holder, c_persist_stream * chunk_stream) const
    {
        assert_tag_debug_untracked_jul_11_2011(81, m_restore_section_proc);
        assert_tag_debug_untracked_jul_11_2011(82, chunk_stream);
        assert_tag_debug_untracked_jul_11_2011(83, header);
        assert_tag_debug_untracked_jul_11_2011(84, can_handle_chunk(header->chunk_tag, header->chunk_version));
        t_load_context * context = context_holder;
        assert_tag_debug_untracked_jul_11_2011(87, context);
        return (context->*m_restore_section_proc)(chunk_stream);
    }

    virtual bool visit(c_typed_pointer_holder & context_holder) const
    {
        assert_tag_debug_untracked_jul_11_2011(94, m_visit_proc);
        t_visit_context * context = context_holder;
        assert_tag_debug_untracked_jul_11_2011(96, context);
        return (context->*m_visit_proc)();
    }

private:
    char const * m_description;
    unsigned long m_chunk_tag;
    long m_chunk_version;
    t_persist_section_proc m_persist_section_proc;
    t_restore_section_proc m_restore_section_proc;
    t_visit_proc m_visit_proc;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

extern bool traverse_tag_persist_layout(c_persist_archiver_visitor * visitor, e_tag_persist_layout_traversal_type traversal_type, e_tag_persist_layout_version layout_version);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_LAYOUT_H__

