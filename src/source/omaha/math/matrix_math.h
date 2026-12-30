#pragma once
#ifndef __MATRIX_MATH_H__
#define __MATRIX_MATH_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void matrix4x3_rotation_between_vectors(real_matrix4x3 * matrix, vector3d const * v0, vector3d const * v1);
extern void matrix4x3_identity(real_matrix4x3 * matrix);
extern void matrix4x3_translation(real_matrix4x3 * matrix, real_point3d const * translation);
extern void matrix4x3_from_point_and_nonaxial_vectors(real_matrix4x3 * matrix, real_point3d const * point, vector3d const * forward, vector3d const * up);
extern void matrix4x3_rotation_from_axis_and_angle(real_matrix4x3 * matrix, vector3d const * axis, float sine, float cosine);

/* ---------- globals */

/* ---------- public code */

extern vector3d * matrix4x3_transform_normal(real_matrix4x3 const * m, vector3d const * n, vector3d * result);
extern vector3d * matrix4x3_inverse_transform_normal(real_matrix4x3 const * m, vector3d const * n, vector3d * result);
extern real_point3d * matrix4x3_transform_point(real_matrix4x3 const * m, real_point3d const * p, real_point3d * result);
extern void matrix4x3_transform_points(real_matrix4x3 const * m, long count, real_point3d const * const points, real_point3d * const results);
extern real_point3d * matrix4x3_inverse_transform_point(real_matrix4x3 const * m, real_point3d const * p, real_point3d * result);
extern vector3d * matrix4x3_transform_normal(real_matrix4x3 const * m, vector3d const * n, vector3d * result);
extern vector3d * matrix4x3_inverse_transform_normal(real_matrix4x3 const * m, vector3d const * n, vector3d * result);
extern vector3d * matrix4x3_inverse_transform_vector(real_matrix4x3 const * m, vector3d const * v, vector3d * result);
extern matrix3x3 * matrix3x3_multiply(matrix3x3 const * a, matrix3x3 const * b, matrix3x3 * result);
extern matrix3x3 * matrix3x3_from_forward_and_up(matrix3x3 * matrix, vector3d const * forward, vector3d const * up);
extern matrix3x3 * matrix3x3_transpose(matrix3x3 const * matrix, matrix3x3 * result);
extern vector3d * matrix3x3_transform_vector(matrix3x3 const * matrix, vector3d const * vector, vector3d * result);
extern void matrix4x3_from_point_and_nonaxial_forward_and_left(real_matrix4x3 * matrix, real_point3d const * point, vector3d const * forward, vector3d const * left);
extern void matrix4x3_rotation_from_vectors(real_matrix4x3 * matrix, vector3d const * forward, vector3d const * up);
extern void matrix4x3_rotation_from_nonaxial_vectors(real_matrix4x3 * matrix, vector3d const * forward, vector3d const * up);
extern vector3d * matrix3x3_inverse_transform_vector(matrix3x3 const * matrix, vector3d const * vector, vector3d * result);
extern void matrix4x3_rotation_to_quaternion(real_matrix4x3 const * matrix, real32_quaternion * quaternion);
extern void matrix4x3_rotation_from_quaternion(real_matrix4x3 * matrix, real32_quaternion const * quaternion);
extern real32_quaternion * matrix3x3_rotation_to_quaternion(matrix3x3 const * __restrict matrix, real32_quaternion * __restrict quaternion);
extern matrix3x3 * matrix3x3_rotation_from_quaternion(matrix3x3 * __restrict matrix, real32_quaternion const * __restrict quaternion);
extern void matrix3x3_from_angles(matrix3x3 * matrix, float yaw, float pitch, float roll);
extern float pow(float base, float exponent);
extern float angle_between_vectors3d(vector3d const * a, vector3d const * b);
extern void real_vector3d_build_axes_from_vectors_using_up(
    vector3d const * forward_hint,
    vector3d const * up_hint,
    vector3d * forward,
    vector3d * left,
    vector3d * up);
extern void quaternions_interpolate_long_and_normalize(
    real32_quaternion const * q1,
    real32_quaternion const * q2,
    float alpha,
    real32_quaternion * output);
extern void orientations_interpolate(real_orientation const * a, real_orientation const * b, real t, real_orientation * result);
extern void orientation_inverse(
    real_orientation const * input,
    real_orientation * output);
extern void matrix4x3_multiply(real_matrix4x3 const * __restrict left, real_matrix4x3 const * __restrict right, real_matrix4x3 * __restrict result);
extern void matrix4x3_from_point_and_quaternion(real_matrix4x3 * matrix, real_point3d const * point, real32_quaternion const * quaternion);

#endif // __MATRIX_MATH_H__

