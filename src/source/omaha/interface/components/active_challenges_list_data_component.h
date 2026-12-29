#ifndef __ACTIVE_CHALLENGES_LIST_DATA_COMPONENT_H__
#define __ACTIVE_CHALLENGES_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\game\challenges\challenge_definitions.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_challenges_list_data_component.h"

/* ---------- constants */

/* ---------- definitions */

struct s_active_challenge
{
    unsigned long unknown_00;
    unsigned long unknown_04;
    s_challenge_definition const * definition; // +0x08
};

class c_active_challenges_list_data_component :
    public c_cui_object_component
{
public:
    long get_item_count(void) const;
    s_active_challenge * get_challenge_info(long index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_active_challenges_list_data_component ** out_component)
{
    assert_tag_debug_untracked_jul_11_2011(114, property_value);
    assert_tag_debug_untracked_jul_11_2011(115, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(116, out_component);
    *out_component = cui_dynamic_cast<c_active_challenges_list_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_active_challenges_list_data_component * component)
{
    assert_tag_debug_untracked_jul_11_2011(126, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = component;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ACTIVE_CHALLENGES_LIST_DATA_COMPONENT_H__

