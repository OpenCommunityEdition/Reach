/* ---------- headers */

#include <math.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\color_math.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_shaders.h"

/* ---------- constants */

static float const k_red_luminance = 0.212656f;
static float const k_green_luminance = 0.715158f;
static float const k_blue_luminance = 0.0721856f;

/* ---------- globals */

c_hue_saturation_control c_hue_saturation_control::x_default = { 0.0f, 1.0f, 1.0f, 1.0f, 1.0f };
c_hue_saturation_control c_hue_saturation_control::x_exposed_to_hs = c_hue_saturation_control::x_default;
static float g_contrast_scale = 4.0f;

/* ---------- public code */

void build_saturation_matrix(float saturation, XMMATRIX * matrix)
{
    float a = (1.0 - saturation) * k_red_luminance + saturation;
    float b = (1.0 - saturation) * k_red_luminance;
    float c = (1.0 - saturation) * k_red_luminance;
    float d = (1.0 - saturation) * k_green_luminance;
    float e = (1.0 - saturation) * k_green_luminance + saturation;
    float f = (1.0 - saturation) * k_green_luminance;
    float g = (1.0 - saturation) * k_blue_luminance;
    float h = (1.0 - saturation) * k_blue_luminance;
    float i = (1.0 - saturation) * k_blue_luminance + saturation;

    matrix->_11 = a;
    matrix->_12 = b;
    matrix->_13 = c;
    matrix->_14 = 0.0f;
    matrix->_21 = d;
    matrix->_22 = e;
    matrix->_23 = f;
    matrix->_24 = 0.0f;
    matrix->_31 = g;
    matrix->_32 = h;
    matrix->_33 = i;
    matrix->_34 = 0.0f;
    matrix->_41 = 0.0f;
    matrix->_42 = 0.0f;
    matrix->_43 = 0.0f;
    matrix->_44 = 1.0f;
}

void xrotatemat(XMMATRIX * matrix, float sine, float cosine)
{
    matrix->_11 = 1.0f;
    matrix->_12 = 0.0f;
    matrix->_13 = 0.0f;
    matrix->_14 = 0.0f;
    matrix->_21 = 0.0f;
    matrix->_22 = cosine;
    matrix->_23 = sine;
    matrix->_24 = 0.0f;
    matrix->_31 = 0.0f;
    matrix->_32 = -sine;
    matrix->_33 = cosine;
    matrix->_34 = 0.0f;
    matrix->_41 = 0.0f;
    matrix->_42 = 0.0f;
    matrix->_43 = 0.0f;
    matrix->_44 = 1.0f;
}

void yrotatemat(XMMATRIX * matrix, float sine, float cosine)
{
    matrix->_11 = cosine;
    matrix->_12 = 0.0f;
    matrix->_13 = -sine;
    matrix->_14 = 0.0f;
    matrix->_21 = 0.0f;
    matrix->_22 = 1.0f;
    matrix->_23 = 0.0f;
    matrix->_24 = 0.0f;
    matrix->_31 = sine;
    matrix->_32 = 0.0f;
    matrix->_33 = cosine;
    matrix->_34 = 0.0f;
    matrix->_41 = 0.0f;
    matrix->_42 = 0.0f;
    matrix->_43 = 0.0f;
    matrix->_44 = 1.0f;
}

void zrotatemat(XMMATRIX * matrix, float sine, float cosine)
{
    matrix->_11 = cosine;
    matrix->_12 = sine;
    matrix->_13 = 0.0f;
    matrix->_14 = 0.0f;
    matrix->_21 = -sine;
    matrix->_22 = cosine;
    matrix->_23 = 0.0f;
    matrix->_24 = 0.0f;
    matrix->_31 = 0.0f;
    matrix->_32 = 0.0f;
    matrix->_33 = 1.0f;
    matrix->_34 = 0.0f;
    matrix->_41 = 0.0f;
    matrix->_42 = 0.0f;
    matrix->_43 = 0.0f;
    matrix->_44 = 1.0f;
}

void zshearmat(XMMATRIX * matrix, float x, float y)
{
    matrix->_11 = 1.0f;
    matrix->_12 = 0.0f;
    matrix->_13 = x;
    matrix->_14 = 0.0f;
    matrix->_21 = 0.0f;
    matrix->_22 = 1.0f;
    matrix->_23 = y;
    matrix->_24 = 0.0f;
    matrix->_31 = 0.0f;
    matrix->_32 = 0.0f;
    matrix->_33 = 1.0f;
    matrix->_34 = 0.0f;
    matrix->_41 = 0.0f;
    matrix->_42 = 0.0f;
    matrix->_43 = 0.0f;
    matrix->_44 = 1.0f;
}

