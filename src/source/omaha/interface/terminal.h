#pragma once
#ifndef __TERMINAL_H__
#define __TERMINAL_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\dialogs\edit_text.h"
#include "omaha\input\input.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

enum
{
    k_terminal_printf_maximum_line_length = 255,
    k_output_maximum_lines = 32,
    k_scroll_minimum_characters = 20,
    k_scroll_maximum_characters = 60,
};

/* ---------- definitions */

struct s_data_array;
union short_rectangle2d;

struct terminal_gets_state
{
    short key_count; // 0x0
    key_stroke keys[32]; // 0x2
    argb_color color; // 0xC4
    char prompt[32]; // 0xD4
    char result[256]; // 0xF4
    short horizontal_scroll_amount; // 0x1F4
    edit_text edit; // 0x1F8
};

struct output_line_datum
{
    short identifier; // 0x0
    long newer_line_index; // 0x4
    long older_line_index; // 0x8
    bool tabstop; // 0xC
    char buffer[255]; // 0xD
    argb_color color; // 0x10C
    float timer; // 0x11C
};

struct s_terminal_globals
{
    bool initialized; // 0x0
    bool suppress_output; // 0x1
    s_data_array * output_lines; // 0x4
    long newest_output_line_index; // 0x8
    long oldest_output_line_index; // 0xC
    terminal_gets_state * input_state; // 0x10
    bool insertion_point_visible; // 0x14
    float insertion_point_toggle_timer; // 0x18
};

struct s_terminal_draw_input_state
{
    long start_character_index; // 0x0
    argb_color color; // 0x4
    s_static_string<288> text; // 0x14
};

struct s_terminal_draw_state
{
    s_terminal_draw_input_state input_state; // 0x0
    long line_count; // 0x134
    s_static_array<output_line_datum, k_output_maximum_lines> output_lines; // 0x138
};

/* ---------- prototypes */

extern void terminal_initialize(void);
extern void terminal_dispose(void);
extern void terminal_clear(void);
extern bool terminal_gets_active(void);
extern bool terminal_gets_begin(terminal_gets_state * state);
extern void terminal_gets_end(terminal_gets_state const * state);
extern bool terminal_update(float dt);
extern void terminal_suppress_output(bool suppress_output);
extern void terminal_printf(argb_color const * color, char const * format, ...);
extern void terminal_draw(short_rectangle2d * screen_bounds, short_rectangle2d * frame_bounds);

/* ---------- globals */

extern bool g_terminal_render_enable;

/* ---------- public code */

#endif // __TERMINAL_H__
