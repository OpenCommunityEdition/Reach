#pragma once
#ifndef __SCENARIO_DESIGNER_ZONES_DEFINITIONS_H__
#define __SCENARIO_DESIGNER_ZONES_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\scenario\scenario_zone_sets.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum e_scenario_designer_zone_palette_type
{
    _scenario_designer_zone_palette_biped,
    _scenario_designer_zone_palette_vehicle,
    _scenario_designer_zone_palette_weapon,
    _scenario_designer_zone_palette_equipment,
    _scenario_designer_zone_palette_scenery,
    _scenario_designer_zone_palette_machine,
    _scenario_designer_zone_palette_terminal,
    _scenario_designer_zone_palette_control,
    _scenario_designer_zone_palette_sound_scenery,
    _scenario_designer_zone_palette_crate,
    _scenario_designer_zone_palette_creature,
    _scenario_designer_zone_palette_giant,
    _scenario_designer_zone_palette_effect_scenery,
    _scenario_designer_zone_palette_character,
    _scenario_designer_zone_palette_budget_reference,
    k_scenario_designer_zone_palette_count
};

/* ---------- definitions */

struct s_scenario_designer_zone_descriptor
{
    long zone_block_offset;
    long palette_offset;
    long element_size;
    long reference_offset;
};

struct s_scenario_unattached_designer_zone_flags
{
    s_static_array<c_big_flags_typed_no_init<long, 256>, k_scenario_designer_zone_palette_count> palettes;
};

template<typename t_type>
class c_output_stream
{
public:
    virtual bool can_consume(long count) const = 0;
    virtual void consume(t_type const & element) = 0;
};

template<typename t_type> class c_basic_buffer;
struct s_tag_struct_definition;
class c_tag_allocator;

class c_scenario_designer_zone_machine_palette_index_vtable
{
public:
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(
        c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
        c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
        c_tag_allocator * allocator, bool source_from_disk);
};

/* ---------- prototypes */

extern long scenario_block_get_designer_zone_palette_type(long scenario_index, s_tag_block const * block);
extern s_tag_block * scenario_get_designer_zone_palette(long scenario_index, e_scenario_designer_zone_palette_type palette_type);
extern void scenario_designer_zones_remap_merged_palette(long scenario_index, e_scenario_designer_zone_palette_type palette_type, s_tag_block const * old_palette);
extern long scenario_designer_zone_get_palette_entries_count(s_scenario_designer_zone const * designer_zone, e_scenario_designer_zone_palette_type palette_type);
extern s_tag_reference const * scenario_designer_zone_get_palette_entry_reference(long scenario_index, s_scenario_designer_zone const * designer_zone, e_scenario_designer_zone_palette_type palette_type, long entry_index);
extern s_tag_reference const * scenario_designer_zone_get_palette_entry_reference(long scenario_index, e_scenario_designer_zone_palette_type palette_type, long entry_index);
extern void scenario_get_designer_zone_blocks(long scenario_index, c_output_stream<s_tag_block const *> * output);
extern void scenario_get_unattached_designer_zone_flags(long scenario_index, s_scenario_unattached_designer_zone_flags * out_unattached_flags);
extern bool scenario_block_is_designer_zone_block(long scenario_index, s_tag_block const * block);
extern long tag_block_find_element(s_tag_block const * source, s_tag_block const * destination, long index, bool (*compare)(void *, void *));

/* ---------- globals */

extern s_tag_block_definition scenario_biped_palette_block;

/* ---------- public code */

#endif // __SCENARIO_DESIGNER_ZONES_DEFINITIONS_H__

