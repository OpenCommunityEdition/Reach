#ifndef __RASTERIZER_INSTANCE_OCCLUSION_H__
#define __RASTERIZER_INSTANCE_OCCLUSION_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void rasterizer_instance_occlusion_initialize(void);
extern void rasterizer_instance_occlusion_dispose(void);
extern unsigned long get_instance_occlusion_cache_count(void);
extern unsigned long get_instance_occlusion_tombstone_count(void);
extern unsigned long get_instance_occlusion_stopper_count(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_INSTANCE_OCCLUSION_H__
