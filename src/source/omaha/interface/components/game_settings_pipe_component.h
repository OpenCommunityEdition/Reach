#ifndef __GAME_SETTINGS_PIPE_COMPONENT_H__
#define __GAME_SETTINGS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\game\game_variant.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;

class c_game_settings_pipe
{
public:
    c_game_variant * get_edited_game_variant(void);
    void set_edited_game_variant(c_game_variant const * game_variant);

private:
    void * m_vtable;
    long m_reference_count;
    unsigned char m_navigation_stack[0x60];
    long m_stack_depth;
    bool m_dirty;
    bool m_locked;
    c_game_variant m_revert_game_variant;
    c_game_variant m_edited_game_variant;
};

class c_game_settings_pipe_component
{
public:
    c_game_settings_pipe * get_pipe(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_game_settings_pipe::set_edited_game_variant(c_game_variant const * game_variant)
{
    if (!m_locked)
    {
        m_edited_game_variant.copy_from_unsafe(game_variant);
    }
}

template<>
struct s_cui_dynamic_cast<c_game_settings_pipe_component *>
{
    static c_game_settings_pipe_component * cast(c_cui_component * component)
    {
        c_game_settings_pipe_component * result = 0;
        if (component != 0 && cui_component_is_type(component, c_cui_class_component_description<c_game_settings_pipe_component>::get()->name))
        {
            result = reinterpret_cast<c_game_settings_pipe_component *>(component);
        }
        return result;
    }
};

#endif // __GAME_SETTINGS_PIPE_COMPONENT_H__
