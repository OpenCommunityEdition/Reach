#pragma once
#ifndef __FORGE_PIPE_READER_WRITER_COMPONENT_H__
#define __FORGE_PIPE_READER_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\components\forge_menus.h"
#include "omaha\interface\components\forge_pipe_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_forge_pipe;

class c_forge_pipe_reader_writer_component :
    public c_screen_pipe_client_component
{
public:
    c_forge_pipe_reader_writer_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    c_enum<c_forge_pipe::e_forge_menu_type, unsigned char, 0, c_forge_pipe::k_forge_menu_type_count> get_menu_type(void) const;
    c_cui_string_id get_current_menu_name(void) const;
    bool get_menu_has_stats(void) const;
    bool is_holding_item(void) const;
    bool is_highlighting_item(void) const;
    c_cui_string_id get_highlighted_item_name(void) const;
    long get_option_index(void) const;
    void set_option_index(long option_index);
    long get_initial_item_index(void) const;
    void set_current_item_index(long item_index);
    long get_item_count(void) const;
    c_cui_string_id get_item_name(long item_index) const;
    c_cui_string_id get_item_description(long item_index) const;
    bool get_item_enabled(long item_index) const;
    c_enum<c_forge_menu_item_base::e_forge_menu_item_type, unsigned char, 0, c_forge_menu_item_base::k_forge_menu_item_type_count> get_item_type(long item_index) const;
    bool get_item_has_stats(long item_index) const;
    long get_item_stat_cost(long item_index) const;
    long get_item_stat_count_current(long item_index) const;
    c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count> get_item_spinner_type(long item_index) const;
    long get_current_item_spinner_count(long item_index) const;
    char const * get_current_item_spinner_name_string(long item_index) const;
    c_cui_string_id get_current_item_spinner_name_string_id(long item_index) const;
    long get_current_item_spinner_value(long item_index) const;
    long get_initial_item_spinner_index(long item_index) const;
    bool get_reset_item_spinner_index(long item_index, long & out_spinner_index) const;
    long get_item_spinner_index(void) const;
    void set_item_spinner_index(long spinner_index);
    long get_item_spinner_count(void) const;
    char const * get_item_spinner_name_string(long spinner_index) const;
    c_cui_string_id get_item_spinner_name_string_id(long spinner_index) const;
    long get_item_spinner_value(long spinner_index) const;
    bool get_item_action_requires_confirmation(long item_index) const;
    long get_item_stat_count_min(long item_index) const;
    long get_item_stat_count_max(long item_index) const;
    long get_item_stat_count_remaining(long item_index) const;
    c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count> get_current_item_spinner_type(long item_index) const;
    float get_current_item_spinner_real(long item_index) const;
    float get_item_spinner_real(long spinner_index) const;
    bool is_top_level_menu(void) const;
    c_input_event_component * get_close_screen_event(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    c_forge_pipe * get_forge_pipe(void) const;

    long m_stack_index;
    long m_option_index;
    bool m_set_current_item_index_pending;
    bool m_set_item_spinner_index_pending;
    long m_pending_current_item_index;
    long m_pending_item_spinner_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_forge_pipe_reader_writer_component::get_driving_controller_index(void) const
{
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index = k_no_controller;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL)
    {
        controller_index = pipe->get_driving_controller_index();
    }
    return controller_index;
}

inline void c_forge_pipe_reader_writer_component::set_driving_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL)
    {
        pipe->set_driving_controller_index(controller_index);
    }
}

inline void c_forge_pipe_reader_writer_component::set_current_item_index(long item_index)
{
    m_set_current_item_index_pending = true;
    m_pending_current_item_index = item_index;
}

inline void c_forge_pipe_reader_writer_component::set_item_spinner_index(long spinner_index)
{
    m_set_item_spinner_index_pending = true;
    m_pending_item_spinner_index = spinner_index;
}

inline c_forge_pipe * c_forge_pipe_reader_writer_component::get_forge_pipe(void) const
{
    c_forge_pipe_component * pipe_component = cui_dynamic_cast<c_forge_pipe_component *>(get_pipe_component());
    {
        c_forge_pipe * pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
        return pipe;
    }
}

inline long c_forge_pipe_reader_writer_component::get_option_index(void) const
{
    return m_option_index;
}

inline void c_forge_pipe_reader_writer_component::set_option_index(long option_index)
{
    m_option_index = option_index;
}

inline c_enum<c_forge_pipe::e_forge_menu_type, unsigned char, 0, c_forge_pipe::k_forge_menu_type_count> c_forge_pipe_reader_writer_component::get_menu_type(void) const
{
    c_enum<c_forge_pipe::e_forge_menu_type, unsigned char, 0, c_forge_pipe::k_forge_menu_type_count> menu_type(static_cast<c_forge_pipe::e_forge_menu_type>(0));
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        menu_type = pipe->get_menu_type();
    }
    return menu_type;
}

