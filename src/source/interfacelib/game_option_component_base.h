#pragma once
#ifndef __GAME_OPTION_COMPONENT_BASE_H__
#define __GAME_OPTION_COMPONENT_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_maximum_game_option_items = 8,
};

/* ---------- definitions */

class c_cui_update_context;
class c_screen_pipe_component;

class c_game_option_component_base : public c_cui_object_component
{
public:
    long get_option_current_value_index(void) const;
    void set_option_current_value_index(long value_index);
    bool is_numeric_option(void) const;
    long get_item_count(void) const;
    wchar_t const * get_item_display_text(long item_index) const;
    wchar_t const * get_value_description(long item_index) const;
    long get_item_display_value(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context *context);

private:
    void update_data(void);

protected:
    long m_option_index; // 0x38
    bool m_numeric_option; // 0x3C
    bool m_option_locked; // 0x3D
    c_static_wchar_string<80> m_option_name; // 0x3E
    c_static_wchar_string<256> m_option_description; // 0xDE
    c_static_sized_dynamic_array<c_static_wchar_string<80>, k_maximum_game_option_items> m_item_names; // 0x2E0
    c_static_sized_dynamic_array<c_static_wchar_string<256>, k_maximum_game_option_items> m_item_descriptions; // 0x7E4
    long m_item_count; // 0x17E8
    c_cui_component *m_pipe_component; // 0x17EC

public:
    virtual ~c_game_option_component_base(void);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_option_id(void) const;
    void set_option_id(long option_id);
    bool is_locked_option(void) const;
    wchar_t const * get_option_name(void) const;
    wchar_t const * get_option_description(void) const;

protected:
    c_game_option_component_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

/* ---------- prototypes */

template<typename t_type>
t_type int_max(t_type const &a, t_type const &b);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_OPTION_COMPONENT_BASE_H__
