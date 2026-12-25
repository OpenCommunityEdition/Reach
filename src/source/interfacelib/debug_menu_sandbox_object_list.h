#pragma once
#ifndef __DEBUG_MENU_SANDBOX_OBJECT_LIST_H__
#define __DEBUG_MENU_SANDBOX_OBJECT_LIST_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_sandbox_object_list :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_object_list(void);
    void initialize(long player_index);
};

class c_debug_menu_sandbox_object_palette :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_object_palette(c_debug_menu * parent, long palette_index, char const * name);
    void initialize(long player_index);
    virtual void notify_selected(short selection);

private:
    long m_palette_index;
    long m_player_index;
};

class c_debug_menu_sandbox_variant_list :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_variant_list(c_debug_menu * parent, long palette_index, long entry_index, char const * name);
    void initialize(long player_index, long object_index);
    virtual void notify_selected(short selection);

private:
    long m_palette_index;
    long m_entry_index;
    long m_player_index;
    long m_object_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SANDBOX_OBJECT_LIST_H__

