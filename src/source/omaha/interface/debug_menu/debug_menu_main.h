#pragma once
#ifndef __DEBUG_MENU_MAIN_H__
#define __DEBUG_MENU_MAIN_H__

/* ---------- headers */

#include "omaha\input\input_xinput.h"
#include "omaha\interface\debug_menu\debug_menu_constants.h"
#include "omaha\interface\debug_menu\debug_menu_scroll.h"

/* ---------- constants */

/* ---------- definitions */

union argb_color;
class c_debug_menu;
struct gamepad_state;

class c_main_menu :
    public c_debug_menu_scroll
{
public:
    c_main_menu(void);
};

struct s_debug_menu_globals
{
    enum
    {
        k_str_length = 127,
    };
    c_debug_menu * m_main_menu;
    c_debug_menu * m_active_menu;
    char m_caption[DEBUG_MENU_NUM_GLOBAL_CAPTIONS][k_str_length + 1];
    bool m_do_render;
    gamepad_state m_current_gamepad;
    gamepad_state m_last_gamepad;
    long open_menu_time;
};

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
extern void debug_menu_initialize(void);
extern void debug_menu_dispose(void);
extern void debug_menu_initialize_for_new_map(void);
extern void debug_menu_dispose_from_old_map(void);
extern void debug_menu_update(void);
extern void debug_menu_open(void);
extern void debug_menu_seek_to_menu(char const * menu_path);
extern void render_debug_debug_menu_game(void);
extern void render_debug_debug_menu(void);
extern c_debug_menu * debug_menu_get_active_menu(void);
extern c_debug_menu * debug_menu_get_main_menu(void);

extern void debug_menu_megalo_manager_add_if_necessary(c_debug_menu * menu);
extern void sandbox_menu_initialize_for_new_map(void);

/* ---------- globals */

extern bool debug_menu_enabled;
extern s_debug_menu_globals g_debug_menu_globals;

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
