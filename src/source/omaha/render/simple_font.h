#pragma once
#ifndef __SIMPLE_FONT_H__
#define __SIMPLE_FONT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_simple_font_screen_display
{
public:
    c_simple_font_screen_display(void);
    ~c_simple_font_screen_display(void);
    bool open_session(float scale);
    void close_session(void);
    void draw(long column, long row, unsigned long color, char const * format, ...);
    void get_text_row_column_from_screen_pos(union int16_point2d position, long * column, long * row) const;
    void get_text_row_column_from_screen_pos(union real_point2d const * position, long * column, long * row) const;
    void get_screen_pos_from_text_column_row(long column, long row, union int16_point2d * position) const;
    long get_column_width(long column_count) const { return m_max_column / column_count; }
    long get_max_column(void) const;
    long get_max_row(void) const;

private:
    bool m_print_session_open;
    long m_base_x;
    long m_base_y;
    long m_total_width;
    long m_total_height;
    long m_char_width;
    long m_char_height;
    long m_max_column;
    long m_max_row;
    char m_buffer[1024];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMPLE_FONT_H__

