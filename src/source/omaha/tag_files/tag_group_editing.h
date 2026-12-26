#pragma once
#ifndef __TAG_GROUP_EDITING_H__
#define __TAG_GROUP_EDITING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern struct s_tag_block * tag_block_index_resolve_slow(long tag_index, struct s_tag_field const * field, void const * element, void const * address);

extern char const * tag_field_name_find_end(char const * name);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_EDITING_H__

