/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\unicode.h"
#include "omaha\interface\interface.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\profiler\profiler.h"
#include "omaha\sound\game_sound.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\font_fallback.h"
#include "omaha\text\font_group.h"
#include "omaha\text\font_loading.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\draw_string.cpp"

/* ---------- constants */

enum
{
    k_unicode_private_use_font_change_sequence_start = 0xE300,
    k_unicode_private_use_color_change_sequence_start = 0xE301,
    k_unicode_private_use_font_change_mask = 0xA100,
    k_unicode_private_use_color_change_mask = 0xB100,
    k_unicode_private_use_color_change_sequence_length = 5,
    k_unicode_private_use_style_plain = 0xE400,
    k_unicode_private_use_style_italic = 0xE401,
    k_unicode_private_use_style_bold = 0xE402,
    k_unicode_private_use_style_condense = 0xE403,
    k_unicode_private_use_style_underline = 0xE404,
    k_unicode_private_use_justification_left = 0xE405,
    k_unicode_private_use_justification_right = 0xE406,
    k_unicode_private_use_justification_center = 0xE407,
    k_unicode_private_use_font_revert = 0xE408,
    k_unicode_private_use_color_revert = 0xE409,
    k_unicode_private_use_justification_revert = 0xE40A,
};

enum
{
    k_maximum_tab_stops = 16,
    k_draw_string_utf32_chunk_length = 256,
    k_draw_string_utf32_buffer_length = 2048,
};

static s_escape_table const k_draw_string_escape_table[] =
{
    { L'|', 0, { '|' }, NULL, NULL },
    { L'l', 0, { k_unicode_private_use_justification_left }, NULL, NULL },
    { L'r', 0, { k_unicode_private_use_justification_right }, NULL, NULL },
    { L'c', 0, { k_unicode_private_use_justification_center }, NULL, NULL },
    { L'n', 0, { '\r' }, NULL, NULL },
    { L't', 0, { '\t' }, NULL, NULL },
    { L'k', 0, { k_unicode_private_use_color_change_sequence_start }, ascii_parse_set_color_sequence, wchar_parse_set_color_sequence },
    { L'j', 0, { k_unicode_private_use_color_revert }, NULL, NULL },
    { 0, 0, { 0 }, NULL, NULL },
    { 0xFFFF, 0, { static_cast<long>(-1) }, NULL, NULL },
};

/* ---------- helpers */

#define VALID_REAL_ARGB_COLOR_COMPONENTS(c) \
    ((c).alpha >= 0.0f && (c).alpha <= 1.0f && \
     (c).red >= 0.0f && (c).red <= 1.0f && \
     (c).green >= 0.0f && (c).green <= 1.0f && \
     (c).blue >= 0.0f && (c).blue <= 1.0f)

#define CLAMP_REAL_ARGB_COLOR_COMPONENTS(c) \
    do { \
        (c).alpha = PIN((c).alpha, 0.0f, 1.0f); \
        (c).red = PIN((c).red, 0.0f, 1.0f); \
        (c).green = PIN((c).green, 0.0f, 1.0f); \
        (c).blue = PIN((c).blue, 0.0f, 1.0f); \
    } while (0)

#define ds_this (reinterpret_cast<s_draw_string_fields *>(const_cast<c_draw_string *>(this)))
#define GLYPH_CHAR(p) (reinterpret_cast<s_draw_string_font_character const *>(p))
#define ds_const_this (reinterpret_cast<s_draw_string_fields const *>(this))
#define m_flags (ds_this->m_flags)
#define m_font (ds_this->m_font)
#define m_font_header (ds_this->m_font_header)
#define m_style (ds_this->m_style)
#define m_justification (ds_this->m_justification)
#define m_drop_shadow_style (ds_this->m_drop_shadow_style)
#define m_color (ds_this->m_color)
#define m_shadow_color (ds_this->m_shadow_color)
#define m_scale (ds_this->m_scale)
#define m_display_resolution_scale_adjustment (ds_this->m_display_resolution_scale_adjustment)
#define m_height_adjust (ds_this->m_height_adjust)
#define m_tab_stop_count (ds_this->m_tab_stop_count)
#define m_tab_stops (ds_this->m_tab_stops)
#define m_bounds (ds_this->m_bounds)
#define m_text_bounds (ds_this->m_text_bounds)
#define m_clip_bounds (ds_this->m_clip_bounds)
#define m_cursor (ds_this->m_cursor)
#define m_permutation_proc (ds_this->m_permutation_proc)
#define m_permutation_proc_data (ds_this->m_permutation_proc_data)
#define m_initial_indent (ds_this->m_initial_indent)
#define m_paragraph_indent (ds_this->m_paragraph_indent)
#define m_saved_parse_state (ds_this->m_saved_parse_state)
#define m_saved_tab_stop_index (ds_this->m_saved_tab_stop_index)
#define m_saved_line_count (ds_this->m_saved_line_count)
#define m_saved_tab_stop_line_count (ds_this->m_saved_tab_stop_line_count)
#define m_saved_max_line_count (ds_this->m_saved_max_line_count)

/* ---------- public code */

#pragma intrinsic(memset)
c_draw_string::c_draw_string(void)
{
    m_flags.c_flags<e_text_flags, unsigned long, k_text_flag_count>::c_flags();
    m_font = _font_terminal;
    m_font_header = font_get_header(m_font);
    m_style = _text_style_plain;
    m_justification = _text_justification_left;
    m_drop_shadow_style = _shadow_drop;
    m_color = *global_real_argb_white;
    m_shadow_color = *global_real_argb_black;
    m_scale = 1.0f;
    m_display_resolution_scale_adjustment = draw_string_get_glyph_scaling_for_display_settings();
    m_height_adjust = 0;
    m_tab_stop_count = 0;
    memset(&m_tab_stops, 0, sizeof(m_tab_stops));
    memset(&m_bounds, 0, sizeof(m_bounds));
    memset(&m_text_bounds, 0, sizeof(m_text_bounds));
    memset(&m_clip_bounds, 0, sizeof(m_clip_bounds));
    memset(&m_cursor, 0, sizeof(m_cursor));
    m_permutation_proc = NULL;
    m_permutation_proc_data = NULL;
    m_initial_indent = 0;
    m_paragraph_indent = 0;
    memset(&m_saved_parse_state, 0, sizeof(m_saved_parse_state));
    m_saved_tab_stop_index = 0;
    m_saved_line_count = 0;
    m_saved_tab_stop_line_count = 0;
    m_saved_max_line_count = 0;

    short_rectangle2d display_bounds;
    short_rectangle2d display_title_safe_bounds;
    interface_get_current_display_settings(NULL, NULL, &display_bounds, &display_title_safe_bounds);
    {
        short_rectangle2d const * title_safe_bounds = &display_title_safe_bounds;
        set_bounds(title_safe_bounds);
    }
    memset(&m_saved_parse_state, 0, sizeof(m_saved_parse_state));
}
#pragma function(memset)

c_draw_string::~c_draw_string(void)
{
}

