#pragma once
#ifndef __FORGE_PIPE_COMPONENT_H__
#define __FORGE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\forge_menus.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;

class c_forge_pipe :
    public c_cui_screen_pipe
{
public:
    enum e_forge_menu_type
    {
        _forge_menu_type_create = 0,
        _forge_menu_type_object_properties = 1,
        _forge_menu_type_tools = 2,
        k_forge_menu_type_count = 3
    };

    struct s_forge_history_object_stack_node
    {
        c_forge_menu_base * menu;
        long current_item_index;
    };

    c_forge_pipe(void);
    void update(c_cui_component const * component, c_cui_update_context * update_context);
    void update_frame(c_cui_component const * component, c_cui_update_context * update_context);
    void save_forge_state(void);
    long get_stack_index(long stack_depth) const;
    void ascend(void);
    void descend(c_forge_menu_base * menu);
    void refresh(void);
    e_forge_menu_type get_menu_type(void) const;
    long get_menu_name(long stack_index) const;
    bool get_menu_has_stats(long stack_index) const;
    bool is_holding_item(void) const;
    bool is_highlighting_item(void) const;
    long get_highlighted_item_name(void) const;
    c_forge_menu_base * get_menu(long stack_index) const;
    c_forge_menu_item_base * get_menu_item(long stack_index, long item_index) const;
    c_forge_menu_item_action_base * get_menu_item_as_action(long stack_index, long item_index) const;
    c_forge_menu_item_spinner_base * get_menu_item_as_spinner(long stack_index, long item_index) const;
    long get_menu_item_index_by_name(long stack_index, long item_name) const;
    long get_item_count(long stack_index) const;
    long get_item_name(long stack_index, long item_index) const;
    long get_item_description(long stack_index, long item_index) const;
    bool get_item_enabled(long stack_index, long item_index) const;
    c_forge_menu_item_base::e_forge_menu_item_type get_item_type(long stack_index, long item_index) const;
    bool get_item_has_stats(long stack_index, long item_index) const;
    long get_item_stat_cost(long stack_index, long item_index) const;
    long get_item_stat_count_current(long stack_index, long item_index) const;
    long get_item_stat_count_min(long stack_index, long item_index) const;
    long get_item_stat_count_max(long stack_index, long item_index) const;
    long get_item_stat_count_remaining(long stack_index, long item_index) const;
    void do_item_action(long stack_index, long item_index);
    long get_item_action_dialog_name(long stack_index, long item_index) const;
    bool get_item_is_spinner(long stack_index, long item_index) const;
    c_forge_menu_value_list_base::e_forge_menu_value_type get_item_spinner_type(long stack_index, long item_index, long value_index) const;
    long get_item_spinner_count(long stack_index, long item_index) const;
    char const * get_item_spinner_name_string(long stack_index, long item_index, long value_index) const;
    long get_item_spinner_name_string_id(long stack_index, long item_index, long value_index) const;
    long get_item_spinner_value(long stack_index, long item_index, long value_index) const;
    float get_item_spinner_real(long stack_index, long item_index, long value_index) const;
    long get_initial_item_index(long stack_index) const;
    void set_current_item_index(long stack_index, long item_index);
    long get_initial_item_spinner_index(long stack_index, long item_index) const;
    long get_reset_item_spinner_index(long stack_index, long item_index) const;
    void set_item_spinner_index(long stack_index, long item_index, long spinner_index) const;
    void set_is_tools_menu(bool is_tools_menu);
    virtual ~c_forge_pipe(void);
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    c_input_event_component * get_close_screen_event(void) const;

private:
    e_controller_index m_driving_controller_index;
    unsigned long m_last_update_milliseconds;
    long m_player_index;
    long m_object_index;
    bool m_is_in_edit_mode;
    bool m_is_holding_item;
    bool m_is_highlighting_item;
    long m_highlighted_item_name;
    e_forge_menu_type m_menu_type;
    c_forge_menu_base * m_root_menus[k_forge_menu_type_count];
    s_static_array<s_forge_history_object_stack_node, 3> m_menu_stack;
    long m_current_stack_index;
    c_input_event_component * m_pending_close_event;
    c_forge_menu_object_palettes m_menu_object_palettes;
    c_forge_menu_object_entries m_menu_object_entries;
    c_forge_menu_object_variants m_menu_object_variants;
    c_forge_menu_object_properties m_menu_object_properties;
    c_forge_menu_object_properties_advanced m_menu_object_properties_advanced;
    c_forge_menu_tools m_menu_tools;
    c_forge_menu_position_edit m_menu_position_edit;
    bool m_is_tools_menu;
};

class c_forge_pipe_component :
    public c_screen_pipe_component
{
public:
    c_forge_pipe_component(void);
    c_forge_pipe_component(c_forge_pipe_component const & other);

    c_forge_pipe * get_pipe(void) const;
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    bool get_is_tools_menu(void) const;
    void set_is_tools_menu(bool is_tools_menu);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
    virtual void do_update(c_cui_update_context * update_context);

    e_controller_index m_driving_controller_index;
    bool m_is_tools_menu;
};

/* ---------- prototypes */

/* ---------- globals */

class c_cui_long_property_enum_table;
extern c_cui_long_property_enum_table g_forge_menu_type_enum_table;

/* ---------- public code */

inline c_forge_pipe * c_forge_pipe_component::get_pipe(void) const
{
    return reinterpret_cast<c_forge_pipe *>(c_screen_pipe_component::get_pipe());
}

inline c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_forge_pipe::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

inline c_forge_pipe::e_forge_menu_type c_forge_pipe::get_menu_type(void) const
{
    return m_menu_type;
}

inline bool c_forge_pipe::is_holding_item(void) const
{
    return m_is_holding_item;
}

inline bool c_forge_pipe::is_highlighting_item(void) const
{
    return m_is_highlighting_item;
}

inline long c_forge_pipe::get_highlighted_item_name(void) const
{
    return m_highlighted_item_name;
}

inline c_input_event_component * c_forge_pipe::get_close_screen_event(void) const
{
    return m_pending_close_event;
}

#endif // __FORGE_PIPE_COMPONENT_H__
