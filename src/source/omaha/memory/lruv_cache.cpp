/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\config\version.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\formatted_output.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\data_debug.h"
#include "omaha\memory\data_persist.h"
#include "omaha\memory\lruv_cache.h"
#include "omaha\memory\persist.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_debug.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\lruv_cache.cpp"

/* ---------- constants */

enum
{
    LRUV_CACHE_SIGNATURE = 'weee',
    k_lruv_persist_footer_signature = 'lvft',
    k_pre_wrap_frame_index = 0x7FFFFFFFUL,
    k_post_wrap_frame_index = 0x100UL,
    k_lruv_cache_page_usage_flags_built_in_count = 4,
};

enum e_hole_algorithm
{
    _hole_algorithm_age = 0,
    _hole_algorithm_fragmentation,
    _hole_algorithm_blend,
    k_hole_algorithm_count
};

enum e_lruv_cache_block_bit
{
    _lruv_cache_block_locked_bit = 0,
    _lruv_cache_block_always_locked_bit,
    k_lruv_cache_block_bit_count
};

enum e_lruv_cache_bit
{
    _lruv_cache_verify_disable_bit = 0,
    k_lruv_cache_bit_count
};

/* ---------- definitions */

class c_lruv_block_long
{
public:
    operator long(void) const;
    void set(long value);
    long peek(void) const;

private:
    long m_value;
};

struct s_lruv_cache_block
{
    short identifier;
    c_flags_no_init<e_lruv_cache_block_bit, unsigned short, 2, s_default_enum_string_resolver> flags;
    long page_count;
    unsigned long first_page_index;
    long next_block_index;
    long previous_block_index;
    c_lruv_block_long last_used_frame_index;
};

struct s_lruv_cache_hole
{
    long block_index;
    unsigned long last_used_frame_index;
    long first_page_index;
    long page_count;
};

struct s_lruv_persist_header
{
    s_lruv_persist_header(void);

    c_static_string<32> name;
    e_hole_algorithm hole_algorithm;
    long maximum_page_count;
    long page_size_bits;
    unsigned long frame_index;
    long first_block_index;
    long last_block_index;
    unsigned long signature;
};

struct s_lruv_cache
{
    c_static_string<32> name;
    void * proc_context;
    void (* delete_proc)(void *, long, bool, bool);
    bool (* locked_block_proc)(void *, long);
    unsigned char (* usage_proc)(void *, long);
    void (* move_proc)(void *, long, unsigned long, unsigned long);
    bool (* clone_proc)(void *, long, long, unsigned long, unsigned long);
    e_hole_algorithm hole_algorithm;
    long maximum_page_count;
    long page_size_bits;
    long fragmentation_threshold;
    unsigned long frame_index;
    long first_block_index;
    long last_block_index;
    s_static_array<long, 8> failed_pages;
    c_smart_data_array<s_lruv_cache_block> blocks;
    unsigned long signature;
    c_allocation_interface * allocation;
    e_critical_sections critical_section;
    c_flags_no_init<e_lruv_cache_bit, unsigned long, 1, s_default_enum_string_resolver> flags;
};

/* ---------- prototypes */

void lruv_initialize(s_lruv_cache * cache, char const * name, long page_count, long page_size_bits, s_data_array * blocks, void * proc_context, void (* delete_proc)(void *, long, bool, bool), bool (* locked_block_proc)(void *, long), unsigned char (* usage_proc)(void *, long), c_allocation_interface * allocation, long critical_section_index);
void lruv_setup(s_lruv_cache * cache, char const * name, long page_size_bits, void * proc_context, void (* delete_proc)(void *, long, bool, bool), bool (* locked_block_proc)(void *, long), unsigned char (* usage_proc)(void *, long), c_allocation_interface * allocation, long critical_section_index);
long lruv_allocation_size(long maximum_block_count);
void lruv_connect(s_lruv_cache * cache, s_data_array * blocks, long page_count);
void lruv_reset_failed_pages(s_lruv_cache * cache);
void lruv_wrap_frame_index(s_lruv_cache * cache);
bool lruv_restore(s_lruv_cache * cache, c_persist_stream * persist_stream, bool resize);
void lruv_cache_verify(s_lruv_cache * cache, bool verify_blocks);
long lruv_compute_fragmentation_threshold(s_lruv_cache const * cache);
unsigned long lruv_cache_bytes_to_pages(s_lruv_cache const * cache, unsigned long size_in_bytes);
void lruv_cache_purge_hole(s_lruv_cache * cache, s_lruv_cache_hole const * hole, long desired_page_count);
void lruv_block_initialize(s_lruv_cache * cache, s_lruv_cache_hole const * hole, long page_count, long block_index);
long lruv_block_new_in_hole(s_lruv_cache * cache, long force_datum_index, long oldest_unlocked_block_index, s_lruv_cache_hole * hole, long desired_page_count);
long lruv_block_new_at_index(s_lruv_cache * cache, long force_datum_index, long size_in_bytes, long minimum_age);
bool lruv_cache_find_hole(s_lruv_cache * cache, long desired_page_count, long minimum_age, s_lruv_cache_hole * out_hole, long * out_oldest_unlocked_block_index, bool * out_found_hole);
bool lruv_cache_block_is_locked(s_lruv_cache * cache, long minimum_age, long block_index, s_lruv_cache_block * block);
bool lruv_cache_should_use_hole(s_lruv_cache * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2);
bool should_use_this_hole_fragmentation(s_lruv_cache const * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2);
bool should_use_this_hole_blend(s_lruv_cache const * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2);
bool should_use_this_hole_age(s_lruv_cache const * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2);
void lruv_block_detach_and_delete(s_lruv_cache * cache, long block_index);
void lruv_block_delete_internal(s_lruv_cache * cache, long block_index, bool purged);
long lruv_block_get_age(s_lruv_cache * cache, long block_index);
bool sort_render_page_list_compare(long inA, long inB, void const * sort_data);
void sort_render_page_list(s_lruv_cache const * cache, long * block_list, long count);
void lruv_verify_disable_lock(s_lruv_cache * cache);
void lruv_verify_disable_unlock(s_lruv_cache * cache);

#define lruv_cache_block_get(cache, block_index) static_cast<s_lruv_cache_block *>(datum_get((cache)->blocks, (block_index)))

/* ---------- globals */

bool lruv_lirp_enabled = true;

#line 172
template<>
long const c_byte_swap_traits<s_lruv_persist_header>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    32,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_lruv_persist_header>::g_bs_definition_internal =
{
    "s_lruv_persist_header",
    sizeof(s_lruv_persist_header),
    c_byte_swap_traits<s_lruv_persist_header>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    172,
    'bysw',
    false,
};

#line 186
template<>
long const c_byte_swap_traits<s_lruv_cache_block>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _2byte,
    _2byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_lruv_cache_block>::g_bs_definition_internal =
{
    "s_lruv_cache_block",
    sizeof(s_lruv_cache_block),
    c_byte_swap_traits<s_lruv_cache_block>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    186,
    'bysw',
    false,
};

template<>
byte_swap_definition * c_byte_swap_traits<s_lruv_persist_header>::g_bs_definition =
    c_byte_swap_traits<s_lruv_persist_header>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_lruv_cache_block>::g_bs_definition =
    c_byte_swap_traits<s_lruv_cache_block>::get_bs_definition();

/* ---------- public code */

s_lruv_cache * lruv_new(
    char const * name,
    long page_count,
    long page_size_bits,
    long maximum_block_count,
    void * proc_context,
    void (* delete_proc)(void *, long, bool, bool),
    bool (* locked_block_proc)(void *, long),
    unsigned char (* usage_proc)(void *, long),
    char const * file,
    long line,
    c_allocation_interface * allocation,
    long critical_section_index)
{
    long allocation_size = lruv_allocation_size(maximum_block_count);
    s_lruv_cache * cache = static_cast<s_lruv_cache *>(allocation->allocate(allocation_size, file, line, "lruv_cache", 0, name));
    s_data_array * blocks = reinterpret_cast<s_data_array *>(cache + 1);
#line 268
    assert_tag_debug_untracked_jul_11_2011(268, name);
    assert_tag_debug_untracked_jul_11_2011(269, page_size_bits>=0 && page_size_bits<SHORT_BITS);
    assert_tag_debug_untracked_jul_11_2011(270, maximum_block_count>0);

    data_initialize(blocks, name, maximum_block_count, sizeof(s_lruv_cache_block), 0, g_null_allocation);
    data_make_valid(blocks);
    lruv_initialize(cache, name, page_count, page_size_bits, blocks, proc_context, delete_proc, locked_block_proc, usage_proc, allocation, critical_section_index);
    return cache;
}

