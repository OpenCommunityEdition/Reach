#pragma once
#ifndef __DEBUG_MENU_SANDBOX_CONFIRMATION_H__
#define __DEBUG_MENU_SANDBOX_CONFIRMATION_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_sandbox_confirmation :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_confirmation(char const * name);

protected:
    virtual void notify_yes(void);
    virtual void notify_no(void) {}

private:
    virtual void notify_selected(short selection);
};

class c_debug_menu_sandbox_delete_all_confirmation :
    public c_debug_menu_sandbox_confirmation
{
public:
    c_debug_menu_sandbox_delete_all_confirmation(void);
    void initialize(long player_index, long object_definition_index, long object_type, long team_index);

protected:
    virtual void notify_yes(void);

private:
    long m_player_index;
    long m_object_definition_index;
    long m_object_type;
    long m_team_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SANDBOX_CONFIRMATION_H__

