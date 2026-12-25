#pragma once
#ifndef __DEBUG_MENU_MAIN_H__
#define __DEBUG_MENU_MAIN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

union argb_color;
class c_debug_menu;

/* ---------- prototypes */

extern void debug_menu_set_active_menu(c_debug_menu * menu, bool reset_selection);
extern long debug_menu_get_time(void);
extern void * debug_menu_malloc(long size);
extern bool is_debug_menu_address(void * address);

/* ---------- globals */

extern union argb_color const * debug_real_argb_grey;
extern union argb_color const * debug_real_argb_white;
extern union argb_color const * debug_real_argb_tv_white;
extern union argb_color const * debug_real_argb_tv_blue;
extern union argb_color const * debug_real_argb_tv_magenta;
extern union argb_color const * debug_real_argb_tv_orange;
extern union argb_color const * debug_real_argb_tv_green;

/* ---------- public code */

#endif // __DEBUG_MENU_MAIN_H__
