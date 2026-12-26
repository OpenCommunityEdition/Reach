#pragma once
#ifndef __CUI_COMPONENT_COLLECTION_H__
#define __CUI_COMPONENT_COLLECTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;
struct s_cui_component_screen_definition;

struct s_cui_component_collection_id_key
{
    s_cui_component_screen_definition const * screen_definition;
    long name;
};

struct s_compare_component_ptr_search_by_id_with_screen_definition
{
    static long compare(s_cui_component_collection_id_key const & key, c_cui_component const * const * element);
};

struct s_compare_component_ptr_search_by_id
{
    static long compare(s_cui_component_collection_id_key const & key, c_cui_component const * const * element);
};

/* ---------- prototypes */

c_cui_component ** cui_component_collection_find_by_id(c_cui_component ** first, c_cui_component ** last, s_cui_component_screen_definition const * screen_definition, long id);
c_cui_component * const * cui_component_collection_find_by_id(c_cui_component * const * first, c_cui_component * const * last, s_cui_component_screen_definition const * screen_definition, long name);
c_cui_component * const * cui_component_collection_find_by_name(c_cui_component * const * first, c_cui_component * const * last, long name);
c_cui_component ** cui_component_collection_find_by_name(c_cui_component ** first, c_cui_component ** last, long name);
void cui_component_collection_sort_by_id(c_cui_component ** first, c_cui_component ** last);
void cui_component_collection_sort_by_binding_scope(c_cui_component ** first, c_cui_component ** last);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_COMPONENT_COLLECTION_H__

