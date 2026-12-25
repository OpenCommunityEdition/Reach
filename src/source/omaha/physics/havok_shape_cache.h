#pragma once
#ifndef __HAVOK_SHAPE_CACHE_H__
#define __HAVOK_SHAPE_CACHE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
	k_havok_shape_cache_count = 512,
	k_havok_shape_cache_headers_count = 4096,
};

/* ---------- definitions */

typedef unsigned short word;

class c_collision_surface_shape;

struct s_havok_shape_cache_header
{
	unsigned int shape_key; // 0x0
	word last_fetched_game_time; // 0x4
	short structure_bsp_index; // 0x6
	short hash_index; // 0x8
	short next_index; // 0xA
	short previous_index; // 0xC
};

struct s_havok_shape_cache_element
{
	long shape_buffer[44]; // 0x0
};

struct s_havok_shape_cache_globals
{
	s_havok_shape_cache_globals(void)
	{
		initialized = false;
	}

	s_static_array<short, k_havok_shape_cache_headers_count> header_indices; // 0x0
	s_static_array<s_havok_shape_cache_header, k_havok_shape_cache_count> headers; // 0x2000
	s_static_array<s_havok_shape_cache_element, k_havok_shape_cache_count> elements; // 0x4000
	long allocated_count; // 0x1A000
	long element_allocation_index; // 0x1A004
	bool initialized; // 0x1A008
};

struct s_havok_shape_cache_profile
{
	long miss_count; // 0x0
	long fetch_count; // 0x4
};

/* ---------- prototypes */

extern void havok_shape_cache_initialize(void);
extern void havok_shape_cache_dispose(void);
extern bool havok_shape_cache_get(long structure_bsp_index, unsigned int shape_key, c_collision_surface_shape ** shape);
extern void havok_shape_cache_update(void);
extern c_collision_surface_shape * havok_shape_cache_allocate(long structure_bsp_index, unsigned int shape_key);
extern long havok_shape_cache_find_allocation_slot(void);
extern void havok_shape_cache_remove_element(long element_index);
extern long havok_shape_cache_hash(long structure_bsp_index, unsigned int shape_key);

/* ---------- globals */

extern s_havok_shape_cache_globals g_havok_shape_cache_globals;
extern s_havok_shape_cache_profile g_cache_profile;
extern s_havok_shape_cache_profile g_old_cache_profile;

/* ---------- public code */

#endif // __HAVOK_SHAPE_CACHE_H__

