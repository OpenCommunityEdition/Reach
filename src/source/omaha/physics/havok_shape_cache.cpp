#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_shape_cache.cpp"

/* ---------- headers */

#include "omaha\physics\havok_shape_cache.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\physics\havok.h"
#include <string.h>

/* ---------- constants */

static float const k_report_period = 5.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_havok_shape_cache_profile g_old_cache_profile;
s_havok_shape_cache_profile g_cache_profile;
s_havok_shape_cache_globals g_havok_shape_cache_globals;

/* ---------- public code */

void havok_shape_cache_initialize(void)
{
	assert_tag_debug_untracked_jul_11_2011(66, !g_havok_shape_cache_globals.initialized);

	memset(&g_havok_shape_cache_globals.header_indices, NONE, sizeof(g_havok_shape_cache_globals.header_indices));
	memset(&g_havok_shape_cache_globals.headers, NONE, sizeof(g_havok_shape_cache_globals.headers));

	g_havok_shape_cache_globals.allocated_count = 0;
	g_havok_shape_cache_globals.element_allocation_index = 0;
	g_havok_shape_cache_globals.initialized = true;
}

void havok_shape_cache_dispose(void)
{
	assert_tag_debug_untracked_jul_11_2011(80, g_havok_shape_cache_globals.initialized);

	g_havok_shape_cache_globals.initialized = false;
}

bool havok_shape_cache_get(long structure_bsp_index, unsigned int shape_key, c_collision_surface_shape ** shape)
{
	bool found = false;

	assert_tag_debug_untracked_jul_11_2011(94, g_havok_shape_cache_globals.initialized);

	long hash_index = havok_shape_cache_hash(structure_bsp_index, shape_key);
	long header_index = g_havok_shape_cache_globals.header_indices.element(hash_index);

	while (header_index != NONE)
	{
		s_havok_shape_cache_header * header = &g_havok_shape_cache_globals.headers[header_index];

		if (header->shape_key == shape_key && header->structure_bsp_index == structure_bsp_index)
		{
			*shape = reinterpret_cast<c_collision_surface_shape *>(&g_havok_shape_cache_globals.elements[header_index]);
			found = true;
			header->last_fetched_game_time = (word)game_time_get();
			break;
		}

		header_index = header->next_index;
	}

	if (!found)
	{
		c_collision_surface_shape * allocated_shape = havok_shape_cache_allocate(structure_bsp_index, shape_key);

		if (allocated_shape != NULL)
		{
			*shape = allocated_shape;
		}
	}

	g_cache_profile.fetch_count++;
	g_cache_profile.miss_count += !found;

	return found;
}

void havok_shape_cache_update(void)
{
	if (get_havok_constants()->havok_shape_cache_debug)
	{
		long bucket_count = 0;
		long maximum_depth = 0;

		if (game_time_get() % game_seconds_to_ticks_round(k_report_period) == 0)
		{
			g_old_cache_profile = g_cache_profile;
			memset(&g_cache_profile, 0, sizeof(g_cache_profile));
		}

		float fetch_per_sec = (float)g_old_cache_profile.fetch_count / k_report_period;
		float miss_per_sec = (float)g_old_cache_profile.miss_count / k_report_period;

		output_message_block_begin();
		output_message(
			"hit fraction %.3f, fetch_per_sec %.3f, miss_per_sec %.3f",
			1.0f - miss_per_sec / fetch_per_sec,
			fetch_per_sec,
			miss_per_sec);

		for (long header_index_index = 0; header_index_index < k_havok_shape_cache_headers_count; header_index_index++)
		{
			long header_index = g_havok_shape_cache_globals.header_indices.element(header_index_index);

			if (header_index != NONE)
			{
				long depth = 0;

				bucket_count++;

				while (header_index != NONE)
				{
					s_havok_shape_cache_header const * header = &g_havok_shape_cache_globals.headers.element(header_index);

					depth++;
					header_index = header->next_index;
				}

				maximum_depth = MAX(maximum_depth, depth);
			}
		}

		output_message(
			"maximum depth %d, buckets %d, average depth %f",
			maximum_depth,
			bucket_count,
			bucket_count != 0 ? (float)g_havok_shape_cache_globals.allocated_count / (float)bucket_count : 0.0f);
		output_message_block_end();
	}
}

/* ---------- private code */

