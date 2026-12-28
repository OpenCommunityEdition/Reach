#pragma once
#ifndef __FORGE_PIPE_COMPONENT_H__
#define __FORGE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\forge_menus.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;

class c_forge_pipe
{
public:
    enum e_forge_menu_type
    {
        k_forge_menu_type_count = 3
    };

    long get_stack_index(long stack_depth) const;
    void ascend(void);
    void set_current_item_index(long stack_index, long item_index);
    void set_item_spinner_index(long stack_index, long item_index, long spinner_index) const;
    virtual ~c_forge_pipe(void);
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    e_forge_menu_type get_menu_type(void) const;
    long get_menu_name(long stack_index) const;
    bool get_menu_has_stats(long stack_index) const;
    bool is_holding_item(void) const;
    bool is_highlighting_item(void) const;
    long get_highlighted_item_name(void) const;
    long get_initial_item_index(long stack_index) const;
    long get_item_count(long stack_index) const;
    long get_item_name(long stack_index, long item_index) const;
    long get_item_description(long stack_index, long item_index) const;
    bool get_item_enabled(long stack_index, long item_index) const;
    c_forge_menu_item_base::e_forge_menu_item_type get_item_type(long stack_index, long item_index) const;
    long get_item_action_dialog_name(long stack_index, long item_index) const;
    void do_item_action(long stack_index, long item_index);
    bool get_item_has_stats(long stack_index, long item_index) const;
    long get_item_stat_cost(long stack_index, long item_index) const;
    long get_item_stat_count_current(long stack_index, long item_index) const;
    long get_item_stat_count_min(long stack_index, long item_index) const;
    long get_item_stat_count_max(long stack_index, long item_index) const;
    long get_item_stat_count_remaining(long stack_index, long item_index) const;
    long get_item_spinner_count(long stack_index, long item_index) const;
    c_forge_menu_value_list_base::e_forge_menu_value_type get_item_spinner_type(long stack_index, long item_index, long spinner_index) const;
    char const * get_item_spinner_name_string(long stack_index, long item_index, long spinner_index) const;
    long get_item_spinner_name_string_id(long stack_index, long item_index, long spinner_index) const;
    long get_item_spinner_value(long stack_index, long item_index, long spinner_index) const;
    float get_item_spinner_real(long stack_index, long item_index, long spinner_index) const;
    long get_initial_item_spinner_index(long stack_index, long item_index) const;
    long get_reset_item_spinner_index(long stack_index, long item_index) const;
    c_input_event_component * get_close_screen_event(void) const;

private:
    long m_reference_count;
    e_controller_index m_driving_controller_index;
    long m_top_level_menu_index;
    long m_highlighted_item_index;
    long m_selected_item_index;
    bool m_is_tools_menu;
    bool m_is_holding_item;
    bool m_is_highlighting_item;
    long m_highlighted_item_name;
    e_forge_menu_type m_menu_type;
    long m_menu_stack_indices[9];
    long m_pending_item_index;
    c_input_event_component * m_close_screen_event;
};

class c_forge_pipe_component :
    public c_screen_pipe_component
{
public:
    c_forge_pipe * get_pipe(void) const;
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
    return m_close_screen_event;
}

#endif // __FORGE_PIPE_COMPONENT_H__
