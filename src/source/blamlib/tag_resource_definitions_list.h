#pragma once
#ifndef __TAG_RESOURCE_DEFINITIONS_LIST_H__
#define __TAG_RESOURCE_DEFINITIONS_LIST_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_resource_definition;
template<typename t_element> class c_wrapped_array;

/* ---------- prototypes */

c_wrapped_array<s_tag_resource_definition const *> tag_resources_get_definitions_global_list(void);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_DEFINITIONS_LIST_H__

