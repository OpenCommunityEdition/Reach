#pragma once
#ifndef __TAG_FILE_BACKEND_RESOURCE_MANAGER_H__
#define __TAG_FILE_BACKEND_RESOURCE_MANAGER_H__

/* ---------- headers */

#include "omaha\tag_files\tag_resource_cache_interfaces.h"
#include "omaha\tag_files\tag_resource_runtime.h"

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;
struct s_indirect_file;

class c_tag_file_backend_resource_datum_handler_base;

class c_tag_file_backend_resource_manager_interface
{
public:
	virtual void set_datum_handler(c_tag_file_backend_resource_datum_handler_base * datum_handler) = 0;
	virtual void clear_datum_handler(c_tag_file_backend_resource_datum_handler_base * datum_handler) = 0;
};

class c_tag_file_backend_resource_io_arena_interface
{
public:
	virtual bool open_file(s_file_reference const * file, s_tag_resource_cache_file_config const * config, s_indirect_file ** out_indirect_file) = 0;
	virtual void close_file(s_indirect_file * indirect_file) = 0;
	virtual unsigned long get_file_sort_key_base(s_indirect_file * indirect_file) = 0;
};

class c_tag_file_backend_resource_datum_reference_tracker
{
public:
	virtual void begin_tracking_resource(long resource_handle, bool untracked) = 0;
	virtual void set_resource_needs_byteswapping(long resource_handle, bool needs_byteswapping) = 0;
	virtual void unload_resource(long resource_handle) = 0;
	virtual void end_tracking_resource(long resource_handle) = 0;
};

class c_tag_file_backend_resource_datum_handler_base
{
public:
	virtual void initialize(c_tag_resource_runtime_listener * listener, c_tag_file_backend_resource_datum_reference_tracker * reference_tracker) = 0;
	virtual void dispose(void) = 0;
	virtual c_tag_resource_runtime_global_handle_allocator * set_handle_allocator(c_tag_resource_runtime_global_handle_allocator * new_handle_allocator) = 0;
	virtual c_tag_file_backend_resource_cache_file_datum_handler * get_cache_file_datum_handler(void) = 0;
	virtual unsigned long get_maximum_possible_resource_count(void) = 0;
	virtual bool resource_is_tracked(long resource_handle) = 0;
	virtual bool untracked_resource_available(long resource_handle) = 0;
	virtual void * get_untracked_resource_data(long resource_handle) = 0;
	virtual unsigned long get_resource_tracked_size(long resource_handle) = 0;
	virtual long allocate_uninitialized_resource(s_tag_resource_definition const * definition) = 0;
	virtual void free_resource(long resource_handle, s_tag_resource_definition const * definition) = 0;
	virtual void commit_resource(long resource_owner, long resource_handle, s_tag_resource_definition const * definition) = 0;
	virtual void set_resource_owner(long resource_handle, s_tag_resource_definition const * definition, long resource_owner) = 0;
	virtual bool save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary) = 0;
	virtual bool restore_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary) = 0;
	virtual void report_tracked_state(c_formatted_output * output) = 0;
};

class c_tag_file_backend_resource_cache_file_datum_handler :
	public c_tag_resource_cache_file_datum_handler,
	public c_tag_resource_cache_file_location_handler
{
public:
	c_tag_file_backend_resource_cache_file_datum_handler(void);
	virtual bool get_location_sub_location(s_tag_resource_location_handle_struct * handle, s_indirect_cache_file_sub_location * out_sub_location);
	virtual unsigned long get_location_memory_size(s_tag_resource_location_handle_struct * handle);
	virtual bool try_to_get_location_checksum(s_tag_resource_location_handle_struct * handle, s_cache_file_resource_checksum * out_checksum);
	virtual unsigned __int64 get_location_indirect_identifier(s_tag_resource_location_handle_struct * handle);
	virtual unsigned long get_location_file_sort_key(s_tag_resource_location_handle_struct * handle);
	virtual bool describe_location(s_tag_resource_location_handle_struct * handle, c_wrapped_array<char> out_description);
	virtual s_tag_resource_location_handle_struct * get_pageable_location_handle(long resource_handle);
	virtual s_tag_resource_location_handle_struct * get_optional_location_handle(long resource_handle);
	virtual bool get_resource_location(unsigned __int64 location_identifier, s_indirect_cache_file_location * out_location) = 0;
	virtual c_cache_file_decompressor_service * get_decompressor_service(unsigned __int64 location_identifier, long resource_handle);
	virtual bool get_pageable_sub_location(long resource_handle, s_indirect_cache_file_sub_location * out_sub_location) = 0;
	virtual unsigned long get_pageable_memory_size(long resource_handle) = 0;
	virtual bool try_to_get_pageable_checksum(long resource_handle, s_cache_file_resource_checksum * out_checksum) = 0;
	virtual bool get_optional_sub_location(long resource_handle, s_indirect_cache_file_sub_location * out_sub_location) = 0;
	virtual unsigned long get_optional_memory_size(long resource_handle) = 0;
	virtual bool try_to_get_optional_checksum(long resource_handle, s_cache_file_resource_checksum * out_checksum) = 0;
	virtual unsigned __int64 get_cache_location_identifier(long resource_handle, e_tag_resource_lod lod) = 0;
	virtual unsigned long get_resource_file_sort_key(long resource_handle, e_tag_resource_lod lod) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FILE_BACKEND_RESOURCE_MANAGER_H__

