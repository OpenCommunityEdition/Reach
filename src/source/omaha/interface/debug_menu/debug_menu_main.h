#pragma once
#ifndef __DEBUG_MENU_MAIN_H__
#define __DEBUG_MENU_MAIN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

union argb_color;
class c_debug_menu;
struct gamepad_state;

/* ---------- prototypes */

extern void debug_menu_set_active_menu(c_debug_menu * menu, bool reset_selection);
extern long debug_menu_get_time(void);
extern long debug_menu_memory_available(void);
extern void * debug_menu_malloc(long size);
extern bool is_debug_menu_address(void * address);
extern void debug_menu_close(void);
extern void debug_menu_draw_rect(short x0, short y0, short x1, short y1, float alpha, union argb_color const * color);
extern float debug_menu_get_item_indent_y(void);
extern float debug_menu_get_item_width(void);
extern gamepad_state const & debug_menu_get_gamepad_state(void);
extern gamepad_state const & debug_menu_get_last_gamepad_state(void);
extern void debug_menu_set_caption(short caption_index, char const * caption);
extern char const * debug_menu_get_caption(short caption_index);
extern bool debug_menu_get_active(void);

/* ---------- globals */

extern long const k_debug_menu_reserved_size;
extern union argb_color const * debug_real_argb_grey;
extern union argb_color const * debug_real_argb_white;
extern union argb_color const * debug_real_argb_tv_white;
extern union argb_color const * debug_real_argb_tv_blue;
extern union argb_color const * debug_real_argb_tv_magenta;
extern union argb_color const * debug_real_argb_tv_orange;
extern union argb_color const * debug_real_argb_tv_green;

/* ---------- public code */

#endif // __DEBUG_MENU_MAIN_H__
