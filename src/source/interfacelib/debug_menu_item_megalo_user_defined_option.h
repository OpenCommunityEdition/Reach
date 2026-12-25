#pragma once
#ifndef __DEBUG_MENU_ITEM_MEGALO_USER_DEFINED_OPTION_H__
#define __DEBUG_MENU_ITEM_MEGALO_USER_DEFINED_OPTION_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item_type.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_engine_custom_variant;

class c_debug_menu_item_megalo_user_defined_option :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_megalo_user_defined_option(c_debug_menu * menu, c_game_engine_custom_variant * variant, long user_defined_option_index);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    void change_value_index(long value_index);
    void change_value(long value);

    long m_user_defined_option_index;
    c_game_engine_custom_variant * m_variant;
};

class c_debug_menu_item_megalo_score_to_win :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_megalo_score_to_win(c_debug_menu * menu, c_game_engine_custom_variant * variant);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    c_game_engine_custom_variant * m_variant;
};

class c_debug_menu_item_megalo_fire_teams_enabled :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_megalo_fire_teams_enabled(c_debug_menu * menu, c_game_engine_custom_variant * variant);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    c_game_engine_custom_variant * m_variant;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_ITEM_MEGALO_USER_DEFINED_OPTION_H__

