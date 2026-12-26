/* ---------- headers */

#include "omaha\ai\sector_definitions.h"
#include "omaha\ai\ai_hint_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

// The scenario user hint block lies in the unnamed span between squads and script strings.
static long const k_scenario_ai_user_hint_data_offset = 0x418;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable sector_link_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sector_link_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sector_link_block_struct_definition_vtable_shim(&sector_link_block_struct_definition_legacy_vtable, &sector_link_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable sector_vertex_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sector_vertex_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sector_vertex_block_struct_definition_vtable_shim(&sector_vertex_block_struct_definition_legacy_vtable, &sector_vertex_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable sector_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sector_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sector_block_struct_definition_vtable_shim(&sector_block_struct_definition_legacy_vtable, &sector_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable ref_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition ref_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim ref_block_struct_definition_vtable_shim(&ref_block_struct_definition_legacy_vtable, &ref_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable sector_bsp2d_nodes_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sector_bsp2d_nodes_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sector_bsp2d_nodes_block_struct_definition_vtable_shim(&sector_bsp2d_nodes_block_struct_definition_legacy_vtable, &sector_bsp2d_nodes_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable surface_flags_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition surface_flags_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim surface_flags_block_struct_definition_vtable_shim(&surface_flags_block_struct_definition_legacy_vtable, &surface_flags_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable environment_object_bsp_refs_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition environment_object_bsp_refs_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim environment_object_bsp_refs_struct_definition_vtable_shim(&environment_object_bsp_refs_struct_definition_legacy_vtable, &environment_object_bsp_refs_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable environment_object_refs_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition environment_object_refs_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim environment_object_refs_struct_definition_vtable_shim(&environment_object_refs_struct_definition_legacy_vtable, &environment_object_refs_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable instanced_geometry_reference_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition instanced_geometry_reference_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim instanced_geometry_reference_block_struct_definition_vtable_shim(&instanced_geometry_reference_block_struct_definition_legacy_vtable, &instanced_geometry_reference_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable giant_pathfinding_data_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition giant_pathfinding_data_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim giant_pathfinding_data_block_struct_definition_vtable_shim(&giant_pathfinding_data_block_struct_definition_legacy_vtable, &giant_pathfinding_data_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable pf_seam_link_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pf_seam_link_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pf_seam_link_block_struct_definition_vtable_shim(&pf_seam_link_block_struct_definition_legacy_vtable, &pf_seam_link_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable pf_seam_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pf_seam_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pf_seam_block_struct_definition_vtable_shim(&pf_seam_block_struct_definition_legacy_vtable, &pf_seam_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable pf_jump_index_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pf_jump_index_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pf_jump_index_block_struct_definition_vtable_shim(&pf_jump_index_block_struct_definition_legacy_vtable, &pf_jump_index_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable pf_jump_seam_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pf_jump_seam_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pf_jump_seam_block_struct_definition_vtable_shim(&pf_jump_seam_block_struct_definition_legacy_vtable, &pf_jump_seam_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable pf_door_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pf_door_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pf_door_block_struct_definition_vtable_shim(&pf_door_block_struct_definition_legacy_vtable, &pf_door_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable pathfinding_data_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pathfinding_data_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pathfinding_data_block_struct_definition_vtable_shim(&pathfinding_data_block_struct_definition_legacy_vtable, &pathfinding_data_block_struct_definition_manual_fixup);

/* ---------- public code */

bool custom_jump_seam_block_search(
    long tag_index,
    s_tag_field const *field,
    void const *struct_address,
    void const *value_address,
    __int64 field_locator_offset,
    s_tag_block_resolve_custom_result *out_resolve_result)
{
#line 226 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\sector_definitions.cpp"
    assert(out_resolve_result);

    bool result = false;
    s_tag_block const *block = NULL;

    if (tag_get_group_tag(tag_index) == 'scnr')
    {
        unsigned char const *scnr = static_cast<unsigned char const *>(tag_get('scnr', tag_index));
        if (reinterpret_cast<s_tag_block const *>(scnr + k_scenario_ai_user_hint_data_offset)->count > 0)
        {
            user_hint_data const *hint_data = static_cast<user_hint_data const *>(
                tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(scnr + k_scenario_ai_user_hint_data_offset), 0, sizeof(user_hint_data)));
            block = &hint_data->jump_hints;
            c_tag_aggregate_wrapper parent_aggregate(reinterpret_cast<s_tag_block const *>(scnr + k_scenario_ai_user_hint_data_offset), 0);
            out_resolve_result->block = block;
            out_resolve_result->locator_offset = tag_get_locator_offset_to_block_with_parent_block_chain(
                tag_index,
                &parent_aggregate,
                1,
                block);
            result = true;
        }
    }

    return result;
}

bool custom_jump_seam_block_matches(
    s_tag_field const *field,
    s_tag_block_definition const *block_definition)
{
    return block_definition == &user_hint_jump_block;
}

/* ---------- private code */
