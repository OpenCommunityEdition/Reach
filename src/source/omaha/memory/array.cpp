#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\array.cpp"

/* ---------- headers */

#include "omaha\memory\array.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool map_sort_compare_function(long inA, long inB, void const * pData)
{
    s_dynamic_array_sort_data const * data = static_cast<s_dynamic_array_sort_data const *>(pData);

    assert_tag_debug_untracked_jul_11_2011(32, data);
    assert_tag_debug_untracked_jul_11_2011(33, data->element_size>0 && data->element_count>=0);
    assert_tag_debug_untracked_jul_11_2011(34, !data->element_base || data->element_count>0);
    assert_tag_debug_untracked_jul_11_2011(35, inA>=0 && inA<data->element_count);
    assert_tag_debug_untracked_jul_11_2011(36, inB>=0 && inB<data->element_count);

    void const * element_a = static_cast<byte const *>(data->element_base) + inA * data->element_size;
    void const * element_b = static_cast<byte const *>(data->element_base) + inB * data->element_size;

    return data->compare(element_a, element_b, data->user_data);
}

void dynamic_array_new(struct dynamic_array * array, long element_size)
{
    dynamic_array_new(array, element_size, NULL, 0);
}

void dynamic_array_new(struct dynamic_array * array, long element_size, void * inplace_memory, long inplace_count)
{
    assert_tag_debug_untracked_jul_11_2011(185, array);
    assert_tag_debug_untracked_jul_11_2011(186, element_size>0);

    debug_memory_initialize_static();

    array->element_size = element_size;
    array->count = 0;
    array->heap_elements = NULL;
    dynamic_array_inplace_memory_add(array, inplace_memory, inplace_count);
}

void dynamic_array_inplace_memory_add(struct dynamic_array * array, void * inplace_memory, long inplace_count)
{
    array->inplace_memory_offset = 0;
    array->inplace_count = inplace_count;
    if (inplace_memory)
    {
        array->inplace_memory_offset = address_from_pointer(inplace_memory) - address_from_pointer(array);
    }

    assert_tag_debug_untracked_jul_11_2011(215, (array->inplace_memory_offset==0)==(array->inplace_count==0));
}

bool dynamic_array_resize(struct dynamic_array * array, long count)
{
    return dynamic_array_resize_fill(array, count, 0);
}

bool dynamic_array_resize_no_fill(struct dynamic_array * array, long count)
{
    return dynamic_array_resize_fill(array, count, 0, false);
}

bool dynamic_array_resize_fill(struct dynamic_array * array, long count, long fill)
{
    return dynamic_array_resize_fill(array, count, fill, true);
}

bool dynamic_array_resize_fill(struct dynamic_array * array, long count, long fill, bool fill_flag)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(251, array);
    assert_tag_debug_untracked_jul_11_2011(252, array->element_size>0 || array->count == 0 && count == 0);
    assert_tag_debug_untracked_jul_11_2011(253, array->count>=0);
    assert_tag_debug_untracked_jul_11_2011(254, (array->count!=0)==(array->heap_elements!=NULL));

    if (count >= 0 && count <= LONG_MAX)
    {
        if (count != array->count)
        {
            void * new_elements = dynamic_array_realloc(array, count);

            if ((count != 0) == (new_elements != NULL))
            {
                array->heap_elements = new_elements;
                if (count > array->count && fill_flag)
                {
                    memset(static_cast<byte *>(dynamic_array_elements_get(array)) + array->count * array->element_size, fill, (count - array->count) * array->element_size);
                }
                array->count = count;
                success = true;
            }
        }
        else
        {
            success = true;
        }
    }

    return success;
}

