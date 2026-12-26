#ifndef __SPLIT_SCREEN_CONFIG_H__
#define __SPLIT_SCREEN_CONFIG_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_splitscreen_res;

struct s_splitscreen_view_config
{
    float left;
    float top;
    float right;
    float bottom;
    e_splitscreen_res splitscreen_res;
};

class c_splitscreen_config
{
public:
    static s_splitscreen_view_config const * get_view_bounds(long window_index, long window_count, bool widescreen);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SPLIT_SCREEN_CONFIG_H__

