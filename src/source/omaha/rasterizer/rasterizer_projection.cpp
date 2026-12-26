/* ---------- headers */

#define XMASSERT(Expression) ((void)((Expression) || (XMAssert(#Expression, "C:\\SD\\Reach\\Publishing\\Main\\external_libraries\\xdk\\include\\xbox\\xnamathmatrix.inl", __LINE__), 0)))

#include <xtl.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_projection.h"

/* ---------- constants */

XMMATRIX const s_rasterizer_projection::projective_to_texture(
    0.5f, 0.0f, 0.0f, 0.0f,
    0.0f, -0.5f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.0f, 1.0f);

XMMATRIX const s_rasterizer_projection::texture_to_projective(
    2.0f, 0.0f, 0.0f, 0.0f,
    0.0f, -2.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    -1.0f, 1.0f, 0.0f, 1.0f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

XMMATRIX s_rasterizer_projection::get_texture_to_camera(void) const
{
    return safe_xmmatrix_multiply(texture_to_projective, m_projective_to_camera);
}

XMMATRIX s_rasterizer_projection::get_camera_to_texture(void) const
{
    return safe_xmmatrix_multiply(m_camera_to_projective, projective_to_texture);
}

XMMATRIX s_rasterizer_projection::get_camera_to_pixel(void) const
{
    return safe_xmmatrix_multiply(m_camera_to_projective, m_shifted_to_pixel);
}

XMMATRIX s_rasterizer_projection::get_world_to_texture(void) const
{
    return safe_xmmatrix_multiply(m_world_to_projective, projective_to_texture);
}

XMMATRIX s_rasterizer_projection::get_texture_to_world(void) const
{
    return safe_xmmatrix_multiply(texture_to_projective, m_projective_to_world);
}

XMMATRIX s_rasterizer_projection::get_shifted_to_world(void) const
{
    XMVECTOR determinant;
    XMMATRIX result;
    result = XMMatrixInverse(&determinant, m_world_to_shifted);
    return result;
}

XMMATRIX s_rasterizer_projection::get_world_to_pixel(void) const
{
    return safe_xmmatrix_multiply(m_world_to_shifted, m_projective_to_world);
}

XMMATRIX s_rasterizer_projection::get_projective_to_pixel(void) const
{
    return safe_xmmatrix_multiply(m_projective_to_shifted, m_shifted_to_pixel);
}

XMMATRIX s_rasterizer_projection::get_pixel_to_camera(void) const
{
    return safe_xmmatrix_multiply(m_pixel_to_world, m_world_to_camera);
}

XMMATRIX s_rasterizer_projection::get_pixel_to_world_relative_to(real_point3d const * reference_point) const
{
    XMMATRIX result = safe_xmmatrix_multiply(m_pixel_to_world, XMMatrixTranslation(-reference_point->x, -reference_point->y, -reference_point->z));
    return result;
}

XMMATRIX s_rasterizer_projection::get_projective_to_world_relative_to(real_point3d const * reference_point) const
{
    XMMATRIX result = safe_xmmatrix_multiply(m_projective_to_world, XMMatrixTranslation(-reference_point->x, -reference_point->y, -reference_point->z));
    return result;
}

void s_rasterizer_projection::build(
    real_matrix4x3 const * world_to_camera,
    float const (*const projection_matrix)[4],
    short_rectangle2d const * render_pixel_bounds,
    vector2d const * projection_offset)
{
    assert_decomp(
        (render_pixel_bounds->x0 == 0) && (render_pixel_bounds->y0 == 0),
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_projection.cpp",
        106);

    real width = static_cast<real>(render_pixel_bounds->x1 - render_pixel_bounds->x0);
    real height = static_cast<real>(render_pixel_bounds->y1 - render_pixel_bounds->y0);

    m_world_to_camera.m[0][0] = world_to_camera->forward.i;
    m_world_to_camera.m[0][1] = world_to_camera->forward.j;
    m_world_to_camera.m[0][2] = world_to_camera->forward.k;
    m_world_to_camera.m[0][3] = 0.0f;
    m_world_to_camera.m[1][0] = world_to_camera->left.i;
    m_world_to_camera.m[1][1] = world_to_camera->left.j;
    m_world_to_camera.m[1][2] = world_to_camera->left.k;
    m_world_to_camera.m[1][3] = 0.0f;
    m_world_to_camera.m[2][0] = world_to_camera->up.i;
    m_world_to_camera.m[2][1] = world_to_camera->up.j;
    m_world_to_camera.m[2][2] = world_to_camera->up.k;
    m_world_to_camera.m[2][3] = 0.0f;
    m_world_to_camera.m[3][0] = world_to_camera->position.x;
    m_world_to_camera.m[3][1] = world_to_camera->position.y;
    m_world_to_camera.m[3][2] = world_to_camera->position.z;
    m_world_to_camera.m[3][3] = 1.0f;

    memcpy(&m_camera_to_projective, projection_matrix, sizeof(m_camera_to_projective));

    m_projective_to_shifted = XMMatrixTranslation(
        (projection_offset->i * 2.0f) / width,
        (projection_offset->j * 2.0f) / height,
        0.0f);

    {
        XMVECTOR determinant;
        m_camera_to_world = XMMatrixInverse(&determinant, m_world_to_camera);
    }

    {
        XMVECTOR determinant;
        m_projective_to_camera = XMMatrixInverse(&determinant, m_camera_to_projective);
    }

    m_world_to_projective = safe_xmmatrix_multiply(m_world_to_camera, m_camera_to_projective);

    {
        XMVECTOR determinant;
        m_projective_to_world = XMMatrixInverse(&determinant, m_world_to_projective);
    }

    m_world_to_shifted = safe_xmmatrix_multiply(m_world_to_projective, m_projective_to_shifted);

    m_shifted_to_pixel = safe_xmmatrix_multiply(
        XMMatrixScaling(0.5f * width, -0.5f * height, 1.0f),
        XMMatrixTranslation(0.5f * width, 0.5f * height, 0.0f));

    m_pixel_to_shifted = safe_xmmatrix_multiply(
        XMMatrixScaling(2.0f / width, -2.0f / height, 1.0f),
        XMMatrixTranslation(-1.0f, 1.0f, 0.0f));

    m_pixel_to_world = safe_xmmatrix_multiply(m_pixel_to_shifted, get_shifted_to_world());

    m_valid = true;
}

/* ---------- private code */
