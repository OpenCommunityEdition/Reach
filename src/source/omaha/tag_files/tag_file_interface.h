#pragma once
#ifndef __TAG_FILE_INTERFACE_H__
#define __TAG_FILE_INTERFACE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha/tag_files/tag_group_series.h"

/* ---------- constants */

enum e_runtime_platform_type;
enum e_tag_file_open_result;

/* ---------- definitions */

struct s_tag_block;
struct s_persist_chunk_header;
struct tag_field_scan_state;
class c_allocation_interface;
class c_persist_chunk_writer;
class c_persist_stream;
class c_tag_allocator;
class c_tag_persist_context;
class c_tag_resource_persist_reader;
class c_tag_resource_persist_writer;

class c_tag_field_editor
{
public:
    virtual bool write(void * root_address, void * address, void const * definition, c_persist_chunk_writer * chunk_writer, c_tag_persist_context * context) = 0;
    virtual bool create(void * address, void const * definition, c_tag_persist_context * context) = 0;
    virtual void dispose(void * address, void const * definition, c_tag_persist_context * context) = 0;
    virtual bool read(void * root_address, s_tag_struct_definition const * struct_definition, void * address, void const * definition, s_persist_chunk_header const * chunk_header, c_persist_stream * chunk_stream, c_tag_persist_context * context) = 0;
};

class c_tag_field_editor_manager
{
public:
    virtual c_tag_field_editor * tag_field_editor_get(e_tag_field field_type, void const * definition) = 0;
    virtual c_tag_field_editor * tag_struct_editor_get(s_tag_struct_definition const * definition) = 0;
    virtual void set_tag_field_scanner_fields(tag_field_scan_state * state) = 0;
    virtual s_tag_struct_definition const * get_struct_from_block_definition(s_tag_block_definition const * definition) = 0;
    virtual s_tag_struct_definition const * get_struct_from_resource_definition(s_tag_resource_definition const * definition) = 0;
    virtual s_tag_struct_definition const * get_struct_from_interop_definition(s_tag_interop_definition const * definition) = 0;
};

class c_tag_persist_context
{
public:
    virtual c_persist_stream * get_root_data_stream(void) = 0;
    virtual c_tag_field_editor_manager * get_editor_manager(void) = 0;
    virtual c_tag_allocator * get_allocator(void) = 0;
    virtual c_allocation_interface * get_scratch_allocator(void) = 0;
    virtual c_tag_resource_persist_reader * get_resource_reader(void) { return 0; }
    virtual c_tag_resource_persist_writer * get_resource_writer(void) { return 0; }
    virtual e_runtime_platform_type get_runtime_platform(void) = 0;
    virtual bool editing(void) = 0;
    virtual bool for_checkpoint(void) = 0;
};

struct s_file_last_modification_date;
struct s_file_reference;
struct s_tag_block;
struct s_tag_group;
class c_allocation_interface;
class c_cache_file_builder_tag_resource_output;
class c_tag_allocator;
class c_tag_alternate_stream_consumer;
class c_tag_field_editor_manager;
class c_tag_file_alternate_stream_read_iterator;
class c_tag_file_difference_iterator;
class c_tag_file_read_interface;
class c_tag_file_synchronous_read_interface;
class c_tag_file_write_interface;
class c_tag_files_prediction_manager;
class c_tag_group_dictionary;
class c_tag_resource_persist_reader;
class c_tag_resource_persist_writer;
class c_tag_resource_runtime_manager;

struct s_tag_read_parameters
{
    c_allocation_interface * scratch_allocator;
    c_tag_allocator * tag_allocator;
    c_tag_field_editor_manager * editor_manager;
    e_runtime_platform_type runtime_platform;
};

struct s_tag_persist_parameters
{
    c_allocation_interface * scratch_allocator;
    c_tag_allocator * tag_allocator;
    c_tag_field_editor_manager * editor_manager;
    e_runtime_platform_type runtime_platform;
    c_tag_resource_persist_reader * resource_reader;
    c_tag_resource_persist_writer * resource_writer;
};

