#pragma once
#ifndef __RASTERIZER_TEXT_H__
#define __RASTERIZER_TEXT_H__

/* ---------- headers */

#include "omaha\text\draw_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_chud_draw_string
{
public:
    bool precache_wchar_string_for_font(c_font_cache_base * font_cache, wchar_t const * string, e_font_id font_id);

};

class c_rasterizer_draw_string : public c_draw_string
{
public:
    c_rasterizer_draw_string(void);
    virtual ~c_rasterizer_draw_string(void);
    virtual bool draw(class c_font_cache_base * font_cache, char const * string);
    virtual bool draw(class c_font_cache_base * font_cache, wchar_t const * string);

private:
    unsigned char m_rasterizer_draw_string_data[1840];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_TEXT_H__
