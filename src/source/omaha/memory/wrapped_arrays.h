#ifndef __WRAPPED_ARRAYS_H__
#define __WRAPPED_ARRAYS_H__
#pragma once

/* ---------- headers */

#include <algorithm>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_array.h"
#include <new>
#include <string.h>

extern long pointer_distance32(void const * p0, void const * p1);

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#ifdef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory/wrapped_arrays.h"
#else
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\wrapped_arrays.h"
#endif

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

	t_element const &operator[](long index) const
	{
		assert_tag_debug_untracked_jul_11_2011(42, valid_index(index));
		return get_super_class()->begin()[index];
	}

	t_element *begin(void)
	{
		return get_super_class()->begin();
	}

	t_element const *begin(void) const
	{
		return get_super_class()->begin();
	}

	t_element *end(void)
	{
		return get_super_class()->end();
	}

	void set_all(t_element const &value)
	{
		std::fill(begin(), end(), value);
	}

	t_element *get_element(long index)
	{
		assert_tag_debug_untracked_jul_11_2011(68, valid_index(index));
		return &begin()[index];
	}

	t_element const *get_element(long index) const
	{
#line 74
		assert_tag_debug_untracked_jul_11_2011(74, valid_index(index));
		return &begin()[index];
	}

	t_element *get_elements(void)
	{
		return begin();
	}

	t_element const *get_elements(void) const
	{
		return begin();
	}

	long get_total_element_size(void) const
	{
		return count() * sizeof(t_element);
	}

	long count(void) const
	{
		return get_super_class()->count();
	}

	bool empty(void) const
	{
		return count() == 0;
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

	t_element const *begin(void) const
	{
		return m_elements;
	}

	t_element *end(void)
	{
		return m_elements + m_count;
	}

	long count(void) const
	{
		return m_count;
	}

	t_element const *end(void) const
	{
		return m_elements + m_count;
	}

	void set_elements(t_element *elements, long element_count)
	{
		assert_tag_debug_untracked_jul_11_2011(233, element_count>=0);
		m_elements = elements;
		m_count = element_count;
	}

	void clear(void)
	{
		set_elements(NULL, 0);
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
	c_wrapped_array(void)
	{
		set_elements(NULL, 0);
	}

	c_wrapped_array(t_element *elements, long element_count)
	{
		set_elements(elements, element_count);
	}

	c_wrapped_array(t_element * start, t_element * end)
	{
		set_elements(start, static_cast<long>(end - start));
	}

	template<long k_count>
	c_wrapped_array(t_element (&elements)[k_count])
	{
		set_elements(elements, k_count);
	}

	template<typename t_interface, typename t_other_element>
	c_wrapped_array(c_array_operator_interface<t_interface, t_other_element> const & other)
	{
		set_elements(other.get_elements(), other.count());
	}

	template<typename t_interface, typename t_other_element>
	c_wrapped_array(c_array_operator_interface<t_interface, t_other_element> & other)
	{
		set_elements(other.get_elements(), other.count());
	}

	template<typename t_other_element>
	c_wrapped_array(c_wrapped_array<t_other_element> & other)
	{
		set_elements(other.get_elements(), other.count());
	}

	template<typename t_other_element>
	c_wrapped_array(c_wrapped_array<t_other_element> const & other)
	{
		set_elements(other.get_elements(), other.count());
	}
};

template<typename t_interface, typename t_element>
class c_resizeable_array_operator_interface :
	public c_array_operator_interface<t_interface, t_element>
{
public:
	t_element &new_element(void)
	{
		return add_element();
	}

	t_element &add_element(void)
	{
		long new_index = new_element_index();
		assert_tag_debug_untracked_jul_11_2011(128, valid_index(new_index));
		t_element &result = *get_element(new_index);
		return result;
	}

	long new_element_index(void)
	{
		return get_super_class()->new_element_index();
	}

private:
	t_interface *get_super_class(void)
	{
		return static_cast<t_interface *>(this);
	}
};

template<typename t_element>
class c_fixed_sized_dynamic_array :
	public c_resizeable_array_operator_interface<c_fixed_sized_dynamic_array<t_element>, t_element>
{
public:
	c_fixed_sized_dynamic_array(void)
	{
		m_count = 0;
	}

	c_fixed_sized_dynamic_array(c_wrapped_array<t_element> const &storage, long initial_count) :
		m_storage(storage),
		m_count(initial_count)
	{
	}

	void initialize(c_wrapped_array<t_element> const &storage, long initial_count)
	{
		m_storage = storage;
		m_count = initial_count;
	}

	t_element *begin(void)
	{
		return m_storage.begin();
	}

	t_element const *begin(void) const
	{
		return m_storage.begin();
	}

	t_element *end(void)
	{
		return begin() + m_count;
	}

	long get_maximum_count(void) const
	{
		return m_storage.count();
	}

	bool full(void) const
	{
		return m_storage.count() == m_count;
	}

	long count(void) const
	{
		return m_count;
	}

	bool resize(long new_count)
	{
		bool success = false;
		if (new_count >= 0 && new_count <= m_storage.count())
		{
			m_count = new_count;
			success = true;
		}
		return success;
	}

	long new_element_index(void)
	{
		long new_index = m_count;
		assert_tag_debug_untracked_jul_11_2011(392, m_storage.valid_index(new_index));
		m_count++;
		return new_index;
	}

private:
	c_wrapped_array<t_element> m_storage;
	long m_count;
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

	c_basic_buffer(void)
	{
		m_data = NULL;
		m_size = 0;
	}

	c_basic_buffer(t_type * start, t_type * end)
	{
		m_data = start;
		m_size = pointer_distance32(start, end);
#line 588
		assert_tag_debug_untracked_jul_11_2011(588, start<=end);
	}
	c_basic_buffer(t_type * buffer, unsigned long size);
	c_basic_buffer(c_basic_buffer<t_type> buffer, unsigned long offset, unsigned long size);
	template<typename t_other_type> c_basic_buffer(c_basic_buffer<t_other_type> const & other);
	template<typename t_other_type> c_basic_buffer(c_basic_buffer<t_other_type> const & other, unsigned long offset, unsigned long size);
	c_basic_buffer_checked_caster checked_cast(void);
	c_basic_buffer_checked_caster_const checked_cast(void) const;
	void set_buffer(t_type * start, t_type * end)
	{
		assert_tag_debug_untracked_jul_11_2011(622, start<=end);
		m_data = start;
		m_size = pointer_distance32(start, end);
	}
	void set_buffer(t_type * buffer, unsigned long size);
	void clear(void);
	void advance_start(unsigned long bytes);
	void grow_buffer_locked_end(unsigned long bytes, c_basic_buffer<t_type> locked_buffer);
	t_type * begin(void) const;
	t_type * end(void) const;
	bool empty(void) const;
	unsigned long size(void) const;
	bool is_equal(c_basic_buffer<t_type> const & other) const
	{
		return begin() == other.begin() && end() == other.end();
	}
	t_type * get_range(unsigned long offset, unsigned long size);
	t_type const * get_range(unsigned long offset, unsigned long size) const
	{
#line 731
		assert_tag_debug_untracked_jul_11_2011(731, ((offset)>=(0) && (offset)<=(this->size())));
		assert_tag_debug_untracked_jul_11_2011(732, ((offset+size)>=(0) && (offset+size)<=(this->size())));
		return static_cast<t_type const *>(offset_pointer(m_data, offset));
	}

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

	template<typename T>
	T * get_as_type_array(unsigned long count)
	{
		assert_tag_debug_untracked_jul_11_2011(761, size()==sizeof(T)*count);
		return static_cast<T *>(get_range(0, sizeof(T) * count));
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

template<typename t_type>
struct s_type_alignment
{
	enum
	{
		k_alignment = __alignof(t_type),
		k_alignment_bits = k_alignment == 1 ? 0 : k_alignment == 2 ? 1 : k_alignment == 4 ? 2 : k_alignment == 8 ? 3 : 4
	};
};

template<typename t_type>
unsigned long get_total_unaligned_raw_size(long count)
{
	return count * sizeof(t_type) + __alignof(t_type) - 1;
}

class c_raw_storage_buffer_iterator
{
public:
	c_raw_storage_buffer_iterator(void) :
		m_buffer_begin(NULL),
		m_buffer_end(NULL),
		m_buffer_iterator(NULL)
	{
	}

	c_raw_storage_buffer_iterator(void * buffer, long size);

	void initialize(void * buffer_begin, void * buffer_end)
	{
		m_buffer_begin = buffer_begin;
		m_buffer_end = buffer_end;
		m_buffer_iterator = m_buffer_begin;
#line 859
		assert_tag_debug_untracked_jul_11_2011(859, m_buffer_begin<=m_buffer_end);
	}

	void * get_array_elements_explicit(unsigned long element_size, long alignment_bits, long count);

	template<typename t_element>
	t_element * get_array_elements(long count)
	{
		t_element * elements = count == 0 ?
			NULL :
			static_cast<t_element *>(get_array_elements_explicit(sizeof(t_element), s_type_alignment<t_element>::k_alignment_bits, count));
		return elements;
	}

	template<template<typename> class t_array, typename t_element>
	void set_wrapped_array(t_array<t_element> & array, long count)
	{
		t_element * elements = get_array_elements<t_element>(count);
		array.set_elements(elements, count);
	}

private:
	void * m_buffer_begin;
	void * m_buffer_end;
	void * m_buffer_iterator;
};

inline c_raw_storage_buffer_iterator::c_raw_storage_buffer_iterator(void * buffer, long size) :
	m_buffer_begin(buffer),
	m_buffer_end(offset_pointer(buffer, size)),
	m_buffer_iterator(buffer)
{
	assert_tag_debug_untracked_jul_11_2011(845, m_buffer_begin<=m_buffer_end);
}

inline void * c_raw_storage_buffer_iterator::get_array_elements_explicit(unsigned long element_size, long alignment_bits, long count)
{
	void * result = NULL;
	if (element_size > 0)
	{
		result = align_pointer(m_buffer_iterator, alignment_bits);
		m_buffer_iterator = offset_pointer(result, element_size * count);
		assert_tag_debug_untracked_jul_11_2011(902, m_buffer_iterator<=m_buffer_end);
	}
	return result;
}

#define k_int32_bits 32
#define k_int32_bits_bits 5
typedef long int32;

template<typename t_interface>
class c_bit_vector_operator_interface :
	public c_recursive_template_pattern<t_interface>
{
public:
	void clear(void);
	void set_all(void);
	void set(long index, bool value);
	bool test(long index) const;
	long bit_count(void) const;
	unsigned long const * get_bits(void) const { return get_super_class()->get_bits_internal(); }
	unsigned long * get_bits_unsafe(void);

private:
	bool verify_index(unsigned long index) const;
	unsigned long * get_bit_storage(void);
	unsigned long const * get_bit_storage(void) const { return get_super_class()->get_bit_storage(); }
};

template<typename t_interface>
bool c_bit_vector_operator_interface<t_interface>::test(long index) const
{
#line 1158
	assert_tag_debug_untracked_jul_11_2011(1158, verify_index(index));
	unsigned long const * bit_storage = get_bit_storage();
	return (bit_storage[index >> k_int32_bits_bits] & (1 << (index & (k_int32_bits - 1)))) != 0;
}

template<typename t_enum, long k_bit_count>
class c_big_flags_typed_no_init;

class c_wrapped_flags :
	public c_bit_vector_operator_interface<c_wrapped_flags>
{
	friend class c_bit_vector_operator_interface<c_wrapped_flags>;

public:
    template<long k_bit_count>
    explicit c_wrapped_flags(c_big_flags_typed_no_init<long, k_bit_count> * flags) :
        m_bit_storage(flags->get_writeable_bits_direct()),
        m_bit_count(k_bit_count)
    {
    }

	c_wrapped_flags(void) :
		m_bit_storage(NULL),
		m_bit_count(0)
	{
	}
	c_wrapped_flags(void * bits, unsigned long max_bit_count);

	long bit_count(void) const;
	void set_bits(void * bits, unsigned long max_bit_count);
	unsigned long const * get_bits_internal(void) const { return static_cast<unsigned long const *>(m_bit_storage); }
	inline void set_bits(c_basic_buffer<void> storage, unsigned long max_bit_count)
	{
		assert_tag_debug_untracked_jul_11_2011(1236, storage.size()>=(((((max_bit_count)+(k_int32_bits-1))>>k_int32_bits_bits))*sizeof(int32)));
		m_bit_storage = storage.begin();
		m_bit_count = max_bit_count;
	}

private:
	unsigned long const * get_bit_storage(void) const;
	unsigned long * get_bit_storage(void);

	void * m_bit_storage;
	long m_bit_count;
};

inline void c_wrapped_flags::set_bits(void * storage, unsigned long bit_count)
{
	assert_tag_debug_untracked_jul_11_2011(1225, storage || bit_count==0);
	m_bit_storage = storage;
	m_bit_count = bit_count;
}

inline long c_wrapped_flags::bit_count(void) const
{
	return m_bit_count;
}

inline unsigned long * c_wrapped_flags::get_bit_storage(void)
{
	return static_cast<unsigned long *>(m_bit_storage);
}

template<typename t_interface>
void c_bit_vector_operator_interface<t_interface>::set(long index, bool value)
{
#line 1148
	assert_tag_debug_untracked_jul_11_2011(1148, verify_index(index));
	unsigned long * flag_words = get_bit_storage();
	unsigned long flags;
	unsigned long set_bits;
	unsigned long clear_value;
	if (value)
	{
		set_bits = flag_words[index >> k_int32_bits_bits] | (1 << (index & (k_int32_bits - 1)));
		flag_words[index >> k_int32_bits_bits] = set_bits;
		flags = set_bits;
	}
	else
	{
		clear_value = flag_words[index >> k_int32_bits_bits] & ~(1 << (index & (k_int32_bits - 1)));
		flag_words[index >> k_int32_bits_bits] = clear_value;
		flags = clear_value;
	}
}

template<typename t_interface>
long c_bit_vector_operator_interface<t_interface>::bit_count(void) const
{
	return get_super_class()->bit_count();
}

template<typename t_interface>
bool c_bit_vector_operator_interface<t_interface>::verify_index(unsigned long index) const
{
	return index >= 0 && index < static_cast<unsigned long>(bit_count());
}

template<typename t_interface>
unsigned long * c_bit_vector_operator_interface<t_interface>::get_bit_storage(void)
{
	return get_super_class()->get_bit_storage();
}

class c_const_wrapped_flags :
	public c_bit_vector_operator_interface<c_wrapped_flags>
{
public:
	c_const_wrapped_flags(void const * bits, unsigned long max_bit_count) :
		m_bit_storage(bits),
		m_bit_count(max_bit_count)
	{
	}

private:
	void const * m_bit_storage;
	long m_bit_count;
};


template<typename t_element, long k_maximum_count>
class c_static_sized_dynamic_array :
	public c_resizeable_array_operator_interface<c_static_sized_dynamic_array<t_element, k_maximum_count>, t_element>
{
public:
	c_static_sized_dynamic_array(void)
	{
		m_count = 0;
	}

	t_element *begin(void)
	{
		return m_storage.begin();
	}

	t_element const *begin(void) const
	{
		return m_storage.begin();
	}

	t_element *end(void)
	{
		return begin() + m_count;
	}

	void clear(void)
	{
		resize(0);
	}

	long get_maximum_count(void) const
	{
		return m_storage.get_count();
	}

	void resize(long new_size)
	{
#line 510
		assert_tag_debug_untracked_jul_11_2011(510, new_size>=0 && new_size<=m_storage.get_count());
		m_count = new_size;
	}

	long count(void) const
	{
		return m_count;
	}

	bool full(void) const
	{
		return m_storage.get_count() == m_count;
	}

	c_wrapped_array<t_element> get_free_storage(void);

	long new_element_index(void)
	{
		long new_index = m_count;
#line 476
		assert_tag_debug_untracked_jul_11_2011(476, m_storage.valid(new_index));
		m_count++;
		return new_index;
	}

private:
	s_static_array<t_element, k_maximum_count> m_storage;
	long m_count;
};

template<typename t_type, long k_size, long k_alignment>
class c_opaque_data
{
public:
	t_type *get(void)
	{
		t_type *result = reinterpret_cast<t_type *>((reinterpret_cast<unsigned long>(m_storage) + (__alignof(t_type) - 1)) & ~(__alignof(t_type) - 1));
		return result;
	}

	t_type const *get_const(void) const
	{
		t_type const *result = reinterpret_cast<t_type const *>((reinterpret_cast<unsigned long>(m_storage) + (k_alignment - 1)) & ~(k_alignment - 1));
		return result;
	}

protected:
	unsigned char m_storage[k_size];
};

template<typename t_type, long k_size, long k_alignment>
class c_typed_opaque_data :
	public c_opaque_data<t_type, k_size, k_alignment>
{
public:
	c_typed_opaque_data(void) :
		m_live_object(NULL)
	{
	}

	~c_typed_opaque_data(void)
	{
		if (m_live_object)
		{
			destruct();
		}
	}

	t_type *construct(void)
	{
		assert_tag_debug_untracked_jul_11_2011(1015, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type;
		return m_live_object;
	}

	template<typename t_arg0>
	t_type *construct(t_arg0 arg0)
	{
#line 1024
		assert_tag_debug_untracked_jul_11_2011(1024, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type(arg0);
		return m_live_object;
	}

	template<typename t_arg0, typename t_arg1>
	t_type *construct(t_arg0 arg0, t_arg1 arg1)
	{
#line 1033
		assert_tag_debug_untracked_jul_11_2011(1033, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type(arg0, arg1);
		return m_live_object;
	}

	template<typename t_arg0, typename t_arg1, typename t_arg2>
	t_type *construct(t_arg0 arg0, t_arg1 arg1, t_arg2 arg2)
	{
#line 1042
		assert_tag_debug_untracked_jul_11_2011(1042, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type(arg0, arg1, arg2);
		return m_live_object;
	}

	template<typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3>
	t_type *construct(t_arg0 arg0, t_arg1 arg1, t_arg2 arg2, t_arg3 arg3)
	{
#line 1051
		assert_tag_debug_untracked_jul_11_2011(1051, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type(arg0, arg1, arg2, arg3);
		return m_live_object;
	}

	template<typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3, typename t_arg4>
	t_type *construct(t_arg0 arg0, t_arg1 arg1, t_arg2 arg2, t_arg3 arg3, t_arg4 arg4)
	{
#line 1060
		assert_tag_debug_untracked_jul_11_2011(1060, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type(arg0, arg1, arg2, arg3, arg4);
		return m_live_object;
	}

	template<typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3, typename t_arg4, typename t_arg5>
	t_type *construct(t_arg0 arg0, t_arg1 arg1, t_arg2 arg2, t_arg3 arg3, t_arg4 arg4, t_arg5 arg5)
	{
#line 1069
		assert_tag_debug_untracked_jul_11_2011(1069, !m_live_object);
		m_live_object = new (c_opaque_data<t_type, k_size, k_alignment>::get()) t_type(arg0, arg1, arg2, arg3, arg4, arg5);
		return m_live_object;
	}

	void destruct(void)
	{
#line 1077
		assert_tag_debug_untracked_jul_11_2011(1077, m_live_object);
		m_live_object->~t_type();
		m_live_object = NULL;
	}

	t_type *get(void)
	{
#line 1087
		assert_tag_debug_untracked_jul_11_2011(1087, m_live_object);
		return m_live_object;
	}

	t_type const *get_const(void) const
	{
#line 1094
		assert_tag_debug_untracked_jul_11_2011(1094, m_live_object);
		return m_live_object;
	}

	t_type *try_and_get(void)
	{
		return alive() ? get() : NULL;
	}

	bool alive(void) const
	{
		return m_live_object != NULL;
	}

private:
	t_type *m_live_object;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

typedef c_basic_buffer<void const> c_const_buffer;

/* ---------- prototypes */

class c_allocation_interface;

extern c_basic_buffer<void> allocate_scratch_buffer(c_allocation_interface * allocator, unsigned long size);
extern void free_scratch_buffer(c_allocation_interface * allocator, c_basic_buffer<void> * buffer);
extern bool buffer_in_buffer(c_basic_buffer<void const> buffer, c_basic_buffer<void const> container);
extern void copy_buffer(c_basic_buffer<void> destination, c_basic_buffer<void const> source);
extern c_basic_buffer<void> allocate_tracked_scratch_buffer(c_allocation_interface * allocator, unsigned long size, char const * name);
extern bool address_in_buffer(void const * address, c_basic_buffer<void const> buffer);
extern bool buffer_contents_equal(c_basic_buffer<void const> buffer_a, c_basic_buffer<void const> buffer_b);
extern void move_buffer(c_basic_buffer<void> destination, c_basic_buffer<void const> source);

template<typename t_left, typename t_right>
extern bool wrapped_arrays_match(c_wrapped_array_no_init<t_left> const & left, c_wrapped_array_no_init<t_right> const & right);

/* ---------- globals */

/* ---------- public code */

template<typename t_element, long k_count>
c_wrapped_array<t_element> make_wrapped_array(t_element (&elements)[k_count])
{
	return c_wrapped_array<t_element>(elements);
}

template<typename t_element>
c_wrapped_array<t_element> make_wrapped_array(t_element * elements, long element_count)
{
	return c_wrapped_array<t_element>(elements, element_count);
}

template<typename t_element>
c_wrapped_array<t_element> make_wrapped_array(t_element * first_element, t_element * last_element)
{
	return c_wrapped_array<t_element>(first_element, last_element - first_element);
}

template<typename t_element, long k_maximum_count>
c_wrapped_array<t_element> c_static_sized_dynamic_array<t_element, k_maximum_count>::get_free_storage(void)
{
	return make_wrapped_array(m_storage.get_elements() + m_count, m_storage.end());
}

template<typename t_element>
c_wrapped_array<t_element> allocate_wrapped_array(c_allocation_interface * allocator, unsigned long element_count)
{
	c_basic_buffer<void> buffer = allocate_scratch_buffer(allocator, sizeof(t_element) * element_count);
	return make_wrapped_array(buffer.get_as_type_array<t_element>(element_count), element_count);
}

template<typename t_element>
c_wrapped_array<t_element> allocate_tracked_wrapped_array(c_allocation_interface * allocator, unsigned long element_count, char const * name)
{
	c_basic_buffer<void> buffer = allocate_tracked_scratch_buffer(allocator, sizeof(t_element) * element_count, name);
	return make_wrapped_array(buffer.get_as_type_array<t_element>(element_count), element_count);
}

template<typename t_element>
void free_wrapped_array(c_allocation_interface * allocator, c_wrapped_array<t_element> * array)
{
	c_basic_buffer<void> buffer(array->begin(), array->end());
	free_scratch_buffer(allocator, &buffer);
	array->clear();
}

class c_bit_vector_operator_iterator
{
public:
	c_bit_vector_operator_iterator(unsigned long bit_count);
	bool next_flag(c_wrapped_flags flags, long * out_index);

	template<typename t_op>
	bool next_index(t_op const * op, long * out_index)
	{
		while (m_current_dword == 0 && ++m_dword_index < m_dword_count)
		{
			m_current_dword = op->get_dword(m_dword_index);
		}
		return next_index_internal(out_index);
	}

private:
	bool next_index_internal(long * out_index);

	long m_dword_index;
	long m_dword_count;
	unsigned long m_current_dword;
};

template<typename t_type>
void reconstruct(t_type *object)
{
	new (object) t_type();
}

template<typename t_type>
void zero_and_reconstruct(t_type *object)
{
	memset(object, 0, sizeof(t_type));
	reconstruct(object);
}

#endif // __WRAPPED_ARRAYS_H__

