#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component_collection.cpp"

/* ---------- headers */

#include "omaha\interface\cui\cui_component_collection.h"
#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "foundation\baselib\algorithms\qsort.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool component_ptr_compare_sort_by_id(void const * lhs, void const * rhs, void const * context);
bool component_ptr_compare_sort_by_binding_scope(void const * lhs, void const * rhs, void const * context);

/* ---------- globals */

/* ---------- public code */

long s_compare_component_ptr_search_by_id_with_screen_definition::compare(
    s_cui_component_collection_id_key const & key,
    c_cui_component const * const * element)
{
    c_cui_component const * component = *element;
    long name = component->get_name();
    long result;
    if (key.name == name)
    {
        result = key.screen_definition - component->get_screen_definition();
    }
    else
    {
        result = key.name - name;
    }
    return result;
}

long s_compare_component_ptr_search_by_id::compare(
    s_cui_component_collection_id_key const & key,
    c_cui_component const * const * element)
{
    return key.name - (*element)->get_name();
}

void cui_component_collection_sort_by_id(c_cui_component ** begin, c_cui_component ** end)
{
    assert_tag_debug_untracked_jul_11_2011(61, begin <= end);
    unsigned long count = end - begin;
    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(c_cui_component *), component_ptr_compare_sort_by_id, 0);
    }
}

c_cui_component * const * cui_component_collection_find_by_id(
    c_cui_component * const * begin,
    c_cui_component * const * end,
    s_cui_component_screen_definition const * screen_definition,
    long name)
{
    assert_tag_debug_untracked_jul_11_2011(78, begin <= end);
    s_cui_component_collection_id_key key = { screen_definition, name };
    long index = binary_search_elements_fast<s_compare_component_ptr_search_by_id_with_screen_definition>(
        key,
        begin,
        end - begin);
    return (index != NONE) ? (begin + index) : end;
}

c_cui_component * const * cui_component_collection_find_by_name(
    c_cui_component * const * begin,
    c_cui_component * const * end,
    long name)
{
    assert_tag_debug_untracked_jul_11_2011(92, begin <= end);
    s_cui_component_collection_id_key key = { 0, name };
    long index = binary_search_elements_fast<s_compare_component_ptr_search_by_id>(
        key,
        begin,
        end - begin);
    return (index != NONE) ? (begin + index) : end;
}

c_cui_component ** cui_component_collection_find_by_id(
    c_cui_component ** begin,
    c_cui_component ** end,
    s_cui_component_screen_definition const * screen_definition,
    long name)
{
    assert_tag_debug_untracked_jul_11_2011(106, begin <= end);
    s_cui_component_collection_id_key key = { screen_definition, name };
    long index = binary_search_elements_fast<s_compare_component_ptr_search_by_id_with_screen_definition>(
        key,
        begin,
        end - begin);
    return (index != NONE) ? (begin + index) : end;
}

c_cui_component ** cui_component_collection_find_by_name(
    c_cui_component ** begin,
    c_cui_component ** end,
    long name)
{
    assert_tag_debug_untracked_jul_11_2011(120, begin <= end);
    s_cui_component_collection_id_key key = { 0, name };
    long index = binary_search_elements_fast<s_compare_component_ptr_search_by_id>(
        key,
        begin,
        end - begin);
    return (index != NONE) ? (begin + index) : end;
}

void cui_component_collection_sort_by_binding_scope(c_cui_component ** begin, c_cui_component ** end)
{
    assert_tag_debug_untracked_jul_11_2011(132, begin <= end);
    unsigned long count = end - begin;
    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(c_cui_component *), component_ptr_compare_sort_by_binding_scope, 0);
    }
}

/* ---------- private code */

bool component_ptr_compare_sort_by_id(void const * lhs, void const * rhs, void const * context)
{
    c_cui_component const * first_component = *static_cast<c_cui_component const * const *>(lhs);
    c_cui_component const * second_component = *static_cast<c_cui_component const * const *>(rhs);
    long first_name = first_component->get_name();
    long second_name = second_component->get_name();
    return (first_name > second_name) || (first_name == second_name && first_component->get_screen_definition() > second_component->get_screen_definition());
}

bool component_ptr_compare_sort_by_binding_scope(void const * lhs, void const * rhs, void const * context)
{
    c_cui_component const * component_a = *static_cast<c_cui_component const * const *>(lhs);
    c_cui_component const * component_b = *static_cast<c_cui_component const * const *>(rhs);
    return cui_binding_scope_compare_sort(component_a->get_binding_scope(), component_b->get_binding_scope());
}
