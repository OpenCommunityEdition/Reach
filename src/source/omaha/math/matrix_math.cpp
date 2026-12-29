#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\matrix_math.cpp"
/* ---------- headers */

#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

#define XMASSERT(Expression) ((VOID)((Expression) || (XMAssert(#Expression, "C:\\SD\\Reach\\Publishing\\Main\\external_libraries\\xdk\\include\\xbox\\xnamathvector.inl", __LINE__), 0)))
#include <xtl.h>
#include <xboxmath.h>
#include <ppcintrinsics.h>

/* ---------- constants */

/* ---------- definitions */

#define assert_valid_real(LINE, EXPRESSION) \
    vassert_tag_debug_untracked_jul_11_2011( \
        LINE, \
        valid_real(EXPRESSION), \
        c_string_builder("%s: assert_valid_real(0x%08X %f)", #EXPRESSION, *reinterpret_cast<unsigned long const *>(&(EXPRESSION)), (EXPRESSION)))

/* ---------- prototypes */

extern void prefetch_block(void const * pointer, long size);

template<typename t_type>
void prefetch(t_type const * pointer)
{
    prefetch_block(pointer, sizeof(t_type));
}

extern void real_vector3d_build_axes_from_vectors(
    vector3d const * forward_hint,
    vector3d const * up_hint,
    vector3d * forward,
    vector3d * left,
    vector3d * up);

extern void real_vector3d_build_axes_from_forward_and_left(
    vector3d const * forward_hint,
    vector3d const * left_hint,
    vector3d * forward,
    vector3d * left,
    vector3d * up);

extern bool valid_real_plane3d(plane3d const * plane);
extern void quaternion_transform_point(real32_quaternion const * q, real_point3d const * p, real_point3d * result);
extern void quaternion_to_angle_and_vector(real32_quaternion const * q, float * angle, vector3d * vector);

static void matrix4x3_apply_orientation_vmx(real_matrix4x3 const * __restrict matrix, real_orientation const * __restrict orientation, real_matrix4x3 * __restrict result);
static void matrix4x3_multiply_vmx(real_matrix4x3 const * a, real_matrix4x3 const * b, real_matrix4x3 * result);
static void matrix3x3_from_angles_vmx(matrix3x3 * matrix, float yaw, float pitch, float roll);

/* ---------- globals */

__declspec(selectany) extern __vector4 const x_one_vector = { 1.0f, 1.0f, 1.0f, 1.0f };
__declspec(selectany) extern __vector4 const x_two_vector = { 2.0f, 2.0f, 2.0f, 2.0f };

__declspec(selectany) extern __declspec(align(16)) unsigned char const k_matrix_perm_table[48] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x10, 0x11, 0x12, 0x13,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,
};

static __vector4 const x_epsilon_vector = { k_real_epsilon, k_real_epsilon, k_real_epsilon, k_real_epsilon };

/* ---------- public code */

void matrix4x3_identity(real_matrix4x3 * matrix)
{
    matrix->scale = 1.0f;
    matrix->n[0][0] = 1.0f;
    matrix->n[0][1] = 0.0f;
    matrix->n[0][2] = 0.0f;
    matrix->n[1][0] = 0.0f;
    matrix->n[1][1] = 1.0f;
    matrix->n[1][2] = 0.0f;
    matrix->n[2][0] = 0.0f;
    matrix->n[2][1] = 0.0f;
    matrix->n[2][2] = 1.0f;
    matrix->n[3][0] = 0.0f;
    matrix->n[3][1] = 0.0f;
    matrix->n[3][2] = 0.0f;
}

void matrix4x3_transpose(real_matrix4x3 * matrix)
{
    real swap;

    swap = matrix->n[1][0];
    matrix->n[1][0] = matrix->n[0][1];
    matrix->n[0][1] = swap;
    swap = matrix->n[2][0];
    matrix->n[2][0] = matrix->n[0][2];
    matrix->n[0][2] = swap;
    swap = matrix->n[2][1];
    matrix->n[2][1] = matrix->n[1][2];
    matrix->n[1][2] = swap;
}

void matrix4x3_inverse(real_matrix4x3 const * matrix, real_matrix4x3 * result)
{
    real swap;
    real x = -matrix->origin.x;
    real y = -matrix->origin.y;
    real z = -matrix->origin.z;

    if (matrix->scale != 1.0f)
    {
        result->scale = 1.0f / (matrix->scale >= 0.0f ? MAX(matrix->scale, k_real_epsilon) : (matrix->scale > -k_real_epsilon ? -k_real_epsilon : matrix->scale));
        x *= result->scale;
        y *= result->scale;
        z *= result->scale;
    }
    else
    {
        result->scale = 1.0f;
    }

    result->n[0][0] = matrix->n[0][0];
    result->n[1][1] = matrix->n[1][1];
    result->n[2][2] = matrix->n[2][2];
    swap = matrix->n[1][0];
    result->n[1][0] = matrix->n[0][1];
    result->n[0][1] = swap;
    swap = matrix->n[2][0];
    result->n[2][0] = matrix->n[0][2];
    result->n[0][2] = swap;
    swap = matrix->n[2][1];
    result->n[2][1] = matrix->n[1][2];
    result->n[1][2] = swap;

    result->n[3][0] = x * result->n[0][0] + y * result->n[1][0] + z * result->n[2][0];
    result->n[3][1] = x * result->n[0][1] + y * result->n[1][1] + z * result->n[2][1];
    result->n[3][2] = x * result->n[0][2] + y * result->n[1][2] + z * result->n[2][2];
}

void matrix4x3_scale(real_matrix4x3 * matrix, float scale)
{
    matrix->scale = scale;
    matrix->n[0][0] = 1.0f;
    matrix->n[0][1] = 0.0f;
    matrix->n[0][2] = 0.0f;
    matrix->n[1][0] = 0.0f;
    matrix->n[1][1] = 1.0f;
    matrix->n[1][2] = 0.0f;
    matrix->n[2][0] = 0.0f;
    matrix->n[2][1] = 0.0f;
    matrix->n[2][2] = 1.0f;
    matrix->n[3][0] = 0.0f;
    matrix->n[3][1] = 0.0f;
    matrix->n[3][2] = 0.0f;
}

void matrix4x3_translation(real_matrix4x3 * matrix, real_point3d const * point)
{
    matrix->scale = 1.0f;
    matrix->n[0][0] = 1.0f;
    matrix->n[0][1] = 0.0f;
    matrix->n[0][2] = 0.0f;
    matrix->n[1][0] = 0.0f;
    matrix->n[1][1] = 1.0f;
    matrix->n[1][2] = 0.0f;
    matrix->n[2][0] = 0.0f;
    matrix->n[2][1] = 0.0f;
    matrix->n[2][2] = 1.0f;
    matrix->position = *point;
}

void matrix4x3_rotation_from_axis_and_angle(real_matrix4x3 * matrix, vector3d const * axis, float sine, float cosine)
{
    vector3d axis_squared;
    vector3d axis_sine;

    axis_squared.i = axis->i * axis->i;
    axis_squared.j = axis->j * axis->j;
    axis_squared.k = axis->k * axis->k;
    axis_sine.i = sine * axis->i;
    axis_sine.j = sine * axis->j;
    axis_sine.k = sine * axis->k;

    matrix->scale = 1.0f;
    matrix->n[0][0] = axis_squared.i + cosine * (1.0f - axis_squared.i);
    {
        real temp = axis->i * axis->j * (1.0f - cosine);
        matrix->n[0][1] = temp;
        matrix->n[1][0] = temp;
    }
    matrix->n[1][0] -= axis_sine.k;
    matrix->n[0][1] += axis_sine.k;
    matrix->n[1][1] = axis_squared.j + cosine * (1.0f - axis_squared.j);
    {
        real temp = axis->k * axis->i * (1.0f - cosine);
        matrix->n[0][2] = temp;
        matrix->n[2][0] = temp;
    }
    matrix->n[2][0] += axis_sine.j;
    matrix->n[0][2] -= axis_sine.j;
    matrix->n[2][2] = axis_squared.k + cosine * (1.0f - axis_squared.k);
    {
        real temp = axis->j * axis->k * (1.0f - cosine);
        matrix->n[1][2] = temp;
        matrix->n[2][1] = temp;
    }
    matrix->n[2][1] -= axis_sine.i;
    matrix->n[1][2] += axis_sine.i;
    matrix->n[3][2] = 0.0f;
    matrix->n[3][1] = 0.0f;
    matrix->n[3][0] = 0.0f;
}

void matrix4x3_rotation_from_vectors(real_matrix4x3 * matrix, vector3d const * forward, vector3d const * up)
{
    matrix->scale = 1.0f;
    matrix->forward = *forward;
    cross_product3d(up, forward, &matrix->left);
    matrix->up = *up;
    set_real_point3d(&matrix->position, 0.0f, 0.0f, 0.0f);
}

void matrix4x3_rotation_from_nonaxial_vectors(real_matrix4x3 * matrix, vector3d const * forward, vector3d const * up)
{
    assert_tag_debug_untracked_jul_11_2011(155, matrix);
    assert_tag_debug_untracked_jul_11_2011(156, forward);
    assert_tag_debug_untracked_jul_11_2011(157, up);

    matrix->scale = 1.0f;
    set_real_point3d(&matrix->position, 0.0f, 0.0f, 0.0f);
    real_vector3d_build_axes_from_vectors(forward, up, &matrix->forward, &matrix->left, &matrix->up);
}

void matrix4x3_rotation_from_nonaxial_vectors_using_up(real_matrix4x3 * matrix, vector3d const * forward, vector3d const * up)
{
    assert_tag_debug_untracked_jul_11_2011(169, matrix);
    assert_tag_debug_untracked_jul_11_2011(170, forward);
    assert_tag_debug_untracked_jul_11_2011(171, up);

    matrix->scale = 1.0f;
    set_real_point3d(&matrix->position, 0.0f, 0.0f, 0.0f);
    real_vector3d_build_axes_from_vectors_using_up(forward, up, &matrix->forward, &matrix->left, &matrix->up);
}

void matrix4x3_rotation_from_nonaxial_forward_and_left(real_matrix4x3 * matrix, vector3d const * forward, vector3d const * left)
{
    assert_tag_debug_untracked_jul_11_2011(183, matrix);
    assert_tag_debug_untracked_jul_11_2011(184, forward);
    assert_tag_debug_untracked_jul_11_2011(185, left);

    matrix->scale = 1.0f;
    set_real_point3d(&matrix->position, 0.0f, 0.0f, 0.0f);
    real_vector3d_build_axes_from_forward_and_left(forward, left, &matrix->forward, &matrix->left, &matrix->up);
}

void matrix4x3_rotation_between_vectors(real_matrix4x3 * matrix, vector3d const * from_vector, vector3d const * to_vector)
{
    real32_quaternion q;

    assert_tag_debug_untracked_jul_11_2011(197, matrix);
    assert_tag_debug_untracked_jul_11_2011(198, valid_real_normal3d(from_vector));
    assert_tag_debug_untracked_jul_11_2011(199, valid_real_normal3d(to_vector));

    real dot = dot_product3d(from_vector, to_vector);
    dot = PIN(dot, -1.0f, 1.0f);

    real cos_half_angle = sqrt(0.5f * (1.0f + dot));
    real sin_half_angle = sqrt(0.5f * (1.0f - dot));
    real sin_angle = 2.0f * sin_half_angle * cos_half_angle;

    if (sin_angle != 0.0f)
    {
        cross_product3d(from_vector, to_vector, &q.v);
        scale_vector3d(&q.v, sin_half_angle / sin_angle, &q.v);
        q.w = cos_half_angle;
    }
    else if (dot < 0.0f)
    {
        perpendicular3d(from_vector, &q.v);
        q.w = 0.0f;
    }
    else
    {
        q = *global_identity_quaternion;
    }

    *matrix = *global_identity4x3;
    quaternion_transform_point(&q, reinterpret_cast<real_point3d const *>(&matrix->forward), reinterpret_cast<real_point3d *>(&matrix->forward));
    quaternion_transform_point(&q, reinterpret_cast<real_point3d const *>(&matrix->up), reinterpret_cast<real_point3d *>(&matrix->up));
    quaternion_transform_point(&q, reinterpret_cast<real_point3d const *>(&matrix->left), reinterpret_cast<real_point3d *>(&matrix->left));

    if (!valid_real_vector3d_axes3(&matrix->forward, &matrix->left, &matrix->up))
    {
        normalize3d(&matrix->up);
        cross_product3d(&matrix->up, &matrix->forward, &matrix->left);
        normalize3d(&matrix->left);
        cross_product3d(&matrix->left, &matrix->up, &matrix->forward);
    }
}

void matrix4x3_rotation_from_angles(real_matrix4x3 * matrix, float yaw, float pitch, float roll)
{
    real a = cosine(roll);
    real b = sine(roll);
    real c = cosine(pitch);
    real d = sine(pitch);
    real e = cosine(yaw);
    real f = sine(yaw);
    real ad = a * d;
    real bd = b * d;

    matrix->scale = 1.0f;
    matrix->n[0][0] = c * e;
    matrix->n[0][1] = -bd * e + a * f;
    matrix->n[0][2] = ad * e + b * f;
    matrix->n[1][0] = -c * f;
    matrix->n[1][1] = bd * f + a * e;
    matrix->n[1][2] = -ad * f + b * e;
    matrix->n[2][0] = -d;
    matrix->n[2][1] = -b * c;
    matrix->n[2][2] = a * c;
    matrix->n[3][0] = 0.0f;
    matrix->n[3][1] = 0.0f;
    matrix->n[3][2] = 0.0f;
}

void matrix4x3_rotation_to_angles(real_matrix4x3 const * matrix, euler_angles3d * angles)
{
    real C;
    real tr_x;
    real tr_y;

    angles->pitch = -arcsine(matrix->up.i);
    C = cosine(angles->pitch);

    if (C > 0.0001)
    {
        tr_x = matrix->up.k / C;
        tr_y = -matrix->up.j / C;
        angles->roll = arctangent(tr_y, tr_x);

        tr_x = matrix->forward.i / C;
        tr_y = -matrix->left.i / C;
        angles->yaw = arctangent(tr_y, tr_x);
    }
    else
    {
        angles->roll = 0.0f;

        tr_x = matrix->left.j;
        tr_y = matrix->forward.j;
        angles->yaw = arctangent(tr_y, tr_x);
    }
}

matrix3x3 * matrix3x3_rotation_from_quaternion(matrix3x3 * __restrict matrix, real32_quaternion const * __restrict quaternion)
{
    real n = quaternion->v.i * quaternion->v.i + quaternion->v.j * quaternion->v.j + quaternion->v.k * quaternion->v.k + quaternion->w * quaternion->w;
    real scale = n > k_real_epsilon ? 2.0f / n : 0.0f;
    real xs = quaternion->v.i * scale;
    real ys = quaternion->v.j * scale;
    real zs = quaternion->v.k * scale;
    real wx = quaternion->w * xs;
    real wy = quaternion->w * ys;
    real wz = quaternion->w * zs;
    real xx = quaternion->v.i * xs;
    real xy = quaternion->v.i * ys;
    real xz = quaternion->v.i * zs;
    real yy = quaternion->v.j * ys;
    real yz = quaternion->v.j * zs;
    real zz = quaternion->v.k * zs;
    matrix->forward.i = 1.0f - (yy + zz);
    matrix->left.i = xy - wz;
    matrix->up.i = xz + wy;
    matrix->forward.j = xy + wz;
    matrix->left.j = 1.0f - (xx + zz);
    matrix->up.j = yz - wx;
    matrix->forward.k = xz - wy;
    matrix->left.k = yz + wx;
    matrix->up.k = 1.0f - (xx + yy);
    return matrix;
}

void matrix4x3_rotation_from_quaternion(real_matrix4x3 * matrix, real32_quaternion const * quaternion)
{
    matrix3x3_rotation_from_quaternion(&matrix->matrix3x3, quaternion);
    matrix->origin.x = 0.0f;
    matrix->origin.y = 0.0f;
    matrix->origin.z = 0.0f;
    matrix->scale = 1.0f;
}

real32_quaternion * matrix3x3_rotation_to_quaternion(matrix3x3 const * __restrict matrix, real32_quaternion * __restrict quaternion)
{
    real trace = matrix->n[0][0] + matrix->n[1][1] + matrix->n[2][2];
    if (trace > 0.0f)
    {
        quaternion->w = 0.5f * square_root(trace + 1.0f);
        assert_tag_debug_untracked_jul_11_2011(396, quaternion->w > k_real_epsilon);
        real s = 0.25f / quaternion->w;
        quaternion->v.i = (matrix->n[1][2] - matrix->n[2][1]) * s;
        quaternion->v.j = (matrix->n[2][0] - matrix->n[0][2]) * s;
        quaternion->v.k = (matrix->n[0][1] - matrix->n[1][0]) * s;
    }
    else
    {
        long i = 0;
        if (matrix->n[1][1] > matrix->n[0][0])
        {
            i = 1;
        }
        if (matrix->n[2][2] > matrix->n[i][i])
        {
            i = 2;
        }
        long j = (i + 1) % 3;
        long k = (i + 2) % 3;
        quaternion->v.n[i] = 0.5f * square_root(matrix->n[i][i] - matrix->n[j][j] - matrix->n[k][k] + 1.0f);
        assert_tag_debug_untracked_jul_11_2011(420, quaternion->v.n[i] > k_real_epsilon);
        real s = 0.25f / quaternion->v.n[i];
        quaternion->w = (matrix->n[j][k] - matrix->n[k][j]) * s;
        quaternion->v.n[j] = (matrix->n[j][i] + matrix->n[i][j]) * s;
        quaternion->v.n[k] = (matrix->n[k][i] + matrix->n[i][k]) * s;
    }
    if (quaternion->w < 0.0f)
    {
        quaternion->w = -quaternion->w;
        negate_vector3d(&quaternion->v, &quaternion->v);
    }
    return quaternion;
}

bool matrix3x3_normalize(matrix3x3 * matrix)
{
    vector3d component;
    real up_forward_dot;
    bool failure = false;

    failure |= normalize3d(&matrix->forward) == 0.0f;
    normalize3d(&matrix->up);

    up_forward_dot = dot_product3d(&matrix->up, &matrix->forward);
    scale_vector3d(&matrix->forward, up_forward_dot, &component);
    subtract_vectors3d(&matrix->up, &component, &matrix->up);

    failure |= normalize3d(&matrix->up) == 0.0f;
    cross_product3d(&matrix->up, &matrix->forward, &matrix->left);
    failure |= normalize3d(&matrix->left) == 0.0f;

    return !failure;
}

void matrix4x3_rotation_to_quaternion(real_matrix4x3 const * matrix, real32_quaternion * quaternion)
{
    matrix3x3_rotation_to_quaternion(&matrix->matrix3x3, quaternion);
}

void matrix4x3_from_point_and_vectors(real_matrix4x3 * matrix, real_point3d const * point, vector3d const * forward, vector3d const * up)
{
    assert_tag_debug_untracked_jul_11_2011(473, point);
    matrix4x3_rotation_from_vectors(matrix, forward, up);
    matrix->position = *point;
}

void matrix4x3_from_point_and_nonaxial_vectors(real_matrix4x3 * matrix, real_point3d const * point, vector3d const * forward, vector3d const * up)
{
    assert_tag_debug_untracked_jul_11_2011(486, point);
    matrix4x3_rotation_from_nonaxial_vectors(matrix, forward, up);
    matrix->position = *point;
}

void matrix4x3_from_point_and_nonaxial_vectors_using_up(real_matrix4x3 * matrix, real_point3d const * point, vector3d const * forward, vector3d const * up)
{
    assert_tag_debug_untracked_jul_11_2011(499, point);
    matrix4x3_rotation_from_nonaxial_vectors_using_up(matrix, forward, up);
    matrix->position = *point;
}

void matrix4x3_from_point_and_nonaxial_forward_and_left(real_matrix4x3 * matrix, real_point3d const * point, vector3d const * forward, vector3d const * left)
{
    assert_tag_debug_untracked_jul_11_2011(512, point);
    matrix4x3_rotation_from_nonaxial_forward_and_left(matrix, forward, left);
    matrix->position = *point;
}

void matrix4x3_from_point_and_quaternion(real_matrix4x3 * matrix, real_point3d const * point, real32_quaternion const * quaternion)
{
    matrix4x3_rotation_from_quaternion(matrix, quaternion);
    matrix->position = *point;
}

void matrix4x3_from_orientation(real_matrix4x3 * __restrict matrix, real_orientation const * __restrict orientation)
{
    matrix3x3_rotation_from_quaternion(&matrix->matrix3x3, &orientation->rotation);
    matrix->origin = orientation->translation;
    matrix->scale = orientation->scale;
}

void matrix4x3_to_orientation(real_matrix4x3 const * __restrict matrix, real_orientation * __restrict orientation)
{
    matrix3x3_rotation_to_quaternion(&matrix->matrix3x3, &orientation->rotation);
    orientation->translation = matrix->origin;
    orientation->scale = matrix->scale;
}

void matrix4x3_apply_orientation(real_matrix4x3 const * __restrict matrix, real_orientation const * __restrict orientation, real_matrix4x3 * __restrict result)
{
    prefetch(result);
    matrix4x3_apply_orientation_vmx(matrix, orientation, result);
}

static void matrix4x3_apply_orientation_vmx(real_matrix4x3 const * __restrict matrix, real_orientation const * __restrict orientation, real_matrix4x3 * __restrict result)
{
    XMVECTOR v_m_r3_rot;
    XMVECTOR m_pos_x_term;
    XMVECTOR reg_q_yz;
    XMVECTOR cur_o_pos_y;
    XMVECTOR m_off_20;
    XMVECTOR mat_zz_plus_yy;
    XMVECTOR val_off_21;
    XMVECTOR vec_r02;
    XMVECTOR vec_out0;
    XMVECTOR orient_q_inv;
    XMVECTOR sum_qs_yzzz;
    XMVECTOR out_zz_plus_xx;
    XMVECTOR in_res_r1;
    XMVECTOR sum_pos_xy_term;
    XMVECTOR vec_yy_plus_xx;
    XMVECTOR part_off_10;
    XMVECTOR vec_r11;
    XMVECTOR acc_out1;
    XMVECTOR reg_perm2;
    XMVECTOR data_q_sq;
    XMVECTOR work_q_zz;
    XMVECTOR in_q_wy;
    XMVECTOR splat_nr_err;
    XMVECTOR diag_1;
    XMVECTOR reg_res_scale;
    XMVECTOR mat_diag_2;
    XMVECTOR out_res_r2;
    XMVECTOR comp_perm1;
    XMVECTOR vec_q_len2;
    XMVECTOR v_r10;
    XMVECTOR elem_mat_r1;
    XMVECTOR m_q_w_scaled;
    XMVECTOR prod_q_wz;
    XMVECTOR out_m_r0_rot;
    XMVECTOR val_q_inv_est;
    XMVECTOR x_q_xxyy;
    XMVECTOR work_q_yy;
    XMVECTOR next_diag_0;
    XMVECTOR vec_perm0;
    XMVECTOR sum_m_scale;
    XMVECTOR v_off_01;
    XMVECTOR part_r01;
    XMVECTOR src_out2;
    XMVECTOR in_mat_r0;
    XMVECTOR vec_q_w;
    XMVECTOR comp_o_pos_x;
    XMVECTOR calc_off_12;
    XMVECTOR tmp_res_r3;
    XMVECTOR x_mat_r2;
    XMVECTOR simd_s_two_inv;
    XMVECTOR v_q_scaled;
    XMVECTOR work_r00;
    XMVECTOR part_trans_scale;
    XMVECTOR src_o_scale;
    XMVECTOR lane_pos_xyz_term;
    XMVECTOR val_q;
    XMVECTOR out_res_r0;
    XMVECTOR v_mat_r3;
    XMVECTOR splat_q_xy;
    XMVECTOR simd_q_wx;
    XMVECTOR term_r12;
    XMVECTOR src_o_pos_z;
    XMVECTOR reg_q_cross;
    XMVECTOR v_q_xx;
    XMVECTOR next_q_xz;
    XMVECTOR vec_off_02;

    in_mat_r0 = __loadunalignedvector(matrix);
    v_mat_r3 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(matrix) + 36);
    val_q = __lvx(orientation, 0);
    part_trans_scale = __lvx(orientation, 16);
    vec_perm0 = __lvx(k_matrix_perm_table, 0);
    comp_perm1 = __lvx(k_matrix_perm_table, 16);
    reg_perm2 = __lvx(k_matrix_perm_table, 32);
    elem_mat_r1 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(matrix) + 16);
    x_mat_r2 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(matrix) + 28);

    sum_m_scale = __vspltw(in_mat_r0, 0);
    src_o_scale = __vspltw(part_trans_scale, 3);
    out_m_r0_rot = __vpermwi(in_mat_r0, VPERMWI_CONST(1, 2, 3, 0));
    v_m_r3_rot = __vpermwi(v_mat_r3, VPERMWI_CONST(1, 2, 3, 0));

    vec_q_len2 = __vmsum4fp(val_q, val_q);
    val_q_inv_est = __vrefp(vec_q_len2);
    splat_nr_err = __vnmsubfp(val_q_inv_est, vec_q_len2, x_one_vector);
    orient_q_inv = __vmaddfp(val_q_inv_est, splat_nr_err, val_q_inv_est);
    simd_s_two_inv = __vmulfp(orient_q_inv, x_two_vector);
    v_q_scaled = __vmulfp(val_q, simd_s_two_inv);

    comp_o_pos_x = __vspltw(part_trans_scale, 0);
    cur_o_pos_y = __vspltw(part_trans_scale, 1);
    src_o_pos_z = __vspltw(part_trans_scale, 2);
    vec_q_w = __vspltw(val_q, 3);
    x_q_xxyy = __vpermwi(val_q, VPERMWI_CONST(0, 0, 1, 1));

    m_q_w_scaled = __vmulfp(vec_q_w, v_q_scaled);
    data_q_sq = __vmulfp(val_q, v_q_scaled);
    sum_qs_yzzz = __vpermwi(v_q_scaled, VPERMWI_CONST(1, 2, 2, 2));
    reg_q_cross = __vmulfp(sum_qs_yzzz, x_q_xxyy);

    m_pos_x_term = __vmulfp(out_m_r0_rot, comp_o_pos_x);

    v_q_xx = __vspltw(data_q_sq, 0);
    work_q_yy = __vspltw(data_q_sq, 1);
    work_q_zz = __vspltw(data_q_sq, 2);
    splat_q_xy = __vspltw(reg_q_cross, 0);
    prod_q_wz = __vspltw(m_q_w_scaled, 2);
    next_q_xz = __vspltw(reg_q_cross, 1);
    in_q_wy = __vspltw(m_q_w_scaled, 1);
    reg_q_yz = __vspltw(reg_q_cross, 2);
    simd_q_wx = __vspltw(m_q_w_scaled, 0);

    sum_pos_xy_term = __vmaddfp(elem_mat_r1, cur_o_pos_y, m_pos_x_term);

    vec_yy_plus_xx = __vaddfp(v_q_xx, work_q_yy);
    out_zz_plus_xx = __vaddfp(v_q_xx, work_q_zz);
    mat_zz_plus_yy = __vaddfp(work_q_yy, work_q_zz);

    next_diag_0 = __vsubfp(x_one_vector, mat_zz_plus_yy);
    v_off_01 = __vsubfp(splat_q_xy, prod_q_wz);
    vec_off_02 = __vaddfp(next_q_xz, in_q_wy);
    part_off_10 = __vaddfp(splat_q_xy, prod_q_wz);
    diag_1 = __vsubfp(x_one_vector, out_zz_plus_xx);
    calc_off_12 = __vsubfp(reg_q_yz, simd_q_wx);
    m_off_20 = __vsubfp(next_q_xz, in_q_wy);
    val_off_21 = __vaddfp(reg_q_yz, simd_q_wx);
    mat_diag_2 = __vsubfp(x_one_vector, vec_yy_plus_xx);

    work_r00 = __vmulfp(out_m_r0_rot, next_diag_0);
    part_r01 = __vmulfp(out_m_r0_rot, v_off_01);
    vec_r02 = __vmulfp(out_m_r0_rot, vec_off_02);

    lane_pos_xyz_term = __vmaddfp(x_mat_r2, src_o_pos_z, sum_pos_xy_term);
    reg_res_scale = __vmulfp(sum_m_scale, src_o_scale);

    v_r10 = __vmaddfp(elem_mat_r1, part_off_10, work_r00);
    vec_r11 = __vmaddfp(elem_mat_r1, diag_1, part_r01);
    term_r12 = __vmaddfp(elem_mat_r1, calc_off_12, vec_r02);

    __stvewx(reg_res_scale, result, 0);

    out_res_r0 = __vmaddfp(x_mat_r2, m_off_20, v_r10);
    in_res_r1 = __vmaddfp(x_mat_r2, val_off_21, vec_r11);
    out_res_r2 = __vmaddfp(x_mat_r2, mat_diag_2, term_r12);
    tmp_res_r3 = __vmaddfp(lane_pos_xyz_term, sum_m_scale, v_m_r3_rot);

    vec_out0 = __vperm(out_res_r0, in_res_r1, vec_perm0);
    acc_out1 = __vperm(in_res_r1, out_res_r2, comp_perm1);
    src_out2 = __vperm(out_res_r2, tmp_res_r3, reg_perm2);

    __stvlx(vec_out0, result, 4);
    __stvrx(vec_out0, reinterpret_cast<unsigned char *>(result) + 4, 16);
    __stvlx(acc_out1, result, 20);
    __stvrx(acc_out1, reinterpret_cast<unsigned char *>(result) + 20, 16);
    __stvlx(src_out2, result, 36);
    __stvrx(src_out2, reinterpret_cast<unsigned char *>(result) + 36, 16);
}

