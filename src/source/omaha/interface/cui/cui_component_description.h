#pragma once
#ifndef __CUI_COMPONENT_DESCRIPTION_H__
#define __CUI_COMPONENT_DESCRIPTION_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component.h"

/* ---------- constants */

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
void cui_component_description_destroy_component(c_cui_component * component);

/* ---------- globals */

/* ---------- public code */


template<typename t_class>
s_cui_component_description const * c_cui_class_component_description<t_class>::get(void)
{
    return &g_instance;
}

#endif // __CUI_COMPONENT_DESCRIPTION_H__

