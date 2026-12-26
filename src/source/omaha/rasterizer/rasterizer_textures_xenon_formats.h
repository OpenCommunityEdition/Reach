#pragma once
#ifndef __RASTERIZER_TEXTURES_XENON_FORMATS_H__
#define __RASTERIZER_TEXTURES_XENON_FORMATS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern unsigned long MAKE_GOOD_SRGB_FMT(unsigned long format);
extern unsigned long bitmap_clear_special_flags(unsigned long format);
extern unsigned long const g_gputextureformat_to_srgb_gputextureformat_table[64];

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_TEXTURES_XENON_FORMATS_H__

