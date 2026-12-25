#ifndef __CUSTOM_BITMAP_MANAGER_H__
#define __CUSTOM_BITMAP_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_custom_bitmap;

/* ---------- prototypes */

extern void custom_bitmap_acquire(c_custom_bitmap *bitmap);
extern void custom_bitmap_release(c_custom_bitmap *bitmap);
extern void custom_bitmap_manager_initialize_for_new_map(void);
extern void custom_bitmap_manager_dispose_from_old_map(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CUSTOM_BITMAP_MANAGER_H__