s_lruv_cache * lruv_allocate(
    char const * name,
    long page_size_bits,
    void * proc_context,
    void (* delete_proc)(void *, long, bool, bool),
    bool (* locked_block_proc)(void *, long),
    unsigned char (* usage_proc)(void *, long),
    char const * file,
    long line,
    c_allocation_interface * allocation,
    long critical_section_index)
{
    long allocation_size = sizeof(s_lruv_cache);
    s_lruv_cache * cache = static_cast<s_lruv_cache *>(allocation->allocate(allocation_size, file, line, "lruv_cache", 0, name));
    lruv_setup(cache, name, page_size_bits, proc_context, delete_proc, locked_block_proc, usage_proc, allocation, critical_section_index);
    return cache;
}

long lruv_allocation_size(long maximum_block_count)
{
    return sizeof(s_lruv_cache) + data_allocation_size(maximum_block_count, sizeof(s_lruv_cache_block), 0);
}

void lruv_initialize(
    s_lruv_cache * cache,
    char const * name,
    long page_count,
    long page_size_bits,
    s_data_array * blocks,
    void * proc_context,
    void (* delete_proc)(void *, long, bool, bool),
    bool (* locked_block_proc)(void *, long),
    unsigned char (* usage_proc)(void *, long),
    c_allocation_interface * allocation,
    long critical_section_index)
{
    lruv_setup(cache, name, page_size_bits, proc_context, delete_proc, locked_block_proc, usage_proc, allocation, critical_section_index);
    lruv_connect(cache, blocks, page_count);
}

void lruv_setup(
    s_lruv_cache * cache,
    char const * name,
    long page_size_bits,
    void * proc_context,
    void (* delete_proc)(void *, long, bool, bool),
    bool (* locked_block_proc)(void *, long),
    unsigned char (* usage_proc)(void *, long),
    c_allocation_interface * allocation,
    long critical_section_index)
{
#line 336
    assert_tag_debug_untracked_jul_11_2011(336, name);
    assert_tag_debug_untracked_jul_11_2011(337, page_size_bits>=0 && page_size_bits<SHORT_BITS);

    memset(cache, 0, sizeof(s_lruv_cache));
    cache->critical_section = static_cast<e_critical_sections>(critical_section_index);
    cache->name.set(name);
    cache->proc_context = proc_context;
    cache->delete_proc = delete_proc;
    cache->locked_block_proc = locked_block_proc;
    cache->usage_proc = usage_proc;
    cache->maximum_page_count = 0;
    cache->page_size_bits = page_size_bits;
    cache->fragmentation_threshold = lruv_compute_fragmentation_threshold(cache);
    cache->blocks = NULL;
    cache->signature = LRUV_CACHE_SIGNATURE;
    cache->first_block_index = NONE;
    cache->last_block_index = NONE;
    cache->frame_index = 1;
    cache->hole_algorithm = _hole_algorithm_age;
    cache->allocation = allocation;
}

void lruv_connect(s_lruv_cache * cache, s_data_array * blocks, long page_count)
{
#line 374
    assert_tag_debug_untracked_jul_11_2011(374, cache);
    assert_tag_debug_untracked_jul_11_2011(375, blocks);
    assert_tag_debug_untracked_jul_11_2011(376, cache->blocks==NULL);

    cache->maximum_page_count = page_count;
    cache->blocks = blocks;
    cache->fragmentation_threshold = lruv_compute_fragmentation_threshold(cache);
    lruv_reset_failed_pages(cache);
    lruv_cache_verify(cache, true);
}

void lruv_set_hole_algorithm(s_lruv_cache * cache, e_hole_algorithm hole_algorithm)
{
#line 394
    assert_tag_debug_untracked_jul_11_2011(394, cache);
    cache->hole_algorithm = hole_algorithm;
}

void lruv_set_function_pointers_new(
    s_lruv_cache * cache,
    void (* delete_proc)(void *, long, bool, bool),
    bool (* locked_block_proc)(void *, long),
    void (* move_proc)(void *, long, unsigned long, unsigned long),
    bool (* clone_proc)(void *, long, long, unsigned long, unsigned long))
{
#line 408
    assert_tag_debug_untracked_jul_11_2011(408, cache);
    cache->delete_proc = delete_proc;
    cache->locked_block_proc = locked_block_proc;
    cache->move_proc = move_proc;
    cache->clone_proc = clone_proc;
}

void lruv_delete(s_lruv_cache * cache, char const * file, long line)
{
    c_allocation_interface * allocation = cache->allocation;
    lruv_cache_verify(cache, true);
    data_dispose(cache->blocks, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 426);
    allocation->deallocate(cache, file, line);
}

void lruv_reset_failed_pages(s_lruv_cache * cache)
{
#line 459
    assert_tag_debug_untracked_jul_11_2011(459, cache);
    for (long index = 0; index < NUMBEROF(cache->failed_pages); index++)
    {
        cache->failed_pages[index] = 0x7FFFFFFF; // wait let's check ori 0xFFFF in disasm!
    }
}

void lruv_idle(s_lruv_cache * cache)
{
    c_critical_section_scope lock(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
    lruv_cache_verify(cache, false);
    if (cache->frame_index == k_pre_wrap_frame_index)
    {
        lruv_wrap_frame_index(cache);
    }
    else
    {
        cache->frame_index++;
    }
    lruv_reset_failed_pages(cache);
}

void lruv_wrap_frame_index(s_lruv_cache * cache)
{
    cache->frame_index = k_post_wrap_frame_index + 1;
    c_data_iterator<s_lruv_cache_block> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        unsigned long block_age = k_pre_wrap_frame_index - iterator.m_datum->last_used_frame_index;
        if (block_age > k_post_wrap_frame_index)
        {
            iterator.m_datum->last_used_frame_index.set(0);
        }
        else
        {
            iterator.m_datum->last_used_frame_index.set(k_post_wrap_frame_index - block_age);
#line 449
            assert_tag_debug_untracked_jul_11_2011(449, (k_post_wrap_frame_index - iterator.m_datum->last_used_frame_index) == block_age);
        }
    }
}

c_lruv_block_long::operator long(void) const
{
    return peek();
}

void c_lruv_block_long::set(long value)
{
    m_value = value;
}

long c_lruv_block_long::peek(void) const
{
    return m_value;
}

long lruv_persist_compact_size(s_lruv_cache const * cache)
{
    return data_persist_compact_size(cache->blocks) + 64;
}

bool lruv_persist(s_lruv_cache const * cache, c_persist_stream * persist_stream)
{
    bool success = false;
    if (persist_stream)
    {
        s_lruv_persist_header header;
        header.name = cache->name;
        header.hole_algorithm = cache->hole_algorithm;
        header.maximum_page_count = cache->maximum_page_count;
        header.page_size_bits = cache->page_size_bits;
        header.frame_index = cache->frame_index;
        header.first_block_index = cache->first_block_index;
        header.last_block_index = cache->last_block_index;
        header.signature = cache->signature;
        if (!persist_stream->write_typed(&header, 1))
        {
            goto end;
        }
        if (!data_persist(cache->blocks, persist_stream, c_byte_swap_traits<s_lruv_cache_block>::g_bs_definition, NULL))
        {
            goto end;
        }
        {
            unsigned long footer = k_lruv_persist_footer_signature;
            if (!persist_stream->write_typed(&footer, 1))
            {
                goto end;
            }
        }
        success = true;
    }
end:
    return success;
}

s_lruv_persist_header::s_lruv_persist_header(void)
{
}

