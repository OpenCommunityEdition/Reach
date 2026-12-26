#pragma once
#ifndef __CACHE_FILE_TAG_RESOURCE_HELPERS_H__
#define __CACHE_FILE_TAG_RESOURCE_HELPERS_H__

/* ---------- headers */

#include "omaha/memory/wrapped_arrays.h"
#include "omaha\cache\cache_files.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block_definition;

template<typename t_element>
class c_typed_tag_block :
	public c_array_operator_interface<c_typed_tag_block<t_element>, t_element>
{
public:
	long count(void) const;
	t_element * begin(void);
	t_element const * begin(void) const;
	t_element * end(void);
	t_element const * end(void) const;

private:
	long m_count;
	t_element * m_elements;
	s_tag_block_definition const * m_definition;
};

class c_tag_block_bit_vector :
	public c_bit_vector_operator_interface<c_tag_block_bit_vector>
{
	friend class c_bit_vector_operator_interface<c_tag_block_bit_vector>;

public:
	long bit_count(void) const;

private:
	unsigned long const * get_bit_storage(void) const;

	c_typed_tag_block<unsigned long> m_storage;
};

template<>
inline unsigned long const * c_bit_vector_operator_interface<c_tag_block_bit_vector>::get_bits(void) const
{
	return get_super_class()->get_bit_storage();
}

struct s_cache_file_zone_manifest
{
	c_tag_block_bit_vector required_resources;          // 0x00
	unsigned char reserved_0x0C[0x18];                  // 0x0C
	c_tag_block_bit_vector optional_resources;          // 0x24
	unsigned char reserved_0x30[0x3C];                  // 0x30
	c_tag_block_bit_vector active_resource_owners;      // 0x6C
	unsigned char reserved_0x78[0x28];                  // 0x78
};

class c_cache_file_zone_resource_collector
{
public:
	c_cache_file_zone_resource_collector(
		c_wrapped_flags active_resources,
		c_wrapped_flags active_resource_owners,
		bool include_optional_resources,
		s_cache_file_loaded_tags_header const * tags_header);
	c_cache_file_zone_resource_collector(
		c_wrapped_flags active_resources,
		c_wrapped_flags active_resource_owners,
		bool include_optional_resources);

	void add_zone_mask(c_typed_tag_block<s_cache_file_zone_manifest> const * zones, unsigned long zone_mask);
	void add_all_zones(c_typed_tag_block<s_cache_file_zone_manifest> const * zones);
	void add_all_resources(void);

private:
	void add_single_zone(s_cache_file_zone_manifest const * zone_manifest);

	s_cache_file_tag_instance_bounds m_instance_bounds;                  // 0x00
	c_typed_opaque_data<c_wrapped_flags, 8, 4> m_active_resources;       // 0x08
	c_typed_opaque_data<c_wrapped_flags, 8, 4> m_active_resource_owners; // 0x14
	bool m_include_optional_resources;                                   // 0x20
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_TAG_RESOURCE_HELPERS_H__

