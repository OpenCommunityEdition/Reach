#pragma once
#ifndef __CUI_COMPONENT_DESCRIPTION_H__
#define __CUI_COMPONENT_DESCRIPTION_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component.h"

/* ---------- constants */

enum e_cui_component_type_flags
{
    _cui_component_type_flags_component_bit = 0,
    _cui_component_type_flags_widget_bit = 1,
    _cui_component_type_flags_bit_2 = 2,
    _cui_component_type_flags_bit_3 = 3,
    _cui_component_type_flags_container_bit = 4,
    _cui_component_type_flags_bit_5 = 5,
    _cui_component_type_flags_replicator_bit = 6,
};

/* ---------- definitions */

struct s_cui_component_description
{
    void * vtable_or_base;
    long name;
    long category;
    c_cui_component * (*create_func)(void);
    c_cui_component * (*clone_func)(c_cui_component const *);
    void (*destroy_func)(c_cui_component *);
};

template<typename t_class>
class c_cui_class_component_description
{
public:
    static s_cui_component_description const * get(void);

private:
    static s_cui_component_description const g_instance;
};

template<typename t_target>
struct s_cui_dynamic_cast;

template<typename t_class>
struct s_cui_dynamic_cast<t_class *>
{
    static t_class * cast(c_cui_component * component)
    {
        t_class * result = 0;
        if (component != 0 && cui_component_is_type(component, c_cui_class_component_description<t_class>::get()->name))
        {
            result = static_cast<t_class *>(component);
        }
        return result;
    }
};

template<typename t_class>
struct s_cui_dynamic_cast<t_class const *>
{
    static t_class const * cast(c_cui_component const * component)
    {
        t_class const * result = 0;
        if (component != 0 && cui_component_is_type(component, c_cui_class_component_description<t_class>::get()->name))
        {
            result = static_cast<t_class const *>(component);
        }
        return result;
    }
};

/* ---------- prototypes */

template<typename t_target>
inline t_target cui_dynamic_cast(c_cui_component * component)
{
    return s_cui_dynamic_cast<t_target>::cast(component);
}

template<typename t_target>
inline t_target cui_dynamic_cast(c_cui_component const * component)
{
    return s_cui_dynamic_cast<t_target>::cast(component);
}

c_cui_component * cui_component_description_create_component(long type);
c_cui_component * cui_component_description_clone_component(c_cui_component const * component);
void cui_component_description_destroy_component(c_cui_component * component);

/* ---------- globals */

/* ---------- public code */


template<typename t_class>
s_cui_component_description const * c_cui_class_component_description<t_class>::get(void)
{
    return &g_instance;
}

template<typename t_component>
t_component * c_cui_component::get_first_child_of_type(void) const
{
    return static_cast<t_component *>(get_first_child_of_type(c_cui_class_component_description<t_component>::get()->name));
}

template<typename t_component>
t_component * c_cui_component::get_last_child_of_type(void) const
{
    return static_cast<t_component *>(get_last_child_of_type(c_cui_class_component_description<t_component>::get()->name));
}

template<typename t_component>
t_component * c_cui_component::get_next_child_of_type(c_cui_component const * child) const
{
    return static_cast<t_component *>(get_next_child_of_type(child, c_cui_class_component_description<t_component>::get()->name));
}

#endif // __CUI_COMPONENT_DESCRIPTION_H__

