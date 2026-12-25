#pragma once
#ifndef __FONT_CACHE_H__
#define __FONT_CACHE_H__

class c_font_cache_base
{
public:
    virtual bool initialize(void) { return false; }
};

class c_font_cache_mt_safe : public c_font_cache_base
{
public:
    c_font_cache_mt_safe(void);
    ~c_font_cache_mt_safe(void);
};

#endif // __FONT_CACHE_H__
