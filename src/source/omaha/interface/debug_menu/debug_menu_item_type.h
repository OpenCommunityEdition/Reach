#pragma once
#ifndef __DEBUG_MENU_ITEM_TYPE_H__
#define __DEBUG_MENU_ITEM_TYPE_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"
#include "omaha\interface\debug_menu\debug_menu_value_hs_global_external.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_item_type :
    public c_debug_menu_item_numbered
{
public:
    enum
    {
        k_value_width = 60,
        k_value_margin = 6,
    };

    c_debug_menu_item_type(c_debug_menu * menu, char const * name, bool readonly, bool active);
    virtual void update(void);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);
    virtual void notify_selected(void);
    bool get_readonly(void) const;

protected:
    virtual void to_string(char * buffer, long buffer_size);
    virtual void render_value(c_font_cache_base * font_cache, int16_point2d const & position);

private:
    bool m_readonly;
};

class c_debug_menu_item_type_bool :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_type_bool(c_debug_menu * menu, char const * name, bool readonly, char const * variable, bool * value);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    bool * m_value_pointer;
    c_debug_menu_value_hs_global_external<bool> m_value;
};

template<typename t_type, typename t_traits>
class c_debug_menu_item_type_template :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_type_template(c_debug_menu * menu, char const * name, t_type * value, bool active) :
        c_debug_menu_item_type(menu, name, false, active)
    {
        m_value = value;
    }

    virtual void notify_selected(void)
    {
        if (t_traits::k_maximum_value - t_traits::k_large_increment < *m_value)
        {
            *m_value = t_traits::k_minimum_value;
        }
        else
        {
            *m_value += t_traits::k_large_increment;
        }
    }

    virtual void notify_left(void)
    {
        if (t_traits::k_minimum_value + t_traits::k_increment > *m_value)
        {
            *m_value = t_traits::k_maximum_value;
        }
        else
        {
            *m_value -= t_traits::k_increment;
        }
    }

    virtual void notify_right(void)
    {
        if (t_traits::k_maximum_value - t_traits::k_increment < *m_value)
        {
            *m_value = t_traits::k_minimum_value;
        }
        else
        {
            *m_value += t_traits::k_increment;
        }
    }

protected:
    virtual void to_string(char * buffer, long buffer_size)
    {
        t_traits::to_string(buffer, buffer_size, *m_value);
    }

private:
    friend class c_debug_menu_item_type_sandbox_megalo_label;
    t_type * m_value;
};

template<typename t_enum>
class c_debug_menu_item_type_enum :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_type_enum(c_debug_menu * menu, char const * name, t_enum * value, bool active) :
        c_debug_menu_item_type(menu, name, false, active)
    {
        m_value = value;
    }

    virtual void notify_left(void)
    {
        long value = *m_value - 1;
        if (value < t_enum::k_enum_min_value)
        {
            value = t_enum::k_enum_max_value_plus_one - 1;
        }
        m_value->set_raw_value(value);
    }

    virtual void notify_right(void)
    {
        long value = *m_value + 1;
        if (value == t_enum::k_enum_max_value_plus_one)
        {
            value = t_enum::k_enum_min_value;
        }
        m_value->set_raw_value(value);
    }

protected:
    virtual void to_string(char * buffer, long buffer_size)
    {
        c_static_string<64> value_string = m_value->to_string();
        strncpy(buffer, value_string, buffer_size);
    }

private:
    t_enum * m_value;
};

class c_debug_menu_item_type_short :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_type_short(c_debug_menu * menu, char const * name, bool readonly, char const * variable, short minimum, short maximum, short increment);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    c_debug_menu_value_hs_global_external<short> m_value;
    short m_minimum;
    short m_maximum;
    short m_increment;
};

class c_debug_menu_item_type_long :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_type_long(c_debug_menu * menu, char const * name, bool readonly, char const * variable, long minimum, long maximum, long increment);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    c_debug_menu_value_hs_global_external<long> m_value;
    long m_minimum;
    long m_maximum;
    long m_increment;
};

class c_debug_menu_item_type_real :
    public c_debug_menu_item_type
{
public:
    c_debug_menu_item_type_real(c_debug_menu * menu, char const * name, bool readonly, char const * variable, float minimum, float maximum, float increment);
    virtual void notify_left(void);
    virtual void notify_right(void);

protected:
    virtual void to_string(char * buffer, long buffer_size);

private:
    c_debug_menu_value_hs_global_external<float> m_value;
    float m_minimum;
    float m_maximum;
    float m_increment;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_ITEM_TYPE_H__

