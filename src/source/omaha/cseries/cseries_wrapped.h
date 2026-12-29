#ifndef __CSERIES_WRAPPED_H__
#define __CSERIES_WRAPPED_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\cseries_wrapped.h"

template<typename t_type, t_type failure_value>
class c_status_value
{
public:
	c_status_value(t_type const & t) :
		m_value(t)
	{
	}

	t_type & operator=(t_type const & t)
	{
		assert_tag_debug_untracked_jul_11_2011(305, t!=failure_value);
		m_value = t;
		return *this;
	}

	operator t_type &(void)
	{
		return m_value;
	}

private:
	t_type m_value;
};

template<typename t_type>
class c_output_stream
{
public:
	virtual bool check_capacity(unsigned long count) = 0;
	virtual void write(t_type const & value) = 0;
	virtual void ensure_capacity(unsigned long count)
	{
	}
};

template<typename t_type>
class c_counting_output_stream :
	public c_output_stream<t_type>
{
public:
	c_counting_output_stream(void) :
		m_count(0)
	{
	}

	virtual bool check_capacity(unsigned long count)
	{
		return count <= 0xFFFFFFFFUL - m_count;
	}

	virtual void write(t_type const & value)
	{
		assert_tag_debug_untracked_jul_11_2011(348, check_capacity(1));
		++m_count;
	}

	unsigned long get_count(void) const
	{
		return m_count;
	}

private:
	unsigned long m_count;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_WRAPPED_H__