void xformpnt(XMMATRIX const * matrix, float x, float y, float z, float * tx, float * ty, float * tz)
{
    *tx = x * matrix->_11 + y * matrix->_21 + z * matrix->_31 + matrix->_41;
    *ty = x * matrix->_12 + y * matrix->_22 + z * matrix->_32 + matrix->_42;
    *tz = x * matrix->_13 + y * matrix->_23 + z * matrix->_33 + matrix->_43;
}

void build_hue_matrix(float angle, XMMATRIX * matrix)
{
    XMMATRIX temp;
    XMMATRIX mmat;

    // Align the gray axis with Z, then shear the luminance plane to horizontal.
    float mag = sqrtf(2.0f);
    float xrs = 1.0 / mag;
    float xrc = 1.0 / mag;
    xrotatemat(&mmat, xrs, xrc);

    mag = sqrt(3.0);
    float yrs = -1.0 / mag;
    float yrc = sqrt(2.0) / mag;
    yrotatemat(&temp, yrs, yrc);
    mmat = safe_xmmatrix_multiply(mmat, temp);

    float lx, ly, lz;
    xformpnt(&mmat, k_red_luminance, k_green_luminance, k_blue_luminance, &lx, &ly, &lz);
    float zshear_x = lx / lz;
    float zsy = ly / lz;
    zshearmat(&temp, zshear_x, zsy);
    mmat = safe_xmmatrix_multiply(mmat, temp);

    float zrs = sin(angle * XM_PI / 180.0f);
    float zrc = cos(angle * XM_PI / 180.0f);
    zrotatemat(&temp, zrs, zrc);
    mmat = safe_xmmatrix_multiply(mmat, temp);

    // Undo the shear and the two axis rotations.
    zshearmat(&temp, -zshear_x, -zsy);
    mmat = safe_xmmatrix_multiply(mmat, temp);
    yrotatemat(&temp, -yrs, yrc);
    mmat = safe_xmmatrix_multiply(mmat, temp);
    xrotatemat(&temp, -xrs, xrc);
    mmat = safe_xmmatrix_multiply(mmat, temp);
    *matrix = mmat;
}

void c_hue_saturation_control::reset()
{
    m_hue = 0.0f;
    m_saturation = 1.0f;
    m_red = 1.0f;
    m_green = 1.0f;
    m_blue = 1.0f;
}

void render_postprocess_reset_color_tweaking()
{
    c_hue_saturation_control::x_exposed_to_hs.reset();
}

void c_hue_saturation_control::set_hue_saturaton_and_color_filters(
    float hue_rotation,
    float saturation,
    float contrast,
    real_linear_rgb_color * color_filter,
    real_linear_rgb_color * color_floor)
{
    float hue = fmod(m_hue + hue_rotation, 360.0f);
    if (hue < 0.0f)
        hue += 360.0f;

    float total_saturation = PIN(m_saturation + saturation, -10.0f, 10.0f);
    float filter_red = PIN(m_red, 0.0f, 1.0f) * color_filter->red;
    float green_filter = PIN(m_green, 0.0f, 1.0f) * color_filter->green;
    float blue_filter = PIN(m_blue, 0.0f, 1.0f) * color_filter->blue;
    contrast *= contrast;

    XMMATRIX hue_matrix;
    XMMATRIX saturation_matrix;
    XMMATRIX color_filter_matrix;
    XMMATRIX transform;

    color_filter_matrix = XMMatrixIdentity();
    color_filter_matrix._11 = sqrt(filter_red) * (1.0f + g_contrast_scale * contrast);
    color_filter_matrix._22 = sqrt(green_filter) * (1.0f + g_contrast_scale * contrast);
    color_filter_matrix._33 = sqrt(blue_filter) * (1.0f + g_contrast_scale * contrast);
    color_filter_matrix._41 = -color_floor->red - contrast;
    color_filter_matrix._42 = -color_floor->green - contrast;
    color_filter_matrix._43 = -color_floor->blue - contrast;

    build_hue_matrix(hue, &hue_matrix);
    build_saturation_matrix(total_saturation, &saturation_matrix);
    transform = saturation_matrix * color_filter_matrix * hue_matrix;
    transform = safe_xmmatrix_transpose(transform);
    c_rasterizer_shaders::set_pixel_shader_constant(129, 3, reinterpret_cast<vector4d const *>(&transform));
}

XMMATRIX safe_xmmatrix_multiply(XMMATRIX const & matrix_a, XMMATRIX const & matrix_b)
{
    XMMATRIX result;
    result = XMMatrixMultiply(matrix_a, matrix_b);
    return result;
}

XMMATRIX safe_xmmatrix_transpose(XMMATRIX const & matrix)
{
    XMMATRIX result;
    result = XMMatrixTranspose(matrix);
    return result;
}