inline c_cui_string_id c_forge_pipe_reader_writer_component::get_current_menu_name(void) const
{
    long menu_name = NONE;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        menu_name = pipe->get_menu_name(m_stack_index);
    }
    return c_cui_string_id(menu_name);
}

inline bool c_forge_pipe_reader_writer_component::get_menu_has_stats(void) const
{
    bool has_stats = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        has_stats = pipe->get_menu_has_stats(m_stack_index);
    }
    return has_stats;
}

inline bool c_forge_pipe_reader_writer_component::is_holding_item(void) const
{
    bool holding = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        holding = pipe->is_holding_item();
    }
    return holding;
}

inline bool c_forge_pipe_reader_writer_component::is_highlighting_item(void) const
{
    bool highlighting = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        highlighting = pipe->is_highlighting_item();
    }
    return highlighting;
}

inline c_cui_string_id c_forge_pipe_reader_writer_component::get_highlighted_item_name(void) const
{
    long item_name = NONE;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        item_name = pipe->get_highlighted_item_name();
    }
    return c_cui_string_id(item_name);
}

inline long c_forge_pipe_reader_writer_component::get_initial_item_index(void) const
{
    long initial_index = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        initial_index = pipe->get_initial_item_index(m_stack_index);
    }
    return initial_index;
}

inline long c_forge_pipe_reader_writer_component::get_item_count(void) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_count(m_stack_index);
    }
    return count;
}

inline c_cui_string_id c_forge_pipe_reader_writer_component::get_item_name(long item_index) const
{
    long name = NONE;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        name = pipe->get_item_name(m_stack_index, item_index);
    }
    return c_cui_string_id(name);
}

inline c_cui_string_id c_forge_pipe_reader_writer_component::get_item_description(long item_index) const
{
    long description = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        description = pipe->get_item_description(m_stack_index, item_index);
    }
    return c_cui_string_id(description);
}

inline bool c_forge_pipe_reader_writer_component::get_item_enabled(long item_index) const
{
    bool enabled = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        enabled = pipe->get_item_enabled(m_stack_index, item_index);
    }
    return enabled;
}

inline c_enum<c_forge_menu_item_base::e_forge_menu_item_type, unsigned char, 0, c_forge_menu_item_base::k_forge_menu_item_type_count> c_forge_pipe_reader_writer_component::get_item_type(long item_index) const
{
    c_enum<c_forge_menu_item_base::e_forge_menu_item_type, unsigned char, 0, c_forge_menu_item_base::k_forge_menu_item_type_count> item_type(c_forge_menu_item_base::k_forge_menu_item_type_count);
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        item_type = pipe->get_item_type(m_stack_index, item_index);
    }
    return item_type;
}

inline bool c_forge_pipe_reader_writer_component::get_item_action_requires_confirmation(long item_index) const
{
    bool requires_confirmation = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        requires_confirmation = pipe->get_item_action_dialog_name(m_stack_index, item_index) != -1;
    }
    return requires_confirmation;
}

inline bool c_forge_pipe_reader_writer_component::get_item_has_stats(long item_index) const
{
    bool has_stats = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        has_stats = pipe->get_item_has_stats(m_stack_index, item_index);
    }
    return has_stats;
}

inline long c_forge_pipe_reader_writer_component::get_item_stat_cost(long item_index) const
{
    long cost = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        cost = pipe->get_item_stat_cost(m_stack_index, item_index);
    }
    return cost;
}

inline long c_forge_pipe_reader_writer_component::get_item_stat_count_current(long item_index) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_stat_count_current(m_stack_index, item_index);
    }
    return count;
}

inline long c_forge_pipe_reader_writer_component::get_item_stat_count_min(long item_index) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_stat_count_min(m_stack_index, item_index);
    }
    return count;
}

inline long c_forge_pipe_reader_writer_component::get_item_stat_count_max(long item_index) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_stat_count_max(m_stack_index, item_index);
    }
    return count;
}

inline long c_forge_pipe_reader_writer_component::get_item_stat_count_remaining(long item_index) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_stat_count_remaining(m_stack_index, item_index);
    }
    return count;
}

inline long c_forge_pipe_reader_writer_component::get_current_item_spinner_count(long item_index) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_spinner_count(m_stack_index, item_index);
    }
    return count;
}

inline c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count> c_forge_pipe_reader_writer_component::get_current_item_spinner_type(long item_index) const
{
    c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count> value_type(c_forge_menu_value_list_base::k_forge_menu_value_type_count);
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        value_type = pipe->get_item_spinner_type(m_stack_index, item_index, pipe->get_initial_item_spinner_index(m_stack_index, item_index));
    }
    return value_type;
}

