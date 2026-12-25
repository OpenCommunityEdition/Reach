/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\reference_lists.cpp"

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\objects\reference_lists.h"

/* ---------- constants */

typedef unsigned long dword;

const long k_cache_line_alignment_bits = 5;
const long k_cache_line_alignment_size = 32;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_data_array * reference_list_new(char const * name, long payload_size, long maximum_count, c_allocation_interface * allocator)
{
    char buffer[256];
    s_data_array * result;

    assert_tag_debug_untracked_jul_11_2011(25, payload_size>=0);

    csnzprintf(buffer, NUMBEROF(buffer), "%s reference", name);

    if (payload_size + sizeof(struct data_reference) == k_cache_line_alignment_size)
    {
        result = data_new(buffer, maximum_count, payload_size + sizeof(struct data_reference), k_cache_line_alignment_bits, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 31, allocator);

        assert_tag_debug_untracked_jul_11_2011(32, result);
        assert_tag_debug_untracked_jul_11_2011(33, (((dword)DATA_ARRAY_GET_DATA(result)) & MASK(k_cache_line_alignment_bits))==0);
    }
    else
    {
        result = data_new(buffer, maximum_count, payload_size + sizeof(struct data_reference), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 38, allocator);

        assert_tag_debug_untracked_jul_11_2011(39, result);
    }

    return result;
}

long reference_list_get_next_datum_index(s_data_array * array, long * reference_index)
{
    if (*reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, *reference_index);
        long next_reference_index = reference->next_reference_index;

        if (next_reference_index != NONE)
        {
            prefetch_memory(datum_get(array, next_reference_index), 0);
        }

        *reference_index = next_reference_index;

        return reference->datum_index;
    }
    else
    {
        return NONE;
    }
}

long reference_list_get_next_datum_and_payload(s_data_array * array, long * reference_index, long payload_size, void const ** out_payload)
{
    if (*reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, *reference_index);
        long next_reference_index = reference->next_reference_index;

        assert_tag_debug_untracked_jul_11_2011(84, (size_t)payload_size==array->size-sizeof(struct data_reference));
        assert_tag_debug_untracked_jul_11_2011(85, payload_size>0);
        assert_tag_debug_untracked_jul_11_2011(86, out_payload);

        *out_payload = offset_pointer(reference, sizeof(struct data_reference));

        if (next_reference_index != NONE)
        {
            prefetch_memory(datum_get(array, next_reference_index), 0);
        }

        *reference_index = next_reference_index;

        return reference->datum_index;
    }
    else
    {
        return NONE;
    }
}

void reference_list_add(s_data_array * array, long * first_reference_index, long datum_index, long payload_size, void const * payload)
{
    assert_tag_debug_untracked_jul_11_2011(114, array);
    assert_tag_debug_untracked_jul_11_2011(115, first_reference_index);

    if (payload_size > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(119, (size_t)payload_size==array->size-sizeof(struct data_reference));
        assert_tag_debug_untracked_jul_11_2011(120, payload!=NULL);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(124, array->size==sizeof(struct data_reference));
        assert_tag_debug_untracked_jul_11_2011(125, payload==NULL);
    }

    long new_reference_index = datum_new(array);
    if (new_reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, new_reference_index);

        reference->datum_index = datum_index;
        reference->next_reference_index = *first_reference_index;
        *first_reference_index = new_reference_index;

        if (payload != NULL)
        {
            void * payload_storage = offset_pointer(reference, sizeof(struct data_reference));

            memcpy(payload_storage, payload, payload_size);
        }
    }
    else
    {
        generate_event(_event_warning, "WARNING: maximum %ss per map (%d) exceeded.", array->name.get_string(), array->maximum_count);
    }
}

void reference_list_update_payload(s_data_array * array, long const * first_reference_index, long datum_index, long payload_size, void const * payload)
{
    bool found = false;

    assert_tag_debug_untracked_jul_11_2011(163, array);
    assert_tag_debug_untracked_jul_11_2011(164, first_reference_index);
    assert_tag_debug_untracked_jul_11_2011(165, (size_t)payload_size==array->size-sizeof(struct data_reference));
    assert_tag_debug_untracked_jul_11_2011(166, payload!=NULL);

    long reference_index = *first_reference_index;
    while (reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, reference_index);
        if (reference->datum_index == datum_index)
        {
            void * payload_storage = offset_pointer(reference, sizeof(struct data_reference));

            memcpy(payload_storage, payload, payload_size);
            found = true;
            break;
        }

        reference_index = reference->next_reference_index;
    }

    vassert_tag_debug_untracked_jul_11_2011(185, found, c_string_builder("attempt to update payload for invalid element %ld in reference list", datum_index));
}

void reference_list_remove(s_data_array * array, long * first_reference_index, long datum_index)
{
    while (*first_reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, *first_reference_index);
        if (reference->datum_index == datum_index)
        {
            long next_reference_index = reference->next_reference_index;

            datum_delete(array, *first_reference_index);
            *first_reference_index = next_reference_index;

            return;
        }

        first_reference_index = &reference->next_reference_index;
    }

    vassert_tag_debug_untracked_jul_11_2011(212, false, c_string_builder("attempt to remove invalid element %ld from reference list", datum_index));
}

bool reference_list_contains(s_data_array * array, long const * first_reference_index, long datum_index)
{
    bool contains = false;

    while (*first_reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, *first_reference_index);
        if (reference->datum_index == datum_index)
        {
            contains = true;
            break;
        }

        first_reference_index = &reference->next_reference_index;
    }

    return contains;
}

void reference_list_delete(s_data_array * array, long first_reference_index)
{
    while (first_reference_index != NONE)
    {
        data_reference * reference = DATUM_GET(array, data_reference, first_reference_index);
        long next_reference_index = reference->next_reference_index;

        datum_delete(array, first_reference_index);

        first_reference_index = next_reference_index;
    }
}

void reference_list_copy(s_data_array * result, s_data_array const * source)
{
    data_copy(source, result);
}

/* ---------- private code */
