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
    k_public_font_id_count = 11,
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
union real_rectangle2d;
union real_point2d;
enum e_utf32;
struct s_font_character;
struct s_font_header;
struct dynamic_screen_vertex;
struct s_draw_string_fields;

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
public:
    enum e_text_flags
    {
        _text_wrap_horizontally = 0,
        _text_wrap_vertically,
        _text_center_vertically,
        _text_align_bottom_vertically,
        _text_compute_bounds,
        _text_precache_required,
        _text_draw_more,
        k_text_flag_count,
    };

    enum e_parse_token_type
    {
        _parse_token_end = 0,
        _parse_token_newline,
        _parse_token_tab,
        _parse_token_justification,
        _parse_token_style,
        _parse_token_font,
        _parse_token_color,
        _parse_token_character,
        k_parse_token_count,
    };

    struct s_parse_string_state;
    struct s_line_results;

    bool valid_state(void) const;
    void set_permutation_proc(bool (*proc)(dynamic_screen_vertex *, void *), void * user_data);
    unsigned long get_color(void) const;
    argb_color * get_color(argb_color * color) const;
    unsigned long get_shadow_color(void) const;
    argb_color * get_shadow_color(argb_color * color) const;
    void set_color(unsigned long color);
    void set_color_deprecated(unsigned long color, bool allow_overbright);
    void set_color_deprecated(argb_color const * color, bool allow_overbright);
    void set_shadow_color(unsigned long color);
    void set_indents(short initial_indent, short paragraph_indent);
    void set_wrap_vertically(bool wrap);
    void set_center_vertically(bool center);
    void set_align_bottom_vertically(bool align_bottom);
    void set_height_adjust(short height_adjust);
    void set_initial_indent(short initial_indent);
    void set_paragraph_indent(short paragraph_indent);
    void set_bounds(short_rectangle2d const * bounds, short_rectangle2d const * clip_bounds);
    void set_bounds(real_rectangle2d const * bounds, real_rectangle2d const * clip_bounds);
    void set_bounds(real_rectangle2d const * bounds);
    short_rectangle2d * get_bounds(short_rectangle2d * bounds) const;
    real_rectangle2d * get_bounds(real_rectangle2d * bounds) const;
    void set_precache_required(bool precache_required);
    bool draw_more(c_font_cache_base * font_cache, wchar_t const * string);
    bool draw_more(c_font_cache_base * font_cache, utf32 const * string);
    void get_cursor(real_point2d * cursor) const;
    bool compute_char_string_bounds(c_font_cache_base * font_cache, char const * string, short_rectangle2d * text_bounds, short_rectangle2d * cursor_bounds);
    bool compute_wchar_string_bounds(c_font_cache_base * font_cache, wchar_t const * string, short_rectangle2d * text_bounds, short_rectangle2d * cursor_bounds);
    bool compute_utf32_string_bounds(c_font_cache_base * font_cache, utf32 const * string, short_rectangle2d * text_bounds, short_rectangle2d * cursor_bounds);
    bool precache_char_string_for_font(c_font_cache_base * font_cache, char const * string, e_font_id font);
    bool precache_utf32_string_for_font(c_font_cache_base * font_cache, utf32 const * string, e_font_id font);
    bool precache_char_string(c_font_cache_base * font_cache, char const * string);
    bool precache_wchar_string(c_font_cache_base * font_cache, wchar_t const * string);
    bool precache_utf32_string(c_font_cache_base * font_cache, utf32 const * string);
    e_text_justification get_justification(void) const;

private:
    virtual bool predict_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character) = 0;
    virtual bool precache_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character, s_font_character const ** out_character) = 0;
    virtual void draw_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character, unsigned long color, unsigned long shadow_color, float x, float y, float width, float height, float u_offset, float v_offset);

    bool draw_internal(c_font_cache_base * font_cache, utf32 const * string);
    void adjust_bounds_for_vertical_alignment(c_font_cache_base * font_cache, utf32 const * string, real_rectangle2d * out_bounds, bool center, bool align_bottom);
    e_font_id get_styled_font(void) const;
    bool parse_string_new(e_font_id font, utf32 const * string, s_parse_string_state * parse_string_state);
    void parse_string(s_parse_string_state * parse_string_state);
    void draw_partial(c_font_cache_base * font_cache, s_parse_string_state * parse_state, long length);
    bool recache_font_header(void);
    void text_bounds_draw_character(float x, float y, float width, float height);
    s_line_results build_one_line_of_text_to_draw(c_font_cache_base * font_cache, s_parse_string_state * parse_state, real_rectangle2d const * bounds, float scale);

    s_draw_string_fields * get_fields(void) { return reinterpret_cast<s_draw_string_fields *>(m_draw_string_data); }
    s_draw_string_fields const * get_fields(void) const { return reinterpret_cast<s_draw_string_fields const *>(m_draw_string_data); }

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
    virtual bool predict_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character);
    virtual bool precache_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character, s_font_character const ** out_character);
    unsigned char m_simple_font_data[272];
};