c_collision_surface_shape * havok_shape_cache_allocate(long structure_bsp_index, unsigned int shape_key)
{
	long header_index = havok_shape_cache_find_allocation_slot();
	c_collision_surface_shape * result = NULL;

	if (header_index != NONE)
	{
		long hash_index = havok_shape_cache_hash(structure_bsp_index, shape_key);
		s_havok_shape_cache_header * header = &g_havok_shape_cache_globals.headers[header_index];
		long old_header_index = g_havok_shape_cache_globals.header_indices[hash_index];

		header->shape_key = shape_key;
		header->last_fetched_game_time = (word)game_time_get();
		header->structure_bsp_index = (short)structure_bsp_index;
		header->hash_index = (short)hash_index;
		header->next_index = (short)old_header_index;
		header->previous_index = NONE;

		g_havok_shape_cache_globals.header_indices[hash_index] = (short)header_index;

		if (old_header_index != NONE)
		{
			s_havok_shape_cache_header * next_header = &g_havok_shape_cache_globals.headers[old_header_index];

			assert_tag_debug_untracked_jul_11_2011(283, next_header->previous_index==NONE);

			next_header->previous_index = (short)header_index;
		}

		result = reinterpret_cast<c_collision_surface_shape *>(&g_havok_shape_cache_globals.elements[header_index]);
	}
	else
	{
		generate_event(_event_verbose, "havok:shape_cache:failed to allocate element for shapekey 0x%08X", shape_key);
	}

	return result;
}

long havok_shape_cache_find_allocation_slot(void)
{
	long result = NONE;

	assert_tag_debug_untracked_jul_11_2011(225, IN_RANGE_INCLUSIVE(g_havok_shape_cache_globals.allocated_count, 0, k_havok_shape_cache_count));

	if (g_havok_shape_cache_globals.allocated_count == k_havok_shape_cache_count)
	{
		long start_index = g_havok_shape_cache_globals.element_allocation_index;

		for (long element_offset = 0; element_offset < k_havok_shape_cache_count; element_offset++)
		{
			long element_index = (start_index + element_offset) % k_havok_shape_cache_count;
			s_havok_shape_cache_header * header = &g_havok_shape_cache_globals.headers[element_index];

			if (header->last_fetched_game_time != (word)game_time_get())
			{
				havok_shape_cache_remove_element(element_index);
				result = element_index;
				g_havok_shape_cache_globals.element_allocation_index = (element_index + 1) % k_havok_shape_cache_count;
				break;
			}
		}
	}
	else
	{
		result = g_havok_shape_cache_globals.element_allocation_index;
		g_havok_shape_cache_globals.allocated_count++;
		g_havok_shape_cache_globals.element_allocation_index++;
	}

	return result;
}

void havok_shape_cache_remove_element(long element_index)
{
	s_havok_shape_cache_header * header = &g_havok_shape_cache_globals.headers[element_index];

	assert_tag_debug_untracked_jul_11_2011(193, header->last_fetched_game_time!=(word)game_time_get());

	if (header->previous_index != NONE)
	{
		s_havok_shape_cache_header * previous_header = &g_havok_shape_cache_globals.headers[header->previous_index];

		previous_header->next_index = header->next_index;
	}
	else
	{
		assert_tag_debug_untracked_jul_11_2011(204, g_havok_shape_cache_globals.header_indices[header->hash_index]==element_index);

		g_havok_shape_cache_globals.header_indices[header->hash_index] = header->next_index;
	}

	if (header->next_index != NONE)
	{
		s_havok_shape_cache_header * next_header = &g_havok_shape_cache_globals.headers[header->next_index];

		next_header->previous_index = header->previous_index;
	}

	memset(header, NONE, sizeof(*header));
}

long havok_shape_cache_hash(long structure_bsp_index, unsigned int shape_key)
{
	long hash_index = shape_key
		+ ((shape_key >> (structure_bsp_index + 12)) | (shape_key << (structure_bsp_index + 20)))
		+ ((shape_key >> (structure_bsp_index + 24)) | (shape_key << (structure_bsp_index + 8)))
		+ ((shape_key << (structure_bsp_index + 36)) | (shape_key << (structure_bsp_index - 4)));

	hash_index &= hash_index & (k_havok_shape_cache_headers_count - 1);

	assert_tag_debug_untracked_jul_11_2011(310, VALID_INDEX(hash_index, k_havok_shape_cache_headers_count));

	return hash_index;
}
