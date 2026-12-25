#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\curve_codec\\catmull_spline.cpp"

/* ---------- headers */

#include "omaha\animations\curve_codec\catmull_spline.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\real_math.h"
#include <new>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float s_catmull_spline::calculate_fitting_error(
	long sample_count,
	float const * samples,
	float * out_average_error,
	float * out_max_error) const
{
	float accumulated_error = 0.0f;
	float max_error = 0.0f;

	if (sample_count <= 2)
	{
		goto finish;
	}

	for (long sample_index = 0; sample_index < sample_count; sample_index++)
	{
		float interpolated_value = interpolate_by_index(sample_index, sample_count);
		float abs_error = fabs(interpolated_value - samples[sample_index]);

		accumulated_error += abs_error / static_cast<float>(sample_count);
		if (abs_error > max_error)
		{
			max_error = abs_error;
		}
	}

finish:
	if (out_average_error)
	{
		*out_average_error = accumulated_error;
	}
	if (out_max_error)
	{
		*out_max_error = max_error;
	}

	return spline_fitting_preceptual_error(max_error, accumulated_error);
}

float s_catmull_spline::interpolate_by_index(long index, long sample_count) const
{
	float time = index_2_time(index, sample_count);
	return interpolate_by_time(time);
}

void s_catmull_spline::pregenerate_sample_coefficients(long sample_count, s_catmull_coefficients * sample_coeffs) const
{
	assert_tag_debug_untracked_jul_11_2011(38, sample_coeffs);
	assert_tag_debug_untracked_jul_11_2011(39, sample_count >= 2);

	for (long index = 0; index < sample_count; index++)
	{
		float time = index_2_time(index, sample_count);
		calculate_coefficients_by_time(time, &sample_coeffs[index]);
	}
}

float s_catmull_spline::calculate_fitting_error_fast(
	long sample_count,
	float const * samples,
	s_catmull_coefficients const * sample_coeffs,
	float * out_average_error,
	float * out_max_error) const
{
	float accumulated_error = 0.0f;
	float max_error = 0.0f;

	assert_tag_debug_untracked_jul_11_2011(56, sample_coeffs);

	if (sample_count <= 2)
	{
		goto finish;
	}

	for (long sample_index = 0; sample_index < sample_count; sample_index++)
	{
		float interpolated_value = interpolate_by_coefficients(&sample_coeffs[sample_index]);
		float abs_error = fabs(interpolated_value - samples[sample_index]);

		accumulated_error += abs_error / static_cast<float>(sample_count);
		if (abs_error > max_error)
		{
			max_error = abs_error;
		}
	}

finish:
	if (out_average_error)
	{
		*out_average_error = accumulated_error;
	}
	if (out_max_error)
	{
		*out_max_error = max_error;
	}

	return spline_fitting_preceptual_error(max_error, accumulated_error);
}

float s_catmull_spline::fit_with_optimization(long sample_count, float const * samples, float error_tolerance)
{
	assert_tag_debug_untracked_jul_11_2011(85, sample_count > 0);

	s_catmull_coefficients * sample_coeffs = NULL;

	p0 = samples[0];
	p1 = samples[sample_count - 1];

	float linear_slope = samples[sample_count - 1] - samples[0];
	m0 = linear_slope;
	m1 = linear_slope;

	float best_error = calculate_fitting_error(sample_count, samples, NULL, NULL);
	s_catmull_spline candidate_spline;

	if (sample_count <= 2)
	{
		goto finish;
	}

	sample_coeffs = new s_catmull_coefficients[sample_count];
	if (!sample_coeffs)
	{
		goto finish;
	}

	pregenerate_sample_coefficients(sample_count, sample_coeffs);
	candidate_spline = *this;

	for (long m0_index = -k_spline_lean_step_count; m0_index <= k_spline_lean_step_count; m0_index++)
	{
		for (long m1_index = -k_spline_lean_step_count; m1_index <= k_spline_lean_step_count; m1_index++)
		{
			candidate_spline.set_lean_indices(static_cast<char>(m0_index), static_cast<char>(m1_index));

			float error = candidate_spline.calculate_fitting_error_fast(sample_count, samples, sample_coeffs, NULL, NULL);
			if (error < best_error)
			{
				m0 = candidate_spline.m0;
				m1 = candidate_spline.m1;
				best_error = error;

				if (best_error < error_tolerance)
				{
					goto finish;
				}
			}
		}
	}

finish:
	if (sample_coeffs)
	{
		delete[] sample_coeffs;
	}

	return best_error;
}

/* ---------- private code */
