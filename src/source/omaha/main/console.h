#pragma once
#ifndef __CONSOLE_H__
#define __CONSOLE_H__

/* ---------- headers */

/* ---------- constants */

enum e_status_line_flags
{
    _status_line_inhibit_drawing_bit = 1,
    _status_line_visible_bit = 2,
    _status_line_left_justify_bit = 2,
};

/* ---------- definitions */

struct c_status_line
{
    c_status_line(void);
    char const * printf(char const * format, ...);
    char const * appendf(char const * format, ...);
    char const * printf_va(char const * format, char * argument_list);
    void set_flag(enum e_status_line_flags flag, bool value);
    void set_color(union rgb_color const & color);

    unsigned long m_storage[73];
};

/* ---------- prototypes */

void status_lines_initialize_simple(struct c_status_line * lines, bool * initialized, char const * name, long count);
void status_lines_initialize(struct c_status_line * lines, bool * render_debug_flag, long count);
void status_lines_clear_text(struct c_status_line * lines, long count);
void status_lines_dispose(struct c_status_line * lines, long count);
void status_line_set_flag(struct c_status_line * line, enum e_status_line_flags flag, bool value);
void status_lines_set_flags(struct c_status_line * lines, enum e_status_line_flags flag, bool value, long count);
void status_line_set_color(struct c_status_line * line, union rgb_color const & color);
char const * status_line_printf(struct c_status_line * line, char const * format, ...);
char const * status_line_appendf(struct c_status_line * line, char const * format, ...);
extern void status_line_clear_text(struct c_status_line * line);
extern bool debugging_system_has_focus(void);

extern void status_line_draw(void);
extern void console_close(void);
extern void console_clear(void);
extern void output_message(char const * format, ...);

/* ---------- globals */

extern bool * console_status_render;

/* ---------- public code */

#endif // __CONSOLE_H__