bool c_draw_string::valid_state(void) const
{
    bool valid = true;
    valid &= (m_font == _font_id_fallback) || (m_font >= 0 && m_font < k_public_font_id_count);
    valid &= (m_style == _text_style_plain) || (m_style >= 0 && m_style < k_text_style_count);
    valid &= (m_justification >= 0 && m_justification < k_text_justification_count);
    valid &= (m_bounds.x1 - m_bounds.x0 >= 0.0f);
    valid &= (m_bounds.y1 - m_bounds.y0 >= 0.0f);
    valid &= (m_clip_bounds.x1 - m_clip_bounds.x0 >= 0.0f);
    valid &= (m_clip_bounds.y1 - m_clip_bounds.y0 >= 0.0f);
    valid &= m_flags.valid();
    valid &= VALID_INDEX(m_tab_stop_count, NUMBEROF(m_tab_stops));
    return valid;
}

void c_draw_string::set_permutation_proc(bool (*proc)(dynamic_screen_vertex *, void *), void * user_data)
{
    m_permutation_proc = proc;
    m_permutation_proc_data = user_data;
}

short c_draw_string::get_line_height(void) const
{
    s_font_header const * header = font_get_header(m_font);
    return static_cast<short>(static_cast<float>(font_get_line_height(header)) * get_final_adjusted_scale());
}

unsigned long c_draw_string::get_color(void) const
{
    return real_argb_color_to_pixel32(&m_color);
}

argb_color * c_draw_string::get_color(argb_color * color) const
{
    assert_tag_debug_untracked_jul_11_2011(198, color!=NULL);
    *color = m_color;
    return color;
}

unsigned long c_draw_string::get_shadow_color(void) const
{
    return real_argb_color_to_pixel32(&m_shadow_color);
}

argb_color * c_draw_string::get_shadow_color(argb_color * shadow_color) const
{
    assert_tag_debug_untracked_jul_11_2011(212, shadow_color!=NULL);
    *shadow_color = m_shadow_color;
    return shadow_color;
}

void c_draw_string::set_color(unsigned long color)
{
    argb_color real_color;
    set_color(pixel32_to_real_argb_color(color, &real_color));
}

void c_draw_string::set_color_deprecated(unsigned long color, bool allow_overbright)
{
    argb_color pending;
    set_color_deprecated(pixel32_to_real_argb_color(color, &pending), allow_overbright);
}

void c_draw_string::set_color(argb_color const * color)
{
    set_color_deprecated(color, true);
}

void c_draw_string::set_color_deprecated(argb_color const * color, bool allow_overbright)
{
    assert_tag_debug_untracked_jul_11_2011(250, color!=NULL);
    float const max_val = 0.68f;
    argb_color cur_color = *color;
    bool above_max = (cur_color.red > max_val &&
                          cur_color.green > max_val &&
                          cur_color.blue > max_val);
    if (above_max && !allow_overbright)
    {
        if (!above_max)
        {
            dwarn("c_draw_string::set_color() was given an overbright color");
        }
        float min_rgb = CEILING(cur_color.red, CEILING(cur_color.green, cur_color.blue));
        min_rgb = PIN(min_rgb, max_val, 1.0f);
        float dim_scale = max_val / min_rgb;
        cur_color.red *= dim_scale;
        cur_color.green *= dim_scale;
        cur_color.blue *= dim_scale;
    }

    bool is_valid = VALID_REAL_ARGB_COLOR_COMPONENTS(cur_color);
    if (!is_valid)
    {
        if (!is_valid)
        {
            dwarn("c_draw_string::set_color() was given an out of range color");
        }
        CLAMP_REAL_ARGB_COLOR_COMPONENTS(cur_color);
    }

    m_color = cur_color;
}

void c_draw_string::set_shadow_color(unsigned long color)
{
    argb_color real_color;
    set_shadow_color(pixel32_to_real_argb_color(color, &real_color));
}

void c_draw_string::set_shadow_color(argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(314, color!=NULL);
    argb_color local_color = *color;
    bool in_range = VALID_REAL_ARGB_COLOR_COMPONENTS(local_color);
    if (!in_range)
    {
        if (!in_range)
        {
            dwarn("c_draw_string::set_shadow_color() was given an out of range color");
        }
        CLAMP_REAL_ARGB_COLOR_COMPONENTS(local_color);
    }

    m_shadow_color = local_color;
}

void c_draw_string::set_tab_stops(short const * tab_stops, short count)
{
    assert_tag_debug_untracked_jul_11_2011(345, (tab_stops!=NULL && count>=0) || (tab_stops==NULL && count==0));
    if (tab_stops != NULL)
    {
        m_tab_stop_count = static_cast<short>(CEILING(count, NUMBEROF(m_tab_stops)));
        if (m_tab_stop_count > 0)
        {
            memcpy(m_tab_stops, tab_stops, sizeof(short) * m_tab_stop_count);
        }
    }
    else
    {
        m_tab_stop_count = 0;
    }
}

void c_draw_string::set_indents(short initial_indent, short paragraph_indent)
{
    assert_tag_debug_untracked_jul_11_2011(368, initial_indent>=0);
    assert_tag_debug_untracked_jul_11_2011(369, paragraph_indent>=0);
    m_initial_indent = initial_indent;
    m_paragraph_indent = paragraph_indent;
}

void c_draw_string::set_font(e_font_id font)
{
    e_font_id resolved_font;
    if (font == _font_id_fallback)
    {
        m_font = _font_id_fallback;
        resolved_font = _font_id_fallback;
    }
    else
    {
        m_font = static_cast<e_font_id>(PIN(font, _font_terminal, 10));
        resolved_font = get_styled_font();
    }
    m_font_header = font_get_header(resolved_font);
}

void c_draw_string::set_style(e_text_style style)
{
    assert_tag_debug_untracked_jul_11_2011(404, style==_text_style_plain || (0<=style && style<k_text_style_count));
    if (style != _text_style_plain && !"text style changes not supported")
    {
        dwarn("\"text style changes not supported\"");
    }
    m_style = style;
}

void c_draw_string::set_justification(e_text_justification justification)
{
    assert_tag_debug_untracked_jul_11_2011(414, 0<=justification && justification<k_text_justification_count);
    m_justification = justification;
}

void c_draw_string::set_wrap_horizontally(bool wrap)
{
    m_flags.set(_text_wrap_horizontally, wrap);
}

void c_draw_string::set_wrap_vertically(bool wrap)
{
    m_flags.set(_text_wrap_vertically, wrap);
}

void c_draw_string::set_center_vertically(bool center)
{
    m_flags.set(_text_center_vertically, center);
}

void c_draw_string::set_align_bottom_vertically(bool align_bottom)
{
    m_flags.set(_text_align_bottom_vertically, align_bottom);
}

void c_draw_string::set_height_adjust(short height_adjust)
{
    m_height_adjust = height_adjust;
}

void c_draw_string::set_initial_indent(short initial_indent)
{
    m_initial_indent = initial_indent;
}

void c_draw_string::set_paragraph_indent(short paragraph_indent)
{
    m_paragraph_indent = paragraph_indent;
}