inline char const * c_forge_pipe_reader_writer_component::get_current_item_spinner_name_string(long item_index) const
{
    char const * name_string = NULL;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        name_string = pipe->get_item_spinner_name_string(m_stack_index, item_index, pipe->get_initial_item_spinner_index(m_stack_index, item_index));
    }
    return name_string;
}

inline c_cui_string_id c_forge_pipe_reader_writer_component::get_current_item_spinner_name_string_id(long item_index) const
{
    long name_string_id = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        name_string_id = pipe->get_item_spinner_name_string_id(m_stack_index, item_index, pipe->get_initial_item_spinner_index(m_stack_index, item_index));
    }
    return c_cui_string_id(name_string_id);
}

inline long c_forge_pipe_reader_writer_component::get_current_item_spinner_value(long item_index) const
{
    long value = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        value = pipe->get_item_spinner_value(m_stack_index, item_index, pipe->get_initial_item_spinner_index(m_stack_index, item_index));
    }
    return value;
}

inline float c_forge_pipe_reader_writer_component::get_current_item_spinner_real(long item_index) const
{
    float value = 0.0f;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        value = pipe->get_item_spinner_real(m_stack_index, item_index, pipe->get_initial_item_spinner_index(m_stack_index, item_index));
    }
    return value;
}

inline long c_forge_pipe_reader_writer_component::get_initial_item_spinner_index(long item_index) const
{
    long spinner_index = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        spinner_index = pipe->get_initial_item_spinner_index(m_stack_index, item_index);
    }
    return spinner_index;
}

inline bool c_forge_pipe_reader_writer_component::get_reset_item_spinner_index(long item_index, long & out_spinner_index) const
{
    bool result = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        long reset_index = pipe->get_reset_item_spinner_index(m_stack_index, item_index);
        if (reset_index != NONE)
        {
            out_spinner_index = reset_index;
            result = true;
        }
    }
    return result;
}

inline long c_forge_pipe_reader_writer_component::get_item_spinner_index(void) const
{
    long spinner_index = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        spinner_index = pipe->get_initial_item_spinner_index(m_stack_index, m_option_index);
    }
    return spinner_index;
}

inline long c_forge_pipe_reader_writer_component::get_item_spinner_count(void) const
{
    long count = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        count = pipe->get_item_spinner_count(m_stack_index, m_option_index);
    }
    return count;
}

inline c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count> c_forge_pipe_reader_writer_component::get_item_spinner_type(long spinner_index) const
{
    c_enum<c_forge_menu_value_list_base::e_forge_menu_value_type, unsigned char, 0, c_forge_menu_value_list_base::k_forge_menu_value_type_count> value_type(c_forge_menu_value_list_base::k_forge_menu_value_type_count);
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        value_type = pipe->get_item_spinner_type(m_stack_index, m_option_index, spinner_index);
    }
    return value_type;
}

inline char const * c_forge_pipe_reader_writer_component::get_item_spinner_name_string(long spinner_index) const
{
    char const * name_string = NULL;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        name_string = pipe->get_item_spinner_name_string(m_stack_index, m_option_index, spinner_index);
    }
    return name_string;
}

inline c_cui_string_id c_forge_pipe_reader_writer_component::get_item_spinner_name_string_id(long spinner_index) const
{
    long name_string_id = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        name_string_id = pipe->get_item_spinner_name_string_id(m_stack_index, m_option_index, spinner_index);
    }
    return c_cui_string_id(name_string_id);
}

inline long c_forge_pipe_reader_writer_component::get_item_spinner_value(long spinner_index) const
{
    long value = 0;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        value = pipe->get_item_spinner_value(m_stack_index, m_option_index, spinner_index);
    }
    return value;
}

inline float c_forge_pipe_reader_writer_component::get_item_spinner_real(long spinner_index) const
{
    float value = 0.0f;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL && m_stack_index != NONE)
    {
        value = pipe->get_item_spinner_real(m_stack_index, m_option_index, spinner_index);
    }
    return value;
}

inline bool c_forge_pipe_reader_writer_component::is_top_level_menu(void) const
{
    bool result = false;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_stack_index(0) <= 0;
    }
    return result;
}

inline c_input_event_component * c_forge_pipe_reader_writer_component::get_close_screen_event(void) const
{
    c_input_event_component * event = NULL;
    c_forge_pipe * pipe = get_forge_pipe();
    if (pipe != NULL)
    {
        event = pipe->get_close_screen_event();
    }
    return event;
}

#endif // __FORGE_PIPE_READER_WRITER_COMPONENT_H__

