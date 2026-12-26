#pragma once
#ifndef __MONOLITHIC_TAG_FILE_LAYOUT_REGISTRY_H__
#define __MONOLITHIC_TAG_FILE_LAYOUT_REGISTRY_H__

/* ---------- headers */

#include "omaha/memory/array.h"

/* ---------- constants */

/* ---------- definitions */

class c_allocation_interface;
class c_persist_stream;
class c_single_tag_file_layout_reader;
class c_single_tag_file_layout_writer;
class c_tag_group_dictionary;

class c_monolithic_tag_file_layout_registry
{
public:
    c_monolithic_tag_file_layout_registry(void);
    bool any_resources_potentially_invalidated(void);
    bool resources_still_valid(unsigned long group_tag);
    bool save(c_persist_stream * stream, c_tag_group_dictionary * dictionary, c_single_tag_file_layout_writer * layout_writer);
    bool load(c_persist_stream * stream, c_tag_group_dictionary * dictionary, c_single_tag_file_layout_reader * layout_reader, c_allocation_interface * allocator);

private:
    bool m_any_resources_potentially_invalidated;
    array_template<unsigned long> m_valid_resource_groups;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MONOLITHIC_TAG_FILE_LAYOUT_REGISTRY_H__

