#ifndef __WAYPOINT_STATE_COMPONENT_H__
#define __WAYPOINT_STATE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\saved_games\content\content_overlapped_tasks.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/waypoint_state_component.h"

/* ---------- constants */

enum e_waypoint_state
{
    _waypoint_state_idle = 0,
    _waypoint_state_1 = 1,
    _waypoint_state_2 = 2,
    _waypoint_state_ready = 3,
};

/* ---------- definitions */

class c_waypoint_state_component :
    public c_cui_object_component
{
public:
    bool is_ready(void) const
    {
        return m_state == _waypoint_state_ready;
    }

    s_content_cross_title_enumeration_result const & get_enumeration_result(void) const
    {
        return m_enumeration_result;
    }

private:
    unsigned char m_reserved_38[0x0C];
    e_waypoint_state m_state; // 0x44
    unsigned char m_reserved_48[0x0C];
    s_content_cross_title_enumeration_result m_enumeration_result; // 0x54
};

/* ---------- prototypes */

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_waypoint_state_component ** waypoint_state_component)
{
    assert_tag_debug_untracked_jul_11_2011(126, property_value);
    assert_tag_debug_untracked_jul_11_2011(127, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(128, waypoint_state_component);
    *waypoint_state_component = cui_dynamic_cast<c_waypoint_state_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_waypoint_state_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(138, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __WAYPOINT_STATE_COMPONENT_H__