class c_tag_file_read_backend
{
public:
    c_tag_file_read_backend(void);
    virtual ~c_tag_file_read_backend(void);
    virtual bool can_load_tags(void) = 0;
    virtual bool tag_file_exists(s_tag_group const * group, char const * name) = 0;
    virtual bool tag_file_get_checksum(s_tag_group const * group, char const * name, unsigned long * out_checksum) = 0;
    virtual c_tag_file_read_interface * load_tag_file(c_allocation_interface * allocator, s_tag_group const * group, char const * name, bool * out_read_only, unsigned long * out_checksum, e_tag_file_open_result * out_open_result, c_tag_file_alternate_stream_read_iterator ** out_stream_iterator) = 0;
    virtual void release_tag_file(s_tag_group const * group, char const * name, c_tag_file_read_interface * read_interface) = 0;
    virtual bool get_total_bytes_read(unsigned __int64 * out_bytes_read) = 0;
    virtual bool try_to_read_from_tag_file(s_tag_group const * group, char const * name, unsigned long offset, c_basic_buffer<void> buffer) = 0;
};

class c_tag_file_asynchronous_read_interface
{
public:
    c_tag_file_asynchronous_read_interface(void);
    virtual ~c_tag_file_asynchronous_read_interface(void);
    virtual bool async_data_available(void) = 0;
    virtual bool has_async_data(s_tag_group const * group, char const * name) = 0;
    virtual s_async_task_id read_async(long priority, s_tag_group const * group, char const * name, unsigned long offset, unsigned long size, void * buffer, c_synchronized_int32 * bytes_read, c_synchronized_int32 * done, long category, long flags) = 0;
};

class c_tag_file_create_backend
{
public:
    c_tag_file_create_backend(void);
    virtual ~c_tag_file_create_backend(void);
    virtual c_tag_file_write_interface * create_tag_file(s_tag_group const * group, bool alternate_streams) = 0;
    virtual bool save_tag_file(c_tag_file_write_interface * write_interface, char const * name, unsigned long * out_checksum) = 0;
    virtual void cancel_save_tag_file(c_tag_file_write_interface * write_interface) = 0;
};

class c_tag_file_index_backend
{
public:
    c_tag_file_index_backend(void);
    virtual ~c_tag_file_index_backend(void);
    virtual void * build_complete_tag_file_index(void const * old_index, char const * group_filter, char const * name_filter, c_tag_group_dictionary * dictionary, c_allocation_interface * allocator, bool force_rebuild) = 0;
    virtual void const * try_to_get_master_tag_file_index_DONT_CACHE_DONT_MODIFY(void) = 0;
};

class c_tag_file_attribute_backend
{
public:
    c_tag_file_attribute_backend(void);
    virtual ~c_tag_file_attribute_backend(void);
    virtual bool tag_file_read_only(s_tag_group const * group, char const * name) = 0;
    virtual bool tag_file_get_last_modification_date(s_tag_group const * group, char const * name, s_file_last_modification_date * out_date) = 0;
};

class c_tag_file_directory_backend
{
public:
    c_tag_file_directory_backend(void);
    virtual ~c_tag_file_directory_backend(void);
    virtual bool tag_file_set_writeable(s_tag_group const * group, char const * name, bool writeable) = 0;
    virtual bool tag_file_get_file_reference(s_tag_group const * group, char const * name, s_file_reference * out_reference) = 0;
    virtual bool file_reference_is_tag_file(s_file_reference const * reference, c_tag_group_dictionary * dictionary, s_tag_group const ** out_group, c_static_string<256> * out_name) = 0;
    virtual char const * get_root_directory(void) = 0;
};

class c_tag_file_prefetch_tag_read_context
{
public:
    virtual bool acquire_tag_read_context(s_tag_group const * group, char const * name, s_tag_read_parameters * out_read_parameters) = 0;
    virtual void release_tag_read_context(s_tag_read_parameters * in_out_read_parameters) = 0;
};

class c_tag_file_prefetch_backend
{
public:
    c_tag_file_prefetch_backend(void);
    virtual ~c_tag_file_prefetch_backend(void);
    virtual void predict_tag_load(c_tag_files_prediction_manager * prediction_manager, c_tag_file_prefetch_tag_read_context * read_context, s_tag_group const * group, char const * name) = 0;
    virtual void predict_tag_load_from_block(c_tag_files_prediction_manager * prediction_manager, c_tag_file_prefetch_tag_read_context * read_context, s_tag_block const * block) = 0;
    virtual void finished_predict_tag_load(void) = 0;
};

