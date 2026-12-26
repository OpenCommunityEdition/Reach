#pragma once
#ifndef __CACHE_FILE_TAG_API_INTEROP_H__
#define __CACHE_FILE_TAG_API_INTEROP_H__

/* ---------- headers */

#include "omaha/tag_files/tag_api_interop.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cache_file_tag_interop_vtable
{
	char const *type_name;
	s_tag_persistent_identifier interop_identifier;
	s_tag_persistent_identifier alternate_identifier;
	unsigned long interop_object_size;
	unsigned long interop_object_alignment_bits;
	bool (*on_fixup_interop)(s_tag_interop *in_out_interop, c_tag_interop_verifier *verifier);
	bool (*on_teardown_interop)(s_tag_interop *in_out_interop);
	bool (*check_if_interop_locked)(s_tag_interop *in_out_interop);
};

class c_cache_file_tag_interop_bulk_sizer
{
public:
	c_cache_file_tag_interop_bulk_sizer(void);
	bool add_type_with_identifier(s_tag_persistent_identifier const &type_identifier);
	void add_type_with_type_index(long type_index);
	void add_type_manually(unsigned long size, unsigned long alignment_bits);
	unsigned long get_size(void) const;
	unsigned long get_alignment_bits(void) const;
	unsigned long get_unaligned_total_allocation_size(void) const;
	unsigned long get_next_offset(long type_index) const;
	unsigned long get_next_offset_manual(unsigned long alignment_bits) const;

private:
	unsigned long m_alignment_bits;
	unsigned long m_size;
};

class c_cache_file_tag_inteorp_bulk_allocator
{
public:
	c_cache_file_tag_inteorp_bulk_allocator(void *buffer, unsigned long buffer_size);
	bool allocate_and_fixup(long type_index, s_tag_interop *in_out_interop, c_tag_interop_verifier *verifier);

private:
	c_basic_buffer<void> m_buffer;
	unsigned long m_current_offset;
};

/* ---------- prototypes */

extern long cache_file_tag_interop_get_type_count(void);
extern char const *cache_file_tag_interop_get_type_name(long type_index);
extern s_cache_file_tag_interop_vtable const *cache_file_get_interop_vtable(long type_index);
extern s_tag_persistent_identifier cache_file_tag_interop_get_type_identifier(long type_index);
extern unsigned long get_unaligned_allocation_size(unsigned long allocation_size, unsigned long alignment_bits);

/* ---------- globals */

extern s_cache_file_tag_interop_vtable const g_d3d_vertex_buffer_interop_vtable;
extern s_cache_file_tag_interop_vtable const g_d3d_index_buffer_interop_vtable;
extern s_cache_file_tag_interop_vtable const g_d3d_texture_interop_vtable;
extern s_cache_file_tag_interop_vtable const g_d3d_texture_interleaved_interop_vtable;
extern s_cache_file_tag_interop_vtable const g_d3d_vertex_shader_interop_vtable;
extern s_cache_file_tag_interop_vtable const g_d3d_pixel_shader_interop_vtable;
extern s_cache_file_tag_interop_vtable const *g_cache_file_tag_interop_vtable[6];

/* ---------- public code */

#endif // __CACHE_FILE_TAG_API_INTEROP_H__