bool lruv_restore(s_lruv_cache * cache, c_persist_stream * persist_stream, bool resize)
{
    bool success = false;
    if (persist_stream)
    {
        s_lruv_persist_header header;
        if (!persist_stream->read_typed(&header, 1))
        {
            goto end;
        }
        if (header.signature != cache->signature)
        {
            goto end;
        }
        if (!header.name.is_equal(cache->name.get_string()))
        {
            goto end;
        }
        if (header.page_size_bits != header.page_size_bits)
        {
            goto end;
        }
        if (header.hole_algorithm < _hole_algorithm_age || header.hole_algorithm >= k_hole_algorithm_count)
        {
            goto end;
        }
        if (resize && static_cast<unsigned long>(header.maximum_page_count) > static_cast<unsigned long>(cache->maximum_page_count))
        {
            lruv_resize(cache, header.maximum_page_count);
        }
        if (!data_restore(cache->blocks, persist_stream, c_byte_swap_traits<s_lruv_cache_block>::g_bs_definition, NULL))
        {
            goto end;
        }
        cache->frame_index = header.frame_index;
        cache->first_block_index = header.first_block_index;
        cache->last_block_index = header.last_block_index;
        cache->hole_algorithm = header.hole_algorithm;
        {
            unsigned long footer = k_lruv_persist_footer_signature;
            if (!persist_stream->read_typed(&footer, 1))
            {
                goto end;
            }
            if (static_cast<unsigned long>(header.maximum_page_count) > static_cast<unsigned long>(cache->maximum_page_count))
            {
                c_data_iterator<s_lruv_cache_block> iterator;
                iterator.begin(cache->blocks);
                while (iterator.next())
                {
                    s_lruv_cache_block * block = iterator.get_datum();
                    if (block->first_page_index + block->page_count > static_cast<unsigned long>(header.maximum_page_count))
                    {
                        goto end;
                    }
                }
            }
        }
        lruv_cache_verify(cache, true);
        success = true;
    }
end:
    return success;
}

bool lruv_recreate_from_stream(
    s_lruv_cache ** out_cache,
    char const * name,
    long maximum_page_count,
    long page_size_bits,
    long maximum_block_count,
    void * proc_context,
    void (* delete_proc)(void *, long, bool, bool),
    bool (* locked_block_proc)(void *, long),
    unsigned char (* usage_proc)(void *, long),
    c_allocation_interface * allocation,
    long critical_section_index,
    c_persist_stream * persist_stream)
{
    bool success = false;
    s_data_array * block_array = NULL;
    s_lruv_cache * cache = NULL;
    if (persist_stream)
    {
        s_lruv_persist_header persist_header;
        if (!persist_stream->read_typed(&persist_header, 1))
        {
            goto end;
        }
        if (persist_header.signature != LRUV_CACHE_SIGNATURE)
        {
            goto end;
        }
        if (!persist_header.name.is_equal(name))
        {
            goto end;
        }
        if (persist_header.page_size_bits != page_size_bits)
        {
            goto end;
        }
        if (persist_header.hole_algorithm < _hole_algorithm_age || persist_header.hole_algorithm >= k_hole_algorithm_count)
        {
            goto end;
        }
        if (persist_header.maximum_page_count > maximum_page_count)
        {
            goto end;
        }
        if (!data_recreate_from_stream(&block_array, persist_stream, name, sizeof(s_lruv_cache_block), 0, maximum_block_count, allocation, c_byte_swap_traits<s_lruv_cache_block>::g_bs_definition, NULL))
        {
            goto end;
        }
        cache = static_cast<s_lruv_cache *>(allocation->allocate(sizeof(s_lruv_cache), __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 695, "lruv_cache_recreate", 0, name));
        lruv_setup(cache, name, page_size_bits, proc_context, delete_proc, locked_block_proc, usage_proc, allocation, critical_section_index);
        cache->frame_index = persist_header.frame_index;
        cache->first_block_index = persist_header.first_block_index;
        cache->last_block_index = persist_header.last_block_index;
        cache->hole_algorithm = persist_header.hole_algorithm;
        {
            unsigned long footer = k_lruv_persist_footer_signature;
            if (!persist_stream->read_typed(&footer, 1))
            {
                goto end;
            }
        }
        unsigned long max_page_end = 0;
        if (static_cast<unsigned long>(persist_header.maximum_page_count) > static_cast<unsigned long>(cache->maximum_page_count))
        {
            c_data_iterator<s_lruv_cache_block> iterator;
            iterator.begin(block_array);
            while (iterator.next())
            {
                s_lruv_cache_block * block = iterator.get_datum();
                if (block->first_page_index + block->page_count > static_cast<unsigned long>(persist_header.maximum_page_count))
                {
                    goto end;
                }
                max_page_end = MAX(max_page_end, block->first_page_index + block->page_count);
            }
        }
        lruv_connect(cache, block_array, max_page_end);
        lruv_cache_verify(cache, true);
        *out_cache = cache;
        success = true;
    }
end:
    return success;
}

long lruv_get_age(s_lruv_cache const * cache)
{
    return cache->frame_index;
}

void lruv_flush(s_lruv_cache * cache)
{
    lruv_cache_verify(cache, true);
    c_data_iterator<s_lruv_cache_block> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        lruv_block_delete(cache, iterator.get_index());
    }
}

bool lruv_verify_slave_data_array(s_lruv_cache const * cache, s_data_array const * slave_data)
{
    bool valid = true;
    c_data_iterator<s_lruv_cache_block> lruv_iter;
    lruv_iter.begin(cache->blocks);
    while (lruv_iter.next() && valid)
    {
        valid &= datum_try_and_get_const(slave_data, lruv_iter.get_index()) != NULL;
    }
    c_data_iterator<void> slave_iter;
    slave_iter.begin(const_cast<s_data_array *>(slave_data));
    while (slave_iter.next() && valid)
    {
        valid &= datum_try_and_get(cache->blocks, slave_iter.get_index()) != NULL;
    }
    return valid;
}

void lruv_cache_purge_hole(s_lruv_cache * cache, s_lruv_cache_hole const * hole, long desired_page_count)
{
#line 1302
    assert_tag_debug_untracked_jul_11_2011(1302, desired_page_count >= 0 && hole->first_page_index >= 0);

    long block_index = hole->block_index != NONE ? lruv_cache_block_get(cache, hole->block_index)->next_block_index : cache->first_block_index;
    while (block_index != NONE)
    {
        long current_block_index = block_index;
        s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
        block_index = block->next_block_index;
        if (block->first_page_index < static_cast<unsigned long>(hole->first_page_index + desired_page_count) &&
            block->first_page_index + block->page_count > static_cast<unsigned long>(hole->first_page_index))
        {
            lruv_block_delete_internal(cache, current_block_index, true);
        }
        else
        {
            break;
        }
    }
}