void c_draw_string::set_bounds(short_rectangle2d const * bounds, short_rectangle2d const * clip_bounds)
{
    set_bounds(bounds);
    if (clip_bounds != NULL)
    {
        if (clip_bounds->x1 - clip_bounds->x0 >= 0 && clip_bounds->y1 - clip_bounds->y0 >= 0)
        {
            m_clip_bounds.x0 = static_cast<float>(clip_bounds->x0);
            m_clip_bounds.x1 = static_cast<float>(clip_bounds->x1);
            m_clip_bounds.y0 = static_cast<float>(clip_bounds->y0);
            m_clip_bounds.y1 = static_cast<float>(clip_bounds->y1);
        }
    }
    else
    {
        m_clip_bounds = m_bounds;
    }
}

void c_draw_string::set_bounds(real_rectangle2d const * bounds, real_rectangle2d const * clip_bounds)
{
    set_bounds(bounds);
    if (clip_bounds != NULL)
    {
        if (clip_bounds->x1 - clip_bounds->x0 >= 0.0f && clip_bounds->y1 - clip_bounds->y0 >= 0.0f)
        {
            m_clip_bounds = *clip_bounds;
        }
    }
    else
    {
        m_clip_bounds = m_bounds;
    }
}

void c_draw_string::set_bounds(short_rectangle2d const * bounds)
{
    if (bounds != NULL)
    {
        if (bounds->x1 - bounds->x0 >= 0 && bounds->y1 - bounds->y0 >= 0)
        {
            m_bounds.x0 = static_cast<float>(bounds->x0);
            m_bounds.x1 = static_cast<float>(bounds->x1);
            m_bounds.y0 = static_cast<float>(bounds->y0);
            m_bounds.y1 = static_cast<float>(bounds->y1);
        }
    }
    else
    {
        memset(&m_bounds, 0, sizeof(m_bounds));
    }
}

void c_draw_string::set_bounds(real_rectangle2d const * bounds)
{
    if (bounds != NULL)
    {
        if (bounds->x1 - bounds->x0 >= 0.0f && bounds->y1 - bounds->y0 >= 0.0f)
        {
            m_bounds = *bounds;
        }
    }
    else
    {
        memset(&m_bounds, 0, sizeof(m_bounds));
    }
}

short_rectangle2d * c_draw_string::get_bounds(short_rectangle2d * bounds) const
{
    assert_tag_debug_untracked_jul_11_2011(584, bounds!=NULL);
    bounds->x0 = static_cast<short>(m_bounds.x0);
    bounds->x1 = static_cast<short>(m_bounds.x1);
    bounds->y0 = static_cast<short>(m_bounds.y0);
    bounds->y1 = static_cast<short>(m_bounds.y1);
    return bounds;
}

real_rectangle2d * c_draw_string::get_bounds(real_rectangle2d * bounds) const
{
    assert_tag_debug_untracked_jul_11_2011(596, bounds!=NULL);
    *bounds = m_bounds;
    return bounds;
}

void c_draw_string::set_precache_required(bool precache_required)
{
    m_flags.set(_text_precache_required, precache_required);
}

bool c_draw_string::draw(c_font_cache_base * font_cache, char const * string)
{
    long string_length = static_cast<long>(strlen(string));
    long index = 0;
    bool result = false;
    utf32 buffer[k_draw_string_utf32_chunk_length];
    while (index < string_length)
    {
        long characters_read;
        ascii_string_to_utf32_string(string + index, k_draw_string_escape_table, buffer, k_draw_string_utf32_chunk_length, &characters_read);
        if (index == 0)
        {
            result = draw(font_cache, buffer);
        }
        else
        {
            result = draw_more(font_cache, buffer);
        }
        if (result)
        {
            index += characters_read;
        }
        else
        {
            break;
        }
    }
    return result;
}

bool c_draw_string::draw(c_font_cache_base * font_cache, wchar_t const * string)
{
    long string_length = static_cast<long>(ustrlen(string));
    long index = 0;
    bool result = false;
    utf32 buffer[k_draw_string_utf32_chunk_length];
    while (index < string_length)
    {
        long characters_read;
        wchar_string_to_utf32_string(string + index, k_draw_string_escape_table, buffer, k_draw_string_utf32_chunk_length, &characters_read);
        if (index == 0)
        {
            result = draw(font_cache, buffer);
        }
        else
        {
            result = draw_more(font_cache, buffer);
        }
        if (result)
        {
            index += characters_read;
        }
        else
        {
            break;
        }
    }
    return result;
}

bool c_draw_string::draw(c_font_cache_base * font_cache, utf32 const * string)
{
    bool cache_ok = true;
    bool draw_result = false;
    assert_tag_debug_untracked_jul_11_2011(692, string!=NULL);
    if (m_flags.test(_text_precache_required))
    {
        cache_ok = precache_utf32_string(font_cache, string);
    }
    if (cache_ok)
    {
        real_rectangle2d orig_bounds = m_bounds;
        real_rectangle2d prev_clip = m_clip_bounds;
        float clip_w = m_clip_bounds.x1 - m_clip_bounds.x0;
        float vert_height = m_clip_bounds.y1 - m_clip_bounds.y0;
        bool is_centered = m_flags.test(_text_center_vertically);
        bool bottom_align = m_flags.test(_text_align_bottom_vertically);
        if (clip_w <= 0.0f || vert_height <= 0.0f)
        {
            m_clip_bounds = m_bounds;
        }
        m_shadow_color.alpha = CEILING(m_shadow_color.alpha, m_color.alpha);
        if (is_centered || bottom_align)
        {
            real_rectangle2d aligned_bounds;
            m_flags.set(_text_center_vertically, false);
            m_flags.set(_text_align_bottom_vertically, false);
            adjust_bounds_for_vertical_alignment(font_cache, string, &aligned_bounds, is_centered, bottom_align);
            m_flags.set(_text_center_vertically, is_centered);
            m_flags.set(_text_align_bottom_vertically, bottom_align);
            float vertical_offset = aligned_bounds.y0 - m_bounds.y0;
            offset_real_rectangle2d(&m_bounds, 0.0f, vertical_offset);
            offset_real_rectangle2d(&m_clip_bounds, 0.0f, vertical_offset);
        }
        draw_result = draw_internal(font_cache, string);
        set_bounds(&orig_bounds, &prev_clip);
    }
    return draw_result;
}

bool c_draw_string::draw_more(c_font_cache_base * font_cache, char const * string)
{
    long string_length = static_cast<long>(strlen(string));
    long index = 0;
    bool result = false;
    utf32 buffer[k_draw_string_utf32_chunk_length];
    while (index < string_length)
    {
        long characters_read;
        ascii_string_to_utf32_string(string + index, k_draw_string_escape_table, buffer, k_draw_string_utf32_chunk_length, &characters_read);
        result = draw_more(font_cache, buffer);
        if (result)
        {
            index += characters_read;
        }
        else
        {
            break;
        }
    }
    return result;
}

bool c_draw_string::draw_more(c_font_cache_base * font_cache, wchar_t const * string)
{
    long string_length = static_cast<long>(ustrlen(string));
    long index = 0;
    bool result = false;
    utf32 buffer[k_draw_string_utf32_chunk_length];
    while (index < string_length)
    {
        long characters_read;
        wchar_string_to_utf32_string(string + index, k_draw_string_escape_table, buffer, k_draw_string_utf32_chunk_length, &characters_read);
        result = draw_more(font_cache, buffer);
        if (result)
        {
            index += characters_read;
        }
        else
        {
            break;
        }
    }
    return result;
}

