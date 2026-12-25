#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\datatypes\\data_array_flags_iterator.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array_flags_iterator.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

typedef unsigned short uint16;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void * data_iterator_next_with_word_flags(s_data_iterator * iterator, long flag_offset, unsigned short flag_mask, unsigned short flag_value)
{
	s_data_array const * data = iterator->data;
	void * result;

	vassert_tag_debug_untracked_jul_11_2011(34, iterator->signature == (reinterpret_cast<unsigned long>(data) ^ 'iter'), "uninitialized iterator passed to iterator_next()");
	data_verify(data);
	assert_tag_debug_untracked_jul_11_2011(38, data->valid);
	assert_tag_debug_untracked_jul_11_2011(39, data->size>=0);
	assert_tag_debug_untracked_jul_11_2011(41, flag_offset>=sizeof(s_datum_header) && flag_offset+sizeof(uint16)<=data->size);
	assert_tag_debug_untracked_jul_11_2011(42, flag_mask!=0);
	assert_tag_debug_untracked_jul_11_2011(43, (flag_value&~flag_mask)==0);

	long absolute_index = data_next_absolute_index_with_word_flags(data, iterator->absolute_index + 1, flag_offset, flag_mask, flag_value);
	if (absolute_index != NONE)
	{
		s_datum_header * header = static_cast<s_datum_header *>(offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * data->size));
		assert_tag_debug_untracked_jul_11_2011(52, (*reinterpret_cast<uint16 *>(offset_pointer(header, flag_offset))&flag_mask)==flag_value);
		iterator->absolute_index = absolute_index;
		iterator->index = absolute_index | (header->identifier << 16);
		result = header;
	}
	else
	{
		iterator->absolute_index = iterator->data->maximum_count;
		iterator->index = NONE;
		result = NULL;
	}
	assert_tag_debug_untracked_jul_11_2011(65, (result==NULL && iterator->index==NONE) || (result!=NULL && iterator->index!=NONE));
	return result;
}

long data_next_absolute_index_with_word_flags(s_data_array const * data, long index, long flag_offset, unsigned short flag_mask, unsigned short flag_value)
{
	long result = NONE;

	data_verify(data);
	assert_tag_debug_untracked_jul_11_2011(82, data->valid);
	if (index >= 0 && index < data->active_count)
	{
		unsigned long const * in_use_bits = *static_cast<unsigned long * const *>(offset_pointer(data, 72));
		void const * data_elements = DATA_ARRAY_GET_DATA(data);
		long datum_size = data->size;
		void const * element = offset_pointer(data_elements, index * datum_size + flag_offset);
		long absolute_index = index;
		do
		{
			prefetch_memory(element, 0);
			if ((in_use_bits[absolute_index >> 5] & (1 << (absolute_index & 31))) != 0 &&
				(*static_cast<uint16 const *>(element) & flag_mask) == flag_value)
			{
				result = absolute_index;
				break;
			}
			absolute_index++;
			element = offset_pointer(element, datum_size);
		}
		while (absolute_index < data->active_count);
	}
	return result;
}

/* ---------- private code */
