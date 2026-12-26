#pragma once
#ifndef __EDITOR_FLAGS_H__
#define __EDITOR_FLAGS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EDITOR_FLAGS_H__

#include "omaha\math\real_math.h"

struct editor_comment_definition
{
    real_point3d position;
    unsigned char unknown_0C[4];
    char name[32];
    char description[256];
};

extern bool enable_controller_flag_drop;
extern bool render_comment_flags;
extern bool render_comment_flags_text;
extern bool render_comment_flags_look_at;
extern bool sapien_keyboard_toggle_for_camera_movement;

extern void editor_set_default_flag_name(char const * name);
extern void editor_set_default_flag_description(char const * description);
extern void editor_set_flag_filter_string(char const * substring);
extern void editor_flags_clear(void);
extern void editor_flag_new_at_camera(void);
extern long editor_flag_find_next_camera_flag(long flag_index, real_point3d * position);
extern long find_next_flag_with_substring(long flag_index, char const * substring);
extern void editor_flag_new_at_look_at_point(void);
extern void editor_scripted_flag_new_at_camera(char const * name, char const * description);
extern void editor_scripted_flag_new_at_look_at_point(char const * name, char const * description);
extern void editor_flag_new_internal(char const * name, char const * description, real_point3d const * position);
extern editor_comment_definition * editor_flag_create(void);
extern editor_comment_definition const * editor_flags_get(long * flag_count);
extern void editor_flag_render(char const * name, char const * description, real_point3d const * position, union argb_color const * color, union argb_color const * text_color);
extern void editor_render_flag_internal(char const * name, char const * description, real_point3d const * position, union argb_color const * color, union argb_color const * text_color);
extern void editor_flag_render_look_at_point(void);
extern void editor_flags_import(char const * filename);
extern void render_debug_scenario_comments(void);
