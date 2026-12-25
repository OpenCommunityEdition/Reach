#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\hs\\object_lists.cpp"

/* ---------- headers */

#include "omaha\hs\object_lists.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\reference_lists.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

__declspec(thread) s_data_array * object_list_header_data;
__declspec(thread) s_data_array * object_list_data;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_object_list_header_data_allocator> g_object_list_header_data_allocator;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_object_list_data_allocator> g_object_list_data_allocator;

/* ---------- public code */

void __tls_set_g_object_list_header_data_allocator(void * new_address)
{
    data_set_new_base_address(&object_list_header_data, static_cast<s_data_array *>(new_address));
}

void __tls_set_g_object_list_data_allocator(void * new_address)
{
    data_set_new_base_address(&object_list_data, static_cast<s_data_array *>(new_address));
}

void object_lists_initialize(void)
{
    object_list_header_data = data_new("object list header", MAXIMUM_OBJECT_LISTS_PER_MAP, sizeof(object_list_header_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 46, &g_object_list_header_data_allocator);
    object_list_data = reference_list_new("list object", 0, MAXIMUM_LISTED_OBJECTS_PER_MAP, &g_object_list_data_allocator);
}

void object_lists_dispose(void)
{
}

void object_lists_initialize_for_new_map(void)
{
    data_make_valid(object_list_header_data);
    data_make_valid(object_list_data);
}

void object_lists_dispose_from_old_map(void)
{
    data_make_invalid(object_list_header_data);
    data_make_invalid(object_list_data);
}

long object_list_new(void)
{
    long list_index = datum_new(object_list_header_data);
    if (list_index != NONE)
    {
        object_list_header_datum * list = DATUM_GET(object_list_header_data, object_list_header_datum, list_index);
        list->count = 0;
        list->first_reference_index = NONE;
        hs_runtime_require_object_list_gc();
    }
    else
    {
        generate_event(_event_warning, "design:hs:no more script object lists; something bad will probably happen");
    }
    return list_index;
}

void object_list_delete(long list_index)
{
    if (list_index != NONE)
    {
        object_list_header_datum const * list = DATUM_GET(object_list_header_data, object_list_header_datum, list_index);
        assert_tag_debug_untracked_jul_11_2011(106, list->reference_count==0);
        reference_list_delete(object_list_data, list->first_reference_index);
        datum_delete(object_list_header_data, list_index);
    }
}

void object_list_add(long object_list_index, long object_index)
{
    object_list_header_datum * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
    reference_list_add(object_list_data, &list->first_reference_index, object_index, 0, NULL);
    list->count++;
}

bool object_list_remove(long object_list_index, long object_index)
{
    object_list_header_datum * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
    bool removed = false;
    if (reference_list_contains(object_list_data, &list->first_reference_index, object_index))
    {
        reference_list_remove(object_list_data, &list->first_reference_index, object_index);
        assert_tag_debug_untracked_jul_11_2011(136, list->count>0);
        list->count--;
        removed = true;
    }
    return removed;
}

long object_list_get_first(long object_list_index, long * reference_index)
{
    long first_object_index = NONE;
    if (object_list_index != NONE)
    {
        object_list_header_datum const * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
        *reference_index = list->first_reference_index;
        first_object_index = object_list_get_next(object_list_index, reference_index);
    }
    return first_object_index;
}

long object_list_get_next(long object_list_index, long * reference_index)
{
    return reference_list_get_next_datum_index(object_list_data, reference_index);
}

void object_list_add_reference(long object_list_index)
{
    if (object_list_index != NONE)
    {
        object_list_header_datum * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
        list->reference_count++;
    }
}

void object_list_remove_reference(long object_list_index)
{
    if (object_list_index != NONE)
    {
        object_list_header_datum * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
        assert_tag_debug_untracked_jul_11_2011(189, list->reference_count>0);
        list->reference_count--;
    }
}

void object_list_gc(void)
{
    for (long object_list_index = data_next_index(object_list_header_data, NONE);
        object_list_index != NONE;
        object_list_index = data_next_index(object_list_header_data, object_list_index))
    {
        object_list_header_datum const * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
        if (list->reference_count == 0)
        {
            object_list_delete(object_list_index);
        }
    }
}

short object_list_count(long object_list_index)
{
    short count = 0;
    if (object_list_index != NONE)
    {
        object_list_header_datum const * list = DATUM_GET(object_list_header_data, object_list_header_datum, object_list_index);
        count = list->count;
    }
    return count;
}

short object_list_count_not_dead(long object_list_index)
{
    short count = 0;
    if (object_list_index != NONE)
    {
        long reference_index;
        for (long object_index = object_list_get_first(object_list_index, &reference_index);
            object_index != NONE;
            object_index = object_list_get_next(object_list_index, &reference_index))
        {
            object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
            if (!object->object.damage_flags.test(_object_dead_bit))
            {
                count++;
            }
        }
    }
    return count;
}

/* ---------- private code */
