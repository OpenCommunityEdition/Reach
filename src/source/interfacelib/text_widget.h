#pragma once
#ifndef __TEXT_WIDGET_H__
#define __TEXT_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\color_math.h"
#include "omaha\text\draw_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\text_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_text_widget :
    public c_cui_widget
{
public:
    enum e_text_case
    {
        _text_case_default = 0,
        _text_case_upper,
        _text_case_lower,
        k_text_case_count,
    };

    typedef c_enum<e_text_case, char, _text_case_default, k_text_case_count> t_text_case_enum;
    typedef c_enum<e_font_id, char, _font_id_fallback, static_cast<e_font_id>(11)> t_font_id_enum;
    typedef c_enum<e_text_justification, char, 0, 3> t_text_justification_enum;
    typedef c_enum<e_text_drop_shadow_style, char, 0, 3> t_text_drop_shadow_style_enum;

    static e_text_justification const k_default_justification;
    static e_text_drop_shadow_style const k_default_drop_shadow_style;
    static bool const k_default_wrap_horizontally;
    static bool const k_default_align_bottom_vertically;

    c_text_widget(void);

    c_cui_string_id get_text_id(void) const;
    void set_text_id(c_cui_string_id text_id);
    wchar_t const * get_text(void) const;
    bool set_text(wchar_t const * text);
    char const * get_ascii_text(void) const;
    void set_ascii_text(char const * ascii_text);
    t_text_case_enum get_text_case(void) const;
    void set_text_case(t_text_case_enum text_case);
    t_font_id_enum get_font_id(void) const;
    void set_font_id(t_font_id_enum font_id);
    c_cui_string_id get_color_preset(void) const;
    void set_color_preset(c_cui_string_id color_preset);
    t_text_justification_enum get_justification(void) const;
    void set_justification(t_text_justification_enum justification);
    t_text_drop_shadow_style_enum get_drop_shadow_style(void) const;
    void set_drop_shadow_style(t_text_drop_shadow_style_enum drop_shadow_style);
    void get_drop_shadow_color(argb_color * out_drop_shadow_color) const;
    void set_drop_shadow_color(argb_color const * drop_shadow_color);
    bool get_wrap_horizontally(void) const;
    void set_wrap_horizontally(bool wrap_horizontally);
    bool get_align_bottom_vertically(void) const;
    void set_align_bottom_vertically(bool align_bottom_vertically);
    bool get_allow_markup(void) const;
    void set_allow_markup(bool allow_markup);
    float get_pivot_x(void) const;
    void set_pivot_x(float pivot_x);
    float get_pivot_y(void) const;
    void set_pivot_y(float pivot_y);
    float get_angle_z_degrees(void) const;
    void set_angle_z_degrees(float angle_z_degrees);
    float get_scale(void) const;
    void set_scale(float scale);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;

private:
    enum e_flags
    {
        _flag_wrap_horizontally = 7,
        _flag_align_bottom_vertically = 8,
        _flag_allow_markup = 9,
    };

    long m_text_id;
    wchar_t const * m_text;
    char const * m_ascii_text;
    e_text_case m_text_case;
    e_font_id m_font_id;
    float m_font_size;
    long m_color_preset;
    e_text_justification m_justification;
    e_text_drop_shadow_style m_drop_shadow_style;
    argb_color m_drop_shadow_color;
    c_cui_animated_value<float> m_pivot_x;
    c_cui_animated_value<float> m_pivot_y;
    c_cui_animated_value<float> m_angle_z_degrees;
    c_cui_animated_value<float> m_scale;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_cui_string_id c_text_widget::get_text_id(void) const
{
    return c_cui_string_id(m_text_id);
}

inline void c_text_widget::set_text_id(c_cui_string_id text_id)
{
    m_text_id = text_id;
}

inline wchar_t const * c_text_widget::get_text(void) const
{
    return m_text;
}

inline bool c_text_widget::set_text(wchar_t const * text)
{
    bool result = false;
    if (get_mode() != _cui_component_mode_inactive)
    {
        m_text = text;
        result = true;
    }
    return result;
}

inline char const * c_text_widget::get_ascii_text(void) const
{
    return m_ascii_text;
}

inline void c_text_widget::set_ascii_text(char const * ascii_text)
{
    m_ascii_text = ascii_text;
}

inline c_text_widget::t_text_case_enum c_text_widget::get_text_case(void) const
{
    return t_text_case_enum(m_text_case);
}

inline void c_text_widget::set_text_case(t_text_case_enum text_case)
{
    m_text_case = text_case;
}

inline c_text_widget::t_font_id_enum c_text_widget::get_font_id(void) const
{
    return t_font_id_enum(m_font_id);
}

inline void c_text_widget::set_font_id(t_font_id_enum font_id)
{
    m_font_id = font_id;
}

inline c_cui_string_id c_text_widget::get_color_preset(void) const
{
    return c_cui_string_id(m_color_preset);
}

inline void c_text_widget::set_color_preset(c_cui_string_id color_preset)
{
    m_color_preset = color_preset;
}

inline c_text_widget::t_text_justification_enum c_text_widget::get_justification(void) const
{
    return t_text_justification_enum(m_justification);
}

inline void c_text_widget::set_justification(t_text_justification_enum justification)
{
    m_justification = justification;
}

inline c_text_widget::t_text_drop_shadow_style_enum c_text_widget::get_drop_shadow_style(void) const
{
    return t_text_drop_shadow_style_enum(m_drop_shadow_style);
}

inline void c_text_widget::set_drop_shadow_style(t_text_drop_shadow_style_enum drop_shadow_style)
{
    m_drop_shadow_style = drop_shadow_style;
}

inline void c_text_widget::get_drop_shadow_color(argb_color * out_drop_shadow_color) const
{
    assert_tag_debug_untracked_jul_11_2011(116, out_drop_shadow_color);
    *out_drop_shadow_color = m_drop_shadow_color;
}

inline void c_text_widget::set_drop_shadow_color(argb_color const * drop_shadow_color)
{
    assert_tag_debug_untracked_jul_11_2011(124, drop_shadow_color);
    m_drop_shadow_color = *drop_shadow_color;
}

inline void c_text_widget::set_wrap_horizontally(bool wrap_horizontally)
{
    set_flag(_flag_wrap_horizontally, wrap_horizontally);
}

inline void c_text_widget::set_align_bottom_vertically(bool align_bottom_vertically)
{
    set_flag(_flag_align_bottom_vertically, align_bottom_vertically);
}

inline void c_text_widget::set_allow_markup(bool allow_markup)
{
    set_flag(_flag_allow_markup, allow_markup);
}

inline void c_text_widget::set_pivot_x(float pivot_x)
{
    m_pivot_x.set(pivot_x);
}

inline void c_text_widget::set_pivot_y(float pivot_y)
{
    m_pivot_y.set(pivot_y);
}

inline void c_text_widget::set_angle_z_degrees(float angle_z_degrees)
{
    m_angle_z_degrees.set(angle_z_degrees);
}

inline void c_text_widget::set_scale(float scale)
{
    m_scale.set(scale, 1.0f);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __TEXT_WIDGET_H__

