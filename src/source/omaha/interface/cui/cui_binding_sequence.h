#pragma once
#ifndef __CUI_BINDING_SEQUENCE_H__
#define __CUI_BINDING_SEQUENCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;
struct s_cui_component_screen_definition;

struct s_cui_property_binding_definition
{
    long data[4];
    long target_property_index;
};

struct s_cui_property_binding
{
    s_cui_property_binding_definition const * definition;
    c_cui_component * source_component;
    long source_property_index;
    long source_value;
    c_cui_component * target_component;
    void * target_property;
    long update_sequence;
    unsigned short flags;
    short reserved;
};

struct s_cui_property_binding_target_key
{
    s_cui_component_screen_definition const * screen_definition;
    long component_name;
    long target_property_index;
};

struct s_compare_property_binding_search_by_target
{
    static long compare(s_cui_property_binding_target_key const & key, s_cui_property_binding const * binding);
};

/* ---------- prototypes */

void cui_binding_sequence_sort_by_target(s_cui_property_binding * begin, s_cui_property_binding * end);
s_cui_property_binding const * cui_binding_sequence_find_by_target(
    s_cui_property_binding const * begin,
    s_cui_property_binding const * end,
    s_cui_component_screen_definition const * screen_definition,
    long component_name,
    long property_index,
    long * out_index);
s_cui_property_binding * cui_binding_sequence_find_by_target(
    s_cui_property_binding * begin,
    s_cui_property_binding * end,
    s_cui_component_screen_definition const * screen_definition,
    long component_name,
    long property_index,
    long * out_index);
void cui_binding_sequence_sort_by_update_sequence(s_cui_property_binding * begin, s_cui_property_binding * end);
void cui_binding_sequence_sort_by_scope(s_cui_property_binding * begin, s_cui_property_binding * end);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BINDING_SEQUENCE_H__
