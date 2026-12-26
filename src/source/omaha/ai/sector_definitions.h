#pragma once
#ifndef __SECTOR_DEFINITIONS_H__
#define __SECTOR_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_field;
struct s_tag_block_definition;
struct s_tag_block_resolve_custom_result;

/* ---------- prototypes */

extern bool custom_jump_seam_block_search(
    long tag_index,
    s_tag_field const *field,
    void const *struct_address,
    void const *value_address,
    __int64 field_locator_offset,
    s_tag_block_resolve_custom_result *out_resolve_result);

extern bool custom_jump_seam_block_matches(
    s_tag_field const *field,
    s_tag_block_definition const *block_definition);

/* ---------- globals */

/* ---------- public code */

#endif // __SECTOR_DEFINITIONS_H__

