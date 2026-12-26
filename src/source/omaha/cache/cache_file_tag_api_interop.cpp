/* ---------- headers */

#include "omaha\cache\cache_file_tag_api_interop.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_api_interop.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cache_file_tag_interop_vtable const *g_cache_file_tag_interop_vtable[6] =
{
	&g_d3d_vertex_buffer_interop_vtable,
	&g_d3d_index_buffer_interop_vtable,
	&g_d3d_texture_interop_vtable,
	&g_d3d_texture_interleaved_interop_vtable,
	&g_d3d_vertex_shader_interop_vtable,
	&g_d3d_pixel_shader_interop_vtable,
};

/* ---------- public code */

long cache_file_tag_interop_get_type_count(void)
{
	return NUMBEROF(g_cache_file_tag_interop_vtable);
}

char const *cache_file_tag_interop_get_type_name(long type_index)
{
	return cache_file_get_interop_vtable(type_index)->type_name;
}

s_cache_file_tag_interop_vtable const *cache_file_get_interop_vtable(long type_index)
{
	assert_tag_debug_untracked_jul_11_2011(31, VALID_INDEX(type_index, NUMBEROF(g_cache_file_tag_interop_vtable)));
	return g_cache_file_tag_interop_vtable[type_index];
}

s_tag_persistent_identifier cache_file_tag_interop_get_type_identifier(long type_index)
{
	return cache_file_get_interop_vtable(type_index)->interop_identifier;
}

long cache_file_tag_interop_get_type_index(s_tag_persistent_identifier const &type_identifier)
{
	long result = NONE;
	for (long type_index = 0; type_index < NUMBEROF(g_cache_file_tag_interop_vtable); ++type_index)
	{
		if (tag_persistent_identifiers_equal(type_identifier, cache_file_get_interop_vtable(type_index)->interop_identifier) ||
			tag_persistent_identifiers_equal(type_identifier, cache_file_get_interop_vtable(type_index)->alternate_identifier))
		{
			result = type_index;
			break;
		}
	}
	return result;
}

unsigned long cache_file_tag_interop_get_object_size(long type_index, unsigned long *out_alignment_bits)
{
	assert_tag_debug_untracked_jul_11_2011(78, VALID_INDEX(type_index, NUMBEROF(g_cache_file_tag_interop_vtable)));
	assert_tag_debug_untracked_jul_11_2011(79, out_alignment_bits);

	s_cache_file_tag_interop_vtable const *interop_vtable = cache_file_get_interop_vtable(type_index);
	unsigned long size = interop_vtable->interop_object_size;
	*out_alignment_bits = interop_vtable->interop_object_alignment_bits;
	return size;
}

bool cache_file_tag_interop_fixup(long type_index, s_tag_interop *in_out_interop, c_tag_interop_verifier *verifier)
{
	assert_tag_debug_untracked_jul_11_2011(94, VALID_INDEX(type_index, NUMBEROF(g_cache_file_tag_interop_vtable)));
	assert_tag_debug_untracked_jul_11_2011(95, in_out_interop);

	s_cache_file_tag_interop_vtable const *interop_vtable = cache_file_get_interop_vtable(type_index);
	bool success = interop_vtable->on_fixup_interop == NULL;
	if (interop_vtable->on_fixup_interop != NULL)
	{
		success = interop_vtable->on_fixup_interop(in_out_interop, verifier);
	}
	return success;
}

bool cache_file_tag_interop_teardown(long type_index, s_tag_interop *in_out_interop)
{
	assert_tag_debug_untracked_jul_11_2011(113, VALID_INDEX(type_index, NUMBEROF(g_cache_file_tag_interop_vtable)));
	assert_tag_debug_untracked_jul_11_2011(114, in_out_interop);

	s_cache_file_tag_interop_vtable const *interop_vtable = cache_file_get_interop_vtable(type_index);
	bool success = interop_vtable->on_teardown_interop == NULL;
	if (interop_vtable->on_teardown_interop != NULL)
	{
		success = interop_vtable->on_teardown_interop(in_out_interop);
	}
	return success;
}

bool cache_file_tag_interop_locked(long type_index, s_tag_interop *in_out_interop)
{
	assert_tag_debug_untracked_jul_11_2011(133, VALID_INDEX(type_index, NUMBEROF(g_cache_file_tag_interop_vtable)));
	assert_tag_debug_untracked_jul_11_2011(134, in_out_interop);

	s_cache_file_tag_interop_vtable const *interop_vtable = cache_file_get_interop_vtable(type_index);
	bool is_locked = false;
	if (interop_vtable->check_if_interop_locked != NULL)
	{
		is_locked = interop_vtable->check_if_interop_locked(in_out_interop);
	}
	return is_locked;
}

