#ifndef __WRAPPED_ARRAYS_H__
#define __WRAPPED_ARRAYS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_interface, typename t_element>
class c_array_operator_interface
{
public:
	t_element &operator[](long index);
	t_element *get_elements(void);
};

template<typename t_element>
class c_wrapped_array_no_init :
	public c_array_operator_interface<c_wrapped_array_no_init<t_element>, t_element>
{
public:
	long count(void) const;
	void set_elements(t_element *elements, long element_count)
	{
		assert_tag_debug_untracked_jul_11_2011(233, element_count>=0);
		m_elements = elements;
		m_count = element_count;
	}

protected:
	long m_count;
	t_element *m_elements;
};

template<typename t_element>
class c_wrapped_array :
	public c_wrapped_array_no_init<t_element>
{
public:
	c_wrapped_array(t_element *elements, long element_count);

	template<long k_count>
	c_wrapped_array(t_element (&elements)[k_count])
	{
		set_elements(elements, k_count);
	}
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WRAPPED_ARRAYS_H__