void matrix4x3_from_plane(real_matrix4x3 * matrix, plane3d const * plane)
{
    real_point3d origin;
    vector3d forward;

    assert_tag_debug_untracked_jul_11_2011(948, valid_real_plane3d(plane));

    perpendicular3d(&plane->n, &forward);
    normalize3d(&forward);
    origin.x = plane->n.i * plane->d;
    origin.y = plane->n.j * plane->d;
    origin.z = plane->n.k * plane->d;

    matrix4x3_from_point_and_vectors(matrix, &origin, &forward, &plane->n);
}

void matrix4x3_to_point_and_vectors(real_matrix4x3 const * matrix, real_point3d * point, vector3d * forward, vector3d * up)
{
    *forward = matrix->forward;
    *up = matrix->up;
    *point = matrix->origin;
}

vector3d * vector_from_matrices4x3(real_matrix4x3 const * a, real_matrix4x3 const * b, vector3d * rotation)
{
    real32_quaternion displacement_rotation_quaternion;
    real angle;
    real_matrix4x3 displacement_rotation_matrix;
    real_matrix4x3 a_inverse;

    matrix4x3_inverse(a, &a_inverse);
    matrix4x3_multiply(b, &a_inverse, &displacement_rotation_matrix);
    matrix4x3_rotation_to_quaternion(&displacement_rotation_matrix, &displacement_rotation_quaternion);
    quaternion_to_angle_and_vector(&displacement_rotation_quaternion, &angle, rotation);
    scale_vector3d(rotation, angle, rotation);

    return rotation;
}

