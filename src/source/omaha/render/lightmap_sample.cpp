/* ---------- headers */

#include <math.h>
#include <float.h>
#include <string.h>

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\lightmap_sample.cpp"

#include "omaha\render\lightmap_sample.h"
#include "omaha\math\spherical_harmonics.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- prototypes */

extern void real_math_disable_fpu_exceptions(void);
extern void real_math_recover_fpu_exceptions(void);
extern rgb_color * scale_real_rgb_color(rgb_color const * color, float scale, rgb_color * result);
inline rgb_color * add_real_rgb_colors(rgb_color const * a, rgb_color const * b, rgb_color * result);

/* ---------- globals */

extern rgb_color const * global_real_rgb_black;

static float const ZH_per_band_constant[3] =
{
    sqrt(4.0f * k_pi),
    sqrt(4.0f * k_pi / 3.0f),
    sqrt(4.0f * k_pi / 5.0f)
};

static float const vmf_eval_coeff[3] =
{
    0.5f / sqrtf(k_pi) * ZH_per_band_constant[0],
    sqrtf(3.0f / k_pi) * ZH_per_band_constant[1] / 2.0f,
    sqrtf(5.0f / k_pi) * ZH_per_band_constant[2] / 2.0f
};

/* ---------- public code */

float decompressed_normalized_bandwidth(float y)
{
    y = __min(__max(y, 0.0f), 1.0f);
    assert_tag_debug_untracked_jul_11_2011(22, y<=1);
    assert_tag_debug_untracked_jul_11_2011(23, y>=0);
    float k = 55.3843117f * pow(56.9768753f - y * 56.0f, -0.93375814f) - 0.814276755f;
    return k;
}

float coth(float k)
{
    float denominator = exp(k * 2.0f) - 1.0f;
    if (_finite(denominator))
    {
        if (fabs(denominator) > 1.0e-15f)
            return (exp(k * 2.0f) + 1.0f) / denominator;
        else
            return FLT_MAX;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(43, k>10);
        return 1.0f;
    }
}

void eval_vmf(float k, float CZH[3])
{
    float coth_k = coth(k);
    CZH[0] = vmf_eval_coeff[0];
    if (coth_k != FLT_MAX)
    {
        CZH[1] = vmf_eval_coeff[1] * (coth_k * k - 1.0f) / k;
        CZH[2] = vmf_eval_coeff[2] * (3.0f + k * k - 3.0f * k * coth_k) / (k * k);
    }
    else
    {
        CZH[1] = CZH[2] = 0.0f;
    }

    assert_tag_debug_untracked_jul_11_2011(75, _finite(CZH[0]));
    assert_tag_debug_untracked_jul_11_2011(76, _finite(CZH[1]));
    assert_tag_debug_untracked_jul_11_2011(77, _finite(CZH[2]));

    CZH[2] = __min(CZH[2], CZH[0]);
    CZH[1] = __min(CZH[1], CZH[0]);
}

void s_vmf_light::clear(void)
{
    direction = *global_up3d;
    analytical_mask = 0.0f;
    color = *global_real_rgb_black;
    normalized_bandwidth = 0.0f;
}

void s_dual_vmf_basis::clear(void)
{
    lights[0].clear();
    lights[1].clear();
}

void s_analytical_light::clear(void)
{
    direction = *global_up3d;
    color = *global_real_rgb_black;
    is_directional_light = true;
    unique_id = 0;
}

void s_lightmap_sample::clear(void)
{
    m_dual_vmf.clear();
    m_analytical_light.clear();
    m_secondary_analytical_light.clear();
}

float s_lightmap_sample::get_intensity(bool include_analytical_light) const
{
    rgb_color ambient;
    convert_to_ambient(&ambient, include_analytical_light);
    return ambient.red * 0.30f + ambient.green * 0.59f + ambient.blue * 0.11f;
}

void s_lightmap_sample::get_bright_direction(vector3d * direction) const
{
    *direction = m_analytical_light.direction;
}

