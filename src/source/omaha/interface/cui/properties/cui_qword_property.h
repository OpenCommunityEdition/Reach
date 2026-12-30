#ifndef __CUI_QWORD_PROPERTY_H__
#define __CUI_QWORD_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, unsigned __int64 value);

extern bool cui_property_value_get(s_cui_property_value const * property_value, unsigned __int64 * out_value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, unsigned __int64 * out_qword_value)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_qword_property.h"
    assert_tag_debug_untracked_jul_11_2011(25, property_value);
    assert_tag_debug_untracked_jul_11_2011(26, property_value->type == _cui_property_type_qword);
    assert_tag_debug_untracked_jul_11_2011(27, out_qword_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    *out_qword_value = property_value->qword_value;
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, unsigned __int64 value)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_qword_property.h"
    assert_tag_debug_untracked_jul_11_2011(37, property_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    property_value->type = _cui_property_type_qword;
    property_value->qword_value = value;
}

#endif // __CUI_QWORD_PROPERTY_H__

