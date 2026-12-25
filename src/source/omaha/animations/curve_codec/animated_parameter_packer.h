#ifndef __ANIMATED_PARAMETER_PACKER_H__
#define __ANIMATED_PARAMETER_PACKER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\array.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

class s_animation_byte_pool :
	public array_template<unsigned char>
{
public:
	s_animation_byte_pool(void);
	~s_animation_byte_pool(void);

	long append_allocation(long allocation_size);
	long append_pool(s_animation_byte_pool const * pool);

	template<typename t_type>
	long append(t_type const * elements, long count);

	template<typename t_type>
	void write(long location, t_type const * elements, long count);

private:
	unsigned char & _array(long index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
void s_animation_byte_pool::write(long location, t_type const * elements, long count)
{
	long data_size = count * sizeof(t_type);
	assert_decomp(data_size + location <= size(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\curve_codec\\animated_parameter_packer.h", 277);
	memcpy(&_array(location), elements, data_size);
}

#endif // __ANIMATED_PARAMETER_PACKER_H__

