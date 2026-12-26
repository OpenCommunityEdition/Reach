#pragma once
#ifndef __DEATH_PROGRAM_SELECTION_DEFINITIONS_H__
#define __DEATH_PROGRAM_SELECTION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\objects\damage.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    DEATH_PROGRAM_SELECTOR_TAG = 'bdpd',
};

/* ---------- definitions */

struct s_death_program_selector_velocity_gate
{
    float minimum_velocity;
    long death_program;
    float death_program_scale;
    c_old_string_id death_animation_stance;
};

struct s_death_program_selector_damage_type
{
    e_damage_reporting_type damage_reporting_type;
    s_tag_block velocity_gates;
};

struct s_death_program_selector_special
{
    e_object_damage_aftermath_special_damage_type special_damage_type;
    s_tag_block damage_types;
};

struct s_death_program_selector
{
    s_tag_reference parent;
    s_tag_block special_types;
};

template<typename t_element>
struct s_death_program_selector_iterator
{
public:
    void begin(s_tag_block const * block, long filter);
    bool next(void);
    t_element const * current(void);

private:
    bool matches_filter(void);
    bool increment_filter(void);

    s_tag_block const * m_block;
    long m_index;
    long m_filter;
};

/* ---------- prototypes */

extern s_death_program_selector_velocity_gate * biped_dead_find_death_program(
    long biped_index,
    e_object_damage_aftermath_special_damage_type * out_special_damage_type,
    e_damage_reporting_type * out_damage_reporting_type);

/* ---------- globals */

struct s_tag_reference_definition;
struct s_tag_group_legacy_vtable;
struct s_tag_group_stream_definition;
struct s_tag_group_sync_definition;
class c_legacy_tag_group_vtable_shim;

extern char const * g_global_death_program_result_enum_strings[];
extern s_string_list_definition death_program_result_enum;
extern s_tag_reference_definition death_program_selector_reference;
extern s_tag_block_definition death_program_selector_block;
extern s_tag_group death_program_selector_group;
extern s_tag_group_legacy_vtable legacy_death_program_selector_vtable;
extern s_tag_group_stream_definition legacy_death_program_selector_stream_definition;
extern s_tag_group_sync_definition legacy_death_program_selector_xsync_declaration;
extern c_legacy_tag_group_vtable_shim legacy_death_program_selector_vtable_shim;

/* ---------- public code */

#endif // __DEATH_PROGRAM_SELECTION_DEFINITIONS_H__

