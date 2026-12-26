/* ---------- headers */

#include "omaha\cache\xenon_texture_cache.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\bitmaps\bitmaps.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\xenon_texture_cache.cpp"

/* ---------- public code */

void * _texture_cache_bitmap_get_hardware_format(bitmap_data const * bitmap, long mipmap_index, float lod)
{
    assert_tag_debug_untracked_jul_11_2011(27, bitmap);
    return NULL;
}

void texture_cache_debug_render(void)
{
}

void texture_cache_open_pregame(void)
{
}

void texture_cache_close_pregame(void)
{
}

void texture_cache_open(void)
{
}

void texture_cache_close(void)
{
}

void texture_cache_block_for_one_frame(enum e_texture_cache_block_type block_type)
{
}

void texture_cache_update_for_render(void)
{
}

void texture_cache_idle(void)
{
}

void texture_cache_enable_game_texture(bool enable)
{
}

void texture_cache_flush(void)
{
}

bool texture_cache_is_open(void)
{
    return true;
}

void texture_cache_test_malloc(void)
{
}

void * texture_cache_malloc(long size, enum e_texture_cache_allocation allocation, char const * file, long line,
    void * context, void (*lock)(void *, void *), void (*unlock)(void *, void *))
{
    void * result = NULL;
    return result;
}

void texture_cache_free(void * address, char const * file, long line)
{
    debug_free(address, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 128);
}

bool texture_cache_bitmap_new(long bitmap_index, bitmap_data * bitmap)
{
    assert_tag_debug_untracked_jul_11_2011(138, bitmap->base_address);
    bitmap_rebuild(bitmap);
    return true;
}

void texture_cache_bitmap_delete(bitmap_data * bitmap)
{
}

void texture_cache_bitmap_reset(long bitmap_index, bitmap_data * bitmap)
{
}

void texture_cache_bitmap_downsample(long bitmap_index, bitmap_data * bitmap)
{
}

bool texture_cache_bitmap_permanently_lock(bitmap_data * bitmap)
{
    bool success = true;
    return success;
}

void texture_cache_report_to_file(void)
{
}

bool texture_cache_is_blocking(void)
{
    return false;
}

bool texture_cache_predict(bitmap_data * bitmap)
{
    return true;
}

long texture_cache_get_locked_size(void)
{
    return 0;
}
