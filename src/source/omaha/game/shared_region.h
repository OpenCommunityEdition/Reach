#pragma once
#ifndef __SHARED_REGION_H__
#define __SHARED_REGION_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_restricted_global_shared_memory_size = 0x90000,
    k_restricted_global_shared_memory_mirror_count = 2,
    k_restricted_global_audio_memory_size = 0x30000,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void shared_region_initialize(void);
extern void shared_region_dispose(void);
extern void audio_region_initialize(void);
extern void audio_region_dispose(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SHARED_REGION_H__

