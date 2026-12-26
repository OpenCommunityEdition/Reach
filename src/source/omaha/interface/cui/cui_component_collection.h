#pragma once
#ifndef __CUI_COMPONENT_COLLECTION_H__
#define __CUI_COMPONENT_COLLECTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;
struct s_cui_component_screen_definition;

/* ---------- prototypes */

c_cui_component ** cui_component_collection_find_by_id(c_cui_component ** first, c_cui_component ** last, s_cui_component_screen_definition const * screen_definition, long id);
void cui_component_collection_sort_by_id(c_cui_component ** first, c_cui_component ** last);
void cui_component_collection_sort_by_binding_scope(c_cui_component ** first, c_cui_component ** last);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_COMPONENT_COLLECTION_H__

