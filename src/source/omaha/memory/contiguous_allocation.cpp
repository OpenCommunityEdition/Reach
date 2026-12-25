#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\contiguous_allocation.cpp"

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\memory\contiguous_allocation.h"

#include <numeric>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool allocate_list_contiguous(char const * file, long line, c_allocation_interface * allocator, c_wrapped_array<s_allocation_description> descriptions, char const * name, void ** out_allocation, unsigned long * out_size)
{
	bool success = false;

	unsigned long size = std::accumulate(descriptions.begin(), descriptions.end(), 0, s_allocation_description::accumulate_size);
	void * buffer = allocator->allocate(size, file, line, name, NULL, NULL);
	if (buffer)
	{
		c_raw_storage_buffer_iterator iterator(buffer, size);
		for (long index = 0, description_count = descriptions.count(); index < description_count; index++)
		{
			s_allocation_description & description = descriptions[index];
			*description.storage = iterator.get_array_elements_explicit(description.element_size, description.alignment_bits, description.count);
		}

		*out_allocation = buffer;
		if (out_size)
		{
			*out_size = size;
		}
		success = true;
	}

	return success;
}

unsigned long s_allocation_description::accumulate_size(unsigned long size, s_allocation_description const & description)
{
	return align_up(size, description.alignment_bits) + description.unaligned_size;
}

bool allocate_list_contiguous(char const * file, long line, c_allocation_interface * allocator, c_wrapped_array<s_allocation_description_holder> descriptions, char const * name, void ** out_allocation, unsigned long * out_size)
{
	bool success = false;

	unsigned long size = std::accumulate(descriptions.begin(), descriptions.end(), 0, s_allocation_description_holder::accumulate_size);
	void * buffer = allocator->allocate(size, file, line, name, NULL, NULL);
	if (buffer)
	{
		c_raw_storage_buffer_iterator iterator(buffer, size);
		for (long index = 0, description_count = descriptions.count(); index < description_count; index++)
		{
			s_allocation_description_holder & holder = descriptions[index];
			holder.m_description->assign_storage(iterator);
		}

		*out_allocation = buffer;
		if (out_size)
		{
			*out_size = size;
		}
		success = true;
	}

	return success;
}

unsigned long s_allocation_description_holder::accumulate_size(unsigned long size, s_allocation_description_holder const & holder)
{
	return align_up(size, holder.m_description->get_alignment_bits()) + holder.m_description->get_unaligned_size();
}

c_buffer_allocation_description::c_buffer_allocation_description(c_basic_buffer<void> & buffer, unsigned long size, unsigned long alignment_bits) :
	m_buffer(buffer),
	m_size(size),
	m_alignment_bits(alignment_bits)
{
}

unsigned long c_buffer_allocation_description::get_unaligned_size(void) const
{
	unsigned long size = get_unaligned_allocation_size(m_size, m_alignment_bits);
	return size;
}

unsigned long get_unaligned_allocation_size(unsigned long size, unsigned long alignment_bits)
{
	return size ? size + (1 << alignment_bits) - 1 : 0;
}

unsigned long c_buffer_allocation_description::get_alignment_bits(void) const
{
	return m_alignment_bits;
}

void c_buffer_allocation_description::assign_storage(c_raw_storage_buffer_iterator & iterator) const
{
	m_buffer.set_buffer(iterator.get_array_elements_explicit(m_size, m_alignment_bits, 1), m_size);
}

s_allocation_description_holder make_allocation_description(c_basic_buffer<void> & buffer, unsigned long size, unsigned long alignment_bits)
{
	return make_into_description_holder(c_buffer_allocation_description(buffer, size, alignment_bits));
}

unsigned long c_empty_allocation_description::get_unaligned_size(void) const
{
	return 0;
}

unsigned long c_empty_allocation_description::get_alignment_bits(void) const
{
	return 0;
}

void c_empty_allocation_description::assign_storage(c_raw_storage_buffer_iterator & iterator) const
{
}

s_allocation_description_holder make_empty_allocation_description(void)
{
	return make_into_description_holder(c_empty_allocation_description());
}

unsigned long c_wrapped_flags_allocation_description::get_unaligned_size(void) const
{
	unsigned long size = get_total_unaligned_raw_size<unsigned long>(((m_bit_count + (k_int32_bits - 1)) >> k_int32_bits_bits));
	return size;
}

unsigned long c_wrapped_flags_allocation_description::get_alignment_bits(void) const
{
	return 2;
}

void c_wrapped_flags_allocation_description::assign_storage(c_raw_storage_buffer_iterator & iterator) const
{
	unsigned long * storage = iterator.get_array_elements<unsigned long>(((m_bit_count + (k_int32_bits - 1)) >> k_int32_bits_bits));
	m_flags.set_bits(storage, m_bit_count);
}

c_data_array_allocation_description::c_data_array_allocation_description(s_data_array *& data_array, char const * file, long line, char const * name, long maximum_count, long size, long alignment_bits) :
	m_data_array(data_array),
	m_file(file),
	m_line(line),
	m_name(name),
	m_maximum_count(maximum_count),
	m_size(size),
	m_alignment_bits(alignment_bits)
{
}

unsigned long c_data_array_allocation_description::get_unaligned_size(void) const
{
	return data_allocation_size(m_maximum_count, m_size, m_alignment_bits) + __alignof(s_data_array) - 1;
}

unsigned long c_data_array_allocation_description::get_alignment_bits(void) const
{
	return 2;
}

void c_data_array_allocation_description::assign_storage(c_raw_storage_buffer_iterator & iterator) const
{
	void * buffer = iterator.get_array_elements_explicit(data_allocation_size(m_maximum_count, m_size, m_alignment_bits), 2, 1);
	s_data_array * data = static_cast<s_data_array *>(buffer);
	data_initialize(data, m_name, m_maximum_count, m_size, m_alignment_bits, g_null_allocation);
	m_data_array = data;
}

s_allocation_description_holder make_allocation_description(s_data_array *& data_array, char const * file, long line, char const * name, long maximum_count, long size, long alignment_bits)
{
	return make_into_description_holder(c_data_array_allocation_description(data_array, file, line, name, maximum_count, size, alignment_bits));
}

/* ---------- private code */
