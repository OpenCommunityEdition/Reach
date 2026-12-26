#ifndef __CUI_WIDGET_H__
#define __CUI_WIDGET_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_widget :
    public c_cui_component
{
public:
    bool is_enabled(void) const;
    void set_enabled(bool enabled);
    float get_opacity(void) const;
    void get_tint_color(argb_color * out_tint_color) const;

protected:
    void * m_property_table;
    void * m_widget_flags;
    long m_widget_state;
    long m_widget_layer;
    long m_widget_padding[2];
    c_cui_animated_value<argb_color> m_tint_color;
    c_cui_animated_value<float> m_opacity;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline float c_cui_widget::get_opacity(void) const
{
    return m_opacity.get_multiplicative();
}

inline void c_cui_widget::get_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_widget.h", 148);
    m_tint_color.get_multiplicative(out_tint_color);
}

#endif // __CUI_WIDGET_H__
