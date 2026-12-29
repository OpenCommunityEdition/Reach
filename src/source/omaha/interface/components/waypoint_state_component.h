#ifndef __WAYPOINT_STATE_COMPONENT_H__
#define __WAYPOINT_STATE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\saved_games\content\content_overlapped_tasks.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\tag_files\files.h"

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
    enum e_state
    {
        _state_idle = 0,
        _state_enumerate = 1,
        _state_check_version = 2,
        _state_ready = 3,
    };

    c_waypoint_state_component(void);
    virtual ~c_waypoint_state_component(void);

    c_enum<e_controller_index, short, -1, 255> get_controller_index(void) const
    {
        return m_controller_index;
    }

    void set_controller_index(c_enum<e_controller_index, short, -1, 255> controller_index)
    {
        m_controller_index = controller_index;
    }

    bool is_busy(void) const
    {
        return m_enumerator.is_busy() || m_async_task.is_valid();
    }

    bool is_ready(void) const
    {
        return m_state == _waypoint_state_ready;
    }

    s_content_cross_title_enumeration_result const & get_enumeration_result(void) const
    {
        return m_enumeration_result;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_waypoint_state_component * in_state) :
            m_state(in_state)
        {
            assert_tag_debug_untracked_jul_11_2011(25, m_state);
        }

        bool operator()(s_content_cross_title_enumeration_result const & enumeration_result)
        {
            m_state->on_enumerate_content(enumeration_result);
            return true;
        }

        c_waypoint_state_component * m_state;
    };

    class c_load_version_from_content_item_async
    {
    public:
        typedef e_async_pending_bool t_async_result;

        c_load_version_from_content_item_async(c_static_string<50> * in_version_string) :
            m_version_string(in_version_string)
        {
            assert_tag_debug_untracked_jul_11_2011(48, m_version_string);
        }

        c_load_version_from_content_item_async * initialize(
            s_content_item_mini_metadata const * mini_metadata,
            s_opened_content_item * opened_content_item);
        e_async_pending_bool operator()(c_synchronized_int32 * cancel);

    private:
        c_static_string<50> * m_version_string;
        s_file_reference m_file_reference;
    };

    void switch_state(e_state new_state);
    bool can_exit_current_state(void) const;
    void exit_current_state(void);
    void enter_desired_state(void);
    void update_idle(void);
    void update_enumerate(void);
    void update_check_version(void);
    void on_enumerate_content(s_content_cross_title_enumeration_result const & enumeration_result);

    e_controller_index m_controller_index; // 0x38
    e_controller_index m_active_controller_index; // 0x3C
    e_content_controller_state m_controller_state; // 0x40
    e_waypoint_state m_state; // 0x44
    e_state m_desired_state; // 0x48
    c_ui_content_cross_title_enumerator m_enumerator; // 0x4C
    s_content_cross_title_enumeration_result m_enumeration_result; // 0x54
    c_static_string<50> m_version_string; // 0x18C
    c_synchronized_int32 m_cancel; // 0x1C0
    c_typed_opaque_data<c_content_open_close_cross_title_item_async<c_load_version_from_content_item_async>, 3336, 4> m_open_close_task; // 0x1C4
    c_async_task<e_async_pending_bool> m_async_task; // 0xED0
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

