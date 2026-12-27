#pragma once
#ifndef __FORGE_PIPE_READER_WRITER_COMPONENT_H__
#define __FORGE_PIPE_READER_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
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

#endif // __FORGE_PIPE_READER_WRITER_COMPONENT_H__

