#ifndef __CUI_COMPONENT_H__
#define __CUI_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

enum e_cui_component_mode
{
    _cui_component_mode_none = -1,
    _cui_component_mode_inactive,
    _cui_component_mode_initialized,
    _cui_component_mode_running,

    k_cui_component_mode_count
};

/* ---------- definitions */

struct s_cui_component_description;
struct s_cui_component_screen_definition;
struct s_cui_property_description;
struct s_cui_property_value;
class c_cui_binding_context;
class c_cui_component_context;
class c_cui_update_context;

class c_cui_component_context
{
public:
    unsigned long get_milliseconds(void) const;
    long get_resolution_name(void) const;
    long get_theme_name(void) const;

protected:
    unsigned long m_milliseconds;
    long m_resolution_name;
    long m_theme_name;
};

template<typename t_element> class c_cui_list;

class c_cui_component
{
public:
    friend class c_cui_list<c_cui_component>;

    c_cui_component(s_cui_component_description const * description);
    virtual ~c_cui_component();

    void initialize(c_cui_update_context * update_context);
    void pre_update(c_cui_update_context * update_context);
    void update(c_cui_update_context * update_context);
    long get_name() const;

    bool initialize_mode(e_cui_component_mode mode);
    e_cui_component_mode get_mode() const;
    bool is_initialized() const;

    void set_name(long name);
    s_cui_component_description const * get_description() const;
    s_cui_component_screen_definition const * get_screen_definition() const;
    void set_screen_definition(s_cui_component_screen_definition const * screen_definition);
    c_cui_component_context * get_context();
    void set_context(c_cui_component_context * component_context);
    unsigned long get_milliseconds() const;
    c_cui_binding_scope const * get_binding_scope() const;
    c_cui_binding_scope * get_binding_scope();

    c_cui_component * get_parent() const;
    void set_parent(c_cui_component * parent);
    c_cui_component * get_prev_sibling() const;
    c_cui_component * get_next_sibling() const;

    bool add_child(c_cui_component * child);
    bool remove_child(c_cui_component * child);
    long get_child_count() const;
    c_cui_component * get_first_child() const;
    c_cui_component * get_last_child() const;
    c_cui_component * get_prev_child(c_cui_component const * child) const;
    c_cui_component * get_next_child(c_cui_component const * child) const;
    c_cui_component * get_first_child_of_type(long type) const;
    template<typename t_component>
    t_component * get_first_child_of_type(void) const;
    template<typename t_component>
    t_component * get_last_child_of_type(void) const;
    c_cui_component * get_last_child_of_type(long type) const;
    c_cui_component * get_prev_child_of_type(c_cui_component const * child, long type) const;
    template<typename t_component>
    t_component * get_next_child_of_type(c_cui_component const * child) const;
    c_cui_component * get_next_child_of_type(c_cui_component const * child, long type) const;
    bool replicates_descendant(c_cui_component const * descendant) const;

    long get_property_count() const;
    long get_property_index(long property_id) const;
    bool get_property_description(long property_index, s_cui_property_description * description) const;
    long get_property_element_count(long property_index) const;
    bool get_property(long property_index, s_cui_property_value * value) const;
    bool get_property_element(long property_index, long element_index, s_cui_property_value * value) const;
    bool set_property(long property_index, s_cui_property_value const * value);

protected:
    c_cui_component(c_cui_component const & other);

    virtual bool do_add_child(c_cui_component * child);
    virtual bool do_insert_child(long index, c_cui_component * child);
    virtual bool do_remove_child(c_cui_component * child);
    virtual long do_get_child_count() const;
    virtual c_cui_component * do_get_first_child() const;
    virtual c_cui_component * do_get_last_child() const;
    virtual bool do_initialize_mode(e_cui_component_mode mode);
    virtual bool do_replicates_descendant(c_cui_component const * descendant) const;
    virtual long do_get_property_count() const = 0;
    virtual long do_get_property_index(long property_id) const = 0;
    virtual bool do_get_property_description(long property_index, s_cui_property_description * description) const = 0;
    virtual long do_get_property_element_count(long property_index) const = 0;
    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const = 0;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value) = 0;
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_pre_update(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    virtual c_cui_component * do_replicate() const;

    void initialize_children(c_cui_update_context * update_context);
    void pre_update_children(c_cui_update_context * update_context);

protected:
    s_cui_component_description const * m_description;
    long m_name;
    s_cui_component_screen_definition const * m_screen_definition;
    c_cui_component_context * m_component_context;
    c_enum<e_cui_component_mode, char, _cui_component_mode_none, k_cui_component_mode_count> m_mode;
    bool m_initialized;
    c_cui_component * m_parent;
    c_cui_component * m_prev_sibling;
    c_cui_component * m_next_sibling;
    c_cui_binding_scope m_binding_scope;
};

