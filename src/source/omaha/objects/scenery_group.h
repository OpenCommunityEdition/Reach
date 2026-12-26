#pragma once
#ifndef __SCENERY_GROUP_H__
#define __SCENERY_GROUP_H__

/* ---------- headers */

#include "omaha\objects\object_definitions.h"

/* ---------- constants */

enum
{
    SCENERY_DEFINITION_TAG = 'scen',
};

enum e_pathfinding_policy_old
{
    _pathfinding_policy_old_dynamic = 0,
    _pathfinding_policy_old_cut_out,
    _pathfinding_policy_old_static,
    _pathfinding_policy_old_none,
    k_pathfinding_policy_old_count,
};

enum e_pathfinding_policy
{
    _pathfinding_policy_cut_out = 0,
    _pathfinding_policy_static,
    _pathfinding_policy_dynamic,
    _pathfinding_policy_none,
    k_pathfinding_policy_count,
};

enum e_lightmapping_policy_old
{
    _lightmapping_policy_old_dynamic = 0,
    _lightmapping_policy_old_per_vertex,
    k_lightmapping_policy_old_count,
};

enum e_lightmapping_policy
{
    _lightmapping_policy_per_vertex = 0,
    _lightmapping_policy_per_pixel,
    _lightmapping_policy_dynamic,
    k_lightmapping_policy_count,
};

/* ---------- definitions */

struct s_scenery_definition_fields
{
    short pathfinding_policy;
    unsigned short flags;
    short lightmapping_policy;
    unsigned char m_pad_06[2];
};

// Scenery conversions copy the full object block, including its undecoded tail.
struct s_scenery_object_definition : object_definition
{
    unsigned char m_pad_15C[0x178 - sizeof(object_definition)];
};

struct s_scenery_definition
{
    s_scenery_object_definition object;
    s_scenery_definition_fields scenery;
};

/* ---------- prototypes */

extern void handle_missing_scenery(unsigned long group_tag, char const * name, unsigned long parent_group_tag, unsigned long stream_name, char const * parent_name, long * tag_index);
extern bool scenery_postprocess(long tag_index, bool for_editor);
extern void scenery_definition_fixup(long tag_index);
extern bool scenery_conversion_func_v1_v3(
    unsigned long group_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements);
extern bool scenery_conversion_func_v2_v3(
    unsigned long group_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements);

/* ---------- globals */

extern struct s_tag_group scenery_group;

/* ---------- public code */

#endif // __SCENERY_GROUP_H__

