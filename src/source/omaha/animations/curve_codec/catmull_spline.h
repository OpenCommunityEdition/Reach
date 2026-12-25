#ifndef __CATMULL_SPLINE_H__
#define __CATMULL_SPLINE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

long const k_spline_lean_step_count = 7;

/* ---------- definitions */

struct s_catmull_coefficients
{
	float p0;
	float p1;
	float m0;
	float m1;
};

struct s_catmull_spline
{
public:
	float interpolate_by_time(float time) const;
	float interpolate_by_index(long index, long sample_count) const;
	float calculate_fitting_error(long sample_count, float const * samples, float * out_average_error, float * out_max_error) const;
	float fit_with_optimization(long sample_count, float const * samples, float error_tolerance);
	void set_lean_indices(char m0_index, char m1_index);

	float p0;
	float p1;
	float m0;
	float m1;

private:
	float index_2_time(long index, long sample_count) const;
	void calculate_coefficients_by_time(float time, s_catmull_coefficients * out_coeff) const;
	float interpolate_by_coefficients(s_catmull_coefficients const * coeff) const;
	void pregenerate_sample_coefficients(long sample_count, s_catmull_coefficients * sample_coeffs) const;
	float calculate_fitting_error_fast(long sample_count, float const * samples, s_catmull_coefficients const * sample_coeffs, float * out_average_error, float * out_max_error) const;
};

/* ---------- prototypes */

extern float spline_fitting_preceptual_error(float max_error, float average_error);

/* ---------- globals */

/* ---------- public code */

inline float s_catmull_spline::index_2_time(long index, long sample_count) const
{
	assert_decomp(index>= 0 && sample_count>=2, "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\animations\\curve_codec\\catmull_spline.h", 262);
	assert_decomp(index < sample_count, "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\animations\\curve_codec\\catmull_spline.h", 263);

	float time = static_cast<float>(index) / static_cast<float>(sample_count - 1);
	return time;
}

#endif // __CATMULL_SPLINE_H__

