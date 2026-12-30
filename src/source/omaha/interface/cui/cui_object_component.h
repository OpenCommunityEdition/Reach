#pragma once
#ifndef __CUI_OBJECT_COMPONENT_H__
#define __CUI_OBJECT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_object_property_table;

struct s_cui_object_property_table_entry
{
    struct s_description
    {
        long name;
        e_cui_property_type type;
        unsigned long flags;
        void * enum_table;
    } description;
    long (*get_element_count_func)(void const *);
    bool (*get_func)(void const *, long, s_cui_property_value *);
    bool (*set_func)(void *, long, s_cui_property_value const *);
};

class c_cui_object_property_table
{
public:
    c_cui_object_property_table(
        c_cui_object_property_table * parent,
        s_cui_object_property_table_entry * entries,
        long entry_count);
    c_cui_object_property_table(
        s_cui_object_property_table_entry * entries,
        long entry_count);

    void initialize(void);
    long get_entry_count(void) const;
    s_cui_object_property_table_entry const * find_entry(long name, long * out_index) const;
    s_cui_object_property_table_entry const * get_entry(long index) const;

private:
    c_cui_object_property_table * m_parent;
    s_cui_object_property_table_entry * m_entries;
    long m_entry_count;
    bool m_initialized;
};

template<typename t_component>
class c_cui_class_property_table
{
public:
    static c_cui_object_property_table * get_instance(void)
    {
        return &g_instance;
    }

private:
    static c_cui_object_property_table g_instance;
};

class c_cui_object_component :
    public c_cui_component
{
public:
    c_cui_object_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    virtual ~c_cui_object_component();

protected:
    c_cui_object_component(c_cui_object_component const & other);

    virtual long do_get_property_count() const;
    virtual long do_get_property_index(long property_id) const;
    virtual bool do_get_property_description(long property_index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long property_index) const;
    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value);

    c_cui_object_property_table * m_property_table;
};

/* ---------- prototypes */

extern void cui_property_value_set_component_ptr(s_cui_property_value * value, c_cui_component * component);

template<typename t_component, bool (t_component::*t_get_property)(long, s_cui_property_value *) const>
bool cui_object_component_get_property(void const * component, long element_index, s_cui_property_value * value)
{
    t_component const * object = static_cast<t_component const *>(component);
    return (object->*t_get_property)(element_index, value);
}

template<typename t_component, bool (t_component::*t_set_property)(long, s_cui_property_value const *)>
bool cui_object_component_set_property(void * component, long element_index, s_cui_property_value const * value)
{
    t_component * object = static_cast<t_component *>(component);
    return (object->*t_set_property)(element_index, value);
}

template<typename t_object, typename t_value, t_value (t_object::*t_getter)(void) const>
bool cui_get_scalar_property_by_return_value(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    cui_property_value_set(out_value, (typed_object->*t_getter)());
    return true;
}

template<typename t_object, typename t_value, void (t_object::*t_setter)(t_value const &)>
bool cui_set_scalar_property_by_const_reference(void * object, long element_index, s_cui_property_value const * value)
{
    t_object * typed_object = static_cast<t_object *>(object);
    t_value typed_value;
    bool result = false;
    if (cui_property_value_get(value, &typed_value))
    {
        (typed_object->*t_setter)(typed_value);
        result = true;
    }
    return result;
}

template<typename t_object, typename t_value, bool (t_object::*t_setter)(t_value const &)>
bool cui_try_set_scalar_property_by_const_reference(void * object, long element_index, s_cui_property_value const * value)
{
    t_object * typed_object = static_cast<t_object *>(object);
    bool result = false;
    t_value typed_value;
    if (cui_property_value_get(value, &typed_value))
    {
        result = (typed_object->*t_setter)(typed_value);
    }
    return result;
}

template<typename t_object, typename t_value, void (t_object::*t_setter)(t_value)>
bool cui_set_scalar_property_by_value(void * object, long element_index, s_cui_property_value const * value)
{
    t_object * typed_object = static_cast<t_object *>(object);
    t_value typed_value;
    bool result = false;
    if (cui_property_value_get(value, &typed_value))
    {
        (typed_object->*t_setter)(typed_value);
        result = true;
    }
    return result;
}

template<typename t_object, typename t_value, bool (t_object::*t_getter)(t_value *) const>
bool cui_try_get_scalar_property_by_out_pointer(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    t_value typed_value;
    bool result = false;
    if ((typed_object->*t_getter)(&typed_value))
    {
        cui_property_value_set(out_value, typed_value);
        result = true;
    }
    return result;
}

template<typename t_object, typename t_value, void (t_object::*t_getter)(t_value *) const>
bool cui_get_scalar_property_by_out_pointer(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    t_value typed_value;
    (typed_object->*t_getter)(&typed_value);
    cui_property_value_set(out_value, typed_value);
    return true;
}

template<typename t_object, long (t_object::*t_get_element_count)(void) const>
long cui_object_component_get_property_element_count(void const * object)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    return (typed_object->*t_get_element_count)();
}

