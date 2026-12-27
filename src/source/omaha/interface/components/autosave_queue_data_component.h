#ifndef __AUTOSAVE_QUEUE_DATA_COMPONENT_H__
#define __AUTOSAVE_QUEUE_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/autosave_queue_data_component.h"

/* ---------- constants */

/* ---------- definitions */

struct s_autosave_queue_item;

class c_autosave_queue_data_component :
    public c_cui_object_component
{
public:
    bool is_busy(void) const;
    long get_item_count(void) const;
    s_autosave_queue_item const * get_item(long index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_autosave_queue_data_component ** out_autosave_queue_data)
{
    assert_tag_debug_untracked_jul_11_2011(259, property_value);
    assert_tag_debug_untracked_jul_11_2011(260, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(261, out_autosave_queue_data);
    *out_autosave_queue_data = cui_dynamic_cast<c_autosave_queue_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_autosave_queue_data_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(271, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __AUTOSAVE_QUEUE_DATA_COMPONENT_H__
