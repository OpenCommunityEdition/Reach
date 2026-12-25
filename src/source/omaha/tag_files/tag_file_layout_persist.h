#pragma once
#ifndef __TAG_FILE_LAYOUT_PERSIST_H__
#define __TAG_FILE_LAYOUT_PERSIST_H__

/* ---------- headers */

#include "omaha/tag_files/tag_file_interface.h"
#include "omaha/tag_files/tag_files.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_group_fixupper;
class c_tag_resource_runtime_manager;

struct s_tag_read_parameters
{
    c_allocation_interface * scratch_allocator;
    c_tag_allocator * allocator;
    c_tag_field_editor_manager * editor_manager;
    e_runtime_platform_type runtime_platform;
};

struct s_tag_persist_parameters
{
    c_allocation_interface * scratch_allocator;
    c_tag_allocator * allocator;
    c_tag_field_editor_manager * editor_manager;
    e_runtime_platform_type runtime_platform;
    c_tag_resource_persist_reader * resource_reader;
    c_tag_resource_persist_writer * resource_writer;
};

class c_tag_file_read_interface
{
public:
    virtual c_tag_group_fixupper * get_group_fixupper(void) = 0;
    virtual c_persist_stream * get_root_data_stream(void) = 0;
    virtual void signal_complete(void) = 0;
};

class c_tag_file_write_interface
{
public:
    virtual c_persist_stream * create_root_stream(void) = 0;
    virtual c_persist_stream * create_alternate_data_stream(unsigned long stream_tag, s_tag_block_definition const * definition) = 0;
    virtual bool commit_stream(c_persist_stream * stream) = 0;
};

class c_tag_file_alternate_stream_read_iterator
{
public:
    virtual bool next(void) = 0;
    virtual unsigned long get_alternate_stream_tag(void) = 0;
    virtual c_tag_file_read_interface * get_alternate_stream(s_tag_block_definition const * definition) = 0;
};

class c_tag_alternate_stream_consumer
{
public:
    virtual bool wants_streams(void) = 0;
    virtual s_tag_block * get_stream_block(unsigned long stream_tag, s_tag_block_definition const ** out_definition) = 0;
};

class c_tag_alternate_stream_iterator
{
public:
    virtual bool next(void) = 0;
    virtual unsigned long get_stream_tag(void) = 0;
    virtual s_tag_block * get_stream_block(void) = 0;
};

class c_tag_file_read_backend
{
public:
    virtual ~c_tag_file_read_backend(void);
    virtual bool can_load_tags(void) = 0;
    virtual bool tag_file_exists(s_tag_group const * group, char const * path) = 0;
    virtual bool tag_file_get_checksum(s_tag_group const * group, char const * path, unsigned long * out_checksum) = 0;
    virtual c_tag_file_read_interface * load_tag_file(c_allocation_interface * allocator, s_tag_group const * group, char const * path, bool * out_unknown, unsigned long * out_checksum, e_tag_file_open_result * out_open_result, c_tag_file_alternate_stream_read_iterator ** out_stream_iterator) = 0;
    virtual void release_tag_file(s_tag_group const * group, char const * path, c_tag_file_read_interface * read_interface) = 0;
};

class c_tag_file_resource_backend
{
public:
    virtual ~c_tag_file_resource_backend(void);
    virtual c_tag_resource_runtime_manager * get_runtime_manager(void) = 0;
    virtual c_tag_resource_persist_writer * get_persist_writer(void) = 0;
    virtual c_tag_resource_persist_reader * get_persist_reader(s_tag_group const * group, char const * path) = 0;
    virtual void release_persist_reader(s_tag_group const * group, char const * path, c_tag_resource_persist_reader * persist_reader) = 0;
};

class c_tag_file_create_backend
{
public:
    virtual ~c_tag_file_create_backend(void);
    virtual c_tag_file_write_interface * create_tag_file(s_tag_group const * group, bool unknown) = 0;
    virtual bool save_tag_file(c_tag_file_write_interface * write_interface, char const * path, unsigned long * out_checksum) = 0;
    virtual void cancel_save_tag_file(c_tag_file_write_interface * write_interface) = 0;
};

class c_tag_group_files_persist_context :
    public c_tag_persist_context
{
public:
    c_tag_group_files_persist_context(c_persist_stream * root_data_stream, s_tag_persist_parameters const * persist_parameters, bool editing);
    virtual c_persist_stream * get_root_data_stream(void);
    virtual c_tag_field_editor_manager * get_editor_manager(void);
    virtual c_tag_allocator * get_allocator(void);
    virtual c_allocation_interface * get_scratch_allocator(void);
    virtual c_tag_resource_persist_reader * get_resource_reader(void);
    virtual c_tag_resource_persist_writer * get_resource_writer(void);
    virtual e_runtime_platform_type get_runtime_platform(void);
    virtual bool editing(void);
    virtual bool for_checkpoint(void);

private:
    c_persist_stream * m_root_data_stream;
    s_tag_persist_parameters const * m_persist_parameters;
    bool m_editing;
    bool m_for_checkpoint;
};

/* ---------- prototypes */

extern bool tag_load_new(s_tag_persist_parameters * persist_parameters, c_tag_file_read_backend * read_backend, bool editing, e_tag_file_open_result * out_open_result, bool * out_unknown, unsigned long * out_checksum, s_tag_group const * group, char const * path, s_tag_block * out_block, c_tag_alternate_stream_consumer * stream_consumer);
extern bool tag_save_new(s_tag_persist_parameters * persist_parameters, c_tag_file_create_backend * create_backend, s_tag_group const * group, char const * path, bool unknown, s_tag_block * block, unsigned long * out_new_checksum, c_tag_alternate_stream_iterator * stream_iterator);
extern bool tag_file_write_from_block(c_persist_stream * stream, s_tag_persist_parameters * persist_parameters, s_tag_block * block);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FILE_LAYOUT_PERSIST_H__