bool c_draw_string::draw_more(c_font_cache_base * font_cache, utf32 const * string)
{
    m_flags.set(_text_draw_more, true);
    bool result = draw(font_cache, string);
    m_flags.set(_text_draw_more, false);
    return result;
}

void c_draw_string::draw_character(
    c_font_cache_base * font_cache,
    e_font_id font,
    e_utf32 character,
    unsigned long color,
    unsigned long shadow_color,
    float x,
    float y,
    float width,
    float height,
    float u_offset,
    float v_offset)
{
}

void c_draw_string::get_cursor(int16_point2d * cursor) const
{
    assert_tag_debug_untracked_jul_11_2011(841, cursor!=NULL);
    cursor->x = static_cast<short>(m_cursor.x);
    cursor->y = static_cast<short>(m_cursor.y);
}

void c_draw_string::get_cursor(real_point2d * cursor) const
{
    assert_tag_debug_untracked_jul_11_2011(852, cursor!=NULL);
    *cursor = m_cursor;
}

bool c_draw_string::compute_char_string_bounds(c_font_cache_base * font_cache, char const * string, short_rectangle2d * text_bounds, short_rectangle2d * cursor_bounds)
{
    utf32 buffer[k_draw_string_utf32_buffer_length];
    assert_tag_debug_untracked_jul_11_2011(868, string!=NULL);
    ascii_string_to_utf32_string(string, k_draw_string_escape_table, buffer, k_draw_string_utf32_buffer_length, NULL);
    bool result = compute_utf32_string_bounds(font_cache, buffer, text_bounds, cursor_bounds);
    return result;
}

bool c_draw_string::compute_wchar_string_bounds(c_font_cache_base * font_cache, wchar_t const * string, short_rectangle2d * text_bounds, short_rectangle2d * cursor_bounds)
{
    utf32 buffer[k_draw_string_utf32_buffer_length];
    assert_tag_debug_untracked_jul_11_2011(884, string!=NULL);
    wchar_string_to_utf32_string(string, k_draw_string_escape_table, buffer, k_draw_string_utf32_buffer_length, NULL);
    bool result = compute_utf32_string_bounds(font_cache, buffer, text_bounds, cursor_bounds);
    return result;
}

bool c_draw_string::compute_utf32_string_bounds(c_font_cache_base * font_cache, utf32 const * string, short_rectangle2d * text_bounds, short_rectangle2d * cursor_bounds)
{
    bool result = false;
    if (text_bounds != NULL || cursor_bounds != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(901, valid_state());
        m_text_bounds.y0 = 32767.0f;
        m_text_bounds.x0 = 32767.0f;
        m_text_bounds.y1 = -32768.0f;
        m_text_bounds.x1 = -32768.0f;
        m_flags.set(_text_compute_bounds, true);
        result = c_draw_string::draw(font_cache, string);
        m_flags.set(_text_compute_bounds, false);
        if (cursor_bounds != NULL)
        {
            cursor_bounds->x0 = static_cast<short>(m_cursor.x);
            cursor_bounds->x1 = static_cast<short>(m_cursor.x + 1.0f);
            cursor_bounds->y0 = static_cast<short>(m_cursor.y - static_cast<float>(m_font_header->ascending_height));
            cursor_bounds->y1 = static_cast<short>(m_cursor.y + static_cast<float>(m_font_header->descending_height));
        }
        if (text_bounds != NULL)
        {
            text_bounds->x0 = static_cast<short>(m_text_bounds.x0);
            text_bounds->x1 = static_cast<short>(m_text_bounds.x1);
            text_bounds->y0 = static_cast<short>(m_text_bounds.y0);
            text_bounds->y1 = static_cast<short>(m_text_bounds.y1);
        }
    }
    return result;
}

bool c_draw_string::precache_char_string_for_font(c_font_cache_base * font_cache, char const * string, e_font_id font)
{
    utf32 buffer[k_draw_string_utf32_buffer_length];
    ascii_string_to_utf32_string(string, k_draw_string_escape_table, buffer, k_draw_string_utf32_buffer_length, NULL);
    return precache_utf32_string_for_font(font_cache, buffer, font);
}

bool c_draw_string::precache_wchar_string_for_font(c_font_cache_base * font_cache, wchar_t const * string, e_font_id font)
{
    utf32 buffer[k_draw_string_utf32_buffer_length];
    wchar_string_to_utf32_string(string, k_draw_string_escape_table, buffer, k_draw_string_utf32_buffer_length, NULL);
    return precache_utf32_string_for_font(font_cache, buffer, font);
}

bool c_draw_string::precache_utf32_string_for_font(c_font_cache_base * font_cache, utf32 const * string, e_font_id font)
{
    s_parse_string_state parse_state;
    bool result = parse_string_new(font, string, &parse_state);
    if (result)
    {
        do
        {
            parse_string(&parse_state);
            if (parse_state.current_token == _parse_token_character)
            {
                bool predicted = predict_character(font_cache, font, static_cast<e_utf32>(parse_state.current_character.character));
                result &= predicted;
            }
        }
        while (parse_state.current_token != _parse_token_end);
    }
    return result;
}

bool c_draw_string::precache_char_string(c_font_cache_base * font_cache, char const * string)
{
    return precache_char_string_for_font(font_cache, string, m_font);
}

bool c_draw_string::precache_wchar_string(c_font_cache_base * font_cache, wchar_t const * string)
{
    return precache_wchar_string_for_font(font_cache, string, m_font);
}

bool c_draw_string::precache_utf32_string(c_font_cache_base * font_cache, utf32 const * string)
{
    return precache_utf32_string_for_font(font_cache, string, m_font);
}

