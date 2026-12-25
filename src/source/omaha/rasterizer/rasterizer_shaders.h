#ifndef __RASTERIZER_SHADERS_H__
#define __RASTERIZER_SHADERS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_vertex_buffer_usage
{
	_vertex_buffer_usage_standard = 0,
	_vertex_buffer_usage_lightmap_uv = 1,
	_vertex_buffer_usage_vert_color = 2,
	_vertex_buffer_usage_prt = 3,
};

enum e_entry_point
{
	_entry_point_default = 0,
	_entry_point_albedo = 1,
	_entry_point_static_lighting_default = 2,
	_entry_point_static_lighting_per_pixel = 3,
	_entry_point_static_lighting_per_vertex = 4,
	_entry_point_static_lighting_sh = 5,
	_entry_point_static_lighting_prt_ambient = 6,
	_entry_point_static_lighting_prt_linear = 7,
	_entry_point_static_lighting_prt_quadratic = 8,
	_entry_point_dynamic_lighting = 9,
	_entry_point_shadow_generate = 10,
	_entry_point_shadow_apply = 11,
	_entry_point_active_camo = 12,
	_entry_point_lightmap_debug_mode = 13,
	_entry_point_vertex_color_lighting = 14,
	_entry_point_water_tessellation = 15,
	_entry_point_water_shading = 16,
	_entry_point_dynamic_lighting_cinematic = 17,
	_entry_point_static_lighting_per_pixel_18 = 18,
	_entry_point_static_lighting_per_vertex_19 = 19,
	_entry_point_20 = 20,
	_entry_point_static_lighting_prt_21 = 21,
	_entry_point_22 = 22,
	_entry_point_static_lighting_prt_23 = 23,
};

/* ---------- definitions */

class c_rasterizer_shaders
{
public:
	static unsigned long get_stream_from_usage(e_vertex_buffer_usage usage);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_SHADERS_H__