real_point3d * matrix4x3_transform_point(real_matrix4x3 const * matrix, real_point3d const * point, real_point3d * result)
{
    real x = point->x;
    real y = point->y;
    real z = point->z;

    x *= matrix->scale;
    y *= matrix->scale;
    z *= matrix->scale;

    result->x = x * matrix->n[0][0] + y * matrix->n[1][0] + z * matrix->n[2][0] + matrix->position.x;
    result->y = x * matrix->n[0][1] + y * matrix->n[1][1] + z * matrix->n[2][1] + matrix->position.y;
    result->z = x * matrix->n[0][2] + y * matrix->n[1][2] + z * matrix->n[2][2] + matrix->position.z;

    return result;
}

vector3d * matrix4x3_transform_vector(real_matrix4x3 const * matrix, vector3d const * vector, vector3d * result)
{
    real i = vector->i;
    real j = vector->j;
    real k = vector->k;

    if (matrix->scale != 1.0f)
    {
        i *= matrix->scale;
        j *= matrix->scale;
        k *= matrix->scale;
    }

    result->i = i * matrix->n[0][0] + j * matrix->n[1][0] + k * matrix->n[2][0];
    result->j = i * matrix->n[0][1] + j * matrix->n[1][1] + k * matrix->n[2][1];
    result->k = i * matrix->n[0][2] + j * matrix->n[1][2] + k * matrix->n[2][2];

    return result;
}

