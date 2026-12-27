#pragma once
#ifndef __CHANGE_PRIVACY_LIST_DATA_COMPONENT_H__
#define __CHANGE_PRIVACY_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\network_game_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_change_privacy_list_data_component :
    public c_cui_object_component
{
public:
    c_change_privacy_list_data_component(void);

    long get_item_count(void) const;
    c_cui_string_id get_item_name(long item_index) const;
    c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> get_item_privacy(long item_index) const;
    long get_current_privacy_index(void) const;
    c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> get_current_privacy(void) const;
    c_cui_string_id get_current_privacy_name(void) const;
    void set_current_privacy(c_enum<e_network_session_privacy, char, 0, k_network_session_privacy_count> privacy);

private:
    struct s_privacy_item
    {
        e_network_session_privacy privacy;
        long name;
    };

    enum
    {
        k_maximum_item_count = 4
    };

    void update_items(void);
    void clear_items(void);
    void add_item(e_network_session_privacy privacy, long name);

    long m_item_count;
    s_privacy_item m_items[k_maximum_item_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHANGE_PRIVACY_LIST_DATA_COMPONENT_H__

