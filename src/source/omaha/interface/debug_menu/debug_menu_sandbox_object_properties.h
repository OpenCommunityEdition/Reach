#pragma once
#ifndef __DEBUG_MENU_SANDBOX_OBJECT_PROPERTIES_H__
#define __DEBUG_MENU_SANDBOX_OBJECT_PROPERTIES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_constants.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\interface\debug_menu\debug_menu_item_type.h"
#include "omaha\interface\debug_menu\debug_menu.h"

/* ---------- constants */

/* ---------- definitions */

enum e_sandbox_physics_mode
{
    _sandbox_physics_mode_normal,
    _sandbox_physics_mode_fixed,
    _sandbox_physics_mode_phased,
    k_sandbox_physics_mode_count
};

struct s_sandbox_physics_mode_string_resolver
{
    static void to_string(e_sandbox_physics_mode value, c_static_string<64> * buffer);
};

typedef c_enum<e_sandbox_physics_mode, long, _sandbox_physics_mode_normal, k_sandbox_physics_mode_count, s_sandbox_physics_mode_string_resolver> c_sandbox_physics_mode;

template<typename t_type>
struct t_type_traits
{
    static t_type const k_minimum_value = 0;
    static t_type const k_maximum_value = static_cast<t_type>(-1);
    static t_type const k_increment = 1;
    static t_type const k_large_increment = 1;

    static void to_string(char * buffer, long buffer_size, t_type value)
    {
        csnzprintf(buffer, buffer_size, "%i", value);
    }
};

template<>
struct t_type_traits<char>
{
    static char const k_minimum_value = -1;
    static char const k_maximum_value = 127;
    static char const k_increment = 1;
    static char const k_large_increment = 1;

    static void to_string(char * buffer, long buffer_size, char value)
    {
        csnzprintf(buffer, buffer_size, "%i", value);
    }
};

struct s_shape_dimension_type_traits
{
    static float const k_minimum_value;
    static float const k_maximum_value;
    static float const k_increment;
    static float const k_large_increment;

    static void to_string(char * buffer, long buffer_size, float value)
    {
        csnzprintf(buffer, buffer_size, "%3.1f", value);
    }
};

template<typename t_flags>
class c_debug_menu_item_type_flags :
    public c_debug_menu_item_type
{
public:
    typedef typename t_flags::t_flag_enum t_flag;

    c_debug_menu_item_type_flags(c_debug_menu * menu, t_flags * flags, t_flag flag) :
        c_debug_menu_item_type(menu, t_flags(FLAG(flag)).to_string().get_string(), false, false)
    {
        m_flags = flags;
        m_flag = flag;
    }

    virtual void notify_left(void)
    {
        m_flags->toggle(m_flag);
    }

    virtual void notify_right(void)
    {
        m_flags->toggle(m_flag);
    }

protected:
    virtual void to_string(char * buffer, long buffer_size)
    {
        csnzprintf(buffer, buffer_size, m_flags->test(m_flag) ? "true" : "false");
    }

private:
    t_flags * m_flags;
    t_flag m_flag;
};

class c_debug_menu_item_type_sandbox_megalo_label :
    public c_debug_menu_item_type_template<short, t_type_traits<short> >
{
public:
    c_debug_menu_item_type_sandbox_megalo_label(c_debug_menu * menu, short * label_index);
    virtual void notify_selected(void);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);
};

struct s_variant_multiplayer_object_properties_definition;

class c_debug_menu_sandbox_object_properties :
    public c_debug_menu
{
public:
    c_debug_menu_sandbox_object_properties(void);
    void initialize(long player_index, long object_index, s_variant_multiplayer_object_properties_definition const * properties);

    virtual void update(void);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);
    virtual void notify_closed(void);

protected:
    virtual void notify_left(void);
    virtual void notify_right(void);
    virtual void notify_selected(void);
    virtual short get_num_items_to_render(void);
    void render_active_items(c_font_cache_base * font_cache, int16_point2d const & position);

private:
    void check_for_shape_change(void);
    void apply_properties(void);

    typedef c_debug_menu_item_type_template<float, s_shape_dimension_type_traits> c_shape_dimension_item;

private:
    long m_player_index;
    long m_object_index;
    union
    {
    unsigned char m_data_234[0x318 - 0x234];
        struct
        {
            s_variant_multiplayer_object_properties_definition m_properties;
            c_sandbox_physics_mode m_physics_mode;
            bool m_properties_changed;
            c_debug_menu_item_type_enum<c_multiplayer_object_boundary_shape> m_shape;
            c_shape_dimension_item m_radius;
            c_shape_dimension_item m_width;
            c_shape_dimension_item m_top;
            c_shape_dimension_item m_bottom;
            c_shape_dimension_item m_length;
        };
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SANDBOX_OBJECT_PROPERTIES_H__

