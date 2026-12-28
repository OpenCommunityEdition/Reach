#ifndef __ROSTER_LIST_DATA_COMPONENT_H__
#define __ROSTER_LIST_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/roster_list_data_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_roster_list_data_component :
    public c_cui_object_component
{
public:
    c_team_switch_request_manager * get_team_switch_requestor(void)
    {
        return &m_team_switch_requestor;
    }
    e_multiplayer_team get_controller_desired_team(e_controller_index controller_index) const;
    bool request_controller_team_switch_prev(e_controller_index controller_index)
    {
        return m_team_switch_requestor.request_team_switch_prev(
            controller_index,
            get_milliseconds(),
            get_controller_desired_team(controller_index));
    }
    bool request_controller_team_switch_next(e_controller_index controller_index)
    {
        return m_team_switch_requestor.request_team_switch_next(
            controller_index,
            get_milliseconds(),
            get_controller_desired_team(controller_index));
    }

private:
    unsigned char m_pad_38[0x17D0 - 0x38];
    c_team_switch_request_manager m_team_switch_requestor; // 0x17D0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_roster_list_data_component ** out_roster_list_data)
{
    assert_tag_debug_untracked_jul_11_2011(624, property_value);
    assert_tag_debug_untracked_jul_11_2011(625, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(626, out_roster_list_data);
    *out_roster_list_data = cui_dynamic_cast<c_roster_list_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_roster_list_data_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(636, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ROSTER_LIST_DATA_COMPONENT_H__

