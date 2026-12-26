/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\physical_memory_regions.cpp"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\cache\physical_memory_regions.h"

/* ---------- constants */

static s_physical_memory_allocation_region_definition const k_physical_memory_allocation_region_definitions[k_physical_memory_allocation_region_count] =
{
    { "xaudio physical", 0x1B0000, false },
};

/* ---------- definitions */

template<typename t_type>
void c_basic_buffer<t_type>::advance_start(unsigned long offset)
{
    assert_decomp(offset<=m_size, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\wrapped_arrays.h", 671);
    m_data = static_cast<t_type *>(offset_pointer(m_data, offset));
    m_size -= offset;
}

/* ---------- prototypes */

/* ---------- globals */

s_physical_memory_allocation_region_globals g_physical_memory_allocation_region_globals;

/* ---------- public code */

void physical_memory_regions_initialize(void)
{
    for (long region_index = 0; region_index < k_physical_memory_allocation_region_count; region_index++)
    {
        s_physical_memory_allocation_region_definition const * definition = &k_physical_memory_allocation_region_definitions[region_index];
        c_physical_memory_allocation_region * allocation_region = get_allocation_region(static_cast<e_physical_memory_allocation_region>(region_index));
        void * allocation = _physical_memory_malloc(
            _memory_stage_game_initialize,
            definition->name,
            definition->size,
            2,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            74);
        assert_tag_debug_untracked_jul_11_2011(83, allocation);
        if (definition->size != 0 && definition->write_combined)
        {
            physical_memory_make_range_write_combined(allocation, definition->size);
        }
        c_basic_buffer<void> range(allocation, definition->size);
        allocation_region->initialize(range);
    }
}

c_physical_memory_allocation_region * get_allocation_region(e_physical_memory_allocation_region region)
{
    return &g_physical_memory_allocation_region_globals.regions[region];
}

void physical_memory_regions_dispose(void)
{
}

void * _physical_memory_region_allocate(
    e_physical_memory_allocation_region region,
    unsigned long size,
    long alignment_bits,
    char const * name)
{
    c_physical_memory_allocation_region * allocation_region = get_allocation_region(region);
    return allocation_region->allocate(
        k_physical_memory_allocation_region_definitions[region].name,
        name,
        size,
        alignment_bits);
}

void c_physical_memory_allocation_region::initialize(c_basic_buffer<void> range)
{
    assert_tag_debug_untracked_jul_11_2011(125, m_allocation_range.empty());
    m_allocation_range = range;
    m_range_left = m_allocation_range;
}

void * c_physical_memory_allocation_region::allocate(
    char const * region_name,
    char const * allocation_name,
    unsigned long size,
    long alignment_bits)
{
    void * start = m_range_left.begin();
    void * aligned_start = align_pointer(start, alignment_bits);
    m_range_left.advance_start(pointer_distance32(start, aligned_start));
    assert_tag_debug_untracked_jul_11_2011(146, m_range_left.size()>=size);
    m_range_left.advance_start(size);
    generate_event(
        _event_message,
        "system:physical_memory_region: region %s malloc %s %ld (alignment %d) at 0x%08X, remaining: %ld",
        region_name,
        allocation_name,
        size,
        pointer_distance32(start, aligned_start),
        aligned_start,
        m_range_left.size());
    return aligned_start;
}

/* ---------- private code */
