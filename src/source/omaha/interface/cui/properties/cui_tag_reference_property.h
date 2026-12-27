#ifndef __CUI_TAG_REFERENCE_PROPERTY_H__
#define __CUI_TAG_REFERENCE_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void cui_property_value_set_tag_reference(s_cui_property_value * property_value, s_tag_reference const * value);
extern void cui_tag_reference_initialize(s_tag_reference * tag_reference);
extern bool cui_property_value_get(s_cui_property_value const * property_value, s_tag_reference * out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, s_tag_reference const * value);
extern void cui_property_value_set(s_cui_property_value * property_value, s_tag_reference const & value);

extern bool cui_tag_reference_property_to_string(s_cui_property_value const * property_value, wchar_t * buffer, unsigned int buffer_size);
extern bool cui_tag_reference_property_from_string(wchar_t const * string, unsigned int length, s_cui_property_value * out_value);
extern bool cui_tag_reference_property_valid(long name, char const * context, s_tag_reference const * tag_reference, unsigned long expected_group_tag);
extern bool cui_tag_reference_one_of(long name, char const * context, s_tag_reference const * tag_reference, unsigned long const * expected_tags, unsigned int expected_tag_count);

/* ---------- globals */

/* ---------- public code */

inline void cui_property_value_get_tag_reference(s_cui_property_value const * property_value, s_tag_reference * out_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_tag_reference_property.h", 127);
    assert_decomp(property_value->type == _cui_property_type_tag_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_tag_reference_property.h", 128);
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_tag_reference_property.h", 129);
    tag_reference_initialize(out_value);
    tag_reference_copy(reinterpret_cast<s_tag_reference const *>(&property_value->storage), out_value);
}

#endif // __CUI_TAG_REFERENCE_PROPERTY_H__
