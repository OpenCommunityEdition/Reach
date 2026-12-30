#pragma once
#ifndef __CHANGE_TEAMS_LIST_DATA_COMPONENT_H__
#define __CHANGE_TEAMS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/change_teams_list_data_component.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, 255> t_controller_index_enum;
typedef c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> t_multiplayer_team_enum;

class c_change_teams_list_data_component :
    public c_cui_object_component
{
public:
    c_change_teams_list_data_component(void);

    t_controller_index_enum get_driving_controller_index(void) const
    {
        return t_controller_index_enum(m_driving_controller_index);
    }

    void set_driving_controller_index(t_controller_index_enum controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    long get_team_switch_duration(void) const
    {
        return m_team_switch_request_manager.get_window_milliseconds();
    }

    void set_team_switch_duration(long duration_milliseconds)
    {
        m_team_switch_request_manager.set_window_milliseconds(duration_milliseconds);
    }

    long get_team_count(void) const
    {
        return m_team_count;
    }

    c_cui_string_id get_team_string_id(long list_index) const
    {
        return c_cui_string_id(m_teams[list_index].string_id);
    }

    wchar_t const * get_team_name(long list_index) const
    {
        return m_teams[list_index].name.get_string();
    }

    t_multiplayer_team_enum get_team_index(long list_index) const
    {
        return m_teams[list_index].team_index;
    }

    void get_team_text_tint_color(long list_index, argb_color * out_tint_color) const
    {
        assert_tag_debug_untracked_jul_11_2011(100, out_tint_color);
        *out_tint_color = m_teams[list_index].text_tint_color;
    }

    void get_team_bitmap_tint_color(long list_index, argb_color * out_tint_color) const
    {
        assert_tag_debug_untracked_jul_11_2011(109, out_tint_color);
        *out_tint_color = m_teams[list_index].bitmap_tint_color;
    }

    bool is_player_switching_teams(void) const
    {
        return VALID_CONTROLLER(m_driving_controller_index)
            && m_team_switch_request_manager.is_request_valid(m_driving_controller_index)
            && (m_team_switch_request_manager.get_requested_team(m_driving_controller_index) != get_player_team_index());
    }

    t_multiplayer_team_enum get_player_team_index(void) const
    {
        return m_player_team_index;
    }

    long get_player_selected_team_index(void) const
    {
        return m_player_selected_team_index;
    }

    t_multiplayer_team_enum get_player_desired_team(void) const
    {
        return (VALID_CONTROLLER(m_driving_controller_index)
            && m_team_switch_request_manager.is_request_valid(m_driving_controller_index))
            ? m_team_switch_request_manager.get_requested_team(m_driving_controller_index)
            : get_player_team_index();
    }

    void set_player_desired_team(t_multiplayer_team_enum team);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum
    {
        k_default_team_switch_duration = 1500,
        k_maximum_team_count = 8,
    };

    struct s_team
    {
        t_multiplayer_team_enum team_index;
        long string_id;
        c_static_wchar_string<256> name;
        argb_color text_tint_color;
        argb_color bitmap_tint_color;
    };

    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(e_multiplayer_team team);

    e_controller_index m_driving_controller_index;
    t_multiplayer_team_enum m_player_team_index;
    long m_player_selected_team_index;
    c_team_switch_request_manager m_team_switch_request_manager;
    long m_team_count;
    s_team m_teams[k_maximum_team_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CHANGE_TEAMS_LIST_DATA_COMPONENT_H__

