#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\periodic_functions.cpp"
/* ---------- headers */

#include "omaha\math\periodic_functions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

#include <ppcintrinsics.h>
#include <stdio.h>

/* ---------- constants */

enum
{
	PERIODIC_FUNCTION_PERIODS_PER_TABLE = 28,
	WRAPPING_FUNCTION_FLAGS = FLAG(_periodic_function_slide) | FLAG(_periodic_function_slide_variable_period),
};

/* ---------- definitions */

/* ---------- prototypes */

extern real fabs(real x);
extern real fmod(real x, real y);
extern real real_sgn(real x);

/* ---------- globals */

/* ---------- public code */

void byte_table_writer(FILE* stream, void const* ptr, long i, long j)
{
	mangled_ppc("?byte_table_writer@@YAXPAU_iobuf@@PBXJJ@Z");

	long values_per_line;
	unsigned char const* bp;
	long x;
	long y;

	bp = static_cast<unsigned char const*>(ptr);
	values_per_line = 4;

	fprintf(stream, "{\n");

	for (x = 0; x < i; x++)
	{
		fprintf(stream, "\t{\n\t\t");

		for (y = 0; y < j; y++)
		{
			fprintf(stream, "%d", *bp);
			bp++;

			if (y + 1 < j)
				fprintf(stream, ",");

			if (values_per_line - 1 == y % values_per_line)
				fprintf(stream, "\n\t\t");
		}

		fprintf(stream, "\n\t}");

		if (x + 1 < i)
			fprintf(stream, ",");

		fprintf(stream, "\n");
	}

	fprintf(stream, "};\n");
};

void periodic_functions_initialize(void)
{
	mangled_ppc("?periodic_functions_initialize@@YAXXZ");
};

void periodic_functions_dispose(void)
{
	mangled_ppc("?periodic_functions_dispose@@YAXXZ");
};

real periodic_function_evaluate(short function_type, real time)
{
	mangled_ppc("?periodic_function_evaluate@@YAMFM@Z");

	real result;

	if (function_type == _periodic_function_one)
	{
		result = 1.0f;
	}
	else
	{
		real fractional_time;
		long integer_time;

		assert_tag_debug_untracked_jul_11_2011(216, function_type>=0 && function_type<k_periodic_functions_count);

		{
			real const function_period = static_cast<real>(FUNCTION_TABLE_SIZE) / static_cast<real>(PERIODIC_FUNCTION_PERIODS_PER_TABLE);
			time = time * function_period;
		}

		fractional_time = time - __fcfid(__fctidz(time));
		assert_tag_debug_untracked_jul_11_2011(228, realcmp(fractional_time, fmod(time, 1.f)));

		integer_time = (long)((time - fractional_time) + real_sgn(time - fractional_time) * 0.5f) & (FUNCTION_TABLE_SIZE - 1);

		{
			real result0;
			real result1;
			real const one_over_255 = 1.0f / 255.0f;
			unsigned char const* table = periodic_function_tables[function_type];

			assert_tag_debug_untracked_jul_11_2011(237, VALID_INDEX(integer_time, NUMBEROF(periodic_function_tables[function_type])));

			result0 = table[integer_time] * one_over_255;
			result1 = table[(integer_time + 1) & (FUNCTION_TABLE_SIZE - 1)] * one_over_255;

			if (FLAG(function_type) & WRAPPING_FUNCTION_FLAGS)
			{
				if (result0 > 0.75f && result1 < 0.25f)
					result1 += 1.0f;

				result = result0 * (1.0f - fractional_time) + result1 * fractional_time;

				if (result > 1.0f)
					result -= 1.0f;
			}
			else
			{
				result = result0 * (1.0f - fractional_time) + result1 * fractional_time;
			}
		}
	}

	return result;
};

real transition_function_evaluate(short function_type, real time)
{
	mangled_ppc("?transition_function_evaluate@@YAMFM@Z");

	real result;

	if (time < 0.0f)
		time = 0.0f;
	else if (time > 1.0f)
		time = 1.0f;

	if (function_type == _transition_function_linear)
	{
		result = time;
	}
	else
	{
		assert_tag_debug_untracked_jul_11_2011(275, function_type>=0 && function_type<k_transition_functions_count);

		real const one_over_255 = 1.0f / 255.0f;
		unsigned char const* table = transition_function_tables[function_type];
		real index = static_cast<real>(FUNCTION_TABLE_SIZE - 1) * time;
		real fractional_index = index - __fcfid(__fctidz(index));
		short integer_index = (short)(long)((index - 0.1f) + real_sgn(index - 0.1f) * 0.5f);

		if (integer_index == FUNCTION_TABLE_SIZE - 1)
		{
			result = table[integer_index] * one_over_255;
		}
		else
		{
			real result0 = table[integer_index] * one_over_255;
			real result1 = table[integer_index + 1] * one_over_255;

			result = result0 * (1.0f - fractional_index) + result1 * fractional_index;
		}

		result = MIN(MAX(result, 0.0f), 1.0f);
	}

	return result;
};

/* ---------- private code */

/* ---------- reverse engineering */

// char const **global_periodic_functions_enum_strings; // "?global_periodic_functions_enum_strings@@3PAPBDA"
// struct s_string_list_definition global_periodic_functions_enum; // "?global_periodic_functions_enum@@3Us_string_list_definition@@A"
// char const **global_transition_functions_enum_strings; // "?global_transition_functions_enum_strings@@3PAPBDA"
// struct s_string_list_definition global_transition_functions_enum; // "?global_transition_functions_enum@@3Us_string_list_definition@@A"
// char const **global_reverse_transition_functions_enum_strings; // "?global_reverse_transition_functions_enum_strings@@3PAPBDA"
// struct s_string_list_definition global_reverse_transition_functions_enum; // "?global_reverse_transition_functions_enum@@3Us_string_list_definition@@A"
// unsigned char (*periodic_function_tables)[1024]; // "?periodic_function_tables@@3PAY0EAA@EA"
// unsigned char (*transition_function_tables)[1024]; // "?transition_function_tables@@3PAY0EAA@EA"