class c_hardware_draw_string : public c_draw_string
{
public:
    c_hardware_draw_string(void);

protected:
    virtual bool predict_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character);
    virtual bool precache_character(c_font_cache_base * font_cache, e_font_id font, e_utf32 character, s_font_character const ** out_character);
};


#if defined(__COLOR_MATH_H__) && defined(__STATIC_ARRAYS_H__) && defined(__UNICODE_H__)
struct c_draw_string::s_parse_string_state
{
    long string_index;
    utf32 const * string;
    e_parse_token_type current_token;
    e_parse_token_type previous_token;
    utf32 current_character;
    utf32 previous_character;
    e_font_id current_font;
    e_font_id previous_font;
    argb_color base_color;
    argb_color current_color;
    e_text_justification current_justification;
    e_text_justification previous_justification;
    bool can_line_break;
};

struct c_draw_string::s_line_results
{
    float width;
    long end_index;
};

struct s_draw_string_font_character
{
    short character_width;
    unsigned short packed_size;
    short bitmap_width;
    short bitmap_height;
    short bitmap_origin_x;
    short bitmap_origin_y;
};

struct s_draw_string_fields
{
    void * m_vtable;
    c_flags<c_draw_string::e_text_flags, unsigned long, c_draw_string::k_text_flag_count> m_flags;
    e_font_id m_font;
    s_font_header const * m_font_header;
    e_text_style m_style;
    e_text_justification m_justification;
    e_text_drop_shadow_style m_drop_shadow_style;
    argb_color m_color;
    argb_color m_shadow_color;
    float m_scale;
    float m_display_resolution_scale_adjustment;
    short m_height_adjust;
    short m_tab_stop_count;
    short m_tab_stops[16];
    real_rectangle2d m_bounds;
    real_rectangle2d m_text_bounds;
    real_rectangle2d m_clip_bounds;
    real_point2d m_cursor;
    bool (*m_permutation_proc)(dynamic_screen_vertex *, void *);
    void * m_permutation_proc_data;
    short m_initial_indent;
    short m_paragraph_indent;
    c_draw_string::s_parse_string_state m_saved_parse_state;
    short m_saved_tab_stop_index;
    short m_saved_line_count;
    short m_saved_tab_stop_line_count;
    short m_saved_max_line_count;
};
#endif

/* ---------- prototypes */

extern float draw_string_get_glyph_scaling_for_display_settings(void);
extern void unicode_set_font_change_character_sequence(e_font_id font, wchar_t * const sequence);
extern bool utf32_get_font_change_character_sequence(utf32 const * sequence, long * characters_parsed, e_font_id * font);
extern void unicode_set_color_change_character_sequence(unsigned long argb_color, wchar_t * const sequence);
extern bool utf32_get_color_change_character_sequence(utf32 const * sequence, long * characters_parsed, unsigned long * argb_color);
extern void ascii_parse_set_color_sequence(char const * in_src, char const ** out_src, utf32 * result, long result_max_length, long * characters_produced);
extern bool parse_ascii_hexadecimal_digit(char digit, long shift_bits, unsigned long * out_value);
extern void wchar_parse_set_color_sequence(wchar_t const * in_src, wchar_t const ** out_src, utf32 * result, long result_max_length, long * characters_produced);
extern bool parse_wchar_hexadecimal_digit(wchar_t digit, long shift_bits, unsigned long * out_value);
extern void wchar_string_to_clean_wchar_string(wchar_t const * source, wchar_t * destination, long max_length, long * out_chars_removed);
extern real_rectangle2d * offset_real_rectangle2d(real_rectangle2d * rectangle, float dx, float dy);

/* ---------- globals */

/* ---------- public code */

#endif // __DRAW_STRING_H__
