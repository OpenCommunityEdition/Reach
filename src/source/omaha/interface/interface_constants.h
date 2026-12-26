#pragma once
#ifndef __INTERFACE_CONSTANTS_H__
#define __INTERFACE_CONSTANTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

union short_rectangle2d;

/* ---------- prototypes */

extern void interface_get_current_display_settings(
    short_rectangle2d * render_bounds,
    short_rectangle2d * render_title_safe_bounds,
    short_rectangle2d * display_bounds,
    short_rectangle2d * display_title_safe_bounds);

extern void interface_get_current_window_settings(
    short_rectangle2d * render_bounds,
    short_rectangle2d * render_title_safe_bounds,
    short_rectangle2d * display_bounds,
    short_rectangle2d * display_title_safe_bounds);

/* ---------- globals */

/* ---------- public code */

#endif // __INTERFACE_CONSTANTS_H__
