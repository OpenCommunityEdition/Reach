#pragma once
#ifndef __FONT_CACHE_H__
#define __FONT_CACHE_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_font_cache_flags
{
    _font_cache_block_bit = 0,
    _font_cache_load_bit = 1,
    _font_cache_predicted_bit = 2,
    k_font_cache_flag_count = 3,
};

/* ---------- definitions */

typedef c_flags<e_font_cache_flags, unsigned long, k_font_cache_flag_count> c_font_cache_flags;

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

private:
    // The constructor and destructor manage the embedded scope lock at offset 4.
    bool m_scope_locked;
};

class c_font_cache_scope_lock
{
public:
    c_font_cache_scope_lock(void);
    ~c_font_cache_scope_lock(void);
};

/* ---------- prototypes */

extern void font_cache_new(void);
extern void font_cache_delete(void);
extern void font_cache_idle(void);
extern void font_cache_flush(void);
extern bool font_cache_locked(void);

/* ---------- globals */

extern bool g_font_cache_status;

/* ---------- public code */

#endif // __FONT_CACHE_H__
