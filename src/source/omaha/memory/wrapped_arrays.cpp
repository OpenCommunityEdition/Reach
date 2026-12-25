#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\wrapped_arrays.cpp"
/* ---------- headers */

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_basic_buffer<void> allocate_scratch_buffer(c_allocation_interface * allocator, unsigned long size)
{
	return allocate_tracked_scratch_buffer(allocator, size, NULL);
}

c_basic_buffer<void> allocate_tracked_scratch_buffer(c_allocation_interface * allocator, unsigned long size, char const * name)
{
	c_basic_buffer<void> scratch_buffer(allocator->allocate(size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 22, NULL, NULL, name), size);
	if (!(scratch_buffer.empty() || scratch_buffer.begin()))
	{
		debug_notify_out_of_memory(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 24);
		assert_tag_debug_untracked_jul_11_2011(24, scratch_buffer.empty() || scratch_buffer.begin());
	}
	return scratch_buffer;
}

void free_scratch_buffer(c_allocation_interface * allocator, c_basic_buffer<void> * buffer)
{
	assert_tag_debug_untracked_jul_11_2011(31, buffer);
	allocator->deallocate(buffer->begin(), __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 32);
	buffer->clear();
}

bool address_in_buffer(void const * address, c_basic_buffer<void const> buffer)
{
	return address >= buffer.begin() && address <= buffer.end();
}

bool buffer_in_buffer(c_basic_buffer<void const> buffer, c_basic_buffer<void const> container)
{
	return buffer.begin() >= container.begin() && buffer.begin() <= container.end() &&
		buffer.end() >= container.begin() && buffer.end() <= container.end();
}

bool buffer_contents_equal(c_basic_buffer<void const> buffer_a, c_basic_buffer<void const> buffer_b)
{
	return buffer_a.size() == buffer_b.size() && memcmp(buffer_a.begin(), buffer_b.begin(), buffer_a.size()) == 0;
}

void copy_buffer(c_basic_buffer<void> dest_buffer, c_basic_buffer<void const> source_buffer)
{
	assert_tag_debug_untracked_jul_11_2011(65, dest_buffer.size()==source_buffer.size());
	memcpy(dest_buffer.begin(), source_buffer.begin(), source_buffer.size());
}

void move_buffer(c_basic_buffer<void> dest_buffer, c_basic_buffer<void const> source_buffer)
{
	assert_tag_debug_untracked_jul_11_2011(76, dest_buffer.size()==source_buffer.size());
	memmove(dest_buffer.begin(), source_buffer.begin(), source_buffer.size());
}

/* ---------- private code */
