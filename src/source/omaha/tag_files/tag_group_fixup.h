#pragma once
#ifndef __TAG_GROUP_FIXUP_H__
#define __TAG_GROUP_FIXUP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block;
struct s_tag_block_definition;
class c_tag_allocator;
class c_tag_resource_persist_reader;

struct s_tag_fixup_context
{
    c_tag_allocator * allocator;
    c_tag_resource_persist_reader * resource_reader;
    bool needs_byteswapping;
};

class c_tag_group_fixupper
{
public:
    virtual bool fixup_tag(s_tag_block * source_block, s_tag_block * destination_block, s_tag_fixup_context const * context) = 0;
    virtual s_tag_block_definition const * get_source_block_definition(void) = 0;
    virtual s_tag_block_definition const * get_destination_block_definition(void) = 0;
    virtual bool xsynced_resources_still_valid(void) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_FIXUP_H__

