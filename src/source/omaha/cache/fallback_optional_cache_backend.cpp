/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\fallback_optional_cache_backend.cpp"

#include "omaha\cache\fallback_optional_cache_backend.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\memory_pool.h"

/* ---------- constants */

static t_memory_pool_relocation_function const k_no_relocation = NULL;

/* ---------- public code */

c_fallback_optional_cache_backend::c_fallback_optional_cache_backend(void) :
    m_allocation(_memory_stage_map_type_configuration, "fallback optional cache backend"),
    m_memory_pool(NULL)
{
}

void c_fallback_optional_cache_backend::initialize(
    e_map_memory_configuration memory_configuration,
    s_static_array<s_optional_cache_user_memory_configuration, k_optional_cache_user_count> const * configurations)
{
    s_optional_cache_priority_sizes cache_priority_sizes;
    optional_cache_calculate_priority_sizes(configurations, &cache_priority_sizes);

    unsigned long memory_pool_size = cache_priority_sizes.maximum_required_size > cache_priority_sizes.maximum_optional_size
        ? cache_priority_sizes.maximum_required_size
        : cache_priority_sizes.maximum_optional_size;
    memory_pool_size += 1024;

    m_memory_pool = memory_pool_new("fallback optional cache memory pool", memory_pool_size, k_no_relocation,
        &m_allocation, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 47);
    memory_pool_set_allocation_from_anywhere_in_pool(m_memory_pool, true);
}

void c_fallback_optional_cache_backend::dispose(void)
{
    vassert_tag_debug_untracked_jul_11_2011(58, memory_pool_get_used_size(m_memory_pool) == 0, "optional cache leakage!");

    memory_pool_dispose(m_memory_pool, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 61);
    m_memory_pool = NULL;
}

void * c_fallback_optional_cache_backend::try_to_allocate(
    e_optional_cache_user user,
    e_optional_cache_user_priority priority,
    char const * file,
    long line,
    long size,
    c_optional_cache_user_callback * callback)
{
    void * memory = NULL;
    if (m_memory_pool)
    {
        memory_pool_block_allocate_tracked(m_memory_pool, &memory, size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 78);
        if (!memory)
        {
            generate_event(_event_warning, "optional_cache:fallback: allocation failed for optional cache [req size %d / contig. free size %d]",
                size, memory_pool_get_contiguous_free_size(m_memory_pool));
        }
    }
    return memory;
}

void c_fallback_optional_cache_backend::deallocate(e_optional_cache_user user, char const * file, long line, void * memory)
{
    assert_tag_debug_untracked_jul_11_2011(96, m_memory_pool);
    memory_pool_block_free(m_memory_pool, &memory);
}