bool c_draw_string::draw_internal(c_font_cache_base * font_cache, utf32 const * string)
{
    static long s_profile_definition_index;
    static unsigned long s_profile_definition_flags = 0;
    if ((s_profile_definition_flags & 1) == 0)
    {
        s_profile_definition_flags |= 1;
        s_profile_definition_index = profiler_add_new_definition("draw_string_draw_internal", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1009);
    }
    c_profile_instance profile_instance(s_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }
    bool draw_next = m_flags.test(_text_draw_more);
    bool succeeded = false;
    real_rectangle2d cur_bounds = m_bounds;
    assert_tag_debug_untracked_jul_11_2011(1020, valid_state());

    s_parse_string_state scan_state;
    short cur_stop;
    short line_ctr;
    short tab_rows;
    short limit_lines;
    bool inited;

    if (draw_next)
    {
        memcpy(&scan_state, &m_saved_parse_state, sizeof(scan_state));
        scan_state.string_index = 0;
        scan_state.string = string;
        cur_stop = m_saved_tab_stop_index;
        line_ctr = m_saved_line_count;
        tab_rows = m_saved_tab_stop_line_count;
        limit_lines = m_saved_max_line_count;
        cur_bounds.x0 = m_cursor.x;
        inited = recache_font_header();
    }
    else
    {
        cur_stop = 0;
        line_ctr = 0;
        tab_rows = 0;
        limit_lines = 0;
        m_cursor.x = cur_bounds.x0;
        m_cursor.y = cur_bounds.y0;
        inited = parse_string_new(m_font, string, &scan_state);
    }

    if (inited)
    {
        long iteration = 0;
        do
        {
            iteration++;
            e_text_justification justify = m_justification;
            real_rectangle2d out_rect = cur_bounds;
            if (m_tab_stop_count > 0)
            {
                vassert_tag_debug_untracked_jul_11_2011(1069, cur_stop>=0 && cur_stop<=m_tab_stop_count, "tab_stop_index>=0 && tab_stop_index<=m_tab_stop_count");
                if (cur_stop != 0)
                {
                    out_rect.x0 = get_final_adjusted_scale() * static_cast<float>(m_tab_stops[cur_stop - 1]);
                }
                else if (line_ctr != 0)
                {
                    out_rect.x0 += get_final_adjusted_scale() * static_cast<float>(m_paragraph_indent);
                }
                else
                {
                    out_rect.x0 += get_final_adjusted_scale() * static_cast<float>(m_initial_indent);
                }
                if (cur_stop < m_tab_stop_count)
                {
                    out_rect.x1 = get_final_adjusted_scale() * static_cast<float>(m_tab_stops[cur_stop]);
                }
            }
            else if (line_ctr != 0)
            {
                out_rect.x0 += get_final_adjusted_scale() * static_cast<float>(m_paragraph_indent);
            }
            else
            {
                out_rect.x0 += get_final_adjusted_scale() * static_cast<float>(m_initial_indent);
            }

            if (!draw_next || iteration != 1 || m_cursor.x <= out_rect.x0)
            {
                m_cursor.x = out_rect.x0 + get_final_adjusted_scale() * static_cast<float>(m_font_header->leading_width);
            }

            m_cursor.y = out_rect.y0 + get_final_adjusted_scale() * static_cast<float>(
                m_font_header->ascending_height +
                (line_ctr + tab_rows) *
                    (m_font_header->ascending_height +
                     m_font_header->descending_height +
                     m_height_adjust +
                     m_font_header->leading_height));

            s_parse_string_state cached_state = scan_state;
            s_line_results row_results;
            row_results = build_one_line_of_text_to_draw(font_cache, &scan_state, &out_rect, get_final_adjusted_scale());
            scan_state.string_index = row_results.end_index;

            switch (justify)
            {
                case _text_justification_left:
                    break;
                case _text_justification_center:
                    m_cursor.x = out_rect.x0 + ((out_rect.x1 - out_rect.x0) - row_results.width) * 0.5f;
                    break;
                case _text_justification_right:
                    m_cursor.x = (out_rect.x0 + (out_rect.x1 - out_rect.x0) - row_results.width) - static_cast<float>(m_font_header->leading_width);
                    break;
            }

            if (m_cursor.y < out_rect.y1)
            {
                real_rectangle2d saved_bounds = m_bounds;
                m_bounds = out_rect;
                draw_partial(font_cache, &cached_state, row_results.end_index);
                m_bounds = saved_bounds;
            }

            switch (scan_state.current_token)
            {
                case _parse_token_character:
                    tab_rows = tab_rows + 1;
                    if (tab_rows > limit_lines)
                    {
                        limit_lines = tab_rows;
                    }
                    break;
                case _parse_token_tab:
                    if (cur_stop < m_tab_stop_count)
                    {
                        cur_stop = cur_stop + 1;
                        tab_rows = 0;
                    }
                    break;
                case _parse_token_justification:
                    tab_rows = 0;
                    break;
                case _parse_token_style:
                    break;
                case _parse_token_font:
                    break;
                case _parse_token_color:
                    break;
                case _parse_token_newline:
                    cur_stop = 0;
                    tab_rows = 0;
                    line_ctr += limit_lines + 1;
                    limit_lines = 0;
                    break;
                case _parse_token_end:
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(1185, "unreachable");
                    break;
            }

            cur_bounds = m_bounds;
        }
        while (scan_state.current_token != _parse_token_end);

        memcpy(&m_saved_parse_state, &scan_state, sizeof(scan_state));
        m_saved_tab_stop_index = cur_stop;
        m_saved_line_count = line_ctr;
        m_saved_tab_stop_line_count = tab_rows;
        m_saved_max_line_count = limit_lines;

        if (m_justification != _text_justification_left)
        {
            m_cursor.x = cur_bounds.x0;
        }
        succeeded = true;
    }
    return succeeded;
}

void c_draw_string::adjust_bounds_for_vertical_alignment(c_font_cache_base * font_cache, utf32 const * string, real_rectangle2d * out_bounds, bool center, bool align_bottom)
{
    assert_tag_debug_untracked_jul_11_2011(1218, center || align_bottom);
    short_rectangle2d string_bounds;
    compute_utf32_string_bounds(
        font_cache,
        string,
        set_rectangle2d(
            &string_bounds,
            static_cast<short>(m_bounds.x0),
            static_cast<short>(m_bounds.y0),
            static_cast<short>(m_bounds.x1),
            static_cast<short>(m_bounds.y1)),
        NULL);
    float text_height = static_cast<float>(string_bounds.y1 - string_bounds.y0);
    float bounds_height = m_bounds.y1 - m_bounds.y0;
    out_bounds->x0 = static_cast<float>(string_bounds.x0);
    out_bounds->x1 = static_cast<float>(string_bounds.x1);
    out_bounds->y0 = static_cast<float>(string_bounds.y0);
    out_bounds->y1 = static_cast<float>(string_bounds.y1);
    if (center)
    {
        out_bounds->y0 = (m_bounds.y0 + bounds_height * 0.5f) - text_height * 0.5f;
        out_bounds->y1 = out_bounds->y0 + text_height;
    }
    else if (align_bottom)
    {
        out_bounds->y1 = m_bounds.y1;
        out_bounds->y0 = out_bounds->y1 - text_height;
    }
}

e_font_id c_draw_string::get_styled_font(void) const
{
    e_font_id styled_font = m_font;
    return styled_font;
}

bool c_draw_string::parse_string_new(e_font_id font, utf32 const * string, s_parse_string_state * parse_string_state)
{
    assert_tag_debug_untracked_jul_11_2011(1271, parse_string_state!=NULL);
    memset(parse_string_state, 0, sizeof(*parse_string_state));
    parse_string_state->string = string;
    parse_string_state->current_font = font;
    parse_string_state->previous_font = parse_string_state->current_font;
    get_color(&parse_string_state->base_color);
    parse_string_state->current_color = *global_real_argb_white;
    parse_string_state->current_justification = get_justification();
    parse_string_state->previous_justification = parse_string_state->current_justification;
    return recache_font_header();
}

e_text_justification c_draw_string::get_justification(void) const
{
    return m_justification;
}

