#pragma once
#ifndef __RENDER_MESH_H__
#define __RENDER_MESH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_compression_info;

/* ---------- prototypes */

extern void render_mesh_submit_compression(s_compression_info const * compression_info);

/* ---------- globals */

extern bool render_tessellated_mesh_enabled;

/* ---------- public code */

#endif // __RENDER_MESH_H__
