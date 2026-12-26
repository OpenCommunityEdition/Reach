#ifndef __GAME_SETTINGS_PIPE_COMPONENT_H__
#define __GAME_SETTINGS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_game_variant;

class c_game_settings_pipe
{
public:
    c_game_variant * get_edited_game_variant(void);
    void set_edited_game_variant(c_game_variant const * game_variant);
};

class c_game_settings_pipe_component
{
public:
    c_game_settings_pipe * get_pipe(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_PIPE_COMPONENT_H__
