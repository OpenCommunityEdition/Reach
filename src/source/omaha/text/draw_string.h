#pragma once
#ifndef __DRAW_STRING_H__
#define __DRAW_STRING_H__

/* ---------- headers */

/* ---------- constants */

enum e_font_id
{
    _font_id_fallback = -2,
    _font_terminal = 0,
    _super_large_font = 3,
    _full_screen_hud_message_font = 6,
    _subtitle_font = 9,
};

enum e_text_justification
{
    _text_justification_left = 0,
    _text_justification_right,
    _text_justification_center,
    k_text_justification_count,
};

enum e_text_drop_shadow_style
{
    _shadow_none = 0,
    _shadow_drop,
    _shadow_outline,
    k_text_drop_shadow_style_count,
};

/* ---------- definitions */

struct utf32;
union argb_color;
union short_rectangle2d;
union int16_point2d;
class c_font_cache_base;

class c_draw_string
{
public:
    c_draw_string(void);
    virtual ~c_draw_string(void);

    virtual bool draw(c_font_cache_base * font_cache, char const * string);
    virtual bool draw(c_font_cache_base * font_cache, wchar_t const * string);
    virtual bool draw(c_font_cache_base * font_cache, utf32 const * string);

    bool draw_more(c_font_cache_base * font_cache, char const * string);
    bool precache_wchar_string_for_font(c_font_cache_base * font_cache, wchar_t const * string, e_font_id font);
    void set_scale(float scale);
    void set_font(e_font_id font);
    void set_style(enum e_text_style style);
    void set_justification(e_text_justification justification);
    void set_wrap_horizontally(bool wrap);
    void set_color(argb_color const * color);
    void set_shadow_color(argb_color const * color);
    void set_bounds(short_rectangle2d const * bounds);
    void set_tab_stops(short const * tab_stops, short tab_stop_count);
    short get_line_height(void) const;
    void get_cursor(int16_point2d * cursor) const;
    float get_final_adjusted_scale(void) const
    {
        return *reinterpret_cast<float const *>(&m_draw_string_data[56]) *
               *reinterpret_cast<float const *>(&m_draw_string_data[60]);
    }

protected:
    unsigned char m_draw_string_data[252];
};

class c_simple_font_draw_string : public c_draw_string
{
public:
    c_simple_font_draw_string(void);
    virtual ~c_simple_font_draw_string(void);
    virtual bool draw(c_font_cache_base * font_cache, char const * string);

protected:
    unsigned char m_simple_font_data[272];
};

class c_hardware_draw_string : public c_draw_string
{
public:
    c_hardware_draw_string(void);
    virtual ~c_hardware_draw_string(void);
};

/* ---------- prototypes */

extern float draw_string_get_glyph_scaling_for_display_settings(void);

/* ---------- globals */

/* ---------- public code */

#endif // __DRAW_STRING_H__
