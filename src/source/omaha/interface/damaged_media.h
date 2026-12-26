#pragma once
#ifndef __DAMAGED_MEDIA_H__
#define __DAMAGED_MEDIA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void damaged_media_halt_and_display_error(char const * format, ...);

extern void damaged_media_display_error(void);
extern void damaged_media_update(void);
extern bool damaged_media_halted(void);
extern bool damaged_media_get_global_memory(unsigned long * size, void const ** memory);

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGED_MEDIA_H__
