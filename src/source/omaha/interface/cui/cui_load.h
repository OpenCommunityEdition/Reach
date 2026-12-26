#ifndef __CUI_LOAD_H__
#define __CUI_LOAD_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_component.h"

#include "interfacelib\cui_property_description.h"

/* ---------- constants */

/* ---------- definitions */

enum e_cui_property_type;
class c_cui_screen_widget;
struct s_cui_component_screen_definition;
struct s_cui_component_definition;
struct s_cui_overlay_definition;
struct s_cui_property_definition;
struct s_cui_property_binding_definition;

struct s_cui_load_property_description : s_cui_property_description
{
    e_cui_property_type type;
    long property_data[2];
};

class c_cui_load_error
{
public:
    enum e_type
    {
        _type_none = -1,
        _type_component_collection_full,
        _type_create_component_failed,
        _type_child_missing,
        _type_parent_missing,
        _type_property_types_incompatible,
        _type_get_property_description_failed,
        _type_set_property_failed,
        _type_component_missing,
        _type_binding_source_component_missing,
        _type_binding_target_component_missing,
        _type_binding_sequence_full,
        k_type_count
    };

    c_cui_load_error();
    e_type get_type() const;
    void set_type(e_type type);
    long get_screen_tag_index() const;
    void set_screen_tag_index(long screen_tag_index);
    s_cui_component_screen_definition const * get_screen_definition() const;
    void set_screen_definition(s_cui_component_screen_definition const * screen_definition);
    s_cui_component_definition const * get_component_definition() const;
    void set_component_definition(s_cui_component_definition const * component_definition);
    s_cui_overlay_definition const * get_overlay_definition() const;
    void set_overlay_definition(s_cui_overlay_definition const * overlay_definition);
    s_cui_property_definition const * get_property_definition() const;
    void set_property_definition(s_cui_property_definition const * property_definition);
    s_cui_property_binding_definition const * get_property_binding_definition() const;
    void set_property_binding_definition(s_cui_property_binding_definition const * property_binding_definition);

private:
    e_type m_type;
    long m_screen_tag_index;
    s_cui_component_screen_definition const * m_screen_definition;
    s_cui_component_definition const * m_component_definition;
    s_cui_overlay_definition const * m_overlay_definition;
    s_cui_property_definition const * m_property_definition;
    s_cui_property_binding_definition const * m_property_binding_definition;
};

class c_cui_load_error_collection
{
public:
    c_cui_load_error_collection(c_cui_load_error * errors, unsigned int capacity);
    unsigned int get_count() const;
    c_cui_load_error * get(unsigned int index);
    bool add(c_cui_load_error::e_type type);
    bool add(c_cui_load_error::e_type type, s_cui_component_definition const * component_definition);
    bool add(c_cui_load_error::e_type type, s_cui_property_binding_definition const * property_binding_definition);

private:
    c_cui_load_error * m_errors;
    unsigned int m_capacity;
    unsigned int m_count;
};

class c_cui_load_error_scope
{
public:
    c_cui_load_error_scope(c_cui_load_error_collection * errors);

protected:
    c_cui_load_error_collection * m_errors;
    unsigned int m_first;
};

class c_cui_load_error_screen_scope :
    public c_cui_load_error_scope
{
public:
    c_cui_load_error_screen_scope(c_cui_load_error_collection * errors, long screen_tag_index, s_cui_component_screen_definition const * definition);
    ~c_cui_load_error_screen_scope();

private:
    long m_screen_tag_index;
    s_cui_component_screen_definition const * m_definition;
};

class c_cui_load_error_component_scope :
    public c_cui_load_error_scope
{
public:
    c_cui_load_error_component_scope(c_cui_load_error_collection * errors, s_cui_component_definition const * definition);
    ~c_cui_load_error_component_scope();

private:
    s_cui_component_definition const * m_definition;
};

class c_cui_load_error_overlay_scope :
    public c_cui_load_error_scope
{
public:
    c_cui_load_error_overlay_scope(c_cui_load_error_collection * errors, s_cui_overlay_definition const * definition);
    ~c_cui_load_error_overlay_scope();

private:
    s_cui_overlay_definition const * m_definition;
};

class c_cui_load_error_property_scope :
    public c_cui_load_error_scope
{
public:
    c_cui_load_error_property_scope(c_cui_load_error_collection * errors, s_cui_property_definition const * definition);
    ~c_cui_load_error_property_scope();

private:
    s_cui_property_definition const * m_definition;
};

/* ---------- prototypes */

void cui_load_set_screen_name_override_prefix(char const * prefix);
void cui_load_emit_error_events(c_cui_load_error_collection * errors);
c_cui_screen_widget * cui_load_screen_by_name(long name, long resolution, long theme);
c_cui_screen_widget * cui_load_screen_by_name(long name, long resolution, long theme, c_cui_load_error_collection * out_load_errors, e_cui_component_mode mode);
c_cui_screen_widget * cui_load_screen_by_tag_index(long tag_index, long resolution, long theme);
c_cui_screen_widget * cui_load_screen_by_tag_index(long tag_index, long resolution, long theme, c_cui_load_error_collection * out_load_errors, e_cui_component_mode mode);

extern void cui_property_value_set_bool(struct s_cui_property_value * value, bool bool_value);
extern void cui_property_value_set_long(struct s_cui_property_value * value, long long_value);
extern void cui_property_value_set_real(struct s_cui_property_value * value, float real_value);
extern void cui_property_value_set_argb_color(struct s_cui_property_value * value, union argb_color const * argb_color_value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_LOAD_H__

