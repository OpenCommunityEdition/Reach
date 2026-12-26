#pragma once
#ifndef __RASTERIZER_OCCLUSION_QUERIES_H__
#define __RASTERIZER_OCCLUSION_QUERIES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_occlusion_profile
{
    void clear(void);
};

/* ---------- prototypes */

extern s_occlusion_profile * occlusion_profile_get(void);
extern long rasterizer_occlusions_retrieve(long player_window_index, unsigned long type_mask, bool expire_old_entries);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_OCCLUSION_QUERIES_H__

