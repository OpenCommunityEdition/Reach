/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\network_memory.h"
#include "omaha\simulation\simulation_definition_table.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_definition_table.cpp"

/* ---------- constants */

enum
{
    k_simulation_definition_table_heap_index = 21,
    k_simulation_definition_table_bit_count = 32,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_simulation_definition_table g_definition_table;
s_simulation_definition_table * g_current_definition_table;

/* ---------- public code */

void simulation_definition_table_initialize_for_new_map(void)
{
    bool initialized = build_simulation_definition_table(&g_definition_table);
    if (initialized)
    {
        g_current_definition_table = &g_definition_table;
    }
}

void simulation_definition_table_dispose_from_old_map(void)
{
    if (g_current_definition_table != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(82, g_current_definition_table->elements);
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 83, k_simulation_definition_table_heap_index, g_current_definition_table->elements);
        g_current_definition_table = NULL;
    }
}

void simulation_write_definition_index(
    char const * name,
    c_bitstream * packet,
    long definition_index,
    unsigned long tag_group)
{
    packet->write_integer(name, definition_index, k_simulation_definition_table_bit_count);
}

long simulation_read_definition_index(
    char const * name,
    c_bitstream * packet,
    unsigned long tag_group)
{
    long definition_index = NONE;
    definition_index = packet->read_integer(name, k_simulation_definition_table_bit_count);
    return definition_index;
}

long simulation_definition_index_required_bits(unsigned long tag_group)
{
    return k_simulation_definition_table_bit_count;
}

bool build_simulation_definition_table(s_simulation_definition_table * table)
{
    bool success = false;
    long table_size = 0;
    long definition_element_count = 0;
    long tag_index = NONE;
    unsigned long tag_groups[] = { 'weap', 'jpt!', 'obje', 'proj', 'item', 'effe' };

    for (unsigned long group_index = 0; group_index < NUMBEROF(tag_groups); group_index++)
    {
        tag_iterator iterator;
        tag_iterator_new(&iterator, tag_groups[group_index]);
        while ((tag_index = tag_iterator_next(&iterator)) != NONE)
        {
            table_size++;
        }
    }

    if (table_size >= k_simulation_definition_table_max_elements)
    {
        generate_event(
            _event_error,
            "simulation_definition_table: simulation definition table size exceeded [%d >= %d], falling back on inefficient encoding.",
            table_size,
            k_simulation_definition_table_max_elements);
    }
    else
    {
        table->elements = static_cast<long *>(network_heap_allocate_block(
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            256,
            k_simulation_definition_table_heap_index,
            table_size * sizeof(long)));
        if (table->elements != NULL)
        {
            table->element_count = table_size;
            table->group_count = NUMBEROF(tag_groups);

            for (unsigned long group_index = 0; group_index < NUMBEROF(tag_groups); group_index++)
            {
                table->group_tags[group_index] = tag_groups[group_index];
                table->group_start_indices[group_index] = definition_element_count;

                tag_iterator iterator;
                tag_iterator_new(&iterator, tag_groups[group_index]);
                while ((tag_index = tag_iterator_next(&iterator)) != NONE)
                {
                    long * element = &table->elements[definition_element_count];
                    *element = tag_index;
                    definition_element_count++;
                }
            }

            assert_tag_debug_untracked_jul_11_2011(285, definition_element_count == table_size);

            for (unsigned long group_index = 0; group_index < NUMBEROF(tag_groups); group_index++)
            {
                long * group_start = &table->elements[table->group_start_indices[group_index]];
                long group_count = 0;
                if (group_index < NUMBEROF(tag_groups) - 1)
                {
                    group_count = table->group_start_indices[group_index + 1] - table->group_start_indices[group_index];
                }
                else
                {
                    group_count = table->element_count - table->group_start_indices[group_index];
                }

                qsort_elements(group_start, group_count, sizeof(long), simulation_definition_table_element_compare, NULL);
            }

            success = true;
        }
    }

    return success;
}

bool simulation_definition_table_element_compare(void const * a, void const * b, void const * user_data)
{
    long const * element_a = static_cast<long const *>(a);
    long const * element_b = static_cast<long const *>(b);
    return *element_a > *element_b;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