void lruv_block_initialize(s_lruv_cache * cache, s_lruv_cache_hole const * hole, long page_count, long block_index)
{
    if (block_index != NONE)
    {
        c_critical_section_scope lock(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
        s_lruv_cache_block * block_ptr = lruv_cache_block_get(cache, block_index);
        if (hole->block_index == NONE)
        {
            if (cache->first_block_index == NONE)
            {
                block_ptr->previous_block_index = NONE;
                cache->last_block_index = block_index;
            }
            else
            {
                s_lruv_cache_block * next_block = lruv_cache_block_get(cache, cache->first_block_index);
#line 1377
                assert_tag_debug_untracked_jul_11_2011(1377, next_block->previous_block_index==NONE);
                assert_tag_debug_untracked_jul_11_2011(1379, next_block->first_page_index>=hole->first_page_index);
                assert_tag_debug_untracked_jul_11_2011(1380, next_block->first_page_index>=hole->first_page_index + hole->page_count);
                block_ptr->previous_block_index = NONE;
                next_block->previous_block_index = block_index;
            }
        }
        else
        {
            s_lruv_cache_block * previous_block = lruv_cache_block_get(cache, hole->block_index);
#line 1390
            assert_tag_debug_untracked_jul_11_2011(1390, previous_block->first_page_index<hole->first_page_index);
            assert_tag_debug_untracked_jul_11_2011(1391, previous_block->first_page_index + previous_block->page_count <= hole->first_page_index);
            if (previous_block->next_block_index == NONE)
            {
                block_ptr->previous_block_index = cache->last_block_index;
                cache->last_block_index = block_index;
            }
            else
            {
                s_lruv_cache_block * next_block = lruv_cache_block_get(cache, previous_block->next_block_index);
#line 1402
                assert_tag_debug_untracked_jul_11_2011(1402, next_block->first_page_index>=hole->first_page_index);
                assert_tag_debug_untracked_jul_11_2011(1403, next_block->first_page_index>=hole->first_page_index + hole->page_count);
                block_ptr->previous_block_index = next_block->previous_block_index;
                next_block->previous_block_index = block_index;
            }
        }
        if (hole->block_index == NONE)
        {
            block_ptr->next_block_index = cache->first_block_index;
            cache->first_block_index = block_index;
        }
        else
        {
            s_lruv_cache_block * previous_block = lruv_cache_block_get(cache, hole->block_index);
            block_ptr->next_block_index = previous_block->next_block_index;
            previous_block->next_block_index = block_index;
        }
        block_ptr->first_page_index = hole->first_page_index;
        block_ptr->page_count = page_count;
        block_ptr->last_used_frame_index.set(cache->frame_index);
        lruv_cache_verify(cache, true);
    }
}

long lruv_block_new_in_hole(s_lruv_cache * cache, long force_datum_index, long oldest_unlocked_block_index, s_lruv_cache_hole * hole, long desired_page_count)
{
    lruv_cache_purge_hole(cache, hole, desired_page_count);
    if (cache->blocks->actual_count == cache->blocks->maximum_count)
    {
#line 1448
        assert_tag_debug_untracked_jul_11_2011(1448, force_datum_index==NONE);
        if (oldest_unlocked_block_index != NONE)
        {
            if (hole->block_index == oldest_unlocked_block_index)
            {
                hole->block_index = lruv_cache_block_get(cache, oldest_unlocked_block_index)->previous_block_index;
            }
#line 1458
            assert_tag_debug_untracked_jul_11_2011(1458, lruv_cache_block_get(cache, oldest_unlocked_block_index));
            assert_tag_debug_untracked_jul_11_2011(1459, !lruv_cache_block_get(cache, oldest_unlocked_block_index)->flags.test(_lruv_cache_block_always_locked_bit));
            assert_tag_debug_untracked_jul_11_2011(1460, !cache->locked_block_proc || !cache->locked_block_proc(cache->proc_context, oldest_unlocked_block_index));
            lruv_block_delete_internal(cache, oldest_unlocked_block_index, true);
        }
    }
    long block_index = force_datum_index != NONE ? datum_new_at_index(cache->blocks, force_datum_index) : datum_new(cache->blocks);
    lruv_block_initialize(cache, hole, desired_page_count, block_index);
    return block_index;
}

long lruv_block_new_at_index(s_lruv_cache * cache, long force_datum_index, long size_in_bytes, long minimum_age)
{
    c_critical_section_scope cs_scope(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
    long desired_page_count = lruv_cache_bytes_to_pages(cache, size_in_bytes);
    long new_block_index = NONE;
    long fail_bucket = PIN(minimum_age, 0, 7);
#line 1486
    assert_tag_debug_untracked_jul_11_2011(1486, desired_page_count>0);
    assert_tag_debug_untracked_jul_11_2011(1487, minimum_age>=0);
    if (desired_page_count >= cache->failed_pages[fail_bucket] && fail_bucket > 0)
    {
        goto exit_alloc;
    }
    if (force_datum_index != NONE && !datum_available_at_index(cache->blocks, force_datum_index))
    {
        goto exit_alloc;
    }
    {
        long oldest_unlocked_block_index = NONE;
        s_lruv_cache_hole hole;
        bool all_holes;
        bool found_hole = lruv_cache_find_hole(cache, desired_page_count, minimum_age, &hole, &oldest_unlocked_block_index, &all_holes);
        if (found_hole)
        {
            new_block_index = lruv_block_new_in_hole(cache, force_datum_index, oldest_unlocked_block_index, &hole, desired_page_count);
        }
        else if (minimum_age == fail_bucket)
        {
            cache->failed_pages[fail_bucket] = (cache->failed_pages[fail_bucket] > desired_page_count) ? desired_page_count : cache->failed_pages[fail_bucket];
        }
    }
exit_alloc:
    return new_block_index;
}

bool lruv_cache_find_hole(s_lruv_cache * cache, long desired_page_count, long minimum_age, s_lruv_cache_hole * out_hole, long * out_oldest_unlocked_block_index, bool * out_found_hole)
{
    bool has_hole = false;
    long next_write_idx;
    bool no_wrap_err = true;
    long stale_block = NONE;
    unsigned long oldest_found_age_val;
    long hole_read_index = 0;
    next_write_idx = 0;
    long block_index = cache->first_block_index;
    long prior_block_index = NONE;
    s_lruv_cache_hole target_hole;
    s_lruv_cache_hole hole_candidates_array[256];
    unsigned long pg_cur = 0;
    while (pg_cur < static_cast<unsigned long>(cache->maximum_page_count))
    {
        if ((next_write_idx + 1) % static_cast<long>(NUMBEROF(hole_candidates_array)) == hole_read_index)
        {
            no_wrap_err = false;
        }
        else
        {
            s_lruv_cache_hole * new_hole = &hole_candidates_array[next_write_idx];
            new_hole->block_index = prior_block_index;
            new_hole->first_page_index = pg_cur;
            new_hole->last_used_frame_index = 0;
            new_hole->page_count = 0;
            next_write_idx = (next_write_idx + 1) % static_cast<long>(NUMBEROF(hole_candidates_array));
        }
        unsigned long last_used_frame_index;
        long page_count;
        bool block_locked;
        if (block_index == NONE)
        {
            last_used_frame_index = 0;
            page_count = cache->maximum_page_count - pg_cur;
            block_locked = false;
            pg_cur = cache->maximum_page_count;
        }
        else
        {
            s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
            if (pg_cur == block->first_page_index)
            {
                last_used_frame_index = block->last_used_frame_index;
                page_count = block->page_count;
                block_locked = lruv_cache_block_is_locked(cache, minimum_age, block_index, block);
                if (!block_locked)
                {
                    if (stale_block == NONE || static_cast<unsigned long>(block->last_used_frame_index) < oldest_found_age_val)
                    {
                        stale_block = block_index;
                        oldest_found_age_val = block->last_used_frame_index;
                    }
                }
                prior_block_index = block_index;
                block_index = block->next_block_index;
                pg_cur = block->first_page_index + block->page_count;
                prefetch_memory(*reinterpret_cast<void * const *>(offset_pointer(static_cast<s_data_array *>(cache->blocks), 68)), DATUM_INDEX_TO_ABSOLUTE_INDEX(block_index) * sizeof(s_lruv_cache_block));
            }
            else
            {
                last_used_frame_index = 0;
                page_count = block->first_page_index - pg_cur;
                block_locked = false;
#line 1099
                assert_tag_debug_untracked_jul_11_2011(1099, page_count>0);
                pg_cur = block->first_page_index;
            }
        }
        if (block_locked)
        {
            hole_read_index = next_write_idx;
        }
        else
        {
            for (long hole_index = hole_read_index; hole_index != next_write_idx; hole_index = (hole_index + 1) % static_cast<long>(NUMBEROF(hole_candidates_array)))
            {
                s_lruv_cache_hole * hole = &hole_candidates_array[hole_index];
                prefetch_memory(&hole_candidates_array[(hole_index + 1) % static_cast<long>(NUMBEROF(hole_candidates_array))], 0);
                if (last_used_frame_index > hole->last_used_frame_index)
                {
                    hole->last_used_frame_index = last_used_frame_index;
                }
                hole->page_count += page_count;
                if (hole->page_count >= desired_page_count)
                {
                    if (!has_hole || lruv_cache_should_use_hole(cache, desired_page_count, hole, &target_hole))
                    {
                        target_hole = *hole;
                        has_hole = true;
                    }
#line 1138
                    assert_tag_debug_untracked_jul_11_2011(1138, hole_read_index==hole_index);
                    hole_read_index = (hole_read_index + 1) % static_cast<long>(NUMBEROF(hole_candidates_array));
                }
            }
        }
    }
    if (has_hole)
    {
        *out_hole = target_hole;
        *out_oldest_unlocked_block_index = stale_block;
    }
    if (out_found_hole)
    {
        *out_found_hole = no_wrap_err;
    }
    return has_hole;
}

bool lruv_cache_block_is_locked(s_lruv_cache * cache, long minimum_age, long block_index, s_lruv_cache_block * block)
{
    bool locked;
    if (block->flags.test(_lruv_cache_block_always_locked_bit))
    {
        locked = true;
    }
    else if (static_cast<unsigned long>(block->last_used_frame_index + minimum_age) >= cache->frame_index)
    {
        locked = true;
    }
    else
    {
        locked = cache->locked_block_proc && cache->locked_block_proc(cache->proc_context, block_index);
    }
    return locked;
}

bool lruv_cache_should_use_hole(s_lruv_cache * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2)
{
    bool result;
    switch (cache->hole_algorithm)
    {
    case _hole_algorithm_age:
        result = should_use_this_hole_age(cache, page_count, hole1, hole2);
        break;
    case _hole_algorithm_fragmentation:
        result = should_use_this_hole_fragmentation(cache, page_count, hole1, hole2);
        break;
    case _hole_algorithm_blend:
        result = should_use_this_hole_blend(cache, page_count, hole1, hole2);
        break;
    default:
#line 933
        halt_tag_debug_untracked_jul_11_2011(933, "unreachable");
        break;
    }
    return result;
}

bool should_use_this_hole_fragmentation(s_lruv_cache const * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2)
{
    bool should_use = false;
    long k_maximum_age = 300;
    long age_slop = 150;
    long age1 = MIN((cache->frame_index - hole1->last_used_frame_index) ? (cache->frame_index - hole1->last_used_frame_index) : 0UL, static_cast<unsigned long>(k_maximum_age));
    long age2 = MIN((cache->frame_index - hole2->last_used_frame_index) ? (cache->frame_index - hole2->last_used_frame_index) : 0UL, static_cast<unsigned long>(k_maximum_age));
    if (age1 + age_slop < age2)
    {
        should_use = false;
    }
    else if (age1 > age2 + age_slop)
    {
        should_use = true;
    }
    else if (hole1->page_count < hole2->page_count)
    {
        should_use = true;
    }
    return should_use;
}

bool should_use_this_hole_blend(s_lruv_cache const * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2)
{
    bool should_use = false;
    if (hole1->last_used_frame_index == 0 && hole2->last_used_frame_index != 0)
    {
        should_use = true;
    }
    else if (hole1->last_used_frame_index != 0 && hole2->last_used_frame_index == 0)
    {
        should_use = false;
    }
    else
    {
        unsigned long first_hole_age = (cache->frame_index - hole1->last_used_frame_index) ? (cache->frame_index - hole1->last_used_frame_index) : 0UL;
        unsigned long second_hole_age = (cache->frame_index - hole2->last_used_frame_index) ? (cache->frame_index - hole2->last_used_frame_index) : 0UL;
        long first_hole_size = hole1->page_count;
        long hole2_size = hole2->page_count;
        should_use = static_cast<long>(first_hole_age * hole2_size) > static_cast<long>(second_hole_age * first_hole_size);
    }
    return should_use;
}

bool should_use_this_hole_age(s_lruv_cache const * cache, long page_count, s_lruv_cache_hole const * hole1, s_lruv_cache_hole const * hole2)
{
    bool result = false;
    if (hole1->last_used_frame_index < hole2->last_used_frame_index ||
        (hole1->last_used_frame_index == hole2->last_used_frame_index && hole1->page_count < hole2->page_count))
    {
        result = true;
    }
    return result;
}

long lruv_block_new(s_lruv_cache * cache, long size_in_bytes, long minimum_age)
{
    return lruv_block_new_at_index(cache, NONE, size_in_bytes, minimum_age);
}

long lruv_block_new_at_index_and_page(s_lruv_cache * cache, long block_index, long page_index, long size_in_bytes)
{
    long new_block_index = NONE;
    lruv_cache_verify(cache, false);
    if (datum_available_at_index(cache->blocks, block_index))
    {
        long desired_page_count = lruv_cache_bytes_to_pages(cache, size_in_bytes);
        long one_past_last_page_index = page_index + desired_page_count;
        bool was_placed = false;
        s_lruv_cache_hole hole;
        if (cache->first_block_index == NONE)
        {
            if (page_index >= 0 && static_cast<unsigned long>(page_index) < static_cast<unsigned long>(cache->maximum_page_count) && static_cast<unsigned long>(one_past_last_page_index) <= static_cast<unsigned long>(cache->maximum_page_count))
            {
                hole.first_page_index = page_index;
                hole.page_count = desired_page_count;
                hole.last_used_frame_index = NONE;
                hole.block_index = NONE;
                new_block_index = lruv_block_new_in_hole(cache, block_index, NONE, &hole, desired_page_count);
                was_placed = true;
            }
        }
        else
        {
            long previous_page_end = 0;
            long list_block_index = cache->first_block_index;
            while (list_block_index != NONE)
            {
                s_lruv_cache_block * block = lruv_cache_block_get(cache, list_block_index);
                list_block_index = block->next_block_index;
                long start_page_index = block->first_page_index;
                long block_end = block->first_page_index + block->page_count;
                if ((page_index >= start_page_index && page_index < block_end) ||
                    (one_past_last_page_index > start_page_index && one_past_last_page_index <= block_end))
                {
                    break;
                }
                else if (page_index >= previous_page_end &&
                    page_index < start_page_index &&
                    one_past_last_page_index <= start_page_index)
                {
                    hole.first_page_index = page_index;
                    hole.page_count = desired_page_count;
                    hole.last_used_frame_index = NONE;
                    hole.block_index = block->previous_block_index;
                    if (hole.block_index != NONE)
                    {
                        s_lruv_cache_block * previous_block = lruv_cache_block_get(cache, block->previous_block_index);
#line 1642
                        assert_tag_debug_untracked_jul_11_2011(1642, previous_block->first_page_index<page_index);
                    }
                    else
                    {
#line 1646
                        assert_tag_debug_untracked_jul_11_2011(1646, block->first_page_index>=one_past_last_page_index);
                    }
                    new_block_index = lruv_block_new_in_hole(cache, block_index, NONE, &hole, desired_page_count);
                    was_placed = true;
                    break;
                }
                else if (block->next_block_index == NONE)
                {
                    if (block->first_page_index + block->page_count <= static_cast<unsigned long>(page_index) &&
                        one_past_last_page_index <= static_cast<unsigned long>(cache->maximum_page_count))
                    {
                        hole.first_page_index = page_index;
                        hole.page_count = desired_page_count;
                        hole.last_used_frame_index = NONE;
                        hole.block_index = cache->last_block_index;
                        new_block_index = lruv_block_new_in_hole(cache, block_index, NONE, &hole, desired_page_count);
                        was_placed = true;
                        break;
                    }
                }
                else
                {
                    previous_page_end = block_end;
                }
            }
        }
    }
    return new_block_index;
}

bool lruv_block_clone(s_lruv_cache * cache, long dst_block_index, long src_block_index)
{
    return cache->clone_proc(cache->proc_context, dst_block_index, src_block_index, lruv_block_get_page_index(cache, dst_block_index), lruv_block_get_page_index(cache, src_block_index));
}

void lruv_block_detach_and_delete(s_lruv_cache * cache, long block_index)
{
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    if (block->previous_block_index != NONE)
    {
        s_lruv_cache_block * previous_block = lruv_cache_block_get(cache, block->previous_block_index);
        previous_block->next_block_index = block->next_block_index;
    }
    else
    {
#line 1705
        assert_tag_debug_untracked_jul_11_2011(1705, cache->first_block_index==block_index);
        cache->first_block_index = block->next_block_index;
    }
    if (block->next_block_index != NONE)
    {
        s_lruv_cache_block * next_block = lruv_cache_block_get(cache, block->next_block_index);
        next_block->previous_block_index = block->previous_block_index;
    }
    else
    {
#line 1718
        assert_tag_debug_untracked_jul_11_2011(1718, cache->last_block_index==block_index);
        cache->last_block_index = block->previous_block_index;
    }
    datum_delete(cache->blocks, block_index);
    lruv_cache_verify(cache, true);
}

void lruv_block_delete_internal(s_lruv_cache * cache, long block_index, bool purged)
{
    c_critical_section_scope lock(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
    lruv_cache_verify(cache, true);
    if (cache->delete_proc)
    {
        cache->delete_proc(cache->proc_context, block_index, purged, false);
    }
    lruv_block_detach_and_delete(cache, block_index);
}

void lruv_block_delete(s_lruv_cache * cache, long block_index)
{
    lruv_block_delete_internal(cache, block_index, false);
}

void lruv_block_prepare_for_delete(s_lruv_cache * cache, long block_index)
{
    c_critical_section_scope lock(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
    lruv_cache_verify(cache, true);
    if (cache->delete_proc)
    {
        cache->delete_proc(cache->proc_context, block_index, false, true);
    }
}

void lruv_block_touch(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    block->last_used_frame_index.set(cache->frame_index);
}

long lruv_block_get_age(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    long age = cache->frame_index - block->last_used_frame_index;
    return age;
}

void lruv_block_set_age(s_lruv_cache * cache, long block_index, long age)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    block->last_used_frame_index.set(cache->frame_index - age);
}

unsigned long lruv_block_get_address(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    unsigned long address = lruv_get_address_from_page_index(cache, block->first_page_index);
    return address;
}

void lruv_block_set_page_index(s_lruv_cache * cache, long block_index, unsigned long page_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    block->first_page_index = page_index;
}

unsigned long lruv_block_get_page_index(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    return block->first_page_index;
}

unsigned long lruv_block_get_size(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    return block->page_count << cache->page_size_bits;
}

long lruv_block_get_absolute_index(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    return DATUM_INDEX_TO_ABSOLUTE_INDEX(block_index);
}

bool lruv_block_touched(s_lruv_cache * cache, long block_index)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    return block->last_used_frame_index.peek() == cache->frame_index;
}

void lruv_block_set_always_locked(s_lruv_cache * cache, long block_index, bool always_locked)
{
    lruv_cache_verify(cache, false);
    s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
    block->flags.set(_lruv_cache_block_always_locked_bit, always_locked);
}

void lruv_cache_get_page_usage(s_lruv_cache * cache, unsigned char * page_usage)
{
    lruv_cache_verify(cache, true);
    memset(page_usage, 0, cache->maximum_page_count);
    c_data_iterator<s_lruv_cache_block> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        s_lruv_cache_block * block = iterator.get_datum();
        unsigned char usage = FLAG(0);
        if (cache->locked_block_proc && cache->locked_block_proc(cache->proc_context, iterator.get_index()))
        {
            SET_FLAG(usage, 3, true);
        }
        if (block->last_used_frame_index.peek() == static_cast<long>(cache->frame_index))
        {
            SET_FLAG(usage, 1, true);
        }
        if (static_cast<unsigned long>(block->last_used_frame_index + 30) < cache->frame_index)
        {
            SET_FLAG(usage, 2, true);
        }
        if (cache->usage_proc)
        {
            unsigned char custom = cache->usage_proc(cache->proc_context, iterator.get_index());
#line 1947
            assert_tag_debug_untracked_jul_11_2011(1947, (custom & FLAG_RANGE(0, k_lruv_cache_page_usage_flags_built_in_count-1)) == 0);
            usage |= custom;
        }
        memset(page_usage + block->first_page_index, usage, block->page_count);
    }
}

unsigned long lruv_get_address_from_page_index(s_lruv_cache const * cache, unsigned long page_index)
{
#line 1964
    assert_tag_debug_untracked_jul_11_2011(1964, VALID_INDEX(page_index, cache->maximum_page_count));
    return page_index << cache->page_size_bits;
}

void lruv_resize(s_lruv_cache * cache, long new_page_count)
{
#line 1973
    assert_tag_debug_untracked_jul_11_2011(1973, new_page_count >= 0);
    c_critical_section_scope lock(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
    lruv_cache_verify(cache, true);
    c_data_iterator<s_lruv_cache_block> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        s_lruv_cache_block * block = iterator.get_datum();
        if (block->first_page_index + block->page_count > static_cast<unsigned long>(new_page_count))
        {
            lruv_block_delete(cache, iterator.get_index());
        }
    }
    cache->maximum_page_count = new_page_count;
    cache->fragmentation_threshold = lruv_compute_fragmentation_threshold(cache);
}

void lruv_resize_non_destructive(s_lruv_cache * cache, long new_page_count)
{
#line 2005
    assert_tag_debug_untracked_jul_11_2011(2005, new_page_count >= 0);
    assert_tag_debug_untracked_jul_11_2011(2006, new_page_count >= lruv_get_used_page_end(cache));
    lruv_cache_verify(cache, true);
    c_data_iterator<s_lruv_cache_block> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        s_lruv_cache_block * block = iterator.get_datum();
#line 2022
        vassert_tag_debug_untracked_jul_11_2011(2022, block->first_page_index + block->page_count <= static_cast<unsigned long>(new_page_count), "can't resize non-destructively if we have blocks allocated past the new page count");
    }
    cache->maximum_page_count = new_page_count;
    cache->fragmentation_threshold = lruv_compute_fragmentation_threshold(cache);
}