void c_draw_string::parse_string(s_parse_string_state * parse_string_state)
{
    utf32 character;
    e_parse_token_type item = static_cast<e_parse_token_type>(-1);
    assert_tag_debug_untracked_jul_11_2011(1291, parse_string_state!=NULL);
    do
    {
        character = parse_string_state->string[parse_string_state->string_index++];
        switch (character.character)
        {
            case k_unicode_private_use_style_plain:
                set_style(_text_style_plain);
                item = _parse_token_style;
                break;
            case k_unicode_private_use_style_italic:
                set_style(static_cast<e_text_style>(1));
                item = _parse_token_style;
                break;
            case k_unicode_private_use_style_bold:
                set_style(static_cast<e_text_style>(0));
                item = _parse_token_style;
                break;
            case k_unicode_private_use_style_condense:
                set_style(static_cast<e_text_style>(2));
                item = _parse_token_style;
                break;
            case k_unicode_private_use_style_underline:
                set_style(static_cast<e_text_style>(3));
                item = _parse_token_style;
                break;
            case k_unicode_private_use_justification_left:
                parse_string_state->previous_justification = parse_string_state->current_justification;
                parse_string_state->current_justification = _text_justification_left;
                item = _parse_token_justification;
                break;
            case k_unicode_private_use_justification_right:
                parse_string_state->previous_justification = parse_string_state->current_justification;
                parse_string_state->current_justification = _text_justification_right;
                item = _parse_token_justification;
                break;
            case k_unicode_private_use_justification_center:
                parse_string_state->previous_justification = parse_string_state->current_justification;
                parse_string_state->current_justification = _text_justification_center;
                item = _parse_token_justification;
                break;
            case k_unicode_private_use_justification_revert:
                parse_string_state->current_justification = parse_string_state->previous_justification;
                item = _parse_token_justification;
                break;
            case k_unicode_private_use_font_change_sequence_start:
            {
                long characters_read;
                e_font_id world;
                utf32 const * sequence = &parse_string_state->string[parse_string_state->string_index - 1];
                if (utf32_get_font_change_character_sequence(sequence, &characters_read, &world))
                {
                    parse_string_state->previous_font = parse_string_state->current_font;
                    parse_string_state->current_font = world;
                    parse_string_state->string_index += characters_read - 1;
                    item = _parse_token_font;
                }
                else
                {
                    parse_string_state->can_line_break = m_flags.test(_text_wrap_horizontally) ? utf32_can_line_break(parse_string_state->current_character, character) : false;
                    item = _parse_token_character;
                }
                break;
            }
            case k_unicode_private_use_font_revert:
                parse_string_state->current_font = parse_string_state->previous_font;
                item = _parse_token_font;
                break;
            case k_unicode_private_use_color_change_sequence_start:
            {
                long characters_read;
                unsigned long new_color;
                utf32 const * sequence = &parse_string_state->string[parse_string_state->string_index - 1];
                if (utf32_get_color_change_character_sequence(sequence, &characters_read, &new_color))
                {
                    pixel32_to_real_argb_color(new_color, &parse_string_state->current_color);
                    parse_string_state->string_index += characters_read - 1;
                    item = _parse_token_color;
                }
                else
                {
                    parse_string_state->can_line_break = m_flags.test(_text_wrap_horizontally) ? utf32_can_line_break(parse_string_state->current_character, character) : false;
                    item = _parse_token_character;
                }
                break;
            }
            case k_unicode_private_use_color_revert:
                parse_string_state->current_color = *global_real_argb_white;
                item = _parse_token_color;
                break;
            case '\r':
                item = _parse_token_newline;
                break;
            case '\t':
                item = _parse_token_tab;
                break;
            case '\n':
                break;
            case 0:
                item = _parse_token_end;
                break;
            default:
                parse_string_state->can_line_break = m_flags.test(_text_wrap_horizontally) ? utf32_can_line_break(parse_string_state->current_character, character) : false;
                item = _parse_token_character;
                break;
        }
    }
    while (item == static_cast<e_parse_token_type>(-1));

    switch (parse_string_state->previous_token)
    {
        case _parse_token_character:
            parse_string_state->previous_character = parse_string_state->current_character;
            break;
        default:
            parse_string_state->previous_character.character = 0;
            break;
    }
    parse_string_state->previous_token = parse_string_state->current_token;
    parse_string_state->current_token = item;
    parse_string_state->current_character = character;
}

void c_draw_string::draw_partial(c_font_cache_base * font_cache, s_parse_string_state * parse_state, long length)
{
    float next = get_final_adjusted_scale();
    float context = -32768.0f;
    float mode = -32768.0f;
    float kind = 32767.0f;
    float info = 32767.0f;
    next = CEILING(next, 1.0f);
    if (m_bounds.x0 > context)
    {
        context = m_bounds.x0;
    }
    if (m_bounds.x1 < kind)
    {
        kind = m_bounds.x1;
    }
    if (m_bounds.y0 > mode)
    {
        mode = m_bounds.y0;
    }
    if (m_bounds.y1 < info)
    {
        info = m_bounds.y1;
    }
    if (m_clip_bounds.x0 > context)
    {
        context = m_clip_bounds.x0;
    }
    if (m_clip_bounds.x1 < kind)
    {
        kind = m_clip_bounds.x1;
    }
    if (m_clip_bounds.y0 > mode)
    {
        mode = m_clip_bounds.y0;
    }
    if (m_clip_bounds.y1 < info)
    {
        info = m_clip_bounds.y1;
    }

    if (context < kind && mode < info)
    {
        while (parse_state->string_index < length)
        {
            s_font_character const * end = NULL;
            parse_string(parse_state);
            if (parse_state->current_character.character == 0)
            {
                assert_tag_debug_untracked_jul_11_2011(1498, parse_state->string_index==length);
                break;
            }
            if (parse_state->current_token == _parse_token_character && utf32_isprint(parse_state->current_character))
            {
                if (precache_character(font_cache, m_font, static_cast<e_utf32>(parse_state->current_character.character), &end))
                {
                    float prev_work = 0.0f;
                    float prev_prior = 0.0f;
                    float next_item = static_cast<float>(GLYPH_CHAR(end)->bitmap_width);
                    float next_data = static_cast<float>(GLYPH_CHAR(end)->bitmap_height);
                    float prev_spare = get_final_adjusted_scale() * static_cast<float>(font_get_kerning_pair_offset(m_font_header, parse_state->previous_character.character, parse_state->current_character.character));
                    float prev_other = get_final_adjusted_scale() * static_cast<float>(GLYPH_CHAR(end)->bitmap_origin_x);
                    float prev_metric_val = prev_other + prev_spare + m_cursor.x;
                    float next_desc = m_cursor.y - get_final_adjusted_scale() * static_cast<float>(GLYPH_CHAR(end)->bitmap_origin_y);

                    if ((prev_metric_val + next_item) * next > kind)
                    {
                        next_item = kind - prev_metric_val;
                    }
                    if (prev_metric_val < context)
                    {
                        prev_work = context - prev_metric_val;
                        prev_metric_val = context;
                        next_item -= prev_work;
                    }
                    if ((next_desc + next_data) * next > info)
                    {
                        next_data = info - next_desc;
                    }
                    if (next_desc < mode)
                    {
                        prev_prior = mode - next_desc;
                        next_desc = mode;
                        next_data -= prev_prior;
                    }

                    if (next_item > 0.0f && next_data > 0.0f)
                    {
                        if (m_flags.test(_text_compute_bounds))
                        {
                            text_bounds_draw_character(prev_metric_val, next_desc, next_item, next_data);
                        }
                        else
                        {
                            argb_color child;
                            real_argb_colors_multiply(&parse_state->base_color, &parse_state->current_color, &child);
                            unsigned long pixel_color = real_argb_color_to_pixel32(&child);
                            unsigned long shadow_pixel = real_argb_color_to_pixel32(&m_shadow_color);
                            if (utf32_ismonochrome(parse_state->current_character))
                            {
                                pixel_color |= 0x00FFFFFF;
                            }
                            draw_character(font_cache, m_font, static_cast<e_utf32>(parse_state->current_character.character), pixel_color, shadow_pixel, prev_metric_val, next_desc, prev_work, prev_prior, next_item, next_data);
                        }
                    }

                    m_cursor.x += (get_final_adjusted_scale() * static_cast<float>(GLYPH_CHAR(end)->character_width) + prev_other) + prev_spare;
                }
            }
        }
    }
}

