/* ---------- headers */

#include "omaha\interface\cui\cui_binding_sequence.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_definitions.h"

/* ---------- constants */

#define NULL 0

/* ---------- definitions */

/* ---------- prototypes */

bool property_binding_compare_sort_by_target(void const * left, void const * right, void const * user_data);
bool property_binding_compare_sort_by_update_sequence(void const * left, void const * right, void const * user_data);
bool property_binding_compare_sort_by_scope(void const * left, void const * right, void const * user_data);

/* ---------- globals */

/* ---------- public code */

long s_compare_property_binding_search_by_target::compare(
    s_cui_property_binding_target_key const & key,
    s_cui_property_binding const * binding)
{
    long component_name = binding->target_component->get_name();
    long result = 0;

    if (key.component_name == component_name)
    {
        s_cui_component_screen_definition const * screen_definition = binding->target_component->get_screen_definition();

        if (key.screen_definition == screen_definition)
        {
            result = key.target_property_index - binding->definition->target_property_index;
        }
        else
        {
            result = key.screen_definition - screen_definition;
        }
    }
    else
    {
        result = key.component_name - component_name;
    }

    return result;
}

void cui_binding_sequence_sort_by_target(
    s_cui_property_binding * begin,
    s_cui_property_binding * end)
{
    assert_decomp(begin <= end, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_sequence.cpp", 70);

    unsigned long count = end - begin;

    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(s_cui_property_binding), property_binding_compare_sort_by_target, NULL);
    }
}

s_cui_property_binding const * cui_binding_sequence_find_by_target(
    s_cui_property_binding const * begin,
    s_cui_property_binding const * end,
    s_cui_component_screen_definition const * screen_definition,
    long component_name,
    long property_index,
    long * out_index)
{
    assert_decomp(begin <= end, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_sequence.cpp", 89);

    s_cui_property_binding_target_key key = { screen_definition, component_name, property_index };
    long index = binary_search_elements_fast<s_compare_property_binding_search_by_target>(key, begin, end - begin);

    if (out_index != NULL)
    {
        *out_index = index;
    }

    return index != NONE ? begin + index : end;
}

s_cui_property_binding * cui_binding_sequence_find_by_target(
    s_cui_property_binding * begin,
    s_cui_property_binding * end,
    s_cui_component_screen_definition const * screen_definition,
    long component_name,
    long property_index,
    long * out_index)
{
    assert_decomp(begin <= end, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_sequence.cpp", 110);

    s_cui_property_binding_target_key key = { screen_definition, component_name, property_index };
    long index = binary_search_elements_fast<s_compare_property_binding_search_by_target>(key, begin, end - begin);

    if (out_index != NULL)
    {
        *out_index = index;
    }

    return index != NONE ? begin + index : end;
}

void cui_binding_sequence_sort_by_update_sequence(
    s_cui_property_binding * begin,
    s_cui_property_binding * end)
{
    assert_decomp(begin <= end, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_sequence.cpp", 127);

    unsigned long count = end - begin;

    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(s_cui_property_binding), property_binding_compare_sort_by_update_sequence, NULL);
    }
}

void cui_binding_sequence_sort_by_scope(
    s_cui_property_binding * begin,
    s_cui_property_binding * end)
{
    assert_decomp(end >= begin, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_sequence.cpp", 142);

    unsigned long count = end - begin;

    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(s_cui_property_binding), property_binding_compare_sort_by_scope, NULL);
    }
}

/* ---------- private code */

bool property_binding_compare_sort_by_target(void const * left, void const * right, void const * user_data)
{
    s_cui_property_binding const * lhs_binding = static_cast<s_cui_property_binding const *>(left);
    s_cui_property_binding const * rhs_binding = static_cast<s_cui_property_binding const *>(right);
    long lhs_component_id = lhs_binding->target_component->get_name();
    long rhs_component_id = rhs_binding->target_component->get_name();
    bool result = false;

    if (lhs_component_id == rhs_component_id)
    {
        s_cui_component_screen_definition const * lhs_screen = lhs_binding->target_component->get_screen_definition();
        s_cui_component_screen_definition const * rhs_screen = rhs_binding->target_component->get_screen_definition();

        if (lhs_screen == rhs_screen)
        {
            result = lhs_binding->definition->target_property_index > rhs_binding->definition->target_property_index;
        }
        else
        {
            result = lhs_screen > rhs_screen;
        }
    }
    else
    {
        result = lhs_component_id > rhs_component_id;
    }

    return result;
}

bool property_binding_compare_sort_by_update_sequence(void const * left, void const * right, void const * user_data)
{
    s_cui_property_binding const * binding_left = static_cast<s_cui_property_binding const *>(left);
    s_cui_property_binding const * binding_right = static_cast<s_cui_property_binding const *>(right);

    return binding_left->update_sequence > binding_right->update_sequence;
}

bool property_binding_compare_sort_by_scope(void const * left, void const * right, void const * user_data)
{
    s_cui_property_binding const * binding_left = static_cast<s_cui_property_binding const *>(left);
    s_cui_property_binding const * binding_right = static_cast<s_cui_property_binding const *>(right);

    return cui_binding_scope_compare_sort(
        binding_left->target_component->get_binding_scope(),
        binding_right->target_component->get_binding_scope());
}