bool lruv_find_page_hole(s_lruv_cache const * cache, long * out_block_index, unsigned long * out_page_index)
{
    bool found = false;
    unsigned long next_available_page_index = 0;
    for (long block_index = cache->first_block_index; block_index != NONE; block_index = lruv_cache_block_get(const_cast<s_lruv_cache *>(cache), block_index)->next_block_index)
    {
        s_lruv_cache_block const * block = lruv_cache_block_get(const_cast<s_lruv_cache *>(cache), block_index);
#line 2051
        assert_tag_debug_untracked_jul_11_2011(2051, block->first_page_index>=next_available_page_index);
        if (block->first_page_index > next_available_page_index)
        {
            *out_block_index = block_index;
            *out_page_index = next_available_page_index;
            found = true;
        }
        next_available_page_index += block->page_count;
    }
    return found;
}

unsigned long lruv_compact(s_lruv_cache * cache)
{
    lruv_cache_verify(cache, true);
    unsigned long next_available_page_index = 0;
    for (long block_index = cache->first_block_index; block_index != NONE; block_index = lruv_cache_block_get(cache, block_index)->next_block_index)
    {
        s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
#line 2086
        assert_tag_debug_untracked_jul_11_2011(2086, block->first_page_index>=next_available_page_index);
        if (block->first_page_index > next_available_page_index)
        {
            if (cache->move_proc)
            {
                cache->move_proc(cache->proc_context, block_index, block->first_page_index, next_available_page_index);
            }
            block->first_page_index = next_available_page_index;
        }
#line 2098
        assert_tag_debug_untracked_jul_11_2011(2098, block->first_page_index==next_available_page_index);
        next_available_page_index += block->page_count;
    }
    return next_available_page_index;
}

