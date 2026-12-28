#pragma once
#ifndef __GAME_SETTINGS_VALUES_LIST_DATA_COMPONENT_H__
#define __GAME_SETTINGS_VALUES_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_screen_pipe_component;

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> t_controller_index_enum;

class c_game_settings_values_list_data_component :
    public c_cui_object_component
{
public:
    static long const k_max_item_count = 100;

    c_game_settings_values_list_data_component(void);
    c_game_settings_values_list_data_component(c_game_settings_values_list_data_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_current_submenu_category(void) const;
    void set_current_submenu_category(long submenu_category);
    long get_current_template_category(void) const;
    void set_current_template_category(long template_category);
    long get_current_option_index(void) const;
    void set_current_option_index(long option_index);
    bool get_visible(void) const;
    long get_item_count(void) const;
    c_cui_string_id get_item_name(long item_index) const;
    c_cui_string_id get_item_description(long item_index) const;
    bool get_item_enabled(long item_index) const;
    long get_initial_item_index(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    struct s_item
    {
        long name;
        long description;
        bool enabled;
    };

    void update_items(void);
    void clear_items(void);
    void add_item(long name, long description, bool enabled);

    long m_item_count;
    s_item m_items[k_max_item_count];
    long m_current_submenu_category;
    long m_current_template_category;
    long m_current_option_index;
    long m_initial_item_index;
    e_controller_index m_driving_controller_index;
    c_screen_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_VALUES_LIST_DATA_COMPONENT_H__