void * dynamic_array_realloc(struct dynamic_array * array, long count)
{
    long actual_count = dynamic_array_actual_count(count);
    long old_count = dynamic_array_actual_count(array->count);
    void * result;

    if (actual_count != old_count)
    {
        if (array->inplace_count != 0 && actual_count <= array->inplace_count)
        {
            assert_tag_debug_untracked_jul_11_2011(122, (dynamic_array_inplace_memory_get(array)==NULL)==(array->inplace_count==0));

            result = actual_count == 0 ? NULL : dynamic_array_inplace_memory_get(array);
            if (array->heap_elements != NULL && array->heap_elements != USING_INPLACE_POINTER)
            {
                if (result != NULL)
                {
                    memcpy(result, array->heap_elements, (array->count > count ? count : array->count) * array->element_size);
                }
                debug_realloc(array->heap_elements, 0, _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 132, NONE, NULL, NULL, NULL);
            }
            result = array->heap_elements = result != NULL ? USING_INPLACE_POINTER : NULL;

            assert_tag_debug_untracked_jul_11_2011(137, count==0 || result!=NULL);
        }
        else if (array->heap_elements == USING_INPLACE_POINTER)
        {
            result = debug_realloc(NULL, actual_count * array->element_size, _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 143, NONE, NULL, NULL, NULL);
            if (result != NULL)
            {
                memcpy(result, dynamic_array_inplace_memory_get(array), (array->count > count ? count : array->count) * array->element_size);
            }
            array->heap_elements = result;

            assert_tag_debug_untracked_jul_11_2011(150, count==0 || result!=NULL);
        }
        else
        {
            result = debug_realloc(array->heap_elements, actual_count * array->element_size, _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 154, NONE, NULL, NULL, NULL);

            assert_tag_debug_untracked_jul_11_2011(155, count==0 || result!=NULL);
        }
    }
    else
    {
        result = array->heap_elements;

        assert_tag_debug_untracked_jul_11_2011(163, count==0 || result!=NULL);
    }

    return result;
}

long dynamic_array_actual_count(long count)
{
    long actual_count = 0;

    if (count > 0x20000)
    {
        long granularity = 0x4000;
        if (count > 0x80000)
        {
            granularity = 0x8000;
        }
        else if (count > 0x100000)
        {
            granularity = 0x10000;
        }

        long rounded_count = count - count % granularity;
        long next_count = rounded_count + granularity;
        actual_count = next_count;
    }
    else
    {
        while (actual_count < count)
        {
            actual_count <<= 1;
            actual_count |= 1;
        }
    }

    return actual_count;
}

void dynamic_array_delete(struct dynamic_array * array)
{
    assert_tag_debug_untracked_jul_11_2011(289, array);
    assert_tag_debug_untracked_jul_11_2011(290, array->count>=0);
    assert_tag_debug_untracked_jul_11_2011(291, (array->count!=0)==(array->heap_elements!=NULL));

    array->element_size = NONE;
    array->count = NONE;
    if (array->heap_elements && array->heap_elements != USING_INPLACE_POINTER)
    {
        array->heap_elements = debug_realloc(array->heap_elements, 0, _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 299, NONE, NULL, NULL, NULL);
    }
}