class c_tag_file_xsync_backend
{
public:
    c_tag_file_xsync_backend(void);
    virtual ~c_tag_file_xsync_backend(void);
    virtual void initialize(void) = 0;
    virtual void dispose(void) = 0;
    virtual void on_idle(void) = 0;
    virtual bool tags_changed(void) = 0;
    virtual c_tag_file_difference_iterator * get_difference_iterator(void) = 0;
    virtual void dispose_difference_iterator(c_tag_file_difference_iterator * iterator) = 0;
    virtual void reload_begin(void) = 0;
    virtual void reload_end(void) = 0;
};

class c_tag_file_layout_cache_backend
{
public:
    c_tag_file_layout_cache_backend(void);
    virtual ~c_tag_file_layout_cache_backend(void);
    virtual void pin(void) = 0;
    virtual void unpin(void) = 0;
};

class c_tag_file_resource_backend
{
public:
    c_tag_file_resource_backend(void);
    virtual ~c_tag_file_resource_backend(void);
    virtual c_tag_resource_runtime_manager * get_runtime_manager(void) = 0;
    virtual c_tag_resource_persist_writer * get_persist_writer(void) = 0;
    virtual c_tag_resource_persist_reader * get_persist_reader(s_tag_group const * group, char const * name) = 0;
    virtual void release_persist_reader(s_tag_group const * group, char const * name, c_tag_resource_persist_reader * persist_reader) = 0;
};

class c_tag_file_cache_builder_backend
{
public:
    c_tag_file_cache_builder_backend(void);
    virtual ~c_tag_file_cache_builder_backend(void);
    virtual void set_cache_file_output(c_allocation_interface * allocator, c_cache_file_builder_tag_resource_output * resource_output) = 0;
    virtual void close_cache_file_output(void) = 0;
};

class c_tag_file_instance_read_backend
{
public:
    c_tag_file_instance_read_backend(void);
    virtual bool read_tag_instance(s_tag_read_parameters const * parameters, bool for_editing, e_tag_file_open_result * out_open_result, bool * out_read_only, unsigned long * out_checksum, s_tag_group const * group, char const * name, s_tag_block * out_block, c_tag_alternate_stream_consumer * stream_consumer) = 0;
};

struct s_tag_file_backend
{
    s_tag_file_backend(
        c_tag_file_read_backend * read_backend,
        c_tag_file_synchronous_read_interface * synchronous_read_interface,
        c_tag_file_asynchronous_read_interface * asynchronous_read_interface,
        c_tag_file_create_backend * create_backend,
        c_tag_file_index_backend * index_backend,
        c_tag_file_attribute_backend * attribute_backend,
        c_tag_file_directory_backend * directory_backend,
        c_tag_file_prefetch_backend * prefetch_backend,
        c_tag_file_xsync_backend * xsync_backend,
        c_tag_file_layout_cache_backend * layout_cache_backend,
        c_tag_file_resource_backend * resource_backend,
        c_tag_file_cache_builder_backend * cache_builder_backend,
        c_tag_file_instance_read_backend * instance_read_backend,
        void * context);

    c_tag_file_read_backend * read_backend;
    c_tag_file_synchronous_read_interface * synchronous_read_interface;
    c_tag_file_asynchronous_read_interface * asynchronous_read_interface;
    c_tag_file_create_backend * create_backend;
    c_tag_file_index_backend * index_backend;
    c_tag_file_attribute_backend * attribute_backend;
    c_tag_file_directory_backend * directory_backend;
    c_tag_file_prefetch_backend * prefetch_backend;
    c_tag_file_xsync_backend * xsync_backend;
    c_tag_file_layout_cache_backend * layout_cache_backend;
    c_tag_file_resource_backend * resource_backend;
    c_tag_file_cache_builder_backend * cache_builder_backend;
    c_tag_file_instance_read_backend * instance_read_backend;
    void * context;
};

/* ---------- prototypes */

extern bool tag_block_load_from_context(s_tag_block * block, c_tag_persist_context * context);
extern bool tag_block_save_into_context(s_tag_block * block, c_tag_persist_context * context);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FILE_INTERFACE_H__
