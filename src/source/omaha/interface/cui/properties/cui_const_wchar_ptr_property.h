#ifndef __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#define __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, wchar_t const * value);

/* ---------- globals */

/* ---------- public code */

extern bool cui_property_value_get(s_cui_property_value const * property_value, wchar_t const ** out_value);
inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    wchar_t const ** out_const_wchar_ptr_value)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_const_wchar_ptr_property.h"
    assert_tag_debug_untracked_jul_11_2011(26, property_value);
    assert_tag_debug_untracked_jul_11_2011(27, property_value->type == _cui_property_type_const_wchar_ptr);
    assert_tag_debug_untracked_jul_11_2011(28, out_const_wchar_ptr_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    *out_const_wchar_ptr_value = *reinterpret_cast<wchar_t const * const *>(property_value->storage);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, wchar_t const * value)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_const_wchar_ptr_property.h"
    assert_tag_debug_untracked_jul_11_2011(38, property_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    property_value->type = _cui_property_type_const_wchar_ptr;
    *reinterpret_cast<wchar_t const **>(property_value->storage) = value;
}

#endif // __CUI_CONST_WCHAR_PTR_PROPERTY_H__

