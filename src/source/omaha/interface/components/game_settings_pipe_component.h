#ifndef __GAME_SETTINGS_PIPE_COMPONENT_H__
#define __GAME_SETTINGS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\game\game_variant.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_settings_pipe :
    public c_cui_screen_pipe
{
public:
    enum
    {
        k_max_stack_count = 8,
    };

    struct s_category_stack_entry
    {
        long submenu_category;
        long template_category;
        long option_index;
    };

    c_game_settings_pipe(void);
    virtual ~c_game_settings_pipe(void);

    c_game_variant * get_edited_game_variant(void);
    c_game_variant const * get_edited_game_variant(void) const;
    void set_edited_game_variant(c_game_variant const * game_variant);
    c_game_variant const * get_revert_game_variant(void) const;
    void set_revert_game_variant(c_game_variant const * game_variant);
    void revert(void);

    long get_stack_index(long offset) const;
    long get_submenu_category(long stack_index) const;
    void set_submenu_category(long stack_index, long category);
    long get_template_category(long stack_index) const;
    void set_template_category(long stack_index, long category);
    long get_option_index(long stack_index) const;
    void set_option_index(long stack_index, long option_index);
    void ascend(void);
    void descend(void);

private:
    s_category_stack_entry m_category_stack[k_max_stack_count]; // 0x08
    long m_stack_depth;                                         // 0x68
    bool m_dirty;                                               // 0x6C
    bool m_locked;                                              // 0x6D
    c_game_variant m_revert_game_variant;                       // 0x70
    c_game_variant m_edited_game_variant;                       // 0xF874
};

class c_game_settings_pipe_component :
    public c_screen_pipe_component
{
public:
    c_game_settings_pipe_component(void);
    c_game_settings_pipe_component(c_game_settings_pipe_component const & other);

    c_game_settings_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
    virtual void do_update(c_cui_update_context * update_context);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void cui_property_value_set(s_cui_property_value * property_value, c_game_settings_pipe_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_settings_pipe_component.h", 110);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_game_settings_pipe_component ** out_game_settings_pipe_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_settings_pipe_component.h", 98);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_settings_pipe_component.h", 99);
    assert_decomp(out_game_settings_pipe_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_settings_pipe_component.h", 100);
    *out_game_settings_pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(property_value->component_ptr_value);
    return true;
}

inline c_game_variant const * c_game_settings_pipe::get_edited_game_variant(void) const
{
    return &m_edited_game_variant;
}

inline void c_game_settings_pipe::set_edited_game_variant(c_game_variant const * game_variant)
{
    if (!m_locked)
    {
        m_edited_game_variant.copy_from_unsafe(game_variant);
    }
}

inline c_game_variant const * c_game_settings_pipe::get_revert_game_variant(void) const
{
    return &m_revert_game_variant;
}

inline void c_game_settings_pipe::set_revert_game_variant(c_game_variant const * game_variant)
{
    m_revert_game_variant.copy_from_unsafe(game_variant);
}

inline void c_game_settings_pipe::revert(void)
{
    m_edited_game_variant.copy_from_unsafe(&m_revert_game_variant);
    m_locked = true;
}

inline long c_game_settings_pipe::get_submenu_category(long stack_index) const
{
    return m_category_stack[stack_index].submenu_category;
}

inline long c_game_settings_pipe::get_template_category(long stack_index) const
{
    return m_category_stack[stack_index].template_category;
}

inline long c_game_settings_pipe::get_option_index(long stack_index) const
{
    return m_category_stack[stack_index].option_index;
}

inline void c_game_settings_pipe::set_option_index(long stack_index, long option_index)
{
    m_category_stack[stack_index].option_index = option_index;
}

#endif // __GAME_SETTINGS_PIPE_COMPONENT_H__
