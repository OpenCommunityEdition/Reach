/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_property_editor.cpp"

#include "omaha\interface\cui\cui_property_editor.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool property_editor_ptr_compare_sort(void const * lhs, void const * rhs, void const * context);
long property_editor_ptr_compare_search(void const * lhs, void const * rhs, void const * context);

/* ---------- globals */

static s_cui_property_editor const * g_property_editors[] =
{
    &g_bool_property_editor,
    &g_long_property_editor,
    &g_real_property_editor,
    &g_qword_property_editor,
    &g_const_wchar_ptr_property_editor,
    &g_const_char_ptr_property_editor,
    &g_const_utf8_ptr_property_editor,
    &g_component_ptr_property_editor,
    &g_tag_reference_property_editor,
    &g_string_id_property_editor,
    &g_argb_color_property_editor,
    &g_player_configuration_ptr_property_editor,
    &g_emblem_info_property_editor,
    &g_player_identifier_property_editor,
};

/* ---------- public code */

void cui_property_editors_initialize(void)
{
    qsort_elements(
        g_property_editors,
        NUMBEROF(g_property_editors),
        sizeof(g_property_editors[0]),
        property_editor_ptr_compare_sort,
        NULL);
}

s_cui_property_editor const * cui_property_editor_get(e_cui_property_type property_type)
{
    s_cui_property_editor key = { property_type };
    s_cui_property_editor const * key_ptr = &key;
    long editor_index = binary_search_elements(
        &key_ptr,
        g_property_editors,
        NUMBEROF(g_property_editors),
        sizeof(g_property_editors[0]),
        property_editor_ptr_compare_search,
        NULL);

    return (editor_index != NONE) ? g_property_editors[editor_index] : NULL;
}

bool cui_property_editor_can_convert(e_cui_property_type from_type, e_cui_property_type to_type)
{
    bool result = false;

    if (from_type == to_type)
    {
        result = true;
    }
    else
    {
        s_cui_property_editor const * editor = cui_property_editor_get(to_type);
        if (editor != NULL)
        {
            result = editor->can_convert_from(from_type);
        }
    }

    return result;
}

bool cui_property_editor_convert(
    s_cui_property_value const * property_value,
    e_cui_property_type target_type,
    s_cui_property_value * out_property_value)
{
    assert_tag_debug_untracked_jul_11_2011(84, property_value);
    assert_tag_debug_untracked_jul_11_2011(85, out_property_value);

    bool result = false;

    if (property_value->type == target_type)
    {
        *out_property_value = *property_value;
        result = true;
    }
    else
    {
        s_cui_property_editor const * editor = cui_property_editor_get(target_type);
        if (editor != NULL)
        {
            result = editor->convert_from(property_value, out_property_value);
        }
    }

    return result;
}

bool cui_property_editor_to_string(
    s_cui_property_value const * property_value,
    wchar_t * buffer,
    unsigned int buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(113, property_value);
    assert_tag_debug_untracked_jul_11_2011(114, buffer);

    s_cui_property_editor const * editor = cui_property_editor_get(property_value->type);
    bool result = false;

    if (editor != NULL)
    {
        result = editor->to_string(property_value, buffer, buffer_size);
    }

    return result;
}

bool cui_property_editor_from_string(
    wchar_t const * string,
    unsigned int length,
    e_cui_property_type property_type,
    s_cui_property_value * out_value)
{
    return false;
}

/* ---------- private code */

bool property_editor_ptr_compare_sort(void const * lhs, void const * rhs, void const * context)
{
    s_cui_property_editor const * left = *static_cast<s_cui_property_editor const * const *>(lhs);
    s_cui_property_editor const * right = *static_cast<s_cui_property_editor const * const *>(rhs);
    return left->type > right->type;
}

long property_editor_ptr_compare_search(void const * lhs, void const * rhs, void const * context)
{
    s_cui_property_editor const * left = *static_cast<s_cui_property_editor const * const *>(lhs);
    s_cui_property_editor const * right = *static_cast<s_cui_property_editor const * const *>(rhs);
    return left->type - right->type;
}