vector3d * matrix4x3_transform_normal(real_matrix4x3 const * matrix, vector3d const * normal, vector3d * result)
{
    real i = normal->i;
    real j = normal->j;
    real k = normal->k;

    result->i = i * matrix->n[0][0] + j * matrix->n[1][0] + k * matrix->n[2][0];
    result->j = i * matrix->n[0][1] + j * matrix->n[1][1] + k * matrix->n[2][1];
    result->k = i * matrix->n[0][2] + j * matrix->n[1][2] + k * matrix->n[2][2];

    return result;
}

plane3d * matrix4x3_transform_plane(real_matrix4x3 const * matrix, plane3d const * plane, plane3d * result)
{
    matrix4x3_transform_normal(matrix, &plane->n, &result->n);
    result->d = matrix->scale * plane->d + dot_product3d(reinterpret_cast<vector3d const *>(&matrix->position), &result->n);

    return result;
}

real_point3d * matrix4x3_inverse_transform_point(real_matrix4x3 const * matrix, real_point3d const * point, real_point3d * result)
{
    real x = point->x - matrix->position.x;
    real y = point->y - matrix->position.y;
    real z = point->z - matrix->position.z;

    if (matrix->scale != 1.0f)
    {
        real one_over_scale = 1.0f / (matrix->scale >= 0.0f ? MAX(matrix->scale, k_real_epsilon) : (matrix->scale > -k_real_epsilon ? -k_real_epsilon : matrix->scale));

        x *= one_over_scale;
        y *= one_over_scale;
        z *= one_over_scale;
    }

    result->x = x * matrix->n[0][0] + y * matrix->n[0][1] + z * matrix->n[0][2];
    result->y = x * matrix->n[1][0] + y * matrix->n[1][1] + z * matrix->n[1][2];
    result->z = x * matrix->n[2][0] + y * matrix->n[2][1] + z * matrix->n[2][2];

    return result;
}

