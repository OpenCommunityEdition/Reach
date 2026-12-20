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

template<typename t_super>
class c_recursive_template_pattern
{
public:
	t_super *get_super_class(void)
	{
		return static_cast<t_super *>(this);
	}

	t_super const *get_super_class(void) const
	{
		return static_cast<t_super const *>(this);
	}
};

template<typename t_interface, typename t_element>
class c_array_operator_interface :
	public c_recursive_template_pattern<t_interface>
{
public:
	t_element &operator[](long index)
	{
#line 36
		assert_tag_debug_untracked_jul_11_2011(36, valid_index(index));
		return get_super_class()->begin()[index];
	}

	t_element *get_elements(void);

	long count(void) const
	{
		return get_super_class()->count();
	}

	bool valid_index(long index) const
	{
		return static_cast<unsigned long>(index) < static_cast<unsigned long>(count());
	}
};

template<typename t_element>
class c_wrapped_array_no_init :
	public c_array_operator_interface<c_wrapped_array_no_init<t_element>, t_element>
{
public:
	t_element *begin(void)
	{
		return m_elements;
	}

	long count(void) const
	{
		return m_count;
	}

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

template<typename t_type>
class c_basic_buffer
{
public:
	class c_basic_buffer_checked_caster
	{
	public:
		template<typename t_cast_type>
		operator t_cast_type *(void)
		{
			return m_buffer->get_as_type<t_cast_type>();
		}

	private:
		c_basic_buffer<t_type> * m_buffer;
	};

	class c_basic_buffer_checked_caster_const
	{
	public:
		template<typename t_cast_type>
		operator t_cast_type const *(void)
		{
			return m_buffer->get_as_type<t_cast_type const>();
		}

	private:
		c_basic_buffer<t_type> const * m_buffer;
	};

	c_basic_buffer(void);
	c_basic_buffer(t_type * buffer, unsigned long size);
	c_basic_buffer(c_basic_buffer<t_type> buffer, unsigned long offset, unsigned long size);
	c_basic_buffer_checked_caster checked_cast(void);
	c_basic_buffer_checked_caster_const checked_cast(void) const;
	void set_buffer(t_type * buffer, unsigned long size);
	t_type * begin(void) const;
	bool empty(void) const;
	unsigned long size(void) const;
	t_type * get_range(unsigned long offset, unsigned long size);
	t_type const * get_range(unsigned long offset, unsigned long size) const;

	template<typename T>
	T * get_as_type(void)
	{
#line 749
		assert_tag_debug_untracked_jul_11_2011(749, size()==sizeof(T));
		return get_as_type_from_offset<T>(0);
	}

	template<typename T>
	T * get_as_type(void) const
	{
#line 755
		assert_tag_debug_untracked_jul_11_2011(755, size()==sizeof(T));
		return get_as_type_from_offset<T>(0);
	}

	template<typename t_cast_type>
	t_cast_type * get_as_type_from_offset(unsigned long offset)
	{
		return static_cast<t_cast_type *>(get_range(offset, sizeof(t_cast_type)));
	}

	template<typename t_cast_type>
	t_cast_type * get_as_type_from_offset(unsigned long offset) const
	{
		return static_cast<t_cast_type *>(get_range(offset, sizeof(t_cast_type)));
	}

private:
	t_type * m_data;
	unsigned long m_size;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WRAPPED_ARRAYS_H__