long dynamic_array_add_element(struct dynamic_array * array)
{
    long index = NONE;

    assert_tag_debug_untracked_jul_11_2011(310, array);
    assert_tag_debug_untracked_jul_11_2011(311, array->element_size>0);
    assert_tag_debug_untracked_jul_11_2011(312, array->count>=0);
    assert_tag_debug_untracked_jul_11_2011(313, (array->count!=0)==(array->heap_elements!=NULL));
    assert_tag_debug_untracked_jul_11_2011(314, array->count<LONG_MAX);

    if (array->count < LONG_MAX)
    {
        long count = array->count + 1;
        void * new_elements = dynamic_array_realloc(array, count);
        if (new_elements)
        {
            array->heap_elements = new_elements;
            index = array->count;
            memset(static_cast<byte *>(dynamic_array_elements_get(array)) + index * array->element_size, 0, array->element_size);
            array->count = count;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(332, index!=NONE);

    return index;
}

bool dynamic_array_insert_element(struct dynamic_array * array, long index)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(343, array);
    assert_tag_debug_untracked_jul_11_2011(344, array->element_size>0);
    assert_tag_debug_untracked_jul_11_2011(345, array->count>=0);
    assert_tag_debug_untracked_jul_11_2011(346, (array->count!=0)==(array->heap_elements!=NULL));
    vassert_tag_debug_untracked_jul_11_2011(347, index>=0 && index<=array->count, c_string_builder("index %d outside array range [0,%d]", index, array->count));

    if (dynamic_array_add_element(array) != NONE)
    {
        if (index + 1 < array->count)
        {
            memmove_guarded(dynamic_array_get_element(array, index + 1, array->element_size), dynamic_array_get_element(array, index, array->element_size), (array->count - index - 1) * array->element_size, dynamic_array_elements_get(array), array->count * array->element_size);
        }
        memset(static_cast<byte *>(dynamic_array_elements_get(array)) + index * array->element_size, 0, array->element_size);
        success = true;
    }

    return success;
}

void dynamic_array_delete_element(struct dynamic_array * array, long index)
{
    assert_tag_debug_untracked_jul_11_2011(366, array);
    assert_tag_debug_untracked_jul_11_2011(367, array->element_size>0);
    assert_tag_debug_untracked_jul_11_2011(368, array->count>=0);
    assert_tag_debug_untracked_jul_11_2011(369, (array->count!=0)==(array->heap_elements!=NULL));
    assert_tag_debug_untracked_jul_11_2011(370, index>=0 && index<array->count);

    if (array->count > 0)
    {
        long new_count = array->count - 1;
        if (index < new_count)
        {
            void * element = static_cast<byte *>(dynamic_array_elements_get(array)) + index * array->element_size;
            memmove_guarded(element, static_cast<byte *>(element) + array->element_size, (new_count - index) * array->element_size, dynamic_array_elements_get(array), array->count * array->element_size);
        }
        array->heap_elements = dynamic_array_realloc(array, new_count);
        array->count = new_count;

        assert_tag_debug_untracked_jul_11_2011(386, (array->count!=0)==(array->heap_elements!=NULL));
    }
}

void dynamic_array_swap_elements(struct dynamic_array * array0, struct dynamic_array * array1)
{
    dynamic_array temp;

    assert_tag_debug_untracked_jul_11_2011(398, array0);
    assert_tag_debug_untracked_jul_11_2011(399, array0->element_size>0);
    assert_tag_debug_untracked_jul_11_2011(400, array0->count>=0);
    assert_tag_debug_untracked_jul_11_2011(401, (array0->count!=0)==(array0->heap_elements!=NULL));

    assert_tag_debug_untracked_jul_11_2011(403, array1);
    assert_tag_debug_untracked_jul_11_2011(404, array1->element_size>0);
    assert_tag_debug_untracked_jul_11_2011(405, array1->count>=0);
    assert_tag_debug_untracked_jul_11_2011(406, (array1->count!=0)==(array1->heap_elements!=NULL));

    assert_tag_debug_untracked_jul_11_2011(408, array0->element_size==array1->element_size);

    if (array0->heap_elements == USING_INPLACE_POINTER || array1->heap_elements == USING_INPLACE_POINTER)
    {
        if (array0->heap_elements != USING_INPLACE_POINTER)
        {
            std::swap(array0, array1);
        }

        assert_tag_debug_untracked_jul_11_2011(418, array0->heap_elements==USING_INPLACE_POINTER);

        temp = *array0;
        byte buffer[0x2000];

        assert_tag_debug_untracked_jul_11_2011(422, array0->count*array0->element_size<sizeof(buffer));

        if (array0->count != 0)
        {
            memcpy(buffer, dynamic_array_elements_get(array0), array0->count * array0->element_size);
        }

        bool success = dynamic_array_resize_no_fill(array0, array1->count);
        assert_tag_debug_untracked_jul_11_2011(428, success);
        memcpy(dynamic_array_elements_get(array0), dynamic_array_elements_get(array1), array0->count * array0->element_size);

        success = dynamic_array_resize_no_fill(array1, temp.count);
        assert_tag_debug_untracked_jul_11_2011(434, success);
        memcpy(dynamic_array_elements_get(array1), buffer, array1->count * array1->element_size);
    }
    else
    {
        temp = *array0;
        *array0 = *array1;
        *array1 = temp;
    }
}

long dynamic_array_get_total_size(struct dynamic_array const * array)
{
    assert_tag_debug_untracked_jul_11_2011(450, array);
    assert_tag_debug_untracked_jul_11_2011(451, array->element_size>0);
    assert_tag_debug_untracked_jul_11_2011(452, array->count>=0);

    return array->element_size * array->count;
}

/* ---------- private code */
