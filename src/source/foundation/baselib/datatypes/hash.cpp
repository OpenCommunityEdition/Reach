#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\datatypes\\hash.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\hash.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

static long const k_hash_polynomial_count = 15;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static unsigned char const k_hash_polynomials[k_hash_polynomial_count] =
{
	3, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59
};

/* ---------- public code */

unsigned long c_hash::add_byte(unsigned char byte)
{
	unsigned long value = byte;
#line 27
	assert_tag_debug_untracked_jul_11_2011(27, VALID_INDEX(m_polynomial_index, k_hash_polynomial_count));
	unsigned long polynomial = k_hash_polynomials[m_polynomial_index];
	m_polynomial_index = (m_polynomial_index + 1) % k_hash_polynomial_count;
	m_hash += value * polynomial;
	return m_hash;
}

unsigned long c_hash::add_data_range(void const * data, unsigned int size)
{
	unsigned char const * data_bytes = static_cast<unsigned char const *>(data);
	for (unsigned int index = 0; index < size; index++)
	{
		add_byte(data_bytes[index]);
	}
	return m_hash;
}

/* ---------- private code */