vector3d * matrix4x3_inverse_transform_vector(real_matrix4x3 const * matrix, vector3d const * vector, vector3d * result)
{
    real i = vector->i;
    real j = vector->j;
    real k = vector->k;

    if (matrix->scale != 1.0f)
    {
        real one_over_scale = 1.0f / (matrix->scale >= 0.0f ? MAX(matrix->scale, k_real_epsilon) : (matrix->scale > -k_real_epsilon ? -k_real_epsilon : matrix->scale));

        i *= one_over_scale;
        j *= one_over_scale;
        k *= one_over_scale;
    }

    result->i = i * matrix->n[0][0] + j * matrix->n[0][1] + k * matrix->n[0][2];
    result->j = i * matrix->n[1][0] + j * matrix->n[1][1] + k * matrix->n[1][2];
    result->k = i * matrix->n[2][0] + j * matrix->n[2][1] + k * matrix->n[2][2];

    return result;
}

vector3d * matrix4x3_inverse_transform_normal(real_matrix4x3 const * matrix, vector3d const * normal, vector3d * result)
{
    real i = normal->i;
    real j = normal->j;
    real k = normal->k;

    result->i = i * matrix->n[0][0] + j * matrix->n[0][1] + k * matrix->n[0][2];
    result->j = i * matrix->n[1][0] + j * matrix->n[1][1] + k * matrix->n[1][2];
    result->k = i * matrix->n[2][0] + j * matrix->n[2][1] + k * matrix->n[2][2];

    return result;
}

plane3d * matrix4x3_inverse_transform_plane(real_matrix4x3 const * matrix, plane3d const * plane, plane3d * result)
{
    result->d = plane->d - dot_product3d(reinterpret_cast<vector3d const *>(&matrix->position), &plane->n);

    if (matrix->scale != 1.0f)
    {
        result->d /= (matrix->scale >= 0.0f ? MAX(matrix->scale, k_real_epsilon) : (matrix->scale > -k_real_epsilon ? -k_real_epsilon : matrix->scale));
    }

    matrix4x3_inverse_transform_normal(matrix, &plane->n, &result->n);

    return result;
}

void matrix4x3_transform_points(real_matrix4x3 const * matrix, long point_count, real_point3d const * const points, real_point3d * const results)
{
    for (long point_index = 0; point_index < point_count; point_index++)
    {
        matrix4x3_transform_point(matrix, &points[point_index], &results[point_index]);
    }
}

void matrix4x3_inverse_transform_points(real_matrix4x3 const * matrix, long point_count, real_point3d const * const points, real_point3d * const results)
{
    for (long point_index = 0; point_index < point_count; point_index++)
    {
        matrix4x3_inverse_transform_point(matrix, &points[point_index], &results[point_index]);
    }
}

void matrix4x3_multiply(real_matrix4x3 const * __restrict a, real_matrix4x3 const * __restrict b, real_matrix4x3 * __restrict result)
{
    matrix4x3_multiply_vmx(a, b, result);
}

static void matrix4x3_multiply_vmx(real_matrix4x3 const * a, real_matrix4x3 const * b, real_matrix4x3 * result)
{
    XMVECTOR first_row2;
    XMVECTOR cur_a_r3_rot;
    XMVECTOR row0_term0;
    XMVECTOR rhs_third;
    XMVECTOR rhs_row1_z;
    XMVECTOR packed_0;
    XMVECTOR partial_3_0;
    XMVECTOR src_b_scale;
    XMVECTOR combined_row1;
    XMVECTOR val_b_row1;
    XMVECTOR b_zero_y;
    XMVECTOR perm_two;
    XMVECTOR b0z;
    XMVECTOR permute_one;
    XMVECTOR tmp_1_1;
    XMVECTOR dst_chunk_1;
    XMVECTOR reg_a_row3;
    XMVECTOR mul_3_2;
    XMVECTOR second_row0;
    XMVECTOR calc_b_row3;
    XMVECTOR row2_t1;
    XMVECTOR prod_row2;
    XMVECTOR v_a_row0;
    XMVECTOR perm_zero;
    XMVECTOR row2_sum0;
    XMVECTOR b3_j;
    XMVECTOR calc_1_0;
    XMVECTOR result_scale;
    XMVECTOR res_vec3;
    XMVECTOR output_2;
    XMVECTOR v_b1y;
    XMVECTOR rhs_row3_x;
    XMVECTOR row3_p1;
    XMVECTOR m_b3z;
    XMVECTOR data_a_scale;
    XMVECTOR b2z;
    XMVECTOR reg_a_row1;
    XMVECTOR x_a_r0_rot;
    XMVECTOR second_0x;
    XMVECTOR x_b1x;
    XMVECTOR partial_0_1;
    XMVECTOR res_zero;
    XMVECTOR rhs_two_x;
    XMVECTOR factor_2y;

    v_a_row0 = __loadunalignedvector(a);
    reg_a_row3 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(a) + 36);
    second_row0 = __loadunalignedvector(b);
    calc_b_row3 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(b) + 36);
    val_b_row1 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(b) + 16);
    rhs_third = __loadunalignedvector(reinterpret_cast<unsigned char const *>(b) + 28);
    x_a_r0_rot = __vpermwi(v_a_row0, VPERMWI_CONST(1, 2, 3, 0));
    reg_a_row1 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(a) + 16);
    first_row2 = __loadunalignedvector(reinterpret_cast<unsigned char const *>(a) + 28);
    cur_a_r3_rot = __vpermwi(reg_a_row3, VPERMWI_CONST(1, 2, 3, 0));

    second_0x = __vspltw(second_row0, 1);
    b_zero_y = __vspltw(second_row0, 2);
    b0z = __vspltw(second_row0, 3);
    x_b1x = __vspltw(val_b_row1, 0);
    v_b1y = __vspltw(val_b_row1, 1);
    rhs_row1_z = __vspltw(val_b_row1, 2);
    rhs_two_x = __vspltw(rhs_third, 0);
    factor_2y = __vspltw(rhs_third, 1);
    b2z = __vspltw(rhs_third, 2);
    rhs_row3_x = __vspltw(calc_b_row3, 1);
    b3_j = __vspltw(calc_b_row3, 2);
    m_b3z = __vspltw(calc_b_row3, 3);
    data_a_scale = __vspltw(v_a_row0, 0);
    src_b_scale = __vspltw(second_row0, 0);

    perm_zero = __lvx(k_matrix_perm_table, 0);
    permute_one = __lvx(k_matrix_perm_table, 16);
    perm_two = __lvx(k_matrix_perm_table, 32);

    row0_term0 = __vmulfp(x_a_r0_rot, second_0x);
    partial_0_1 = __vmaddfp(reg_a_row1, b_zero_y, row0_term0);
    res_zero = __vmaddfp(first_row2, b0z, partial_0_1);

    calc_1_0 = __vmulfp(x_a_r0_rot, x_b1x);
    tmp_1_1 = __vmaddfp(reg_a_row1, v_b1y, calc_1_0);
    combined_row1 = __vmaddfp(first_row2, rhs_row1_z, tmp_1_1);

    row2_sum0 = __vmulfp(x_a_r0_rot, rhs_two_x);
    row2_t1 = __vmaddfp(reg_a_row1, factor_2y, row2_sum0);
    prod_row2 = __vmaddfp(first_row2, b2z, row2_t1);

    partial_3_0 = __vmulfp(x_a_r0_rot, rhs_row3_x);
    row3_p1 = __vmaddfp(reg_a_row1, b3_j, partial_3_0);
    mul_3_2 = __vmaddfp(first_row2, m_b3z, row3_p1);
    res_vec3 = __vmaddfp(mul_3_2, data_a_scale, cur_a_r3_rot);

    result_scale = __vmulfp(data_a_scale, src_b_scale);

    packed_0 = __vperm(res_zero, combined_row1, perm_zero);
    dst_chunk_1 = __vperm(combined_row1, prod_row2, permute_one);
    output_2 = __vperm(prod_row2, res_vec3, perm_two);

    __stvewx(result_scale, result, 0);
    __stvlx(packed_0, result, 4);
    __stvrx(packed_0, reinterpret_cast<unsigned char *>(result) + 4, 16);
    __stvlx(dst_chunk_1, result, 20);
    __stvrx(dst_chunk_1, reinterpret_cast<unsigned char *>(result) + 20, 16);
    __stvlx(output_2, result, 36);
    __stvrx(output_2, reinterpret_cast<unsigned char *>(result) + 36, 16);
}