unsigned long lruv_compact_up(s_lruv_cache * cache, long target_block_index)
{
    lruv_cache_verify(cache, true);
    unsigned long next_available_page_index = cache->maximum_page_count;
    if (target_block_index != NONE)
    {
        long stop_block_index = lruv_cache_block_get(cache, target_block_index)->previous_block_index;
        for (long block_index = cache->last_block_index; block_index != stop_block_index; block_index = lruv_cache_block_get(cache, block_index)->previous_block_index)
        {
            s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
#line 2119
            assert_tag_debug_untracked_jul_11_2011(2119, block->first_page_index<next_available_page_index);
            if (block->first_page_index + block->page_count < next_available_page_index)
            {
                if (cache->move_proc)
                {
                    cache->move_proc(cache->proc_context, block_index, block->first_page_index, next_available_page_index - block->page_count);
                }
                block->first_page_index = next_available_page_index - block->page_count;
            }
#line 2131
            assert_tag_debug_untracked_jul_11_2011(2131, (block->first_page_index + block->page_count) == next_available_page_index);
            next_available_page_index -= block->page_count;
        }
    }
    return next_available_page_index;
}

unsigned long lruv_compact_down(s_lruv_cache * cache, long stop_block_index)
{
    lruv_cache_verify(cache, true);
    unsigned long next_available_page_index = 0;
    for (long block_index = cache->first_block_index; block_index != stop_block_index; block_index = lruv_cache_block_get(cache, block_index)->next_block_index)
    {
        s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
#line 2151
        assert_tag_debug_untracked_jul_11_2011(2151, block->first_page_index>=next_available_page_index);
        if (block->first_page_index > next_available_page_index)
        {
            if (cache->move_proc)
            {
                cache->move_proc(cache->proc_context, block_index, block->first_page_index, next_available_page_index);
            }
            block->first_page_index = next_available_page_index;
        }
#line 2163
        assert_tag_debug_untracked_jul_11_2011(2163, block->first_page_index==next_available_page_index);
        next_available_page_index += block->page_count;
    }
    return next_available_page_index;
}

