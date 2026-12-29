#pragma once
#ifndef __CACHE_FILE_TAG_RESOURCE_CONTROL_MANAGER_H__
#define __CACHE_FILE_TAG_RESOURCE_CONTROL_MANAGER_H__

/* ---------- headers */

#include "omaha\cache\cache_file_tag_resource_data_access.h"
#include "omaha\cache\cache_file_tag_resource_helpers.h"
#include "omaha\cseries\cseries_wrapped.h"
#include "omaha\tag_files\tag_groups.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

/* ---------- definitions */

struct s_scenario_zone_state;

template<typename t_type>
struct s_cache_file_fixup_remap
{
	t_type original_value;
	t_type remapped_value;
};

template<typename t_type>
inline s_cache_file_fixup_remap<t_type> make_cache_file_fixup(t_type const & original_value, t_type const & remapped_value)
{
	s_cache_file_fixup_remap<t_type> result;
	result.original_value = original_value;
	result.remapped_value = remapped_value;
	return result;
}

struct s_cache_file_tag_resource_data
{
	s_tag_reference owner_tag;               // 0x00
	short resource_handle_salt;              // 0x10
	unsigned char reserved_0x12[0x2E];       // 0x12
};

struct s_cache_file_resource_gestalt
{
	unsigned char reserved_0x00[0x58];                                        // 0x00
	c_typed_tag_block<s_cache_file_tag_resource_data> resources;              // 0x58
	c_typed_tag_block<s_cache_file_zone_manifest> designer_zone_manifests;    // 0x64
	c_typed_tag_block<s_cache_file_zone_manifest> global_zone_manifest;       // 0x70
	unsigned char reserved_0x7C[0x0C];                                        // 0x7C
	c_typed_tag_block<s_cache_file_zone_manifest> unattached_designer_zone_manifest; // 0x88
	unsigned char reserved_0x94[0x18];                                        // 0x94
	c_typed_tag_block<s_cache_file_zone_manifest> default_bsp_zone_manifests; // 0xAC
	c_typed_tag_block<s_cache_file_zone_manifest> static_bsp_zone_manifests;  // 0xB8
	c_typed_tag_block<s_cache_file_zone_manifest> dynamic_bsp_zone_manifests; // 0xC4
	c_typed_tag_block<s_cache_file_zone_manifest> cinematic_zone_manifests;   // 0xD0
	unsigned char reserved_0xDC[0x138];                                       // 0xDC
};

class c_cache_file_tag_resource_data_access
{
public:
	void initialize(s_cache_file_loaded_tags_header const * cache_file_tags_header);
	void dispose(s_cache_file_loaded_tags_header const * cache_file_tags_header);
	s_cache_file_loaded_tags_header const * get_tags_header(void) const;
	s_cache_file_resource_gestalt const * get_gestalt(void) const;
	long try_to_get_resource_handle_from_absolute_index(long resource_index) const;
	long get_resource_count(void) const;
	s_cache_file_tag_resource_data const * get_resource_data(long resource_handle) const;
	s_cache_file_tag_resource_data const * try_to_get_resource_data(long resource_handle) const;

private:
	s_cache_file_loaded_tags_header const * m_cache_file_tags_header;
	long m_resource_gestalt_tag_index;
};

class c_cache_file_tag_resource_data_combined_access
{
public:
	void initialize(c_allocation_interface * allocator, c_cache_file_tag_resource_handle_remapper const * handle_remapper, long maximum_container_count);
	void dispose(c_allocation_interface * allocator);
	void add_cache_file(long container_index, s_cache_file_loaded_tags_header const * cache_file_tags_header, c_output_stream<s_cache_file_fixup_remap<long> > * out_resource_handle_fixups);
	void remove_cache_file(long container_index, s_cache_file_loaded_tags_header const * cache_file_tags_header);
	s_cache_file_loaded_tags_header const * get_tags_header(long container_index) const;
	s_cache_file_tag_resource_data const * get_resource_data(long global_handle) const;
	s_cache_file_tag_resource_data const * try_to_get_resource_data(long global_handle) const;
	s_cache_file_resource_gestalt const * get_gestalt(long container_index) const;
	long get_resource_container_count(void) const;
	bool verify_resource_and_owner(long global_handle, long owner_tag_index) const;

private:
	void dump_resource_handle_fixups(long container_index, s_cache_file_loaded_tags_header const * cache_file_tags_header, c_output_stream<s_cache_file_fixup_remap<long> > * out_resource_handle_fixups) const;

	c_cache_file_tag_resource_handle_remapper const * m_handle_remapper;
	c_wrapped_array<c_cache_file_tag_resource_data_access> m_access_list;
};

class c_cache_file_tag_resource_combined_set
{
public:
	void initialize(c_cache_file_tag_resource_handle_remapper const * handle_remapper);
	c_wrapped_flags get_local_resource_set_mutable(long container_index);
	bool test_resource(long global_handle) const;

private:
	unsigned long get_local_resource_set_dword_offset(long container_index) const;

	c_cache_file_tag_resource_handle_remapper const * m_handle_remapper;
	s_static_array<unsigned long, 1024> m_resource_flags;
};

class c_cache_file_tag_resource_collector
{
public:
	static void collect_active_resources(
		c_cache_file_tag_resource_data_combined_access const * combined_access,
		s_scenario_zone_state const * zone_state,
		bool include_optional_resources,
		c_cache_file_tag_resource_combined_set * out_active_resources,
		c_wrapped_flags out_active_resource_owners);
	static void collect_pending_resources(
		c_cache_file_tag_resource_data_combined_access const * combined_access,
		s_scenario_zone_state const * zone_state,
		bool include_optional_resources,
		c_cache_file_tag_resource_combined_set * out_pending_resources);
	static void mark_available_tags(
		c_cache_file_tag_resource_data_combined_access const * combined_access,
		bool include_optional_resources,
		unsigned long active_bsp_mask,
		unsigned long touched_bsp_mask,
		unsigned long active_designer_zone_mask,
		unsigned long active_cinematic_zone_mask,
		bool using_designer_zones,
		c_wrapped_flags out_available_tags);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_TAG_RESOURCE_CONTROL_MANAGER_H__

