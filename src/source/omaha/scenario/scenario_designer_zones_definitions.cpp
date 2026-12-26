#include "omaha\scenario\scenario_designer_zones_definitions.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_group_definitions.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_designer_zones_definitions.cpp"

/* ---------- globals */

c_tag_struct_vtable<c_null_tag_vtable> biped_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> vehicle_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> weapon_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> equipment_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> scenery_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_scenario_designer_zone_machine_palette_index_vtable> machine_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> terminal_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> control_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> sound_scenery_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> crate_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> creature_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> giant_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> effect_scenery_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> character_block_index_flags_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> budget_reference_block_index_flags_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const scenario_designer_zone_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const scenario_designer_zone_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim scenario_designer_zone_block_struct_definition_vtable_shim(
    &scenario_designer_zone_block_struct_definition_legacy_vtable,
    &scenario_designer_zone_block_struct_definition_manual_fixup);

// Offset of the zone's short-index block and the corresponding scenario palette.
static s_scenario_designer_zone_descriptor const k_biped_descriptor = { 8, 308, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_vehicle_descriptor = { 20, 332, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_weapon_descriptor = { 32, 380, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_equipment_descriptor = { 44, 356, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_scenery_descriptor = { 56, 284, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_machine_descriptor = { 68, 416, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_terminal_descriptor = { 80, 440, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_control_descriptor = { 92, 464, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_sound_scenery_descriptor = { 104, 488, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_crate_descriptor = { 116, 1568, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_creature_descriptor = { 128, 1632, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_giant_descriptor = { 140, 512, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_effect_scenery_descriptor = { 152, 536, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_character_descriptor = { 164, 1024, sizeof(s_tag_reference), 0 };
static s_scenario_designer_zone_descriptor const k_budget_reference_descriptor = { 176, 2044, sizeof(s_tag_reference), 0 };

s_scenario_designer_zone_descriptor const * k_designer_zone_descriptors_raw[k_scenario_designer_zone_palette_count] =
{
    &k_biped_descriptor,
    &k_vehicle_descriptor,
    &k_weapon_descriptor,
    &k_equipment_descriptor,
    &k_scenery_descriptor,
    &k_machine_descriptor,
    &k_terminal_descriptor,
    &k_control_descriptor,
    &k_sound_scenery_descriptor,
    &k_crate_descriptor,
    &k_creature_descriptor,
    &k_giant_descriptor,
    &k_effect_scenery_descriptor,
    &k_character_descriptor,
    &k_budget_reference_descriptor,
};
static c_wrapped_array<s_scenario_designer_zone_descriptor const *> const k_designer_zone_descriptors(k_designer_zone_descriptors_raw);

c_tag_struct_vtable<c_null_tag_vtable> old_broken_designer_zone_machine_palette_index_struct_struct_vtable;

// The original machine index field mistakenly targeted the biped palette.
static s_tag_field const old_broken_designer_zone_machine_palette_index_fields[] =
{
    { _field_short_block_index, "palette index", &scenario_biped_palette_block },
    { _field_terminator },
};

static s_tag_struct_definition old_broken_designer_zone_machine_palette_index_struct =
{
    "old_broken_designer_zone_machine_palette_index_struct",
    "old_broken_designer_zone_machine_palette_index_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 324,
    { { 0x6DB70476, 0xC3DF4107, 0xB5486259, 0x9E2DA19D } },
    old_broken_designer_zone_machine_palette_index_fields,
    sizeof(short), "sizeof(short)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false,
    &old_broken_designer_zone_machine_palette_index_struct_struct_vtable
};

/* ---------- public code */

long scenario_block_get_designer_zone_palette_type(long scenario_index, s_tag_block const * block)
{
    long found = NONE;
    for (long type_index = 0; type_index < k_scenario_designer_zone_palette_count; ++type_index)
    {
        if (block == scenario_get_designer_zone_palette(scenario_index, static_cast<e_scenario_designer_zone_palette_type>(type_index)))
        {
            found = type_index;
            break;
        }
    }
    return found;
}

s_tag_block * scenario_get_designer_zone_palette(long scenario_index, e_scenario_designer_zone_palette_type palette_type)
{
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[palette_type];
    s_tag_block * block = reinterpret_cast<s_tag_block *>(reinterpret_cast<char *>(scenario) + definition->palette_offset);
    return block;
}

void scenario_designer_zones_remap_merged_palette(long scenario_index, e_scenario_designer_zone_palette_type palette_type, s_tag_block const * old_palette)
{
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    s_tag_block * target = scenario_get_designer_zone_palette(scenario_index, palette_type);
    for (long zone_index = 0; zone_index < scenario->designer_zones.count; ++zone_index)
    {
        s_scenario_designer_zone * data = static_cast<s_scenario_designer_zone *>(
            tag_block_get_element_with_size(&scenario->designer_zones, zone_index, sizeof(s_scenario_designer_zone)));
        s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[palette_type];
        s_tag_block * block = reinterpret_cast<s_tag_block *>(reinterpret_cast<char *>(data) + definition->zone_block_offset);
        for (long element_index = 0; element_index < block->count; ++element_index)
        {
            long old_index = *static_cast<short *>(tag_block_get_element_with_size(block, element_index, sizeof(short)));
            if (old_index != NONE)
            {
                long new_index = tag_block_find_element(old_palette, target, old_index, NULL);
                *static_cast<short *>(tag_block_get_element_with_size(block, element_index, sizeof(short))) = static_cast<short>(new_index);
            }
        }
    }
}

long scenario_designer_zone_get_palette_entries_count(s_scenario_designer_zone const * designer_zone, e_scenario_designer_zone_palette_type palette_type)
{
    assert_tag_debug_untracked_jul_11_2011(193, designer_zone);
    s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[palette_type];
    long count = reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(designer_zone) + definition->zone_block_offset)->count;
    return count;
}

s_tag_reference const * scenario_designer_zone_get_palette_entry_reference(
    long scenario_index, s_scenario_designer_zone const * designer_zone, e_scenario_designer_zone_palette_type palette_type, long entry_index)
{
    s_tag_reference const * reference = NULL;
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[palette_type];
    s_tag_block const * block = reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(designer_zone) + definition->zone_block_offset);
    s_tag_block * data = reinterpret_cast<s_tag_block *>(reinterpret_cast<char *>(scenario) + definition->palette_offset);
    long index = *static_cast<short *>(tag_block_get_element_with_size(block, entry_index, sizeof(short)));
    if (index != NONE)
    {
        void * entry = tag_block_get_element_with_size(data, index, definition->element_size);
        reference = static_cast<s_tag_reference *>(offset_pointer(entry, definition->reference_offset));
    }
    return reference;
}

s_tag_reference const * scenario_designer_zone_get_palette_entry_reference(
    long scenario_index, e_scenario_designer_zone_palette_type palette_type, long entry_index)
{
    s_tag_reference const * reference = NULL;
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[palette_type];
    s_tag_block * block = reinterpret_cast<s_tag_block *>(reinterpret_cast<char *>(scenario) + definition->palette_offset);
    void * entry = tag_block_get_element_with_size(block, entry_index, definition->element_size);
    reference = static_cast<s_tag_reference *>(offset_pointer(entry, definition->reference_offset));
    return reference;
}

void scenario_get_designer_zone_blocks(long scenario_index, c_output_stream<s_tag_block const *> * output)
{
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    vassert_tag_debug_untracked_jul_11_2011(247, output->can_consume(k_scenario_designer_zone_palette_count + 1),
        "output stream should be able to consume at least k_scenario_designer_zone_palette_count + 1 blocks!");

    for (long type_index = 0; type_index < k_scenario_designer_zone_palette_count; ++type_index)
    {
        s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[type_index];
        s_tag_block const * block = reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(scenario) + definition->palette_offset);
        output->consume(block);
    }
    output->consume(&scenario->designer_zones);
}

void scenario_get_unattached_designer_zone_flags(long scenario_index, s_scenario_unattached_designer_zone_flags * out_unattached_flags)
{
    assert_tag_debug_untracked_jul_11_2011(264, out_unattached_flags);
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    for (long type_index = 0; type_index < k_scenario_designer_zone_palette_count; ++type_index)
    {
        s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[type_index];
        s_tag_block * target = scenario_get_designer_zone_palette(scenario_index, static_cast<e_scenario_designer_zone_palette_type>(type_index));
        out_unattached_flags->palettes[type_index].clear();
        if (target->count > 0)
            out_unattached_flags->palettes[type_index].set_range(0, target->count - 1, true);
        for (long zone_index = 0; zone_index < scenario->designer_zones.count; ++zone_index)
        {
            s_scenario_designer_zone const * data = static_cast<s_scenario_designer_zone const *>(
                tag_block_get_element_with_size(&scenario->designer_zones, zone_index, sizeof(s_scenario_designer_zone)));
            s_tag_block const * block = reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(data) + definition->zone_block_offset);
            for (long element_index = 0; element_index < block->count; ++element_index)
            {
                long index = *static_cast<short *>(tag_block_get_element_with_size(block, element_index, sizeof(short)));
                if (index != NONE)
                    out_unattached_flags->palettes[type_index].set(index, false);
            }
        }
    }
}

bool scenario_block_is_designer_zone_block(long scenario_index, s_tag_block const * block)
{
    bool found = false;
    scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    for (long type_index = 0; !found && type_index < k_scenario_designer_zone_palette_count; ++type_index)
    {
        s_scenario_designer_zone_descriptor const * definition = k_designer_zone_descriptors[type_index];
        found = block == reinterpret_cast<s_tag_block *>(reinterpret_cast<char *>(scenario) + definition->palette_offset);
    }
    if (!found)
        found = block == &scenario->designer_zones;
    return found;
}

s_tag_struct_definition * c_scenario_designer_zone_machine_palette_index_vtable::get_fixup_source_definition_proc(void)
{
    return &old_broken_designer_zone_machine_palette_index_struct;
}

bool c_scenario_designer_zone_machine_palette_index_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool source_from_disk)
{
    short * old_index = source.checked_cast();
    short * new_index = destination.checked_cast();
    *new_index = *old_index;
    return true;
}
