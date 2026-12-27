#pragma once
#ifndef __TAG_COPY_PASTE_H__
#define __TAG_COPY_PASTE_H__

/* ---------- headers */

#include "omaha\cseries\runtime_platform.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_file_interface.h"

/* ---------- constants */

enum e_tag_persist_bit
{
    _tag_persist_editing_bit = 0,
    _tag_persist_for_checkpoint_bit,
    k_tag_persist_bit_count,
};

/* ---------- definitions */

struct s_tag_block;
struct s_tag_block_definition;
class c_allocation_interface;
class c_persist_stream;
class c_tag_allocator;
class c_tag_field_editor_manager;
class c_tag_resource_persist_reader;
class c_tag_resource_persist_writer;

typedef c_flags<e_tag_persist_bit, unsigned long, k_tag_persist_bit_count> c_tag_persist_flags;

class c_tag_block_layout_clipboard
{
public:
    c_tag_block_layout_clipboard(void);
    virtual unsigned long get_chunk_tag(void) = 0;
    virtual long get_chunk_version(void) = 0;
    virtual bool persist(c_persist_stream * stream, s_tag_block_definition const * block_definition) = 0;
    virtual bool restore(c_persist_stream * stream, s_tag_block_definition const * block_definition) = 0;
};

class c_default_tag_block_layout_clipboard :
    public c_tag_block_layout_clipboard
{
public:
    c_default_tag_block_layout_clipboard(c_allocation_interface * allocator, s_tag_block_definition const * block_definition);
    virtual unsigned long get_chunk_tag(void);
    virtual long get_chunk_version(void);
    virtual bool persist(c_persist_stream * stream, s_tag_block_definition const * block_definition);
    virtual bool restore(c_persist_stream * stream, s_tag_block_definition const * block_definition);

private:
    c_allocation_interface * m_allocator;
    s_tag_block_definition const * m_block_definition;
};

class c_tag_block_copy_paste_persist_context :
    public c_tag_persist_context
{
public:
    c_tag_block_copy_paste_persist_context(
        c_persist_stream * root_data_stream,
        c_tag_field_editor_manager * editor_manager,
        c_tag_allocator * allocator,
        c_allocation_interface * scratch_allocator,
        c_tag_resource_persist_reader * resource_reader,
        c_tag_resource_persist_writer * resource_writer,
        e_runtime_platform_type runtime_platform,
        c_tag_persist_flags flags);

    operator c_tag_persist_context *(void);

private:
    virtual c_persist_stream * get_root_data_stream(void);
    virtual c_tag_field_editor_manager * get_editor_manager(void);
    virtual c_tag_allocator * get_allocator(void);
    virtual c_allocation_interface * get_scratch_allocator(void);
    virtual c_tag_resource_persist_reader * get_resource_reader(void);
    virtual c_tag_resource_persist_writer * get_resource_writer(void);
    virtual e_runtime_platform_type get_runtime_platform(void);
    virtual bool editing(void);
    virtual bool for_checkpoint(void);

    c_persist_stream * m_root_data_stream;
    c_tag_field_editor_manager * m_editor_manager;
    c_tag_allocator * m_allocator;
    c_allocation_interface * m_scratch_allocator;
    c_tag_resource_persist_reader * m_resource_reader;
    c_tag_resource_persist_writer * m_resource_writer;
    e_runtime_platform_type m_runtime_platform;
    c_tag_persist_flags m_flags;
};

class c_tag_block_edit_context
{
public:
    c_tag_block_edit_context(
        c_tag_field_editor_manager * editor_manager,
        c_allocation_interface * scratch_allocator,
        c_tag_allocator * allocator,
        c_tag_resource_persist_reader * resource_reader,
        e_runtime_platform_type runtime_platform,
        c_tag_persist_flags flags);

    c_tag_block_edit_context(
        c_tag_field_editor_manager * editor_manager,
        c_allocation_interface * scratch_allocator,
        c_tag_allocator * allocator,
        c_tag_resource_persist_writer * resource_writer,
        e_runtime_platform_type runtime_platform,
        c_tag_persist_flags flags);

    c_allocation_interface * get_allocator(void) const;
    c_tag_block_copy_paste_persist_context get_persist_context(c_persist_stream * stream) const;

private:
    c_tag_field_editor_manager * m_editor_manager;
    c_allocation_interface * m_scratch_allocator;
    c_tag_allocator * m_allocator;
    c_tag_resource_persist_reader * m_resource_reader;
    c_tag_resource_persist_writer * m_resource_writer;
    e_runtime_platform_type m_runtime_platform;
    c_tag_persist_flags m_flags;
};

class c_tag_block_copier
{
public:
    c_tag_block_copier(
        c_tag_block_layout_clipboard * layout_clipboard,
        c_tag_block_edit_context * edit_context,
        s_tag_block * block);

    bool write_layout(c_persist_stream * stream);
    bool write_aggregate(c_persist_stream * stream);

private:
    s_tag_block_definition const * get_block_definition(void) const;
    s_tag_block * get_block(void);

    c_tag_block_layout_clipboard * m_layout_clipboard;
    c_tag_block_edit_context * m_edit_context;
    s_tag_block * m_block;
};

class c_tag_block_paster
{
public:
    c_tag_block_paster(
        c_tag_block_layout_clipboard * layout_clipboard,
        c_tag_block_edit_context * edit_context,
        s_tag_block * block);

    ~c_tag_block_paster(void);

    bool read_layout(c_persist_stream * stream);
    bool read_aggregate(c_persist_stream * stream);
    s_tag_block * get_block(void);

private:
    c_tag_block_layout_clipboard * m_layout_clipboard;
    c_tag_block_edit_context * m_edit_context;
    s_tag_block * m_block;
};

struct s_tag_block_copy_context
{
    c_allocation_interface * scratch_allocator;
    c_tag_allocator * tag_allocator;
    c_tag_field_editor_manager * editor_manager;
    c_tag_resource_persist_writer * resource_writer;
    c_tag_block_layout_clipboard * layout_clipboard;
    e_runtime_platform_type runtime_platform;
    c_tag_persist_flags flags;
};

struct s_tag_block_paste_context
{
    c_allocation_interface * scratch_allocator;
    c_tag_allocator * tag_allocator;
    c_tag_field_editor_manager * editor_manager;
    c_tag_resource_persist_reader * resource_reader;
    c_tag_block_layout_clipboard * layout_clipboard;
    e_runtime_platform_type runtime_platform;
    c_tag_persist_flags flags;
};

/* ---------- prototypes */

extern bool tag_block_paste_from_stream(c_persist_stream * stream, s_tag_block * block);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_COPY_PASTE_H__