c_tag_interop_object_type_info::c_tag_interop_object_type_info(s_tag_persistent_identifier const &type_identifier)
{
	m_type_index = cache_file_tag_interop_get_type_index(type_identifier);
	if (valid())
	{
		m_size = cache_file_tag_interop_get_object_size(m_type_index, &m_alignment_bits);
	}
}

c_tag_interop_object_type_info::c_tag_interop_object_type_info(long type_index)
{
	m_type_index = type_index;
	if (valid())
	{
		m_size = cache_file_tag_interop_get_object_size(m_type_index, &m_alignment_bits);
	}
}

bool c_tag_interop_object_type_info::valid(void) const
{
	return VALID_INDEX(m_type_index, NUMBEROF(g_cache_file_tag_interop_vtable));
}

unsigned long c_tag_interop_object_type_info::size(void) const
{
	assert_tag_debug_untracked_jul_11_2011(183, valid());
	return m_size;
}

unsigned long c_tag_interop_object_type_info::alignment_bits(void) const
{
	assert_tag_debug_untracked_jul_11_2011(191, valid());
	return m_alignment_bits;
}

c_cache_file_tag_interop_bulk_sizer::c_cache_file_tag_interop_bulk_sizer(void) :
	m_alignment_bits(0),
	m_size(0)
{
}

bool c_cache_file_tag_interop_bulk_sizer::add_type_with_identifier(s_tag_persistent_identifier const &type_identifier)
{
	bool result = false;
	c_tag_interop_object_type_info type_info(type_identifier);
	if (type_info.valid())
	{
		add_type_manually(type_info.size(), type_info.alignment_bits());
		result = true;
	}
	return result;
}

void c_cache_file_tag_interop_bulk_sizer::add_type_with_type_index(long type_index)
{
	unsigned long alignment_bits;
	unsigned long size = cache_file_tag_interop_get_object_size(type_index, &alignment_bits);
	add_type_manually(size, alignment_bits);
}

void c_cache_file_tag_interop_bulk_sizer::add_type_manually(unsigned long size, unsigned long alignment_bits)
{
	m_alignment_bits = MAX(m_alignment_bits, alignment_bits);
	m_size = align_up(m_size, m_alignment_bits);
	m_size += size;
}

unsigned long c_cache_file_tag_interop_bulk_sizer::get_size(void) const
{
	return m_size;
}

unsigned long c_cache_file_tag_interop_bulk_sizer::get_alignment_bits(void) const
{
	return m_alignment_bits;
}

unsigned long c_cache_file_tag_interop_bulk_sizer::get_unaligned_total_allocation_size(void) const
{
	return get_unaligned_allocation_size(m_size, m_alignment_bits);
}

unsigned long c_cache_file_tag_interop_bulk_sizer::get_next_offset(long type_index) const
{
	unsigned long alignment_bits;
	unsigned long size = cache_file_tag_interop_get_object_size(type_index, &alignment_bits);
	return get_next_offset_manual(alignment_bits);
}

unsigned long c_cache_file_tag_interop_bulk_sizer::get_next_offset_manual(unsigned long alignment_bits) const
{
	return align_up(m_size, alignment_bits);
}

c_cache_file_tag_inteorp_bulk_allocator::c_cache_file_tag_inteorp_bulk_allocator(void *buffer, unsigned long buffer_size) :
	m_buffer(buffer, buffer_size),
	m_current_offset(0)
{
}

bool c_cache_file_tag_inteorp_bulk_allocator::allocate_and_fixup(long type_index, s_tag_interop *in_out_interop, c_tag_interop_verifier *verifier)
{
	bool result = false;
	assert_tag_debug_untracked_jul_11_2011(293, in_out_interop->address==NULL);
	{
		c_tag_interop_object_type_info type_info(type_index);
		if (type_info.valid())
		{
			void *current_address = m_buffer.get_range(m_current_offset, 0);
			unsigned long aligned_offset = m_current_offset + pointer_distance32(current_address, align_pointer(current_address, type_info.alignment_bits()));
			in_out_interop->address = m_buffer.get_range(aligned_offset, type_info.size());
			m_current_offset = aligned_offset + type_info.size();
			result = cache_file_tag_interop_fixup(type_index, in_out_interop, verifier);
		}
	}
	return result;
}
