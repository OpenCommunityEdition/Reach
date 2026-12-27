#pragma once
#ifndef __SCENARIO_PLACEMENT_H__
#define __SCENARIO_PLACEMENT_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"
#include "omaha\objects\object_types.h"

/* ---------- constants */

enum e_object_name_placement_type
{
    _object_name_placement_none = -1,
    _object_name_placement_object = 0,
    _object_name_placement_sky = 1,
};

/* ---------- definitions */

struct scenario;
struct s_scenario_object;
struct s_tag_block;
struct s_tag_reference;

struct s_object_name_placement
{
    e_object_name_placement_type type;
    e_object_type object_type;
    long placement_index;
};

class c_scenario_object_placement_iterator
{
public:
    c_scenario_object_placement_iterator(long scenario_tag_index);
    bool valid(void) const;
    void next(void);
    e_object_type get_placement_object_type(void) const;
    long get_placement_index(void) const;
    s_tag_block * get_palette_block(void) const;
    s_scenario_object const * get_placement(void) const;
    s_scenario_object * get_mutable_placement(void);
    s_tag_reference const * get_placement_definition(void) const;

private:
    void reset_object_type(e_object_type object_type);
    s_tag_block const * get_placement_block(void) const;

    long m_scenario_tag_index;
    scenario * m_scenario;
    e_object_type m_object_type;
    long m_placement_index;
    object_type_definition * m_object_type_definition;
};

class c_scenario_object_placement_hierarchy
{
public:
    c_scenario_object_placement_hierarchy(long scenario_tag_index);
    c_object_identifier const * get_scenario_object_ultimate_parent_identifier(s_scenario_object const * scenario_object) const;
    c_object_identifier const * get_object_identifier_from_name_placement(s_object_name_placement const * name_placement) const;
    s_object_name_placement const * get_scenario_object_immediate_parent(s_scenario_object const * scenario_object) const;
    s_object_name_placement const * get_object_name_immediate_parent(s_object_name_placement const * name_placement) const;
    long get_object_name_definition_index(s_object_name_placement const * name_placement) const;

private:
    void set_object_name_placement(long name_index, e_object_type object_type, long placement_index);
    void set_sky_name_placement(long name_index, long sky_index);
    static bool name_placement_is_null(s_object_name_placement const * name_placement);
    scenario * get_scenario(void) const;

    long m_scenario_tag_index;
    c_static_sized_dynamic_array<s_object_name_placement, 2048> m_name_placements;
    c_static_sized_dynamic_array<c_object_identifier, 32> m_sky_identifiers;
};

/* ---------- prototypes */

extern c_static_string<256> describe_name_placement(long scenario_tag_index, s_object_name_placement const * name_placement);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_PLACEMENT_H__