/* ---------- prototypes */

extern c_cui_component * cui_component_get_root(c_cui_component const * component);
extern c_cui_component * cui_component_get_ancestor_of_type(c_cui_component const * component, long type);
extern bool cui_component_is_type(c_cui_component const * component, long type_name);
extern bool cui_component_is_descendant(c_cui_component const * ancestor, c_cui_component const * descendant);
extern c_cui_component * cui_component_get_first_descendant_of_type(c_cui_component * component, long type);
extern c_cui_component * cui_component_get_first_filtered_descendant_of_type(c_cui_component * component, long type, bool (* filter)(c_cui_component const *));
extern c_cui_component * cui_component_get_first_descendant(c_cui_component const * component, long name);
extern c_cui_component * cui_component_replicate(c_cui_component const * component);
extern void cui_component_destroy(c_cui_component * component);
extern long cui_component_get_bound_element(c_cui_component const * component);
extern c_cui_binding_context * cui_component_get_binding_context(c_cui_component const * component);

template<typename t_component_type>
t_component_type cui_dynamic_cast(c_cui_component * component);

template<typename t_target_type>
struct s_cui_static_cast
{
    static t_target_type cast(c_cui_component * component);
};

template<typename t_target_type>
t_target_type cui_static_cast(c_cui_component * component);

template<typename t_component>
c_cui_component * cui_component_create(void)
{
    return new("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 552, _ui_allocation_marker) t_component();
}

template<typename t_component>
c_cui_component * cui_component_clone(c_cui_component const * source)
{
    return new("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 559, _ui_allocation_marker) t_component(*static_cast<t_component const *>(source));
}

/* ---------- globals */

/* ---------- public code */

inline void c_cui_component::set_parent(c_cui_component * parent)
{
    m_parent = parent;
}

inline bool c_cui_component::add_child(c_cui_component * child)
{
    assert_decomp(child, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 210);
    assert_decomp(!child->get_parent(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 211);
    return do_add_child(child);
}

inline c_cui_component * c_cui_component::get_last_child() const
{
    return do_get_last_child();
}

inline long c_cui_component::get_name() const
{
    return m_name;
}

inline c_cui_component * c_cui_component::get_first_child() const
{
    return do_get_first_child();
}

inline c_cui_component * c_cui_component::get_next_child(c_cui_component const * child) const
{
    assert_decomp(child, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 264);
    return child->get_next_sibling();
}

inline long c_cui_component::get_property_count() const
{
    return do_get_property_count();
}

inline long c_cui_component::get_property_index(long property_id) const
{
    return do_get_property_index(property_id);
}

inline bool c_cui_component::get_property_description(long property_index, s_cui_property_description * out_property_description) const
{
    assert_decomp(property_index >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 317);
    assert_decomp(out_property_description, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 318);
    return do_get_property_description(property_index, out_property_description);
}

inline long c_cui_component::get_property_element_count(long property_index) const
{
    assert_decomp(property_index >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 326);
    return do_get_property_element_count(property_index);
}

inline bool c_cui_component::get_property_element(long property_index, long element_index, s_cui_property_value * out_property_value) const
{
    assert_decomp(property_index >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 336);
    assert_decomp(element_index >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 337);
    assert_decomp(out_property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 338);
    return do_get_property(property_index, element_index, out_property_value);
}

inline c_cui_component * c_cui_component::get_prev_child(c_cui_component const * child) const
{
    assert_decomp(child, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 256);
    return child->get_prev_sibling();
}

#endif // __CUI_COMPONENT_H__
