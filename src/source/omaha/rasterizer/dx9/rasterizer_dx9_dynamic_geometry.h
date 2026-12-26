#pragma once
#ifndef __RASTERIZER_DX9_DYNAMIC_GEOMETRY_H__
#define __RASTERIZER_DX9_DYNAMIC_GEOMETRY_H__

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\interface\user_interface_internal.h"

/* ---------- constants */

/* ---------- definitions */

union int16_point2d;
struct s_tag_reference;

/* ---------- prototypes */

extern void rasterizer_quad_screenspace(int16_point2d const (&points)[4], unsigned long color, s_tag_reference const * texture, short stage, bool additive);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_DX9_DYNAMIC_GEOMETRY_H__