bool c_draw_string::recache_font_header(void)
{
    e_font_id styled_font = get_styled_font();
    m_font_header = font_get_header(styled_font);
    return m_font_header != NULL;
}

void c_draw_string::text_bounds_draw_character(float x, float y, float width, float height)
{
    float max_x = x + get_final_adjusted_scale() * width + 1.0f;
    float max_y = y + get_final_adjusted_scale() * height + 1.0f;
    if (x < m_text_bounds.x0)
    {
        m_text_bounds.x0 = x;
    }
    if (y < m_text_bounds.y0)
    {
        m_text_bounds.y0 = y;
    }
    if (max_x > m_text_bounds.x1)
    {
        m_text_bounds.x1 = max_x;
    }
    if (max_y > m_text_bounds.y1)
    {
        m_text_bounds.y1 = max_y;
    }
}

c_draw_string::s_line_results c_draw_string::build_one_line_of_text_to_draw(c_font_cache_base * font_cache, s_parse_string_state * parse_state, real_rectangle2d const * bounds, float scale)
{
    long measure = -1;
    long end_idx = 0;
    float start_offset = 0.0f;
    long avail_width = 0;
    long draw_pos = 0;
    bool line_batch = false;
    float line_done;
    assert_tag_debug_untracked_jul_11_2011(1640, parse_state!=NULL);

    while (!line_batch)
    {
        bool params = false;
        parse_string(parse_state);
        switch (parse_state->current_token)
        {
            case _parse_token_character:
            {
                s_font_character const * token = NULL;
                if (precache_character(font_cache, m_font, static_cast<e_utf32>(parse_state->current_character.character), &token))
                {
                    float high = scale * static_cast<float>(font_get_kerning_pair_offset(m_font_header, parse_state->previous_character.character, parse_state->current_character.character));
                    float target = scale * static_cast<float>(GLYPH_CHAR(token)->bitmap_origin_x);
                    float low = scale * static_cast<float>(GLYPH_CHAR(token)->character_width);
                    float record = scale * static_cast<float>(GLYPH_CHAR(token)->character_width);
                    if (parse_state->can_line_break)
                    {
                        avail_width = end_idx;
                        line_done = start_offset;
                    }
                    if (m_cursor.x + start_offset + high + target + record < bounds->x1 || draw_pos == 0)
                    {
                        start_offset += high + target + low;
                        draw_pos++;
                    }
                    else if (m_flags.test(_text_wrap_horizontally))
                    {
                        if (avail_width > 0)
                        {
                            end_idx = avail_width;
                            start_offset = line_done;
                            parse_state->current_token = _parse_token_newline;
                            if (utf32_isspace(parse_state->string[end_idx]))
                            {
                                end_idx++;
                            }
                            params = true;
                        }
                        line_batch = true;
                    }
                }
                break;
            }
            case _parse_token_justification:
            case _parse_token_style:
            case _parse_token_font:
            case _parse_token_color:
                break;
            default:
                line_batch = true;
                break;
        }
        if (!params)
        {
            end_idx = parse_state->string_index;
        }
        measure = parse_state->current_token;
    }

    s_line_results cur_result;
    cur_result.end_index = end_idx;
    cur_result.width = start_offset;
    return cur_result;
}

float draw_string_get_glyph_scaling_for_display_settings(void)
{
    e_authored_ui_aspect_ratio current_aspect_ratio = interface_get_closest_authored_ui_aspect_ratio();
    float scale = 1.0f;
    if (current_aspect_ratio == _authored_ui_aspect_ratio_16x9)
    {
    }
    else
    {
        s_user_interface_shared_globals const * globals = user_interface_shared_tag_globals_try_and_get();
        if (globals != NULL)
        {
            scale = CEILING(
                globals->aspect_ratio_content_scale_factor[current_aspect_ratio].i,
                globals->aspect_ratio_content_scale_factor[current_aspect_ratio].j);
        }
        else
        {
            float const k_fallback_display_resolution_scale_adjustment[2] = { 1.0f, 0.73f };
            assert_tag_debug_untracked_jul_11_2011(1767, VALID_INDEX(current_aspect_ratio, NUMBEROF(k_fallback_display_resolution_scale_adjustment)));
            scale = k_fallback_display_resolution_scale_adjustment[current_aspect_ratio];
        }
    }
    return scale;
}

void unicode_set_font_change_character_sequence(e_font_id font, wchar_t * const sequence)
{
    assert_tag_debug_untracked_jul_11_2011(1781, VALID_INDEX(font, k_public_font_id_count));
    assert_tag_debug_untracked_jul_11_2011(1782, sequence!=NULL);
    sequence[0] = static_cast<wchar_t>(k_unicode_private_use_font_change_sequence_start);
    sequence[1] = static_cast<wchar_t>(font | k_unicode_private_use_font_change_mask);
}

bool utf32_get_font_change_character_sequence(utf32 const * sequence, long * characters_parsed, e_font_id * font)
{
    assert_tag_debug_untracked_jul_11_2011(1797, sequence!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1798, characters_parsed!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1799, font!=NULL);
    bool valid;
    *characters_parsed = 0;
    if (sequence[0].character == k_unicode_private_use_font_change_sequence_start &&
        (sequence[1].character & 0xFF00) == k_unicode_private_use_font_change_mask &&
        VALID_INDEX(static_cast<long>(sequence[1].character & 0xFF), k_public_font_id_count))
    {
        *characters_parsed = 2;
        *font = static_cast<e_font_id>(sequence[1].character & 0xFF);
        valid = true;
    }
    else
    {
        valid = false;
    }
    return valid;
}

void unicode_set_color_change_character_sequence(unsigned long argb_color, wchar_t * const sequence)
{
    assert_tag_debug_untracked_jul_11_2011(1825, sequence!=NULL);
    sequence[0] = static_cast<wchar_t>(k_unicode_private_use_color_change_sequence_start);
    sequence[1] = static_cast<wchar_t>((argb_color >> 24) | k_unicode_private_use_color_change_mask);
    sequence[2] = static_cast<wchar_t>(((argb_color >> 16) & 0xFF) | k_unicode_private_use_color_change_mask);
    sequence[3] = static_cast<wchar_t>(((argb_color >> 8) & 0xFF) | k_unicode_private_use_color_change_mask);
    sequence[4] = static_cast<wchar_t>((argb_color & 0xFF) | k_unicode_private_use_color_change_mask);
}

