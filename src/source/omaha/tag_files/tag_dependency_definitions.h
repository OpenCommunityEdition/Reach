#pragma once
#ifndef __TAG_DEPENDENCY_DEFINITIONS_H__
#define __TAG_DEPENDENCY_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_tag_dependency_list_stream_tag = 'want',
};

/* ---------- definitions */

struct s_tag_reference_definition;

struct s_tag_dependency_definition
{
    s_tag_reference reference;
    unsigned long reference_flags;
};

struct s_tag_dependency_list_definition
{
    s_tag_block dependencies;
};

/* ---------- prototypes */

extern bool build_tag_dependency_list_from_tag(s_tag_block const * tag_root_block, s_tag_block * out_dependency_list_block);
extern bool add_tag_dependencies_from_block(s_tag_block const * block, s_tag_dependency_list_definition * out_dependency_list);
extern bool add_single_tag_dependency(s_tag_reference const * reference, s_tag_reference_definition const * reference_definition, s_tag_dependency_list_definition * out_dependency_list);
extern s_tag_block * tag_try_and_get_tag_dependency_list(long tag_index);
extern s_tag_block * tag_get_or_create_tag_dependency_list(long tag_index);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_DEPENDENCY_DEFINITIONS_H__

