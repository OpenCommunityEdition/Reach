#pragma once
#ifndef __DEBUG_MENU_SANDBOX_TOOLS_H__
#define __DEBUG_MENU_SANDBOX_TOOLS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "interfacelib\debug_menu_sandbox_confirmation.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\interface\debug_menu\debug_menu_item_type.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_sandbox_coordinate_manipulation;
class c_debug_menu_item_sandbox_running_megalo;

typedef c_enum_no_init<e_sandbox_rotation_snap, unsigned char, 0, k_sandbox_rotation_snap_count, s_sandbox_rotation_snap_string_resolver> c_sandbox_rotation_snap;
typedef c_enum<long, long, 0, 2> c_megalo_running;

class c_debug_menu_sandbox_tools :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_tools(void);
    void initialize(long player_index, long object_index);
    virtual void update(void);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);
    virtual void notify_selected(short selection);
    virtual void open(void);

protected:
    virtual short get_num_items_to_render(void);
    virtual void notify_left(void);
    virtual void notify_right(void);
    void render_active_items(c_font_cache_base * font_cache, int16_point2d const & position);

private:
    long m_player_index;
    long m_object_index;
    c_sandbox_rotation_snap m_rotation_snap;
    bool m_rotation_snap_changed;
    c_debug_menu_sandbox_coordinate_manipulation * m_coordinate_manipulation_menu;
    c_debug_menu_sandbox_delete_all_confirmation * m_delete_all_confirmation_menu;
    c_debug_menu_item_sandbox_running_megalo * m_running_megalo_item;
};

class c_debug_menu_item_sandbox_running_megalo :
    public c_debug_menu_item_type_enum<c_megalo_running>
{
public:
    c_debug_menu_item_sandbox_running_megalo(c_debug_menu * menu, char const * name, bool active);
    void initialize(long player_index);
    virtual void notify_selected(void);
    virtual void notify_left(void);
    virtual void notify_right(void);
    void value_changed(void);

private:
    long m_player_index;
    c_megalo_running m_running;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SANDBOX_TOOLS_H__

