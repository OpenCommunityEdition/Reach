#pragma once
#ifndef __MEGALOGAMENGINE_STRING_ID_TABLE_H__
#define __MEGALOGAMENGINE_STRING_ID_TABLE_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
/* ---------- constants */

/* ---------- definitions */

template<typename t_type> struct array_template;

struct s_megalo_string_id_table_definition
{
    s_tag_block string_ids;
};

/* ---------- prototypes */

extern long megalo_string_id_table_get_count(void);
extern long megalo_string_id_table_get_string_id(long string_id_table_index);
extern s_megalo_string_id_table_definition const * try_and_get_global_megalo_string_id_table(void);
extern void megalo_string_id_table_add_to_list(array_template<long> * list);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_STRING_ID_TABLE_H__

