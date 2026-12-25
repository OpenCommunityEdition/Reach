#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\algorithms\\binary_search.cpp"

/* ---------- headers */

#include "foundation\baselib\algorithms\binary_search.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long binary_search_4byte(
	long key,
	long const * base,
	long count,
	long (* const compare_function)(long, long, void const *),
	void const * compare_data)
{
	long key_value = key;
	long const * base_ptr = base;
	long const * ptr;
	long result;
	long remaining_elements;

	for (remaining_elements = count; remaining_elements != 0; remaining_elements >>= 1)
	{
		ptr = base_ptr + (remaining_elements >> 1);
		result = compare_function(key_value, *ptr, compare_data);

		if (result == 0)
		{
			assert_tag_debug_untracked_jul_11_2011(70, ptr>=base && ptr<base+count);
			return static_cast<unsigned long>(pointer_distance32(base, ptr)) / sizeof(*base);
		}
		else if (result > 0)
		{
			base_ptr = ptr + 1;
			--remaining_elements;
		}
	}

	return -1;
}

long binary_search_elements(
	void const * key,
	void const * base,
	long count,
	unsigned int element_size,
	long (* const compare_function)(void const *, void const *, void const *),
	void const * compare_data)
{
	char const * base_ptr = static_cast<char const *>(base);
	char const * ptr;
	long result;
	long remaining_elements;

	for (remaining_elements = count; remaining_elements != 0; remaining_elements >>= 1)
	{
		ptr = base_ptr + (remaining_elements >> 1) * element_size;
		result = compare_function(key, ptr, compare_data);

		if (result == 0)
		{
			assert_tag_debug_untracked_jul_11_2011(142, ptr>=base && ptr<base_ptr+count*element_size);
			return static_cast<unsigned long>(pointer_distance(base, ptr)) / element_size;
		}
		else if (result > 0)
		{
			base_ptr = ptr + element_size;
			--remaining_elements;
		}
	}

	return -1;
}

/* ---------- private code */