real matrix3x3_determinant(matrix3x3 const * matrix)
{
    return matrix->n[0][0] * matrix->n[1][1] * matrix->n[2][2] + matrix->n[0][1] * matrix->n[1][2] * matrix->n[2][0] + matrix->n[0][2] * matrix->n[1][0] * matrix->n[2][1] - matrix->n[0][0] * matrix->n[1][2] * matrix->n[2][1] - matrix->n[0][1] * matrix->n[1][0] * matrix->n[2][2] - matrix->n[0][2] * matrix->n[1][1] * matrix->n[2][0];
}

matrix3x3 * matrix3x3_transpose(matrix3x3 const * matrix, matrix3x3 * result)
{
    if (matrix == result)
    {
        real swap;

        swap = matrix->n[0][1];
        result->n[0][1] = matrix->n[1][0];
        result->n[1][0] = swap;
        swap = matrix->n[0][2];
        result->n[0][2] = matrix->n[2][0];
        result->n[2][0] = swap;
        swap = matrix->n[1][2];
        result->n[1][2] = matrix->n[2][1];
        result->n[2][1] = swap;
    }
    else
    {
        result->n[0][0] = matrix->n[0][0];
        result->n[0][1] = matrix->n[1][0];
        result->n[0][2] = matrix->n[2][0];
        result->n[1][0] = matrix->n[0][1];
        result->n[1][1] = matrix->n[1][1];
        result->n[1][2] = matrix->n[2][1];
        result->n[2][0] = matrix->n[0][2];
        result->n[2][1] = matrix->n[1][2];
        result->n[2][2] = matrix->n[2][2];
    }

    return result;
}

matrix3x3 * matrix3x3_inverse(matrix3x3 const * matrix, float determinant, matrix3x3 * result)
{
    matrix3x3 copy;

    if (matrix == result)
    {
        copy = *matrix;
        matrix = &copy;
    }

    assert_valid_real(1764, determinant);

    {
        real oodeterminant = 1.0f / determinant;

        assert_valid_real(1770, oodeterminant);

        short i, j;
        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 3; j++)
            {
                short i1 = static_cast<short>(i < 2 ? i + 1 : 0);
                short i2 = static_cast<short>(i > 0 ? i - 1 : 2);
                short j1 = static_cast<short>(j < 2 ? j + 1 : 0);
                short j2 = static_cast<short>(j > 0 ? j - 1 : 2);

                result->n[j][i] = oodeterminant * (matrix->n[i1][j1] * matrix->n[i2][j2] - matrix->n[i1][j2] * matrix->n[i2][j1]);
            }
        }
    }

    return result;
}

matrix3x3 * matrix3x3_from_forward_and_up(matrix3x3 * matrix, vector3d const * forward, vector3d const * up)
{
    matrix->forward = *forward;
    cross_product3d(up, forward, &matrix->left);
    matrix->up = *up;

    return matrix;
}

matrix3x3 * matrix3x3_from_axis_and_angle(matrix3x3 * matrix, vector3d const * axis, float sine, float cosine)
{
    vector3d axis_squared;
    vector3d axis_sine;

    axis_squared.i = axis->i * axis->i;
    axis_squared.j = axis->j * axis->j;
    axis_squared.k = axis->k * axis->k;
    axis_sine.i = sine * axis->i;
    axis_sine.j = sine * axis->j;
    axis_sine.k = sine * axis->k;

    matrix->n[0][0] = axis_squared.i + cosine * (1.0f - axis_squared.i);
    {
        real temp = axis->i * axis->j * (1.0f - cosine);
        matrix->n[0][1] = temp;
        matrix->n[1][0] = temp;
    }
    matrix->n[1][0] -= axis_sine.k;
    matrix->n[0][1] += axis_sine.k;
    matrix->n[1][1] = axis_squared.j + cosine * (1.0f - axis_squared.j);
    {
        real temp = axis->k * axis->i * (1.0f - cosine);
        matrix->n[0][2] = temp;
        matrix->n[2][0] = temp;
    }
    matrix->n[2][0] += axis_sine.j;
    matrix->n[0][2] -= axis_sine.j;
    matrix->n[2][2] = axis_squared.k + cosine * (1.0f - axis_squared.k);
    {
        real temp = axis->j * axis->k * (1.0f - cosine);
        matrix->n[1][2] = temp;
        matrix->n[2][1] = temp;
    }
    matrix->n[2][1] -= axis_sine.i;
    matrix->n[1][2] += axis_sine.i;

    return matrix;
}

void matrix3x3_from_angles_cpp(matrix3x3 * matrix, float yaw, float pitch, float roll)
{
    real a = cosine(roll);
    real b = sine(roll);
    real c = cosine(pitch);
    real d = sine(pitch);
    real e = cosine(yaw);
    real f = sine(yaw);
    real ae = a * e;
    real af = a * f;
    real be = b * e;
    real bf = b * f;

    matrix->n[0][0] = c * e;
    matrix->n[0][1] = c * f;
    matrix->n[0][2] = d;
    matrix->n[1][0] = -be * d - af;
    matrix->n[1][1] = -bf * d + ae;
    matrix->n[1][2] = b * c;
    matrix->n[2][0] = -ae * d + bf;
    matrix->n[2][1] = -af * d - be;
    matrix->n[2][2] = a * c;
}

void matrix3x3_from_angles(matrix3x3 * matrix, float yaw, float pitch, float roll)
{
    matrix3x3_from_angles_vmx(matrix, yaw, pitch, roll);
}

