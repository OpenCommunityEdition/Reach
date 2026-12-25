#pragma once
#ifndef __DEBUG_MENU_SANDBOX_OBJECT_PROPERTIES_H__
#define __DEBUG_MENU_SANDBOX_OBJECT_PROPERTIES_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu.h"

/* ---------- constants */

/* ---------- definitions */

struct s_variant_multiplayer_object_properties_definition;

class c_debug_menu_sandbox_object_properties :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_object_properties(void);
    void initialize(long player_index, long object_index, s_variant_multiplayer_object_properties_definition const * properties);

private:
    long m_player_index;
    long m_object_index;
    unsigned char m_data_234[0x318 - 0x234];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SANDBOX_OBJECT_PROPERTIES_H__