bool utf32_get_color_change_character_sequence(utf32 const * sequence, long * characters_parsed, unsigned long * argb_color)
{
    assert_tag_debug_untracked_jul_11_2011(1843, sequence!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1844, characters_parsed!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1845, argb_color!=NULL);
    bool valid;
    *characters_parsed = 0;
    if (sequence[0].character == k_unicode_private_use_color_change_sequence_start &&
        (sequence[1].character & 0xFF00) == k_unicode_private_use_color_change_mask &&
        (sequence[2].character & 0xFF00) == k_unicode_private_use_color_change_mask &&
        (sequence[3].character & 0xFF00) == k_unicode_private_use_color_change_mask &&
        (sequence[4].character & 0xFF00) == k_unicode_private_use_color_change_mask)
    {
        *argb_color = ((sequence[1].character & 0xFF) << 24) |
                      ((sequence[2].character & 0xFF) << 16) |
                      ((sequence[3].character & 0xFF) << 8) |
                      (sequence[4].character & 0xFF);
        valid = true;
        *characters_parsed = k_unicode_private_use_color_change_sequence_length;
    }
    else
    {
        valid = false;
    }
    return valid;
}

void ascii_parse_set_color_sequence(char const * in_src, char const ** out_src, utf32 * result, long result_max_length, long * characters_produced)
{
    unsigned long parsed_color = 0;
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(1941, in_src[0]=='|' && in_src[1]=='k');
    valid &= parse_ascii_hexadecimal_digit(in_src[2], 28, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[3], 24, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[4], 20, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[5], 16, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[6], 12, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[7], 8, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[8], 4, &parsed_color);
    valid &= parse_ascii_hexadecimal_digit(in_src[9], 0, &parsed_color);
    if (valid)
    {
        assert_tag_debug_untracked_jul_11_2011(1951, true);
        assert_tag_debug_untracked_jul_11_2011(1958, result_max_length>=k_unicode_private_use_color_change_sequence_length);
        result[0].character = k_unicode_private_use_color_change_sequence_start;
        result[1].character = (parsed_color >> 24) | k_unicode_private_use_color_change_mask;
        result[2].character = ((parsed_color >> 16) & 0xFF) | k_unicode_private_use_color_change_mask;
        result[3].character = ((parsed_color >> 8) & 0xFF) | k_unicode_private_use_color_change_mask;
        result[4].character = (parsed_color & 0xFF) | k_unicode_private_use_color_change_mask;
        *out_src = in_src + 10;
        *characters_produced = k_unicode_private_use_color_change_sequence_length;
    }
    else
    {
        *out_src = in_src + 2;
        *characters_produced = 0;
    }
}

bool parse_ascii_hexadecimal_digit(char digit, long shift_bits, unsigned long * out_value)
{
    unsigned long nibble;
    if (digit >= '0' && digit <= '9')
    {
        nibble = digit - '0';
    }
    else if (digit >= 'a' && digit <= 'f')
    {
        nibble = digit + 10 - 'a';
    }
    else if (digit >= 'A' && digit <= 'F')
    {
        nibble = digit + 10 - 'A';
    }
    else
    {
        return false;
    }
    *out_value |= nibble << shift_bits;
    return true;
}

void wchar_parse_set_color_sequence(wchar_t const * in_src, wchar_t const ** out_src, utf32 * result, long result_max_length, long * characters_produced)
{
    unsigned long parsed_color = 0;
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(1988, in_src[0]==L'|' && in_src[1]==L'k');
    valid &= parse_wchar_hexadecimal_digit(in_src[2], 28, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[3], 24, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[4], 20, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[5], 16, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[6], 12, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[7], 8, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[8], 4, &parsed_color);
    valid &= parse_wchar_hexadecimal_digit(in_src[9], 0, &parsed_color);
    if (valid)
    {
        assert_tag_debug_untracked_jul_11_2011(1998, true);
        assert_tag_debug_untracked_jul_11_2011(2005, result_max_length>=k_unicode_private_use_color_change_sequence_length);
        result[0].character = k_unicode_private_use_color_change_sequence_start;
        result[1].character = (parsed_color >> 24) | k_unicode_private_use_color_change_mask;
        result[2].character = ((parsed_color >> 16) & 0xFF) | k_unicode_private_use_color_change_mask;
        result[3].character = ((parsed_color >> 8) & 0xFF) | k_unicode_private_use_color_change_mask;
        result[4].character = (parsed_color & 0xFF) | k_unicode_private_use_color_change_mask;
        *out_src = in_src + 10;
        *characters_produced = k_unicode_private_use_color_change_sequence_length;
    }
    else
    {
        *out_src = in_src + 2;
        *characters_produced = 0;
    }
}

bool parse_wchar_hexadecimal_digit(wchar_t digit, long shift_bits, unsigned long * out_value)
{
    unsigned long nibble;
    if (digit >= L'0' && digit <= L'9')
    {
        nibble = digit - L'0';
    }
    else if (digit >= L'a' && digit <= L'f')
    {
        nibble = digit + 10 - L'a';
    }
    else if (digit >= L'A' && digit <= L'F')
    {
        nibble = digit + 10 - L'A';
    }
    else
    {
        return false;
    }
    *out_value |= nibble << shift_bits;
    return true;
}

void wchar_string_to_clean_wchar_string(wchar_t const * source, wchar_t * destination, long max_length, long * out_chars_removed)
{
    enum { k_result_buffer_length = 8 };
    s_escape_table const * table_ptr = k_draw_string_escape_table;
    wchar_t const * read_ptr = source;
    wchar_t * dst_ptr = destination;
    long buffer_count = max_length;
    long total_removed = 0;

    while (buffer_count > 0)
    {
        long read_count;
        long characters_produced;
        utf32 decoded[k_result_buffer_length];
        utf32 first_char = wchar_string_to_utf32_characters(
            read_ptr,
            table_ptr,
            &read_ptr,
            &read_count,
            decoded,
            k_result_buffer_length,
            &characters_produced);
        *dst_ptr = static_cast<wchar_t>(first_char.character & 0xFFFF);
        if (characters_produced >= buffer_count)
        {
            *dst_ptr = 0;
        }
        else
        {
            total_removed += read_count;
            if (characters_produced > 1)
            {
                long char_index = 0;
                assert_tag_debug_untracked_jul_11_2011(2059, characters_produced<=k_result_buffer_length);
                while (char_index < characters_produced)
                {
                    *dst_ptr = static_cast<wchar_t>(decoded[char_index].character & 0xFFFF);
                    char_index++;
                }
            }
        }
        if (*dst_ptr == 0)
        {
            break;
        }
        dst_ptr += characters_produced;
        buffer_count -= characters_produced;
        assert_tag_debug_untracked_jul_11_2011(2077, buffer_count>0);
    }

    if (out_chars_removed != NULL)
    {
        *out_chars_removed = total_removed;
    }
}

real_rectangle2d * offset_real_rectangle2d(real_rectangle2d * rectangle, float dx, float dy)
{
    rectangle->x0 += dx;
    rectangle->y0 += dy;
    rectangle->x1 += dx;
    rectangle->y1 += dy;
    return rectangle;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