void s_lightmap_sample::get_bright_color(rgb_color * color) const
{
    float mask_squared = m_dual_vmf.lights[1].analytical_mask * m_dual_vmf.lights[1].analytical_mask;
    float bandwidth = m_dual_vmf.lights[0].normalized_bandwidth;
    static float const k_scale = 1.0f / k_pi;
    color->red = k_scale * (m_dual_vmf.lights[0].color.red * bandwidth + m_dual_vmf.lights[1].color.red + mask_squared * m_analytical_light.color.red);
    color->green = k_scale * (m_dual_vmf.lights[0].color.green * bandwidth + m_dual_vmf.lights[1].color.green + mask_squared * m_analytical_light.color.green);
    color->blue = k_scale * (m_dual_vmf.lights[0].color.blue * bandwidth + m_dual_vmf.lights[1].color.blue + mask_squared * m_analytical_light.color.blue);
}

void s_lightmap_sample::get_dark_color(rgb_color * color) const
{
    static float const k_scale = 1.0f / k_pi;
    float weight = 1.0f - m_dual_vmf.lights[0].normalized_bandwidth;
    color->red = k_scale * (m_dual_vmf.lights[1].color.red + m_dual_vmf.lights[0].color.red * weight);
    color->green = k_scale * (m_dual_vmf.lights[1].color.green + m_dual_vmf.lights[0].color.green * weight);
    color->blue = k_scale * (m_dual_vmf.lights[1].color.blue + m_dual_vmf.lights[0].color.blue * weight);
}

void s_lightmap_sample::convert_to_ambient(rgb_color * color, bool include_analytical_light) const
{
    float mask = include_analytical_light ? m_dual_vmf.lights[1].analytical_mask : 0.0f;
    static float const k_scale = 0.5f / k_pi;
    color->red = k_scale * (m_dual_vmf.lights[0].color.red + m_dual_vmf.lights[1].color.red + mask * m_analytical_light.color.red);
    color->green = k_scale * (m_dual_vmf.lights[0].color.green + m_dual_vmf.lights[1].color.green + mask * m_analytical_light.color.green);
    color->blue = k_scale * (m_dual_vmf.lights[0].color.blue + m_dual_vmf.lights[1].color.blue + mask * m_analytical_light.color.blue);
}

void s_lightmap_sample::adjust_contrast(float maximum_contrast, bool include_analytical_light)
{
    float contribution = include_analytical_light ? m_dual_vmf.lights[1].analytical_mask : 0.0f;
    float brightness = real_rgb_color_brightness(&m_dual_vmf.lights[0].color);
    float direct_brightness = contribution * real_rgb_color_brightness(&m_analytical_light.color);
    float directionality = m_dual_vmf.lights[0].normalized_bandwidth;
    float ambient_brightness = real_rgb_color_brightness(&m_dual_vmf.lights[1].color);
    float maximum_intensity = direct_brightness + brightness * directionality;
    float minimum_intensity = ambient_brightness + brightness * (1.0f - directionality);
    float intensity_ratio = maximum_intensity / __max(minimum_intensity, k_real_epsilon);
    float fill_scale = 0.0f;
    if (maximum_contrast > k_real_epsilon && intensity_ratio > maximum_contrast)
    {
        fill_scale = 1.0f - maximum_contrast / intensity_ratio;
        fill_scale /= maximum_contrast;
        rgb_color scaled_vmf_color;
        rgb_color scaled_analytical_color;
        real_rgb_color_scale(&m_dual_vmf.lights[0].color, fill_scale, &scaled_vmf_color);
        real_rgb_color_scale(&m_analytical_light.color, contribution * fill_scale, &scaled_analytical_color);
        real_rgb_colors_add(&m_dual_vmf.lights[1].color, &scaled_vmf_color, &m_dual_vmf.lights[1].color);
        real_rgb_colors_add(&m_dual_vmf.lights[1].color, &scaled_analytical_color, &m_dual_vmf.lights[1].color);
    }
}