unsigned long lruv_get_page_size(s_lruv_cache const * cache)
{
    unsigned long page_size = 1 << cache->page_size_bits;
    return page_size;
}

long lruv_get_page_count(s_lruv_cache const * cache)
{
    long page_count = cache->maximum_page_count;
    return page_count;
}

bool lruv_has_locked_proc(s_lruv_cache const * cache)
{
#line 2189
    assert_tag_debug_untracked_jul_11_2011(2189, cache);
    return cache->locked_block_proc != NULL;
}

void lruv_debug_to_file(
    c_formatted_output * output,
    char const * failed_name,
    long failed_size,
    s_lruv_cache * cache,
    void * context,
    void (* header_proc)(void *, c_formatted_output *),
    char const * (* name_block_proc)(void *, void *, char *, long, long))
{
    c_critical_section_scope lock(cache->critical_section == -1 ? g_omaha_invalid_critical_section : g_omaha_critical_sections[cache->critical_section]);
    lruv_cache_verify(cache, true);
    if (output)
    {
        output->print_line("%s", cache->name.get_string());
        output->print_line("%s", version_get_full_string());
        header_proc(cache->proc_context, output);
        output->print_line("#%d pages, each #%d bytes", cache->maximum_page_count, 1 << cache->page_size_bits);
        output->print_line("#%d blocks at frame index #%d", cache->blocks->actual_count, cache->frame_index);
        if (failed_name)
        {
            output->print_line("failed allocation of \"%s\" was #%d bytes (#%d pages)", failed_name, failed_size, lruv_cache_bytes_to_pages(cache, failed_size));
        }
        output->print_line("");
        long block_index = cache->first_block_index;
        unsigned long page_index = 0;
        long free_pages = 0;
        while (page_index < static_cast<unsigned long>(cache->maximum_page_count))
        {
            char name_string_buf[1024];
            long age = 0;
            char const * formatted_label = NULL;
            bool locked = false;
            long page_count;
            if (block_index == NONE)
            {
                page_count = cache->maximum_page_count - page_index;
                output->print_line("%s % 6d% 6d% 6d %s", "U", page_count, page_index, NONE, "<unused>");
                free_pages += page_count;
                page_index = cache->maximum_page_count;
            }
            else
            {
                s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
                if (page_index == block->first_page_index)
                {
                    age = cache->frame_index - block->last_used_frame_index;
                    page_count = block->page_count;
                    locked = cache->locked_block_proc && cache->locked_block_proc(cache->proc_context, block_index);
                    if (static_cast<unsigned long>(block->last_used_frame_index + 1) >= cache->frame_index)
                    {
                        locked = true;
                    }
                    if (block->flags.test(_lruv_cache_block_always_locked_bit))
                    {
                        locked = true;
                    }
                    page_index = block->first_page_index + block->page_count;
                    formatted_label = name_block_proc(cache->proc_context, context, name_string_buf, sizeof(name_string_buf), block_index);
                    output->print_line(
                        "%s % 6d% 6d% 6d %s",
                        locked ? "L" : " ",
                        page_count,
                        page_index,
                        VALID_INDEX(static_cast<unsigned long>(age), 9999) ? age : 9999,
                        formatted_label ? formatted_label : "");
                    block_index = block->next_block_index;
                }
                else
                {
                    page_count = block->first_page_index - page_index;
#line 2293
                    assert_tag_debug_untracked_jul_11_2011(2293, page_count>0);
                    output->print_line("%s % 6d% 6d% 6d %s", "U", page_count, page_index, NONE, "<unused>");
                    free_pages += page_count;
                    page_index = block->first_page_index;
                }
            }
        }
        output->print_line("");
        output->print_line("%d free pages (%d bytes)", free_pages, free_pages << cache->page_size_bits);
        output->print_line("");
    }
}

long lruv_get_locked_pages(s_lruv_cache * cache, long minimum_age)
{
    long locked_pages = 0;
    c_data_iterator<s_lruv_cache_block const> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        long block_index = iterator.get_index();
        s_lruv_cache_block const * block = iterator.get_datum();
        bool locked = false;
        if (block->flags.test(_lruv_cache_block_always_locked_bit))
        {
            locked = true;
        }
        else if (static_cast<unsigned long>(block->last_used_frame_index + minimum_age) >= cache->frame_index)
        {
            locked = true;
        }
        else
        {
            locked = cache->locked_block_proc && cache->locked_block_proc(cache->proc_context, block_index);
        }
        if (locked)
        {
            locked_pages += block->page_count;
        }
    }
    return locked_pages;
}

long lruv_get_largest_slot_in_pages(s_lruv_cache * cache)
{
    long largest_slot = 0;
    c_data_iterator<s_lruv_cache_block const> iterator;
    iterator.begin(cache->blocks);
    s_lruv_cache_block const * previous_datum;
    if (iterator.next())
    {
        previous_datum = iterator.get_datum();
        while (iterator.next())
        {
            s_lruv_cache_block const * current_block = iterator.get_datum();
            long gap;
            if (previous_datum)
            {
                gap = current_block->first_page_index - (previous_datum->first_page_index + previous_datum->page_count);
            }
            largest_slot = MAX(largest_slot, gap);
            previous_datum = current_block;
        }
    }
    if (cache->first_block_index != NONE)
    {
        s_lruv_cache_block const * first = lruv_cache_block_get(cache, cache->first_block_index);
        long head_pages = first->first_page_index;
        largest_slot = MAX(largest_slot, head_pages);
        if (cache->last_block_index != NONE)
        {
            s_lruv_cache_block const * last = lruv_cache_block_get(cache, cache->last_block_index);
            long tail = cache->maximum_page_count - last->first_page_index - last->page_count;
            largest_slot = MAX(largest_slot, tail);
        }
    }
    else
    {
        largest_slot = cache->maximum_page_count;
    }
    return largest_slot;
}

unsigned long lruv_get_used_page_end(s_lruv_cache * cache)
{
    lruv_cache_verify(cache, true);
    unsigned long end = 0;
    if (cache->first_block_index != NONE)
    {
#line 2414
        assert_tag_debug_untracked_jul_11_2011(2414, cache->last_block_index!=NONE);
        s_lruv_cache_block * block = lruv_cache_block_get(cache, cache->last_block_index);
        end = block->first_page_index + block->page_count;
    }
    return end;
}

unsigned long lruv_get_used_size(s_lruv_cache * cache)
{
    unsigned long used_page_end = lruv_get_used_page_end(cache);
    return used_page_end << cache->page_size_bits;
}

void lruv_iterator_begin(s_lruv_cache const * cache, s_data_iterator * iterator)
{
    data_iterator_begin(iterator, cache->blocks);
}

void * lruv_iterator_next(s_lruv_cache const * cache, s_data_iterator * iterator)
{
    return const_cast<void *>(data_iterator_next(iterator));
}

long lruv_compute_fragmentation_threshold(s_lruv_cache const * cache)
{
    long threshold = NONE;
    if (static_cast<unsigned long>(cache->maximum_page_count) > 0 && static_cast<s_data_array *>(cache->blocks) != NULL)
    {
        long maximum_blocks = cache->blocks->maximum_count;
#line 2461
        assert_tag_debug_untracked_jul_11_2011(2461, maximum_blocks>0);
        unsigned long average_pages = static_cast<unsigned long>(cache->maximum_page_count) / static_cast<unsigned long>(maximum_blocks);
        threshold = average_pages * 8;
    }
    return threshold;
}

