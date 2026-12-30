#pragma once
#ifndef __REAL_MATH_INL__
#define __REAL_MATH_INL__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\real_math.inl"

/* ---------- public code */

extern vector4d * set_real_vector4d(vector4d * vector, float i, float j, float k, float l);
extern float dot_product3d(vector3d const * a, vector3d const * b);

inline vector4d * offset_vector4d(vector4d const * a, vector4d const * b, float scale, vector4d * result)
{
    result->i = a->i + b->i * scale;
    result->j = a->j + b->j * scale;
    result->k = a->k + b->k * scale;
    result->l = a->l + b->l * scale;
    return result;
}

inline rgb_color * set_real_rgb_color(rgb_color * color, float red, float green, float blue)
{
#line 1975
    assert_tag_debug_untracked_jul_11_2011(1975, color);
    color->red = red;
    color->green = green;
    color->blue = blue;
    return color;
}

inline rgb_color * scale_real_rgb_color(rgb_color const * color, float scale, rgb_color * result)
{
#line 2021
    assert_tag_debug_untracked_jul_11_2011(2021, color);
#line 2022
    assert_tag_debug_untracked_jul_11_2011(2022, result);
    result->red = color->red * scale;
    result->green = color->green * scale;
    result->blue = color->blue * scale;
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __REAL_MATH_INL__
