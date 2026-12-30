#pragma once
#ifndef __RENDER_VISIBILITY_H__
#define __RENDER_VISIBILITY_H__

/* ---------- headers */

#include "omaha\game\players.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void render_visibility_add_first_person_object_to_items(e_output_user_index user_index, long object_index, bool include_first_person_attachments);
extern long render_visibility_add_object_to_items(long object_index, bool include_children, float distance_scale);

extern void render_visibility_reset_visible_clusters_for_frame(void);
extern long render_sphere_visible(union real_point3d const * center, float radius);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_VISIBILITY_H__

