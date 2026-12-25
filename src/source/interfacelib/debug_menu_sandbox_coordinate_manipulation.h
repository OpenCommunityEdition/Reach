#pragma once
#ifndef __DEBUG_MENU_SANDBOX_COORDINATE_MANIPULATION_H__
#define __DEBUG_MENU_SANDBOX_COORDINATE_MANIPULATION_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\math\real_math.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_coordinate_item_type_traits
{
    static real const k_minimum_value;
    static real const k_maximum_value;
    static real const k_increment;
    static real const k_large_increment;

    static void to_string(char * buffer, long buffer_size, real value)
    {
        csnzprintf(buffer, buffer_size, "%4.1f", value);
    }
};

struct s_angle_item_type_traits
{
    static real const k_minimum_value;
    static real const k_maximum_value;
    static real const k_increment;
    static real const k_large_increment;

    static void to_string(char * buffer, long buffer_size, real value)
    {
        csnzprintf(buffer, buffer_size, "%4.1f", value);
    }
};

class c_debug_menu_sandbox_coordinate_manipulation :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_coordinate_manipulation(void);
    void initialize(long player_index, long object_index);
    virtual void update(void);

protected:
    virtual void notify_left(void);
    virtual void notify_right(void);
    virtual void notify_selected(short selection);

private:
    void apply(void);

    long m_player_index;
    long m_object_index;
    bool m_dirty;
    real_point3d m_position;
    euler_angles3d m_angles;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SANDBOX_COORDINATE_MANIPULATION_H__