template<typename t_object, typename t_value, long (t_object::*t_get_element_count)(void) const, t_value (t_object::*t_getter)(long) const>
bool cui_get_array_property_element_by_return_value(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    long element_count = (typed_object->*t_get_element_count)();
    bool result = false;
    if (element_index >= 0 && element_index < element_count)
    {
        cui_property_value_set(out_value, (typed_object->*t_getter)(element_index));
        result = true;
    }
    return result;
}

template<typename t_object, typename t_value, long (t_object::*t_get_element_count)(void) const, bool (t_object::*t_getter)(long, t_value *) const>
bool cui_try_get_array_property_element_by_out_pointer(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    long element_count = (typed_object->*t_get_element_count)();
    bool result = false;
    if (element_index >= 0 && element_index < element_count)
    {
        t_value typed_value;
        if ((typed_object->*t_getter)(element_index, &typed_value))
        {
            cui_property_value_set(out_value, typed_value);
            result = true;
        }
    }
    return result;
}

template<typename t_object, typename t_value, long (t_object::*t_get_element_count)(void) const, bool (t_object::*t_getter)(long, t_value &) const>
bool cui_try_get_array_property_element_by_out_reference(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    long element_count = (typed_object->*t_get_element_count)();
    bool result = false;
    if (element_index >= 0 && element_index < element_count)
    {
        t_value typed_value;
        if ((typed_object->*t_getter)(element_index, typed_value))
        {
            cui_property_value_set(out_value, typed_value);
            result = true;
        }
    }
    return result;
}

template<typename t_component, typename t_value, bool (t_component::*t_setter)(t_value const *)>
bool cui_try_set_scalar_property_by_const_pointer(void * object, long element_index, s_cui_property_value const * value)
{
    t_component * typed_object = static_cast<t_component *>(object);
    bool result = false;
    t_value new_value;
    if (cui_property_value_get(value, &new_value))
    {
        result = (typed_object->*t_setter)(&new_value);
    }
    return result;
}

template<typename t_component, typename t_value, void (t_component::*t_setter)(t_value const *)>
bool cui_set_scalar_property_by_const_pointer(void * object, long element_index, s_cui_property_value const * value)
{
    t_component * typed_object = static_cast<t_component *>(object);
    bool result = false;
    t_value new_value;
    if (cui_property_value_get(value, &new_value))
    {
        (typed_object->*t_setter)(&new_value);
        result = true;
    }
    return result;
}


template<typename t_component, typename t_value, bool (t_component::*t_setter)(t_value)>
bool cui_try_set_scalar_property_by_value(void * object, long element_index, s_cui_property_value const * value)
{
    t_component * typed_object = static_cast<t_component *>(object);
    t_value new_value;
    bool result = false;
    if (cui_property_value_get(value, &new_value))
    {
        result = (typed_object->*t_setter)(new_value);
    }
    return result;
}

template<typename t_object, typename t_value, bool (t_object::*t_getter)(t_value &) const>
bool cui_try_get_scalar_property_by_out_reference(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    t_value typed_value;
    bool result = false;
    if ((typed_object->*t_getter)(typed_value))
    {
        cui_property_value_set(out_value, typed_value);
        result = true;
    }
    return result;
}

template<typename t_object, typename t_value, long (t_object::*t_get_element_count)(void) const, void (t_object::*t_getter)(long, t_value *) const>
bool cui_get_array_property_element_by_out_pointer(void const * object, long element_index, s_cui_property_value * out_value)
{
    t_object const * typed_object = static_cast<t_object const *>(object);
    long element_count = (typed_object->*t_get_element_count)();
    bool result = false;
    if (element_index >= 0 && element_index < element_count)
    {
        t_value typed_value;
        (typed_object->*t_getter)(element_index, &typed_value);
        cui_property_value_set(out_value, typed_value);
        result = true;
    }
    return result;
}


template<typename t_object, typename t_value, long (t_object::*t_get_element_count)(void) const, void (t_object::*t_setter)(long, t_value)>
bool cui_set_array_property_element_by_value(void * object, long element_index, s_cui_property_value const * value)
{
    t_object * typed_object = static_cast<t_object *>(object);
    long element_count = (typed_object->*t_get_element_count)();
    bool result = false;
    if (element_index >= 0 && element_index < element_count)
    {
        t_value typed_value;
        if (cui_property_value_get(value, &typed_value))
        {
            (typed_object->*t_setter)(element_index, typed_value);
            result = true;
        }
    }
    return result;
}

template<typename t_object, typename t_value, long (t_object::*t_get_element_count)(void) const, bool (t_object::*t_setter)(long, t_value)>
bool cui_try_set_array_property_element_by_value(void * object, long element_index, s_cui_property_value const * value)
{
    t_object * typed_object = static_cast<t_object *>(object);
    long element_count = (typed_object->*t_get_element_count)();
    bool result = false;
    if (element_index >= 0 && element_index < element_count)
    {
        t_value typed_value;
        if (cui_property_value_get(value, &typed_value))
        {
            result = (typed_object->*t_setter)(element_index, typed_value);
        }
    }
    return result;
}

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_OBJECT_COMPONENT_H__

