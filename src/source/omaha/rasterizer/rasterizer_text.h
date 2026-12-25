#pragma once
#ifndef __RASTERIZER_TEXT_H__
#define __RASTERIZER_TEXT_H__

/* ---------- headers */

#include "omaha\text\draw_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_draw_string : public c_draw_string
{
public:
    c_rasterizer_draw_string(void);
    virtual ~c_rasterizer_draw_string(void);
    virtual bool draw(class c_font_cache_base * font_cache, char const * string);

private:
    unsigned char m_rasterizer_draw_string_data[1840];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_TEXT_H__