unsigned long lruv_cache_bytes_to_pages(s_lruv_cache const * cache, unsigned long size_in_bytes)
{
    unsigned long page_count = size_in_bytes >> cache->page_size_bits;
    if ((size_in_bytes & ((1 << cache->page_size_bits) - 1)) != 0)
    {
        page_count++;
    }
#line 2481
    assert_tag_debug_untracked_jul_11_2011(2481, page_count==(align_up(size_in_bytes, cache->page_size_bits) >> cache->page_size_bits));
    return page_count;
}

void lruv_cache_verify(s_lruv_cache * cache, bool verify_blocks)
{
#line 2492
    assert_tag_debug_untracked_jul_11_2011(2492, cache);
    assert_tag_debug_untracked_jul_11_2011(2493, cache->signature==LRUV_CACHE_SIGNATURE);
    data_verify(cache->blocks);
    if (verify_blocks && !cache->flags.test(_lruv_cache_verify_disable_bit))
    {
        long block_index = cache->first_block_index;
        while (block_index != NONE)
        {
            s_lruv_cache_block * block = lruv_cache_block_get(cache, block_index);
            if (block->previous_block_index == NONE)
            {
#line 2509
                assert_tag_debug_untracked_jul_11_2011(2509, cache->first_block_index==block_index);
            }
            else
            {
                s_lruv_cache_block * previous_block = lruv_cache_block_get(cache, block->previous_block_index);
#line 2515
                assert_tag_debug_untracked_jul_11_2011(2515, previous_block->next_block_index==block_index);
                assert_tag_debug_untracked_jul_11_2011(2516, previous_block->first_page_index<block->first_page_index);
                assert_tag_debug_untracked_jul_11_2011(2517, previous_block->first_page_index+previous_block->page_count<=block->first_page_index);
            }
            if (block->next_block_index == NONE)
            {
#line 2523
                assert_tag_debug_untracked_jul_11_2011(2523, cache->last_block_index==block_index);
            }
            else
            {
                s_lruv_cache_block * next_block = lruv_cache_block_get(cache, block->next_block_index);
#line 2530
                assert_tag_debug_untracked_jul_11_2011(2530, next_block->previous_block_index==block_index);
                assert_tag_debug_untracked_jul_11_2011(2531, next_block->first_page_index>block->first_page_index);
                assert_tag_debug_untracked_jul_11_2011(2532, block->first_page_index+block->page_count<=next_block->first_page_index);
            }
            block_index = block->next_block_index;
        }
    }
}

void lruv_render_page_usage(
    s_lruv_cache * cache,
    char const * title,
    rgb_color const * (* color_proc)(void *, long, unsigned char),
    long unused_param,
    long y)
{
    unsigned char usage_map[32768];
    const long max_pages = sizeof(usage_map);
    long usage_count = MIN(max_pages, lruv_get_page_count(cache));
    c_rasterizer_draw_string draw_string;
    if (title)
    {
        e_font_id font = _font_terminal;
        real_point2d title_pos;
        draw_string.set_font(font);
        draw_string.set_color(global_real_argb_white);
        draw_string.set_shadow_color(global_real_argb_black);
        long step_y = draw_string.get_line_height();
        y += step_y;
    }
    memset(usage_map, 0, usage_count);
    if (usage_count <= max_pages)
    {
        lruv_cache_get_page_usage(cache, usage_map);
    }
    for (long page_index = 0; page_index < usage_count; page_index++)
    {
        for (long row = 0; row < unused_param; row++)
        {
            rgb_color const * color = color_proc(cache->proc_context, row, usage_map[page_index]);
            if (color)
            {
                argb_color argb;
                argb.rgb = *color;
                argb.alpha = 1.0f;
            }
        }
    }
}

bool sort_render_page_list_compare(long inA, long inB, void const * sort_data)
{
    s_lruv_cache * cache = const_cast<s_lruv_cache *>(static_cast<s_lruv_cache const *>(sort_data));
    s_lruv_cache_block * block_a = lruv_cache_block_get(cache, inA);
    s_lruv_cache_block * second_block_ptr = lruv_cache_block_get(cache, inB);
    long age_a = lruv_block_get_age(cache, inA);
    long age_b = lruv_block_get_age(cache, inB);
    bool old_first = age_a > 9;
    bool old_b = age_b > 9;
    bool result;
    if (old_first && !old_b)
    {
        result = true;
    }
    else if (!old_first && old_b)
    {
        result = false;
    }
    else if (old_first && old_b && static_cast<unsigned long>(block_a->page_count) != static_cast<unsigned long>(second_block_ptr->page_count))
    {
        result = static_cast<unsigned long>(block_a->page_count) < static_cast<unsigned long>(second_block_ptr->page_count);
    }
    else if (age_a != age_b)
    {
        result = age_a > age_b;
    }
    else
    {
#line 2664
        assert_tag_debug_untracked_jul_11_2011(2664, inA!=inB);
        result = inA > inB;
    }
    return result;
}

void lruv_render_page_list(
    s_lruv_cache * cache,
    char const * title,
    void (* block_name_proc)(void *, char *, long, long))
{
    const long k_row_count = 40;
    const long k_cols = 4;
    const long k_blocks_cap = 160;
    long block_list[512];
    long block_list_count = 0;
    long sum_of_used_pages = 0;
    c_static_string<12288> list_text;
    c_data_iterator<s_lruv_cache_block> iterator;
    iterator.begin(cache->blocks);
    while (iterator.next())
    {
        if (block_list_count >= NUMBEROF(block_list))
        {
            sort_render_page_list(cache, block_list, block_list_count);
            block_list_count = k_blocks_cap;
        }
#line 2706
        assert_tag_debug_untracked_jul_11_2011(2706, block_list_count < NUMBEROF(block_list));
        block_list[block_list_count++] = iterator.get_index();
        sum_of_used_pages += iterator.get_datum()->page_count;
    }
    sort_render_page_list(cache, block_list, block_list_count);
    list_text.append_print(
        "%s(used pages:%d, free pages:%d, page size:%d)|n",
        title,
        sum_of_used_pages,
        cache->maximum_page_count - sum_of_used_pages,
        1 << cache->page_size_bits);
    for (long row = 0; row < k_row_count; row++)
    {
        for (long col = 0; col < k_cols; col++)
        {
            long list_index = col * k_row_count + row;
            if (list_index < block_list_count)
            {
                long block_index = block_list[list_index];
                s_lruv_cache_block * entry_block = lruv_cache_block_get(cache, block_index);
                long block_age_value = lruv_block_get_age(cache, block_index);
                char age_label[4];
                if (block_age_value < 9)
                {
                    csnzprintf(age_label, 2, "%d", block_age_value);
                }
                else
                {
                    csnzprintf(age_label, 2, "+");
                }
                char tmp_name_buf[28];
                tmp_name_buf[0] = '\0';
                if (block_name_proc)
                {
                    block_name_proc(cache->proc_context, tmp_name_buf, 27, block_index);
                }
                list_text.append_print("%7d %s %-26s ", entry_block->page_count << cache->page_size_bits, age_label, tmp_name_buf);
            }
        }
        list_text.append("|n");
    }
    if (block_list_count > k_blocks_cap)
    {
        list_text.append("...etc...");
    }
    render_debug_string_force_simple_font(list_text.get_string());
}

void sort_render_page_list(s_lruv_cache const * cache, long * block_list, long count)
{
    qsort_4byte(block_list, count, sort_render_page_list_compare, cache);
}

void lruv_verify_disable_lock(s_lruv_cache * cache)
{
#line 2870
    assert_tag_debug_untracked_jul_11_2011(2870, cache);
    vassert_tag_debug_untracked_jul_11_2011(2871, !cache->flags.test(_lruv_cache_verify_disable_bit), "do not nest lruv_verify_locks!");
    cache->flags.set(_lruv_cache_verify_disable_bit, true);
}

void lruv_verify_disable_unlock(s_lruv_cache * cache)
{
    cache->flags.set(_lruv_cache_verify_disable_bit, false);
    lruv_cache_verify(cache, true);
}

c_lruv_verify_lock::c_lruv_verify_lock(s_lruv_cache * cache)
{
    m_cache = cache;
    lruv_verify_disable_lock(m_cache);
}

c_lruv_verify_lock::~c_lruv_verify_lock(void)
{
    lruv_verify_disable_unlock(m_cache);
}
