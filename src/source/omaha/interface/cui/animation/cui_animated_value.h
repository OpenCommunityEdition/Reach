#ifndef __CUI_ANIMATED_VALUE_H__
#define __CUI_ANIMATED_VALUE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_value>
class c_cui_animated_value
{
public:
    c_cui_animated_value(void);
    c_cui_animated_value(t_value value);
    c_cui_animated_value(t_value base, t_value relative);

    t_value get_absolute(void) const;
    t_value get_additive(void) const;
    void set(t_value value);
    void set(t_value base, t_value relative);

    t_value get_multiplicative(void) const
    {
        return m_base * m_relative;
    }

private:
    t_value m_base;
    t_value m_relative;
};

template<>
class c_cui_animated_value<argb_color>
{
public:
    void get_multiplicative(argb_color * out_argb_color) const;

private:
    argb_color m_base;
    argb_color m_relative;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_cui_animated_value<argb_color>::get_multiplicative(argb_color * out_argb_color) const
{
    assert_decomp(out_argb_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_animated_value.h", 124);
    real_argb_colors_multiply(&m_base, &m_relative, out_argb_color);
    out_argb_color->alpha = PIN(out_argb_color->alpha, 0.0f, 1.0f);
    out_argb_color->red = PIN(out_argb_color->red, 0.0f, 1.0f);
    out_argb_color->green = PIN(out_argb_color->green, 0.0f, 1.0f);
    out_argb_color->blue = PIN(out_argb_color->blue, 0.0f, 1.0f);
}

#endif // __CUI_ANIMATED_VALUE_H__
