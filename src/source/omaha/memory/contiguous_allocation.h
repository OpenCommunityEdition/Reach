#pragma once
#ifndef __CONTIGUOUS_ALLOCATION_H__
#define __CONTIGUOUS_ALLOCATION_H__

/* ---------- headers */

#include "omaha\memory\data_debug.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\memory\wrapped_data_array.h"

/* ---------- constants */

/* ---------- definitions */

class c_allocation_interface;
class c_allocation_description;

struct s_allocation_description
{
	s_allocation_description(void *& storage, unsigned long size, long alignment_bits);

	static unsigned long accumulate_size(unsigned long size, s_allocation_description const & description);

	void ** storage;
	long count;
	unsigned long element_size;
	unsigned long unaligned_size;
	long alignment_bits;
};

struct s_allocation_description_holder
{
	s_allocation_description_holder(void) :
		m_description(reinterpret_cast<c_allocation_description *>(m_storage))
	{
	}

	s_allocation_description_holder(s_allocation_description_holder const & other) :
		m_description(reinterpret_cast<c_allocation_description *>(m_storage))
	{
		memcpy(m_storage, other.m_storage, sizeof(m_storage));
	}

	static unsigned long accumulate_size(unsigned long size, s_allocation_description_holder const & holder);

	c_allocation_description * m_description;
	unsigned char m_storage[32];
};

class c_allocation_description
{
public:
	c_allocation_description(void)
	{
	}

	virtual unsigned long get_unaligned_size(void) const = 0;
	virtual unsigned long get_alignment_bits(void) const = 0;
	virtual void assign_storage(c_raw_storage_buffer_iterator & iterator) const = 0;
};

template<typename t_element>
class c_wrapped_array_allocation_description :
	public c_allocation_description
{
public:
	c_wrapped_array_allocation_description(c_wrapped_array<t_element> & array, unsigned long count) :
		m_array(array),
		m_count(count)
	{
	}

	virtual unsigned long get_unaligned_size(void) const
	{
		unsigned long size = get_total_unaligned_raw_size<t_element>(m_count);
		return size;
	}

	virtual unsigned long get_alignment_bits(void) const
	{
		return (__alignof(t_element) >= 16 ? 4 : (__alignof(t_element) >= 8 ? 3 : 2));
	}

	virtual void assign_storage(c_raw_storage_buffer_iterator & iterator) const
	{
		iterator.set_wrapped_array(m_array, m_count);
	}

private:
	c_wrapped_array<t_element> & m_array;
	unsigned long m_count;
};

class c_buffer_allocation_description :
	public c_allocation_description
{
public:
	c_buffer_allocation_description(c_basic_buffer<void> & buffer, unsigned long size, unsigned long alignment_bits);

	~c_buffer_allocation_description(void)
	{
	}

	virtual unsigned long get_unaligned_size(void) const;
	virtual unsigned long get_alignment_bits(void) const;
	virtual void assign_storage(c_raw_storage_buffer_iterator & iterator) const;

private:
	c_basic_buffer<void> & m_buffer;
	unsigned long m_size;
	unsigned long m_alignment_bits;
};

class c_empty_allocation_description :
	public c_allocation_description
{
public:
	c_empty_allocation_description(void)
	{
	}

private:
	virtual unsigned long get_unaligned_size(void) const;
	virtual unsigned long get_alignment_bits(void) const;
	virtual void assign_storage(c_raw_storage_buffer_iterator & iterator) const;
};

class c_wrapped_flags_allocation_description :
	public c_allocation_description
{
public:
	c_wrapped_flags_allocation_description(c_wrapped_flags & flags, unsigned long bit_count);
	virtual unsigned long get_unaligned_size(void) const;
	virtual unsigned long get_alignment_bits(void) const;
	virtual void assign_storage(c_raw_storage_buffer_iterator & iterator) const;

private:
	c_wrapped_flags & m_flags;
	unsigned long m_bit_count;
};

class c_data_array_allocation_description :
	public c_allocation_description
{
public:
	c_data_array_allocation_description(s_data_array *& data_array, char const * file, long line, char const * name, long maximum_count, long size, long alignment_bits);
	virtual unsigned long get_unaligned_size(void) const;
	virtual unsigned long get_alignment_bits(void) const;
	virtual void assign_storage(c_raw_storage_buffer_iterator & iterator) const;

private:
	s_data_array *& m_data_array;
	char const * m_file;
	long m_line;
	char const * m_name;
	long m_maximum_count;
	long m_size;
	long m_alignment_bits;
};

template<typename t_description>
s_allocation_description_holder make_into_description_holder(t_description description)
{
	s_allocation_description_holder result;
	memset(result.m_storage, 0, sizeof(result.m_storage));
	memcpy(result.m_storage, &description, sizeof(t_description));
	return result;
}

template<typename t_element>
s_allocation_description_holder make_allocation_description(c_wrapped_array<t_element> & array, unsigned long count)
{
	return make_into_description_holder(c_wrapped_array_allocation_description<t_element>(array, count));
}

/* ---------- prototypes */

extern s_allocation_description_holder make_allocation_description(c_basic_buffer<void> & buffer, unsigned long size, unsigned long alignment_bits);
extern s_allocation_description_holder make_allocation_description(c_wrapped_flags & flags, unsigned long bit_count);
extern s_allocation_description_holder make_allocation_description(s_data_array *& data_array, char const * file, long line, char const * name, long maximum_count, long size, long alignment_bits);
extern s_allocation_description_holder make_empty_allocation_description(void);
extern unsigned long get_unaligned_allocation_size(unsigned long size, unsigned long alignment_bits);

template<typename t_datum>
s_allocation_description_holder make_allocation_description(c_smart_data_array<t_datum> & data_array, char const * file, long line, char const * name, long maximum_count)
{
	return make_allocation_description(data_array.get_restricted_data_array_address(), file, line, name, maximum_count, sizeof(t_datum), 2);
}

template<typename t_datum>
s_allocation_description_holder make_allocation_description(c_wrapped_data_array<t_datum> & data_array, char const * file, long line, char const * name, long maximum_count)
{
	return make_allocation_description(data_array.get_data_array_reference(), file, line, name, maximum_count, sizeof(t_datum), 2);
}

extern bool allocate_list_contiguous(char const * file, long line, c_allocation_interface * allocator, c_wrapped_array<s_allocation_description> descriptions, char const * name, void ** out_allocation, unsigned long * out_size);
extern bool allocate_list_contiguous(char const * file, long line, c_allocation_interface * allocator, c_wrapped_array<s_allocation_description_holder> descriptions, char const * name, void ** out_allocation, unsigned long * out_size);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTIGUOUS_ALLOCATION_H__
