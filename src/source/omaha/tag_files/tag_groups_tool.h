#pragma once
#ifndef __TAG_GROUPS_TOOL_H__
#define __TAG_GROUPS_TOOL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block;
struct s_tag_data;

/* ---------- prototypes */

extern void tool_tag_block_resize_internal(s_tag_block * block, long element_count, char const * element_count_string, char const * file, long line);
extern long tool_tag_block_add_element_internal(s_tag_block * block, char const * file, long line);
extern void tool_duplicate_recursive_tag_block_elements_internal(s_tag_block const * source_block, s_tag_block * destination_block, char const * file, long line);
extern void tool_tag_data_resize_internal(s_tag_data * data, unsigned long size, char const * size_string, char const * file, long line);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUPS_TOOL_H__

