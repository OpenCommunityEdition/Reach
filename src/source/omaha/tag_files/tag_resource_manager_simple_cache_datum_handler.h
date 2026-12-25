#pragma once
#ifndef __TAG_RESOURCE_MANAGER_SIMPLE_CACHE_DATUM_HANDLER_H__
#define __TAG_RESOURCE_MANAGER_SIMPLE_CACHE_DATUM_HANDLER_H__

/* ---------- headers */

#include "omaha\memory\data_debug.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_file_backend_resource_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_cache_file_builder_codec;
class c_cache_file_builder_tag_resource_output;

class c_tag_file_backend_resource_cache_file_datum_handler_simple :
	public c_tag_file_backend_resource_cache_file_datum_handler
{
public:
	struct s_simple_cache_file_datum;

	struct s_cache_file_builder_output_location
	{
		s_tag_persistent_identifier identifier;
		long config_unknown100;
		s_indirect_file * indirect_file;
	};

	enum
	{
		k_maximum_resource_locations = 32,
		k_maximum_resource_file_codecs = 64
	};

	c_tag_file_backend_resource_cache_file_datum_handler_simple(
		c_allocation_interface * allocator,
		c_tag_resource_runtime_listener * listener,
		c_cache_file_builder_tag_resource_output * cache_builder_output,
		c_tag_file_backend_resource_io_arena_interface * resource_io_arena);
	~c_tag_file_backend_resource_cache_file_datum_handler_simple(void);
	void dispose(c_tag_file_backend_resource_datum_reference_tracker * reference_tracker);
	void close(void);
	virtual c_basic_buffer<void> get_control_data(long resource_handle, bool is_optional);
	virtual c_tag_resource_fixup get_root_address_fixup(long resource_handle);
	virtual bool is_streamed(long resource_handle);
	virtual s_tag_resource_definition const * get_resource_definition(long resource_handle);
	virtual long get_resource_owner(long resource_handle);
	virtual c_wrapped_array<s_tag_resource_fixup_location const> get_control_fixups(long resource_handle);
	virtual long get_control_data_alignment(long resource_handle);
	virtual bool has_valid_interop_locations(long resource_handle);
	virtual bool describe_resource_cache_location(long resource_handle, e_tag_resource_lod lod, s_tag_resource_cache_file_location * out_resource_layout);
	virtual c_basic_buffer<void> get_interop_buffer(long resource_handle, bool is_optional);
	virtual c_wrapped_array<s_tag_resource_interop_location const> get_interop_locations(long resource_handle);
	virtual bool describe_resource(long resource_handle, c_wrapped_array<char> out_description);
	virtual bool any_pageable_data(long resource_handle);
	virtual bool any_optional_data(long resource_handle);
	virtual unsigned long get_pageable_location_offset(long resource_handle);
	virtual unsigned long get_optional_location_offset(long resource_handle);
	virtual bool get_resource_location(unsigned __int64 location_identifier, s_indirect_cache_file_location * out_location);
	virtual c_cache_file_decompressor_service * get_decompressor_service(unsigned __int64 location_identifier, long resource_handle);
	virtual bool get_pageable_sub_location(long resource_handle, s_indirect_cache_file_sub_location * out_sub_location);
	virtual unsigned long get_pageable_memory_size(long resource_handle);
	virtual bool try_to_get_pageable_checksum(long resource_handle, s_cache_file_resource_checksum * out_checksum);
	virtual bool get_optional_sub_location(long resource_handle, s_indirect_cache_file_sub_location * out_sub_location);
	virtual unsigned long get_optional_memory_size(long resource_handle);
	virtual bool try_to_get_optional_checksum(long resource_handle, s_cache_file_resource_checksum * out_checksum);
	virtual unsigned __int64 get_cache_location_identifier(long resource_handle, e_tag_resource_lod lod);
	virtual unsigned long get_resource_file_sort_key(long resource_handle, e_tag_resource_lod lod);
	virtual unsigned long get_pageable_location_size(long resource_handle);
	virtual unsigned long get_optional_location_size(long resource_handle);
	bool commit_resource_datum(long resource_owner, long resource_handle, void const * resource_data, s_tag_resource_definition const * definition);
	bool resource_is_tracked(long resource_handle) const;
	bool resource_needs_byteswapping(long resource_handle) const;
	void resource_dispose(c_tag_file_backend_resource_datum_reference_tracker * reference_tracker, long resource_handle);
	bool save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	bool restore_tracked_state(c_tag_file_backend_resource_datum_reference_tracker * reference_tracker, c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	void report_tracked_state(c_formatted_output * output);

private:
	c_allocation_interface * m_allocator;
	c_tag_resource_runtime_listener * m_listener;
	c_cache_file_builder_tag_resource_output * m_cache_builder_output;
	c_tag_file_backend_resource_io_arena_interface * m_resource_io_arena;
	c_smart_data_array<s_simple_cache_file_datum> m_resource_datums;
	c_static_sized_dynamic_array<s_cache_file_builder_output_location, k_maximum_resource_locations> m_resource_locations;
	c_static_sized_dynamic_array<c_cache_file_builder_codec *, k_maximum_resource_file_codecs> m_resource_file_codecs;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_MANAGER_SIMPLE_CACHE_DATUM_HANDLER_H__