void s_lightmap_sample::convert_to_sh(float * red, float * green, float * blue, bool include_analytical_light) const
{
    long const k_sh_count = 9;
    float CZH[3][3];
    float coefficients[3][k_sh_count];

    real_math_disable_fpu_exceptions();
    eval_vmf(decompressed_normalized_bandwidth(m_dual_vmf.lights[0].normalized_bandwidth), CZH[0]);
    eval_vmf(decompressed_normalized_bandwidth(m_dual_vmf.lights[1].normalized_bandwidth), CZH[1]);
    eval_vmf(0.01f, CZH[2]);

    sh_eval_direction(coefficients[0], 3, &m_dual_vmf.lights[0].direction);
    memset(coefficients[1], 0, sizeof(coefficients[1]));
    coefficients[1][0] = coefficients[0][0];
    if (include_analytical_light)
        sh_eval_direction(coefficients[2], 3, &m_analytical_light.direction);
    else
        memset(coefficients[2], 0, sizeof(coefficients[2]));

    long index = 0;
    for (long l = 0; l < 3; ++l)
    {
        for (long m = -l; m <= l; ++m)
        {
            red[index] = CZH[0][l] * coefficients[0][index] * m_dual_vmf.lights[0].color.red
                + CZH[1][l] * coefficients[1][index] * m_dual_vmf.lights[1].color.red
                + CZH[2][1] * coefficients[2][index] * m_analytical_light.color.red;
            green[index] = CZH[0][l] * coefficients[0][index] * m_dual_vmf.lights[0].color.green
                + CZH[1][l] * coefficients[1][index] * m_dual_vmf.lights[1].color.green
                + CZH[2][1] * coefficients[2][index] * m_analytical_light.color.green;
            blue[index] = CZH[0][l] * coefficients[0][index] * m_dual_vmf.lights[0].color.blue
                + CZH[1][l] * coefficients[1][index] * m_dual_vmf.lights[1].color.blue
                + CZH[2][1] * coefficients[2][index] * m_analytical_light.color.blue;
            ++index;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(364, 9==index);
    real_math_recover_fpu_exceptions();
}

void s_lightmap_sample::calculate_shadow_direction(vector3d * direction) const
{
    assert_tag_debug_untracked_jul_11_2011(375, m_directional_analytical_light.is_directional_light);
    vector3d weighted_direction;
    float analytical_brightness = m_dual_vmf.lights[0].analytical_mask * real_rgb_color_brightness(&m_directional_analytical_light.color);
    scale_vector3d(&m_directional_analytical_light.direction, analytical_brightness, &weighted_direction);

    float primary_brightness = real_rgb_color_brightness(&m_dual_vmf.lights[0].color);
    point_from_line3d((real_point3d *)&weighted_direction, &m_dual_vmf.lights[0].direction, primary_brightness, (real_point3d *)&weighted_direction);
    float secondary_intensity = real_rgb_color_brightness(&m_dual_vmf.lights[1].color);
    point_from_line3d((real_point3d *)&weighted_direction, &m_dual_vmf.lights[1].direction, secondary_intensity, (real_point3d *)&weighted_direction);
    normalize3d(&weighted_direction);
    negate_vector3d(&weighted_direction, direction);
}

void s_lightmap_sample::calculate_color_in_direction(vector3d const * direction, rgb_color * color) const
{
    // The retail function leaves the supplied color unchanged.
}

float s_lightmap_sample::construct_analytical_light_from_dualvmf(s_analytical_light * light) const
{
    assert_tag_debug_untracked_jul_11_2011(402, m_dual_vmf.lights[0].analytical_mask==m_dual_vmf.lights[1].analytical_mask);

    float brightness0 = m_dual_vmf.lights[0].color.red + m_dual_vmf.lights[0].color.green + m_dual_vmf.lights[0].color.blue;
    float brightness1 = m_dual_vmf.lights[1].color.red + m_dual_vmf.lights[1].color.green + m_dual_vmf.lights[1].color.blue;
    float analytical_intensity = (light->color.red + light->color.green + light->color.blue) * m_dual_vmf.lights[0].analytical_mask;
    float indirect_intensity = brightness0 + brightness1;
    indirect_intensity = __max(indirect_intensity, 1.0e-5f);
    brightness0 /= indirect_intensity;
    brightness1 /= indirect_intensity;
    float mask;
    if (indirect_intensity + analytical_intensity > k_real_epsilon)
    {
        mask = analytical_intensity / (indirect_intensity + analytical_intensity);
        mask = __min(mask, m_dual_vmf.lights[0].analytical_mask);
    }
    else
    {
        mask = m_dual_vmf.lights[0].analytical_mask;
    }

    {
        vector3d primary_direction;
        vector3d secondary_direction;
        vector3d vmf_direction;
        scale_vector3d(&m_dual_vmf.lights[0].direction, brightness0, &primary_direction);
        scale_vector3d(&m_dual_vmf.lights[1].direction, brightness1, &secondary_direction);
        add_vectors3d(&primary_direction, &secondary_direction, &vmf_direction);
        normalize3d(&vmf_direction);

        assert_tag_debug_untracked_jul_11_2011(441, light->is_directional_light);
        vector3d weighted_indirect_direction;
        vector3d analytical_direction;
        vector3d direction;
        scale_vector3d(&vmf_direction, 1.0f - mask, &weighted_indirect_direction);
        scale_vector3d(&light->direction, mask, &analytical_direction);
        add_vectors3d(&weighted_indirect_direction, &analytical_direction, &direction);
        normalize3d(&direction);
        light->direction = direction;
    }

    {
        rgb_color vmf_color0;
        rgb_color color1;
        rgb_color indirect_color;
        scale_real_rgb_color(&m_dual_vmf.lights[0].color, brightness0, &vmf_color0);
        scale_real_rgb_color(&m_dual_vmf.lights[1].color, brightness1, &color1);
        add_real_rgb_colors(&vmf_color0, &color1, &indirect_color);

        rgb_color scaled_indirect_color;
        rgb_color analytical_color;
        rgb_color color;
        scale_real_rgb_color(&indirect_color, 1.0f - mask, &scaled_indirect_color);
        scale_real_rgb_color(&light->color, mask, &analytical_color);
        add_real_rgb_colors(&scaled_indirect_color, &analytical_color, &color);
        light->color = color;
    }
    return mask;
}

long build_max_light_unique_id(long bsp_index, long light_instance_index)
{
    assert_tag_debug_untracked_jul_11_2011(482, bsp_index<250);
    assert_tag_debug_untracked_jul_11_2011(483, light_instance_index< 0xffff);
    unsigned char modified_index = (unsigned char)~(unsigned char)bsp_index;
    assert_tag_debug_untracked_jul_11_2011(486, modified_index!=0);
    return (modified_index << 24) | light_instance_index;
}

void decode_max_light_unique_id(long * bsp_index, long * light_instance_index, long unique_id)
{
    unsigned char modified_index = (unsigned char)(unique_id >> 24);
    modified_index = (unsigned char)~modified_index;
    *bsp_index = modified_index;
    *light_instance_index = unique_id & 0x00ffffff;
}

void s_analytical_light::convert_point_light_to_directional_light(real_point3d const * point, s_analytical_light * light) const
{
    if (!is_directional_light)
    {
        vector3d vector;
        vector_from_points3d(point, &position, &vector);
        float distance_squared = magnitude_squared3d(&vector);
        if (distance_squared > 0.0f)
        {
            float inverse_distance_squared = 1.0f / distance_squared;
            scale_vector3d(&vector, sqrtf(inverse_distance_squared), &light->direction);
        }

        light->is_directional_light = true;
        light->unique_id = 0xFFCAFE00;
        light->color = color;
    }
    else
    {
        *light = *this;
    }
}

inline rgb_color * add_real_rgb_colors(rgb_color const * a, rgb_color const * b, rgb_color * result)
{
    assert_decomp(a, "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\real_math.inl", 1989);
    assert_decomp(b, "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\real_math.inl", 1990);
    assert_decomp(result, "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\real_math.inl", 1991);
    result->red = a->red + b->red;
    result->green = a->green + b->green;
    result->blue = a->blue + b->blue;
    return result;
}
