#pragma once
#ifndef __CUI_PLAYER_SELECT_H__
#define __CUI_PLAYER_SELECT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_select_pipe;
class c_cui_screen_manager;
struct s_cui_screen_parameters;

struct s_cui_player_select_parameters
{
    s_player_identifier m_player_identifier;
    s_player_configuration m_player_configuration;
};

class c_cui_player_select_parameters : public s_cui_player_select_parameters
{
public:
    c_cui_player_select_parameters(void);
    c_cui_player_select_parameters(s_player_identifier player_identifier, s_player_configuration const * player_configuration);
};

class c_cui_player_select_reference : public c_cui_screen_reference
{
public:
    c_cui_player_select_reference(void);
    ~c_cui_player_select_reference(void);
    bool create_by_tag_index(
        c_cui_screen_manager * manager,
        long screen_tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_player_select_parameters const * player_select_parameters);
    bool create_by_name(
        c_cui_screen_manager * manager,
        long name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_player_select_parameters const * select_parameters);

protected:
    c_player_select_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_PLAYER_SELECT_H__