static void matrix3x3_from_angles_vmx(matrix3x3 * matrix, float yaw, float pitch, float roll)
{
    XMVECTOR lane_12;
    XMVECTOR coeff_21;
    XMVECTOR basis_x;
    XMVECTOR s_pitch;
    XMVECTOR left_y;
    XMVECTOR sign_mask_first;
    XMVECTOR rotation_vector;
    XMVECTOR cos_w;
    XMVECTOR cos_sin_yaw;
    XMVECTOR cos_pitch_sin_pitch;
    XMVECTOR m22;
    XMVECTOR out_10;
    XMVECTOR sc_low;
    XMVECTOR sr_signed;
    XMVECTOR v_20;
    XMVECTOR splat_sr;
    XMVECTOR neg_unit;
    XMVECTOR sin_p_neg;
    XMVECTOR yaw_term_b;
    XMVECTOR forward_y;
    XMVECTOR sines;
    XMVECTOR row2;
    XMVECTOR sign_lanes_b;
    XMVECTOR n02;
    XMVECTOR cs_mix;
    __declspec(align(16)) float input_angles[4];
    XMVECTOR interleaved_high;
    XMVECTOR term_base;
    XMVECTOR t1;
    XMVECTOR row1;
    XMVECTOR c;
    XMVECTOR mat_00;
    XMVECTOR cos_r_masked;
    XMVECTOR x_cos_roll;
    XMVECTOR v_zero;

    input_angles[0] = roll;
    input_angles[1] = pitch;
    input_angles[2] = yaw;
    input_angles[3] = 0.0f;
    rotation_vector = __lvx(input_angles, 0);
    XMVectorSinCos(&sines, &c, static_cast<XMVECTOR>(rotation_vector));

    interleaved_high = __vmrghw(c, sines);
    cos_sin_yaw = __vmrglw(c, sines);
    x_cos_roll = __vspltw(c, 0);
    splat_sr = __vspltw(sines, 0);
    s_pitch = __vspltw(sines, 1);
    cos_pitch_sin_pitch = __vmrglw(interleaved_high, interleaved_high);
    sc_low = __vmrglw(sines, c);

    cs_mix = __vor(cos_sin_yaw, cos_sin_yaw);
    cs_mix = __vrlimi(cs_mix, interleaved_high, 3, 0);

    cos_w = __vspltw(c, 3);
    v_zero = __vspltw(sines, 3);
    neg_unit = __vsubfp(v_zero, cos_w);

    sin_p_neg = __vmulfp(s_pitch, neg_unit);
    sin_p_neg = __vrlimi(sin_p_neg, cos_w, 3, 0);

    sign_mask_first = __vor(neg_unit, neg_unit);
    sign_mask_first = __vrlimi(sign_mask_first, cos_w, 7, 0);
    sign_lanes_b = __vmrglw(cos_w, neg_unit);

    cos_r_masked = __vmulfp(x_cos_roll, sign_mask_first);
    sr_signed = __vmulfp(splat_sr, sign_lanes_b);

    basis_x = __vmulfp(cos_pitch_sin_pitch, cos_sin_yaw);
    term_base = __vmulfp(cs_mix, sin_p_neg);
    t1 = __vmulfp(cos_r_masked, sc_low);
    row1 = __vmaddfp(splat_sr, term_base, t1);
    yaw_term_b = __vmulfp(sr_signed, sc_low);
    row2 = __vmaddfp(x_cos_roll, term_base, yaw_term_b);

    mat_00 = __vspltw(basis_x, 0);
    forward_y = __vspltw(basis_x, 1);
    n02 = __vspltw(basis_x, 2);
    out_10 = __vspltw(row1, 0);
    left_y = __vspltw(row1, 1);
    lane_12 = __vspltw(row1, 2);
    v_20 = __vspltw(row2, 0);
    coeff_21 = __vspltw(row2, 1);
    m22 = __vspltw(row2, 2);

    __stvewx(mat_00, matrix, 0);
    __stvewx(forward_y, matrix, 4);
    __stvewx(n02, matrix, 8);
    __stvewx(out_10, matrix, 12);
    __stvewx(left_y, matrix, 16);
    __stvewx(lane_12, matrix, 20);
    __stvewx(v_20, matrix, 24);
    __stvewx(coeff_21, matrix, 28);
    __stvewx(m22, matrix, 32);
}

matrix3x3 * matrix3x3_multiply(matrix3x3 const * a, matrix3x3 const * b, matrix3x3 * result)
{
    matrix3x3 copy;

    if (a == result)
    {
        copy = *a;
        a = &copy;
    }

    if (b == result)
    {
        copy = *b;
        b = &copy;
    }

    result->n[0][0] = a->n[0][0] * b->n[0][0] + a->n[1][0] * b->n[0][1] + a->n[2][0] * b->n[0][2];
    result->n[0][1] = a->n[0][1] * b->n[0][0] + a->n[1][1] * b->n[0][1] + a->n[2][1] * b->n[0][2];
    result->n[0][2] = a->n[0][2] * b->n[0][0] + a->n[1][2] * b->n[0][1] + a->n[2][2] * b->n[0][2];
    result->n[1][0] = a->n[0][0] * b->n[1][0] + a->n[1][0] * b->n[1][1] + a->n[2][0] * b->n[1][2];
    result->n[1][1] = a->n[0][1] * b->n[1][0] + a->n[1][1] * b->n[1][1] + a->n[2][1] * b->n[1][2];
    result->n[1][2] = a->n[0][2] * b->n[1][0] + a->n[1][2] * b->n[1][1] + a->n[2][2] * b->n[1][2];
    result->n[2][0] = a->n[0][0] * b->n[2][0] + a->n[1][0] * b->n[2][1] + a->n[2][0] * b->n[2][2];
    result->n[2][1] = a->n[0][1] * b->n[2][0] + a->n[1][1] * b->n[2][1] + a->n[2][1] * b->n[2][2];
    result->n[2][2] = a->n[0][2] * b->n[2][0] + a->n[1][2] * b->n[2][1] + a->n[2][2] * b->n[2][2];

    return result;
}

vector3d * matrix3x3_transform_vector(matrix3x3 const * matrix, vector3d const * vector, vector3d * result)
{
    vector3d copy;

    if (vector == result)
    {
        copy = *vector;
        vector = &copy;
    }

    result->i = vector->i * matrix->n[0][0] + vector->j * matrix->n[1][0] + vector->k * matrix->n[2][0];
    result->j = vector->i * matrix->n[0][1] + vector->j * matrix->n[1][1] + vector->k * matrix->n[2][1];
    result->k = vector->i * matrix->n[0][2] + vector->j * matrix->n[1][2] + vector->k * matrix->n[2][2];

    return result;
}

vector3d * matrix3x3_inverse_transform_vector(matrix3x3 const * matrix, vector3d const * vector, vector3d * result)
{
    vector3d copy;

    if (vector == result)
    {
        copy = *vector;
        vector = &copy;
    }

    result->i = vector->i * matrix->n[0][0] + vector->j * matrix->n[0][1] + vector->k * matrix->n[0][2];
    result->j = vector->i * matrix->n[1][0] + vector->j * matrix->n[1][1] + vector->k * matrix->n[1][2];
    result->k = vector->i * matrix->n[2][0] + vector->j * matrix->n[2][1] + vector->k * matrix->n[2][2];

    return result;
}

