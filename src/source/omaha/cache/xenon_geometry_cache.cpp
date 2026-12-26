/* ---------- headers */

#include "omaha\cache\xenon_geometry_cache.h"
#include "omaha\cseries\cseries.h"
#include "omaha\geometry\geometry_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\xenon_geometry_cache.cpp"

/* ---------- globals */

geometry_cache_debug_options_definition geometry_cache_debug_options;
bool debug_geometry_cache;

/* ---------- public code */

void geometry_cache_new(void)
{
}

void geometry_cache_delete(void)
{
}

void geometry_cache_memory_initialize(e_map_memory_configuration configuration)
{
}

void geometry_cache_memory_dispose(void)
{
}

void geometry_cache_open(void)
{
}

void geometry_cache_close(void)
{
}

bool geometry_cache_in_use(void)
{
    return false;
}

void geometry_cache_block_for_one_frame(e_geometry_block_type block_type)
{
}

void geometry_cache_update_for_render(void)
{
}

void geometry_cache_idle(void)
{
}

void geometry_cache_clear_structure_block_pending_count(void)
{
}

long geometry_cache_get_structure_block_pending_count(void)
{
    return 0;
}

bool _geometry_cache_block_query(geometry_block_info * block_info, long flags)
{
    return false;
}

void geometry_cache_block_new(geometry_block_info * block_info)
{
#line 110
    assert_tag_debug_untracked_jul_11_2011(110, block_info);
    block_info->runtime_cache_block_index = NONE;
}

void geometry_cache_block_delete(geometry_block_info * block_info)
{
#line 121
    assert_tag_debug_untracked_jul_11_2011(121, block_info);
    block_info->runtime_cache_block_index = NONE;
}

void geometry_cache_set_blocking(bool blocking)
{
}

void geometry_cache_flush(void)
{
}

void geometry_cache_flush_tag(long owner_tag_index)
{
}

void geometry_cache_get_base_address_and_size(void ** base_address, long * size)
{
}

void geometry_cache_debug_render(void)
{
}

bool geometry_cache_predict(geometry_block_info * block_info)
{
    return true;
}

bool geometry_cache_is_blocking(void)
{
    return false;
}

long geometry_cache_get_locked_size(void)
{
    return 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
