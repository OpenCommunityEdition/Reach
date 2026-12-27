#pragma once
#ifndef __AVAILABLE_ROSTERS_LIST_DATA_COMPONENT_H__
#define __AVAILABLE_ROSTERS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_active_roster.h"

/* ---------- constants */

enum e_gui_network_session_advertisement_mode
{
    _gui_network_session_advertisement_mode_xbox_live_friends = 0,
    _gui_network_session_advertisement_mode_1 = 1,
    _gui_network_session_advertisement_mode_2 = 2,
    _gui_network_session_advertisement_mode_system_link = 3,
    _gui_network_session_advertisement_mode_offline = 4,
    k_gui_network_session_advertisement_mode_count = 5
};

/* ---------- definitions */

class c_available_rosters_list_data_component :
    public c_cui_object_component
{
public:
    enum e_roster
    {
        _roster_none = -1,
        _roster_offline = 0,
        _roster_system_link = 1,
        _roster_xbox_live_friends = 2,
        _roster_xbox_live_party = 3,
        k_roster_count = 4
    };

    struct s_item
    {
        s_item(
            e_roster name,
            e_gui_network_session_advertisement_mode advertisement_mode,
            e_network_active_roster_mode active_roster_mode,
            bool enabled);

        e_roster name;
        e_gui_network_session_advertisement_mode advertisement_mode;
        e_network_active_roster_mode active_roster_mode;
        bool enabled;
    };

    c_available_rosters_list_data_component(void);
    c_available_rosters_list_data_component(c_available_rosters_list_data_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    long get_item_count(void) const;
    long get_initial_selected_item_index(void) const;
    c_enum<e_roster, char, _roster_offline, k_roster_count> get_item_name(long item_index) const;
    bool is_item_enabled(long item_index) const;
    c_enum<e_gui_network_session_advertisement_mode, char, _gui_network_session_advertisement_mode_xbox_live_friends, k_gui_network_session_advertisement_mode_count> get_advertisement_mode(long item_index) const;
    c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count> get_active_roster_mode(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context * context);

private:
    static unsigned int const k_max_item_count = 4;

    void update_initial_selected_item_index(void);
    void update_items(c_cui_update_context * context);
    void add_item(s_item const & item);

    e_controller_index m_controller_index;
    c_cui_static_vector<s_item, k_max_item_count> m_items;
    long m_initial_selected_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<>
inline c_cui_static_vector<c_available_rosters_list_data_component::s_item, 4>::c_cui_static_vector(c_cui_static_vector const & other)
{
    m_count = 0;
    for (c_available_rosters_list_data_component::s_item const * element = other.begin(); element != other.end(); ++element)
    {
        push_back(*element);
    }
}

#endif // __AVAILABLE_ROSTERS_LIST_DATA_COMPONENT_H__