bool linear_equation_solve_3x3(double const (* const a)[3], double const * const b, double * const x)
{
    long row_index;
    long x_pivot;
    long y_pivot;
    long reduce_indices[2];
    double x_pivot_row[4];
    double y_pivot_row[3];
    double final_row[2];
    double reduced_rows[2][3];

    if (abs(a[1][0]) > abs(a[2][0]))
    {
        if (abs(a[0][0]) > abs(a[1][0]))
        {
            x_pivot = 0;
            reduce_indices[0] = 1;
            reduce_indices[1] = 2;
        }
        else
        {
            x_pivot = 1;
            reduce_indices[0] = 0;
            reduce_indices[1] = 2;
        }
    }
    else
    {
        if (abs(a[0][0]) > abs(a[2][0]))
        {
            x_pivot = 0;
            reduce_indices[0] = 1;
            reduce_indices[1] = 2;
        }
        else
        {
            x_pivot = 2;
            reduce_indices[0] = 0;
            reduce_indices[1] = 1;
        }
    }
    if (abs(a[x_pivot][0]) < k_real_epsilon)
    {
        return false;
    }
    x_pivot_row[0] = a[x_pivot][0];
    x_pivot_row[1] = a[x_pivot][1] / x_pivot_row[0];
    x_pivot_row[2] = a[x_pivot][2] / x_pivot_row[0];
    x_pivot_row[3] = b[x_pivot] / x_pivot_row[0];
    for (row_index = 0; row_index < 2; row_index++)
    {
        long row = reduce_indices[row_index];
        double multiplier = -a[row][0];
        reduced_rows[row_index][0] = a[row][1] + multiplier * x_pivot_row[1];
        reduced_rows[row_index][1] = a[row][2] + multiplier * x_pivot_row[2];
        reduced_rows[row_index][2] = b[row] + multiplier * x_pivot_row[3];
    }
    y_pivot = abs(reduced_rows[1][0]) > abs(reduced_rows[0][0]);
    if (abs(reduced_rows[y_pivot][0]) < k_real_epsilon)
    {
        return false;
    }
    y_pivot_row[0] = reduced_rows[y_pivot][0];
    y_pivot_row[1] = reduced_rows[y_pivot][1] / y_pivot_row[0];
    y_pivot_row[2] = reduced_rows[y_pivot][2] / y_pivot_row[0];
    {
        double multiplier = -reduced_rows[y_pivot == 0][0];
        final_row[0] = reduced_rows[y_pivot == 0][1] + multiplier * y_pivot_row[1];
        final_row[1] = reduced_rows[y_pivot == 0][2] + multiplier * y_pivot_row[2];
    }
    if (abs(final_row[0]) < k_real_epsilon)
    {
        return false;
    }
    x[2] = final_row[1] / final_row[0];
    x[1] = y_pivot_row[2] - y_pivot_row[1] * x[2];
    x[0] = x_pivot_row[3] - x_pivot_row[2] * x[2] - x_pivot_row[1] * x[1];
    {
        double x_prime[3];
        real_vector3d solution_error;
        x_prime[0] = a[0][0] * x[0] + a[0][1] * x[1] + a[0][2] * x[2];
        x_prime[1] = a[1][0] * x[0] + a[1][1] * x[1] + a[1][2] * x[2];
        x_prime[2] = a[2][0] * x[0] + a[2][1] * x[1] + a[2][2] * x[2];
        solution_error.n[0] = static_cast<float>(x_prime[0] - b[0]);
        solution_error.n[1] = static_cast<float>(x_prime[1] - b[1]);
        solution_error.n[2] = static_cast<float>(x_prime[2] - b[2]);
        assert_tag_debug_untracked_jul_11_2011(2183, magnitude3d(&solution_error) < k_real_epsilon);
    }
    return true;
}

bool linear_equation_solve_4x4(double const (* const a)[4], double const * const b, double * const x)
{
    long row_index;
    long x_pivot;
    long y_pivot;
    long z_pivot;
    double x_pivot_row[5];
    double y_pivot_row[4];
    double z_pivot_row[3];
    double final_row[2];
    long y_reduced_indices[3];
    long z_reduced_indices[2];
    double y_reduced_rows[3][4];
    double z_reduced_rows[2][3];

    {
        double pivot_magnitude = 0.0;
        x_pivot = NONE;
        for (row_index = 0; row_index < 4; row_index++)
        {
            double magnitude = abs(a[row_index][0]);
            if (magnitude > pivot_magnitude)
            {
                pivot_magnitude = magnitude;
                x_pivot = row_index;
            }
        }
        if (pivot_magnitude < k_real_epsilon)
        {
            return false;
        }
        else
        {
            for (row_index = 0; row_index < 3; row_index++)
            {
                y_reduced_indices[row_index] = (x_pivot + row_index + 1) % 4;
            }
        }
    }
    x_pivot_row[0] = a[x_pivot][0];
    x_pivot_row[1] = a[x_pivot][1] / x_pivot_row[0];
    x_pivot_row[2] = a[x_pivot][2] / x_pivot_row[0];
    x_pivot_row[3] = a[x_pivot][3] / x_pivot_row[0];
    x_pivot_row[4] = b[x_pivot] / x_pivot_row[0];
    for (row_index = 0; row_index < 3; row_index++)
    {
        long row = y_reduced_indices[row_index];
        double multiplier = -a[row][0];
        y_reduced_rows[row_index][0] = a[row][1] + multiplier * x_pivot_row[1];
        y_reduced_rows[row_index][1] = a[row][2] + multiplier * x_pivot_row[2];
        y_reduced_rows[row_index][2] = a[row][3] + multiplier * x_pivot_row[3];
        y_reduced_rows[row_index][3] = b[row] + multiplier * x_pivot_row[4];
    }
    {
        double pivot_magnitude = 0.0;
        y_pivot = NONE;
        for (row_index = 0; row_index < 3; row_index++)
        {
            double magnitude = abs(y_reduced_rows[row_index][0]);
            if (magnitude > pivot_magnitude)
            {
                pivot_magnitude = magnitude;
                y_pivot = row_index;
            }
        }
        if (pivot_magnitude < k_real_epsilon)
        {
            return false;
        }
        else
        {
            for (row_index = 0; row_index < 2; row_index++)
            {
                z_reduced_indices[row_index] = (y_pivot + row_index + 1) % 3;
            }
        }
    }
    y_pivot_row[0] = y_reduced_rows[y_pivot][0];
    y_pivot_row[1] = y_reduced_rows[y_pivot][1] / y_pivot_row[0];
    y_pivot_row[2] = y_reduced_rows[y_pivot][2] / y_pivot_row[0];
    y_pivot_row[3] = y_reduced_rows[y_pivot][3] / y_pivot_row[0];
    for (row_index = 0; row_index < 2; row_index++)
    {
        long row = z_reduced_indices[row_index];
        double multiplier = -y_reduced_rows[row][0];
        z_reduced_rows[row_index][0] = y_reduced_rows[row][1] + multiplier * y_pivot_row[1];
        z_reduced_rows[row_index][1] = y_reduced_rows[row][2] + multiplier * y_pivot_row[2];
        z_reduced_rows[row_index][2] = y_reduced_rows[row][3] + multiplier * y_pivot_row[3];
    }
    z_pivot = abs(z_reduced_rows[1][0]) > abs(z_reduced_rows[0][0]);
    if (abs(z_reduced_rows[z_pivot][0]) < k_real_epsilon)
    {
        return false;
    }
    z_pivot_row[0] = z_reduced_rows[z_pivot][0];
    z_pivot_row[1] = z_reduced_rows[z_pivot][1] / z_pivot_row[0];
    z_pivot_row[2] = z_reduced_rows[z_pivot][2] / z_pivot_row[0];
    {
        double multiplier = -z_reduced_rows[z_pivot == 0][0];
        final_row[0] = z_reduced_rows[z_pivot == 0][1] + multiplier * z_pivot_row[1];
        final_row[1] = z_reduced_rows[z_pivot == 0][2] + multiplier * z_pivot_row[2];
    }
    if (abs(final_row[0]) < k_real_epsilon)
    {
        return false;
    }
    x[3] = final_row[1] / final_row[0];
    x[2] = z_pivot_row[2] - z_pivot_row[1] * x[3];
    x[1] = y_pivot_row[3] - y_pivot_row[2] * x[3] - y_pivot_row[1] * x[2];
    x[0] = x_pivot_row[4] - x_pivot_row[3] * x[3] - x_pivot_row[2] * x[2] - x_pivot_row[1] * x[1];
    {
        double x_prime[4];
        real_vector4d solution_error;
        x_prime[0] = a[0][0] * x[0] + a[0][1] * x[1] + a[0][2] * x[2] + a[0][3] * x[3];
        x_prime[1] = a[1][0] * x[0] + a[1][1] * x[1] + a[1][2] * x[2] + a[1][3] * x[3];
        x_prime[2] = a[2][0] * x[0] + a[2][1] * x[1] + a[2][2] * x[2] + a[2][3] * x[3];
        x_prime[3] = a[3][0] * x[0] + a[3][1] * x[1] + a[3][2] * x[2] + a[3][3] * x[3];
        solution_error.i = static_cast<float>(x_prime[0] - b[0]);
        solution_error.j = static_cast<float>(x_prime[1] - b[1]);
        solution_error.k = static_cast<float>(x_prime[2] - b[2]);
        solution_error.l = static_cast<float>(x_prime[3] - b[3]);
        assert_tag_debug_untracked_jul_11_2011(2360, magnitude4d(&solution_error) < k_real_epsilon);
    }
    return true;
}

float magnitude_squared4d(union vector4d const * v)
{
    return v->i * v->i + v->j * v->j + v->k * v->k + v->l * v->l;
}

float magnitude4d(union vector4d const * v)
{
    return square_root(magnitude_squared4d(v));
}
