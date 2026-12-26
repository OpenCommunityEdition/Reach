#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_resource_definitions.cpp"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\scenario\scenario_resource_definitions.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\structures\instanced_geometry_definitions.h"

#include <stddef.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\tag_files.h"
#include "omaha\tag_files\tag_group_dependencies.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\scenario\scenario_definitions.h"
#include "omaha\scenario\scenario_trigger_volumes.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\errors\error_report_render.h"

long default_scenario_ai_type;

static s_tag_struct_legacy_vtable scenario_scenery_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_scenery_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_scenery_resource_struct_definition_vtable_shim(
    &scenario_scenery_resource_struct_definition_legacy_vtable, &scenario_scenery_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_scenery_resource_vtable;
s_tag_group_stream_definition legacy_scenario_scenery_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_scenery_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_scenery_resource_vtable_shim(
    &legacy_scenario_scenery_resource_vtable, &legacy_scenario_scenery_resource_stream_definition, &legacy_scenario_scenery_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_bipeds_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_bipeds_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_bipeds_resource_struct_definition_vtable_shim(
    &scenario_bipeds_resource_struct_definition_legacy_vtable, &scenario_bipeds_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_bipeds_resource_vtable;
s_tag_group_stream_definition legacy_scenario_bipeds_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_bipeds_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_bipeds_resource_vtable_shim(
    &legacy_scenario_bipeds_resource_vtable, &legacy_scenario_bipeds_resource_stream_definition, &legacy_scenario_bipeds_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_vehicles_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_vehicles_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_vehicles_resource_struct_definition_vtable_shim(
    &scenario_vehicles_resource_struct_definition_legacy_vtable, &scenario_vehicles_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_vehicles_resource_vtable;
s_tag_group_stream_definition legacy_scenario_vehicles_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_vehicles_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_vehicles_resource_vtable_shim(
    &legacy_scenario_vehicles_resource_vtable, &legacy_scenario_vehicles_resource_stream_definition, &legacy_scenario_vehicles_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_equipment_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_equipment_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_equipment_resource_struct_definition_vtable_shim(
    &scenario_equipment_resource_struct_definition_legacy_vtable, &scenario_equipment_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_equipment_resource_vtable;
s_tag_group_stream_definition legacy_scenario_equipment_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_equipment_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_equipment_resource_vtable_shim(
    &legacy_scenario_equipment_resource_vtable, &legacy_scenario_equipment_resource_stream_definition, &legacy_scenario_equipment_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_weapons_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_weapons_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_weapons_resource_struct_definition_vtable_shim(
    &scenario_weapons_resource_struct_definition_legacy_vtable, &scenario_weapons_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_weapons_resource_vtable;
s_tag_group_stream_definition legacy_scenario_weapons_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_weapons_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_weapons_resource_vtable_shim(
    &legacy_scenario_weapons_resource_vtable, &legacy_scenario_weapons_resource_stream_definition, &legacy_scenario_weapons_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_sound_scenery_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_sound_scenery_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_sound_scenery_resource_struct_definition_vtable_shim(
    &scenario_sound_scenery_resource_struct_definition_legacy_vtable, &scenario_sound_scenery_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_sound_scenery_resource_vtable;
s_tag_group_stream_definition legacy_scenario_sound_scenery_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_sound_scenery_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_sound_scenery_resource_vtable_shim(
    &legacy_scenario_sound_scenery_resource_vtable, &legacy_scenario_sound_scenery_resource_stream_definition, &legacy_scenario_sound_scenery_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_lights_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_lights_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_lights_resource_struct_definition_vtable_shim(
    &scenario_lights_resource_struct_definition_legacy_vtable, &scenario_lights_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_lights_resource_vtable;
s_tag_group_stream_definition legacy_scenario_lights_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_lights_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_lights_resource_vtable_shim(
    &legacy_scenario_lights_resource_vtable, &legacy_scenario_lights_resource_stream_definition, &legacy_scenario_lights_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_devices_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_devices_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_devices_resource_struct_definition_vtable_shim(
    &scenario_devices_resource_struct_definition_legacy_vtable, &scenario_devices_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_devices_resource_vtable;
s_tag_group_stream_definition legacy_scenario_devices_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_devices_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_devices_resource_vtable_shim(
    &legacy_scenario_devices_resource_vtable, &legacy_scenario_devices_resource_stream_definition, &legacy_scenario_devices_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_effect_scenery_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_effect_scenery_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_effect_scenery_resource_struct_definition_vtable_shim(
    &scenario_effect_scenery_resource_struct_definition_legacy_vtable, &scenario_effect_scenery_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_effect_scenery_resource_vtable;
s_tag_group_stream_definition legacy_scenario_effect_scenery_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_effect_scenery_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_effect_scenery_resource_vtable_shim(
    &legacy_scenario_effect_scenery_resource_vtable, &legacy_scenario_effect_scenery_resource_stream_definition, &legacy_scenario_effect_scenery_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_decals_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_decals_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_decals_resource_struct_definition_vtable_shim(
    &scenario_decals_resource_struct_definition_legacy_vtable, &scenario_decals_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_decals_resource_vtable;
s_tag_group_stream_definition legacy_scenario_decals_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_decals_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_decals_resource_vtable_shim(
    &legacy_scenario_decals_resource_vtable, &legacy_scenario_decals_resource_stream_definition, &legacy_scenario_decals_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_cinematics_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_cinematics_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_cinematics_resource_struct_definition_vtable_shim(
    &scenario_cinematics_resource_struct_definition_legacy_vtable, &scenario_cinematics_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_cinematics_resource_vtable;
s_tag_group_stream_definition legacy_scenario_cinematics_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_cinematics_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_cinematics_resource_vtable_shim(
    &legacy_scenario_cinematics_resource_vtable, &legacy_scenario_cinematics_resource_stream_definition, &legacy_scenario_cinematics_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_trigger_volumes_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_trigger_volumes_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_trigger_volumes_resource_struct_definition_vtable_shim(
    &scenario_trigger_volumes_resource_struct_definition_legacy_vtable, &scenario_trigger_volumes_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_trigger_volumes_resource_vtable;
s_tag_group_stream_definition legacy_scenario_trigger_volumes_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_trigger_volumes_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_trigger_volumes_resource_vtable_shim(
    &legacy_scenario_trigger_volumes_resource_vtable, &legacy_scenario_trigger_volumes_resource_stream_definition, &legacy_scenario_trigger_volumes_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_performances_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_performances_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_performances_resource_struct_definition_vtable_shim(
    &scenario_performances_resource_struct_definition_legacy_vtable, &scenario_performances_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_performances_resource_vtable;
s_tag_group_stream_definition legacy_scenario_performances_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_performances_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_performances_resource_vtable_shim(
    &legacy_scenario_performances_resource_vtable, &legacy_scenario_performances_resource_stream_definition, &legacy_scenario_performances_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_dumplings_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_dumplings_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_dumplings_resource_struct_definition_vtable_shim(
    &scenario_dumplings_resource_struct_definition_legacy_vtable, &scenario_dumplings_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_dumplings_resource_vtable;
s_tag_group_stream_definition legacy_scenario_dumplings_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_dumplings_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_dumplings_resource_vtable_shim(
    &legacy_scenario_dumplings_resource_vtable, &legacy_scenario_dumplings_resource_stream_definition, &legacy_scenario_dumplings_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_cluster_data_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_cluster_data_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_cluster_data_resource_struct_definition_vtable_shim(
    &scenario_cluster_data_resource_struct_definition_legacy_vtable, &scenario_cluster_data_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_cluster_data_resource_vtable;
s_tag_group_stream_definition legacy_scenario_cluster_data_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_cluster_data_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_cluster_data_resource_vtable_shim(
    &legacy_scenario_cluster_data_resource_vtable, &legacy_scenario_cluster_data_resource_stream_definition, &legacy_scenario_cluster_data_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_sky_references_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_sky_references_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_sky_references_resource_struct_definition_vtable_shim(
    &scenario_sky_references_resource_struct_definition_legacy_vtable, &scenario_sky_references_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_sky_references_resource_vtable;
s_tag_group_stream_definition legacy_scenario_sky_references_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_sky_references_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_sky_references_resource_vtable_shim(
    &legacy_scenario_sky_references_resource_vtable, &legacy_scenario_sky_references_resource_stream_definition, &legacy_scenario_sky_references_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_cubemap_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_cubemap_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_cubemap_resource_struct_definition_vtable_shim(
    &scenario_cubemap_resource_struct_definition_legacy_vtable, &scenario_cubemap_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_cubemap_resource_vtable;
s_tag_group_stream_definition legacy_scenario_cubemap_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_cubemap_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_cubemap_resource_vtable_shim(
    &legacy_scenario_cubemap_resource_vtable, &legacy_scenario_cubemap_resource_stream_definition, &legacy_scenario_cubemap_resource_xsync_declaration);

s_tag_group_legacy_vtable legacy_scenario_hs_source_file_vtable;
s_tag_group_stream_definition legacy_scenario_hs_source_file_stream_definition;
s_tag_group_sync_definition legacy_scenario_hs_source_file_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_hs_source_file_vtable_shim(
    &legacy_scenario_hs_source_file_vtable, &legacy_scenario_hs_source_file_stream_definition, &legacy_scenario_hs_source_file_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_ai_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_ai_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_ai_resource_struct_definition_vtable_shim(
    &scenario_ai_resource_struct_definition_legacy_vtable, &scenario_ai_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_ai_resource_vtable;
s_tag_group_stream_definition legacy_scenario_ai_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_ai_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_ai_resource_vtable_shim(
    &legacy_scenario_ai_resource_vtable, &legacy_scenario_ai_resource_stream_definition, &legacy_scenario_ai_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_comments_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_comments_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_comments_resource_struct_definition_vtable_shim(
    &scenario_comments_resource_struct_definition_legacy_vtable, &scenario_comments_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_comments_resource_vtable;
s_tag_group_stream_definition legacy_scenario_comments_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_comments_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_comments_resource_vtable_shim(
    &legacy_scenario_comments_resource_vtable, &legacy_scenario_comments_resource_stream_definition, &legacy_scenario_comments_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_creature_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_creature_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_creature_resource_struct_definition_vtable_shim(
    &scenario_creature_resource_struct_definition_legacy_vtable, &scenario_creature_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_creature_resource_vtable;
s_tag_group_stream_definition legacy_scenario_creature_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_creature_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_creature_resource_vtable_shim(
    &legacy_scenario_creature_resource_vtable, &legacy_scenario_creature_resource_stream_definition, &legacy_scenario_creature_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_decorators_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_decorators_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_decorators_resource_struct_definition_vtable_shim(
    &scenario_decorators_resource_struct_definition_legacy_vtable, &scenario_decorators_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_decorators_resource_vtable;
s_tag_group_stream_definition legacy_scenario_decorators_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_decorators_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_decorators_resource_vtable_shim(
    &legacy_scenario_decorators_resource_vtable, &legacy_scenario_decorators_resource_stream_definition, &legacy_scenario_decorators_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_structure_lighting_resource_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_structure_lighting_resource_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_structure_lighting_resource_struct_definition_vtable_shim(
    &scenario_structure_lighting_resource_struct_definition_legacy_vtable, &scenario_structure_lighting_resource_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_scenario_structure_lighting_resource_vtable;
s_tag_group_stream_definition legacy_scenario_structure_lighting_resource_stream_definition;
s_tag_group_sync_definition legacy_scenario_structure_lighting_resource_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_scenario_structure_lighting_resource_vtable_shim(
    &legacy_scenario_structure_lighting_resource_vtable, &legacy_scenario_structure_lighting_resource_stream_definition, &legacy_scenario_structure_lighting_resource_xsync_declaration);

static s_tag_struct_legacy_vtable scenario_hs_source_reference_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_hs_source_reference_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_hs_source_reference_block_struct_definition_vtable_shim(
    &scenario_hs_source_reference_block_struct_definition_legacy_vtable, &scenario_hs_source_reference_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable scenario_ai_resource_reference_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_ai_resource_reference_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_ai_resource_reference_block_struct_definition_vtable_shim(
    &scenario_ai_resource_reference_block_struct_definition_legacy_vtable, &scenario_ai_resource_reference_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable scenario_resource_reference_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_resource_reference_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_resource_reference_block_struct_definition_vtable_shim(
    &scenario_resource_reference_block_struct_definition_legacy_vtable, &scenario_resource_reference_block_struct_definition_manual_fixup);

c_tag_struct_vtable<c_null_tag_vtable> old_scenario_resources_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> scenario_split_resources_block_struct_struct_vtable;
c_tag_struct_vtable<c_scenario_resources_vtable> scenario_resources_block_struct_struct_vtable;

static char const * scenario_resource_names[k_scenario_resource_type_count] =
{
    "scenery",
    "bipeds",
    "vehicles",
    "equipment",
    "weapons",
    "lights",
    "devices",
    "effect_scenery",
    "decals",
    "cinematics",
    "trigger_volumes",
    "cluster data",
    "sound_scenery",
    "comment flags",
    "creatures",
    "structure lighting",
    "decorators",
    "sky_references",
    "cubemap info",
    "thespian",
    "dumplings"
};

static char const * scenario_ai_resource_names[k_scenario_ai_resource_type_count] =
{
    "master", "cinematic"
};

extern s_tag_struct_definition scenario_scenery_resource_struct_definition;
s_tag_block_definition scenario_scenery_resource_block =
{
    "scenario_scenery_resource_block", "scenario_scenery_resource_block", 1, "1",
    &scenario_scenery_resource_struct_definition
};

static s_tag_reference_definition scenario_resource_reference_definition = { 0, -1, NULL };
static s_tag_reference_definition scenario_hs_source_reference_definition = { 0, 'hsc*', NULL };
s_tag_reference_definition scenario_ai_resource_reference_definition = { 2, 'ai**', NULL };

static s_tag_field scenario_resource_reference_block_fields[] =
{
    { _field_tag_reference, "reference*", &scenario_resource_reference_definition },
    { _field_terminator }
};

static s_tag_struct_definition scenario_resource_reference_block_struct_definition =
{
    "scenario_resource_reference_block", "scenario_resource_reference_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2168,
    { { 0x15DA3453, 0xE60D493D, 0xA717CC66, 0xA242F9A0 } },
    scenario_resource_reference_block_fields, sizeof(scenario_resource_reference), "sizeof(struct scenario_resource_reference)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_resource_reference_block_struct_definition_vtable_shim
};

static s_tag_field scenario_hs_source_reference_block_fields[] =
{
    { _field_tag_reference, "reference*", &scenario_hs_source_reference_definition },
    { _field_terminator }
};

static s_tag_struct_definition scenario_hs_source_reference_block_struct_definition =
{
    "scenario_hs_source_reference_block", "scenario_hs_source_reference_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2156,
    { { 0x8CF36B3A, 0x8C224FCC, 0xA38A9B83, 0xCEC80ED2 } },
    scenario_hs_source_reference_block_fields, sizeof(s_hs_source_reference), "sizeof(struct s_hs_source_reference)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_hs_source_reference_block_struct_definition_vtable_shim
};

static s_tag_field scenario_ai_resource_reference_block_fields[] =
{
    { _field_tag_reference, "reference*", &scenario_ai_resource_reference_definition },
    { _field_terminator }
};

static s_tag_struct_definition scenario_ai_resource_reference_block_struct_definition =
{
    "scenario_ai_resource_reference_block", "scenario_ai_resource_reference_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2162,
    { { 0x59BDC50E, 0x4F624F19, 0x9DDC3B84, 0xFFDFF3A7 } },
    scenario_ai_resource_reference_block_fields, sizeof(s_ai_resource_reference), "sizeof(struct s_ai_resource_reference)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_ai_resource_reference_block_struct_definition_vtable_shim
};

static s_tag_block_definition scenario_resource_reference_block =
{
    "scenario_resource_reference_block", "scenario_resource_reference_block", 127, "CHAR_MAX",
    &scenario_resource_reference_block_struct_definition
};

static s_tag_block_definition scenario_hs_source_reference_block =
{
    "scenario_hs_source_reference_block", "scenario_hs_source_reference_block", 16,
    "k_maximum_hs_source_files_per_scenario", &scenario_hs_source_reference_block_struct_definition
};

static s_tag_block_definition scenario_ai_resource_reference_block =
{
    "scenario_ai_resource_reference_block", "scenario_ai_resource_reference_block",
    k_scenario_ai_resource_type_count, "k_number_of_scenario_ai_types",
    &scenario_ai_resource_reference_block_struct_definition
};

extern s_tag_struct_definition scenario_resources_block_struct;
s_tag_block_definition scenario_resources_block =
{
    "scenario_resources_block", "scenario_resources_block", 1, "1", &scenario_resources_block_struct
};

static s_tag_field old_scenario_resources_fields[] =
{
    { _field_block, "references*", &scenario_resource_reference_block },
    { _field_block, "script source*", &scenario_hs_source_reference_block },
    { _field_block, "ai resources*", &scenario_ai_resource_reference_block },
    { _field_terminator }
};

static s_tag_struct_definition old_scenario_resources_struct =
{
    "old_scenario_resources_struct", "old_scenario_resources_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2178,
    { { 0xE344CD5C, 0x03EE4546, 0x94C4B0E4, 0x554324CE } },
    old_scenario_resources_fields, sizeof(s_scenario_resources_definition_v0), "sizeof(s_scenario_resources_definition_v0)",
    0, -1, -1, NULL, 0, NULL, 0, NULL, false, &old_scenario_resources_struct_struct_vtable
};

// Each entry is the byte offset of the corresponding tag reference in the split block.
static long const scenario_resource_offsets[k_scenario_resource_type_count] =
{
    0, 16, 32, 48, 64, 80, 96, 112, 128, 144, 160, 176, 192, 208, 224, 240, 256, 272, 288, 304, 320
};

extern scenario_resource_private_definition scenery_resource_private_definition;
extern scenario_resource_private_definition biped_resource_private_definition;
extern scenario_resource_private_definition vehicle_resource_private_definition;
extern scenario_resource_private_definition equipment_resource_private_definition;
extern scenario_resource_private_definition weapon_resource_private_definition;
extern scenario_resource_private_definition lights_resource_private_definition;
extern scenario_resource_private_definition devices_resource_private_definition;
extern scenario_resource_private_definition effect_scenery_resource_private_definition;
extern scenario_resource_private_definition decal_resource_private_definition;
extern scenario_resource_private_definition cinematic_resource_private_definition;
extern scenario_resource_private_definition trigger_volume_resource_private_definition;
extern scenario_resource_private_definition cluster_data_resource_private_definition;
extern scenario_resource_private_definition sound_scenery_resource_private_definition;
extern scenario_resource_private_definition comments_resource_private_definition;
extern scenario_resource_private_definition creature_resource_private_definition;
extern scenario_resource_private_definition structure_lighting_resource_private_definition;
extern scenario_resource_private_definition decorators_resource_private_definition;
extern scenario_resource_private_definition sky_reference_resource_private_definition;
extern scenario_resource_private_definition scenario_cubemap_resource_private_definition;
extern scenario_resource_private_definition performances_resource_private_definition;
extern scenario_resource_private_definition dumplings_resource_private_definition;

static scenario_resource_private_definition * scenario_resource_definitions[k_scenario_resource_type_count] =
{
    &scenery_resource_private_definition,
    &biped_resource_private_definition,
    &vehicle_resource_private_definition,
    &equipment_resource_private_definition,
    &weapon_resource_private_definition,
    &lights_resource_private_definition,
    &devices_resource_private_definition,
    &effect_scenery_resource_private_definition,
    &decal_resource_private_definition,
    &cinematic_resource_private_definition,
    &trigger_volume_resource_private_definition,
    &cluster_data_resource_private_definition,
    &sound_scenery_resource_private_definition,
    &comments_resource_private_definition,
    &creature_resource_private_definition,
    &structure_lighting_resource_private_definition,
    &decorators_resource_private_definition,
    &sky_reference_resource_private_definition,
    &scenario_cubemap_resource_private_definition,
    &performances_resource_private_definition,
    &dumplings_resource_private_definition
};

bool scenario_has_split_resources_direct(scenario * scenario_data)
{
    return scenario_data->scenario_resources.count > 0;
}

bool scenario_has_split_scenario_resources_direct(scenario * scenario_data)
{
    return scenario_has_split_resources_direct(scenario_data) &&
        static_cast<s_scenario_split_resource *>(tag_block_get_element_with_size(
            &scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)))->references.count > 0;
}

bool scenario_has_split_hs_source_direct(scenario * scenario_data)
{
    return scenario_has_split_resources_direct(scenario_data) &&
        static_cast<s_scenario_split_resource *>(tag_block_get_element_with_size(
            &scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)))->hs_source_files.count != 0;
}

bool scenario_has_split_ai_resources_direct(scenario * scenario_data)
{
    return scenario_has_split_resources_direct(scenario_data) &&
        static_cast<s_scenario_split_resource *>(tag_block_get_element_with_size(
            &scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)))->ai_resources.count != 0;
}

scenario_resource_reference * scenario_resources_try_to_get_resource(
    scenario_resources_definition const * resources_definition, long resource_type)
{
    scenario_resource_reference * result = NULL;
    if (scenario_resource_offsets[resource_type] != -1 && resources_definition &&
        resources_definition->split_resources.references.count > 0)
    {
        s_scenario_resource_references * references = static_cast<s_scenario_resource_references *>(
            tag_block_get_element_with_size(&resources_definition->split_resources.references,
                0, sizeof(s_scenario_resource_references)));
        result = reinterpret_cast<scenario_resource_reference *>(
            reinterpret_cast<char *>(references) + scenario_resource_offsets[resource_type]);
    }
    return result;
}

bool scenario_resources_all_resource_references_valid(scenario_resources_definition const * resources_definition)
{
    assert_tag_debug_untracked_jul_11_2011(2257, resources_definition);
    bool valid = resources_definition->split_resources.references.count > 0;
    if (valid)
    {
        for (long resource_index = 0; resource_index < k_scenario_resource_type_count; ++resource_index)
        {
            if (scenario_resource_offsets[resource_index] != -1)
            {
                scenario_resource_reference * resource = scenario_resources_try_to_get_resource(resources_definition, resource_index);
                if (!resource)
                    valid = false;
                else if (resource->reference.group_tag != NONE && !reference_points_somewhere(&resource->reference))
                    valid = false;
            }
        }
    }
    return valid;
}

bool match_structure_reference(void * left, void * right)
{
    s_tag_reference const * source = static_cast<s_tag_reference const *>(left);
    s_tag_reference const * destination = static_cast<s_tag_reference const *>(right);
    return source->group_tag == destination->group_tag &&
        source->name_length == destination->name_length &&
        strncmp(source->name, destination->name, destination->name_length) == 0;
}

bool match_scenario_palette_reference(void * left, void * right)
{
    scenario_object_palette_entry const * source = static_cast<scenario_object_palette_entry const *>(left);
    scenario_object_palette_entry const * destination = static_cast<scenario_object_palette_entry const *>(right);
    return source->definition.group_tag == destination->definition.group_tag &&
        source->definition.name_length == destination->definition.name_length &&
        strncmp(source->definition.name, destination->definition.name, destination->definition.name_length) == 0;
}

bool match_cluster_data_reference(void * left, void * right)
{
    s_tag_reference const * source = static_cast<s_tag_reference const *>(left);
    s_tag_reference const * destination = static_cast<s_tag_reference const *>(right);
    return source->group_tag == destination->group_tag &&
        source->name_length == destination->name_length &&
        strncmp(source->name, destination->name, destination->name_length) == 0;
}

bool match_scenario_datum_reference(void * left, void * right)
{
    s_scenario_object const * source = static_cast<s_scenario_object const *>(left);
    s_scenario_object const * destination = static_cast<s_scenario_object const *>(right);
    return source->object.object_id.is_equal(&destination->object.object_id);
}

bool match_scenario_object_name_reference(void * left, void * right)
{
    scenario_object_name const * first = static_cast<scenario_object_name const *>(left);
    scenario_object_name const * second = static_cast<scenario_object_name const *>(right);
    return first->name == second->name;
}

bool tag_is_scenario_resource(long tag_index)
{
    unsigned long group_tag = tag_get_group_tag(tag_index);
    bool result = false;
    for (unsigned long index = 0; index < k_scenario_resource_type_count; ++index)
    {
        if (scenario_resource_definitions[index]->group_tag == group_tag)
        {
            result = true;
            break;
        }
    }
    return result;
}

scenario_resource_private_definition const * get_resource_definition(long type)
{
    return type >= 0 && type < k_scenario_resource_type_count ? scenario_resource_definitions[type] : NULL;
}

bool sort_resource_field(scenario_resource_field_definition const * a,
    scenario_resource_field_definition const * b, void const *)
{
    return a->type == b->type ? a->sort_order > b->sort_order : a->type > b->type;
}

void scenario_prepare_for_resource_merge(scenario * scenario_data)
{
    if (scenario_has_split_hs_source_direct(scenario_data))
        tag_block_delete_all_elements(&scenario_data->hs_source_files);
    if (scenario_has_split_ai_resources_direct(scenario_data))
        scenario_prepare_for_split_ai(scenario_data);
}

bool scenario_merge_scenario_resources_dont_resolve_children(long scenario_index)
{
    return scenario_merge_scenario_resources_internal(scenario_index, false);
}

bool scenario_merge_scenario_resources(long scenario_index)
{
    return scenario_merge_scenario_resources_internal(scenario_index, true);
}

bool scenario_resource_save_end(scenario_resources_definition *, bool, bool)
{
    dwarn(NULL);
    return false;
}

bool scenario_resource_save(long, char const *, scenario_resources_definition *, e_scenario_resource_type, bool)
{
    dwarn(NULL);
    return false;
}

char const * scenario_get_scenario_resource_name(e_scenario_resource_type type)
{
    char const * name = "<unknown type>";
    if (type >= 0 && type < k_scenario_resource_type_count)
        name = scenario_resource_names[type];
    return name;
}

long get_loadable_tag_index(long tag_index, bool resolve_children)
{
    long loadable_tag_index = tag_index;
    assert_tag_debug_untracked_jul_11_2011(2402, loadable_tag_index!=NONE);
    if (resolve_children)
        tag_load_children(loadable_tag_index);
    return loadable_tag_index;
}

void unload_resource_tag_index(long tag_index, long scenario_index)
{
    tag_group_dependencies_register_dependency(scenario_index, tag_index);
}

scenario_ai_resource_type scenario_get_active_ai_type(void)
{
    return static_cast<scenario_ai_resource_type>(default_scenario_ai_type);
}

char const * scenario_get_ai_type_name(scenario_ai_resource_type type)
{
    char const * name = "<invalid scenario ai resource>";
    if (type >= 0 && type < k_scenario_ai_resource_type_count)
        name = scenario_ai_resource_names[type];
    return name;
}

bool scenario_unsplit_resources(long scenario_index)
{
    bool succeeded = true;
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    tag_block_delete_all_elements(&scenario_data->scenario_resources);
    return succeeded;
}

bool scenario_has_split_resources(long scenario_index)
{
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    return scenario_data->scenario_resources.count > 0;
}

bool scenario_has_split_scenario_resources(long scenario_index)
{
    return scenario_has_split_resources(scenario_index) &&
        static_cast<s_scenario_split_resource *>(tag_block_get_element_with_size(
            &static_cast<scenario *>(tag_get('scnr', scenario_index))->scenario_resources,
            0, sizeof(s_scenario_split_resource)))->references.count > 0;
}

bool scenario_has_split_hs_source(long scenario_index)
{
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    return scenario_has_split_resources(scenario_index) &&
        static_cast<s_scenario_split_resource *>(tag_block_get_element_with_size(
            &scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)))->hs_source_files.count != 0;
}

bool scenario_has_split_ai_resources(long scenario_index)
{
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    return scenario_has_split_resources(scenario_index) &&
        static_cast<s_scenario_split_resource *>(tag_block_get_element_with_size(
            &scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)))->ai_resources.count != 0;
}

bool scenario_unsplit_hs_source(long scenario_index)
{
    bool success = true;
    if (scenario_has_split_hs_source(scenario_index))
    {
        scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        s_tag_block * block = &definition->hs_source_files;
        tag_block_delete_all_elements(block);
    }
    return success;
}

void scenario_initialize_resource_state(s_scenario_split_resource_state * state)
{
    tag_block_initialize(&state->resources, &scenario_resources_block);
}

void scenario_save_resource_state(long scenario_index, s_scenario_split_resource_state * state)
{
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    tag_block_delete_all_elements(&state->resources);
    duplicate_recursive_tag_block_elements(&scenario_data->scenario_resources, &state->resources);
}

void scenario_restore_resource_state(long scenario_index, s_scenario_split_resource_state const * state)
{
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    tag_block_delete_all_elements(&scenario_data->scenario_resources);
    duplicate_recursive_tag_block_elements(&state->resources, &scenario_data->scenario_resources);
}

void scenario_destroy_resource_state(s_scenario_split_resource_state * state)
{
    tag_block_delete_all_elements(&state->resources);
}

s_tag_struct_definition * c_scenario_resources_vtable::get_fixup_source_definition_proc(void)
{
    return &old_scenario_resources_struct;
}

bool c_scenario_resources_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool source_from_disk)
{
    bool success = false;
    s_scenario_resources_definition_v0 * old_resources = source.checked_cast();
    scenario_resources_definition * data = destination.checked_cast();

    reassign_tag_block_and_memory(&data->split_resources.ai_resources, &old_resources->ai_resources);
    reassign_tag_block_and_memory(&data->split_resources.hs_source_files, &old_resources->hs_source_files);
    if (old_resources->resources.count == 0)
        success = true;
    else if (tag_block_resize(&data->split_resources.references, 1))
    {
        s_scenario_resource_references * references = static_cast<s_scenario_resource_references *>(
            tag_block_get_element_with_size(&data->split_resources.references, 0, sizeof(s_scenario_resource_references)));
        for (long index = 0; index < old_resources->resources.count; ++index)
        {
            s_tag_reference * reference = static_cast<s_tag_reference *>(
                tag_block_get_element_with_size(&old_resources->resources, index, sizeof(s_tag_reference)));
            long resource_type = scenario_resource_type_from_group_tag(reference->group_tag);
            if (resource_type != NONE && scenario_resource_offsets[resource_type] != -1)
            {
                reassign_tag_reference_and_memory(reinterpret_cast<s_tag_reference *>(
                    reinterpret_cast<char *>(references) + scenario_resource_offsets[resource_type]), reference);
            }
        }
        success = true;
    }
    return success;
}

long scenario_resource_type_from_group_tag(unsigned long group_tag)
{
    long limit = k_scenario_resource_type_count;
    long index;
    for (index = 0; index < limit; ++index)
    {
        scenario_resource_private_definition const * definition = get_resource_definition(index);
        if (definition->group_tag == group_tag)
            break;
    }
    if (index == k_scenario_resource_type_count)
        index = NONE;
    return index;
}

scenario_resource_private_definition scenery_resource_private_definition =
{
    _scenario_resource_scenery, '*cen',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x5C, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_scenery_block, 0x110, 0x30, NULL, 0 },
        { 1, &scenario_scenery_palette_block, 0x11C, 0x24, NULL, 0 },
        { 7, NULL, 0x590, 0x3C, NULL, 0 },
        { 1, &scenario_crate_block, 0x614, 0x4C, NULL, 0 },
        { 1, &scenario_crate_palette_block, 0x620, 0x40, NULL, 0 },
        { 7, NULL, 0x5A0, 0x58, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition biped_resource_private_definition =
{
    _scenario_resource_bipeds, '*ipd',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x40, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_biped_block, 0x128, 0x30, NULL, 0 },
        { 1, &scenario_biped_palette_block, 0x134, 0x24, NULL, 0 },
        { 7, NULL, 0x578, 0x3C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition vehicle_resource_private_definition =
{
    _scenario_resource_vehicles, '*ehi',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x40, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_vehicle_block, 0x140, 0x30, NULL, 0 },
        { 1, &scenario_vehicle_palette_block, 0x14C, 0x24, NULL, 0 },
        { 7, NULL, 0x57C, 0x3C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition equipment_resource_private_definition =
{
    _scenario_resource_equipment, '*qip',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x40, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_equipment_block, 0x158, 0x30, NULL, 0 },
        { 1, &scenario_equipment_palette_block, 0x164, 0x24, NULL, 0 },
        { 7, NULL, 0x584, 0x3C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition weapon_resource_private_definition =
{
    _scenario_resource_weapons, '*eap',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x40, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_weapon_block, 0x170, 0x30, NULL, 0 },
        { 1, &scenario_weapon_palette_block, 0x17C, 0x24, NULL, 0 },
        { 7, NULL, 0x580, 0x3C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition lights_resource_private_definition =
{
    _scenario_resource_lights, '*igh',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x40, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_light_block, 0x224, 0x30, NULL, 0 },
        { 1, &scenario_light_palette_block, 0x230, 0x24, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition devices_resource_private_definition =
{
    _scenario_resource_devices, 'dgr*',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x84, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &device_group_block, 0x188, 0x24, NULL, 0 },
        { 1, &scenario_machine_block, 0x194, 0x30, NULL, 0 },
        { 1, &scenario_machine_palette_block, 0x1A0, 0x3C, NULL, 0 },
        { 1, &scenario_terminal_block, 0x1AC, 0x48, NULL, 0 },
        { 1, &scenario_terminal_palette_block, 0x1B8, 0x54, NULL, 0 },
        { 1, &scenario_control_block, 0x1C4, 0x60, NULL, 0 },
        { 1, &scenario_control_palette_block, 0x1D0, 0x6C, NULL, 0 },
        { 7, NULL, 0x598, 0x7C, NULL, 0 },
        { 7, NULL, 0x594, 0x78, NULL, 0 },
        { 7, NULL, 0x588, 0x80, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition effect_scenery_resource_private_definition =
{
    _scenario_resource_effect_scenery, '*fsc',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x58, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_effect_scenery_block, 0x20C, 0x30, NULL, 0 },
        { 1, &scenario_effect_scenery_palette_block, 0x218, 0x24, NULL, 0 },
        { 7, NULL, 0x5AC, 0x3C, NULL, 0 },
        { 1, &scenario_cheap_particle_systems_block, 0x79C, 0x4C, NULL, 0 },
        { 1, &scenario_cheap_particle_system_palette_block, 0x790, 0x40, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition decal_resource_private_definition =
{
    _scenario_resource_decals, 'dec*',
    {
        { 1, &scenario_decal_palette_block, 0x37C, 0x00, NULL, 0 },
        { 1, &scenario_decals_block, 0x370, 0x0C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition cinematic_resource_private_definition =
{
    _scenario_resource_cinematics, 'cin*',
    {
        { 1, &scenario_cinematics_block, 0x7A8, 0x00, NULL, 0 },
        { 1, &scenario_cutscene_flag_block, 0x480, 0x0C, NULL, 0 },
        { 1, &scenario_cutscene_camera_point_block, 0x48C, 0x18, NULL, 0 },
        { 1, &recorded_animation_block, 0x2C4, 0x24, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x30, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition trigger_volume_resource_private_definition =
{
    _scenario_resource_trigger_volumes, 'trg*',
    {
        { 1, &scenario_trigger_volume_block, 0x288, 0x00, NULL, 0 },
        { 1, &trigger_volume_mopp_code_block, 0x4F4, 0x0C, NULL, 0 },
        { 1, &scenario_named_location_volume_block, 0x2DC, 0x18, NULL, 0 },
        { 5, &scenario_object_names_block, 0x104, 0x24, match_scenario_object_name_reference, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x30, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition cluster_data_resource_private_definition =
{
    _scenario_resource_cluster_data, 'clu*',
    {
        { 6, &scenario_cluster_data_block, 0x56C, 0x00, match_cluster_data_reference, 0 },
        { 1, &scenario_acoustics_palette_block_definition, 0x53C, 0x0C, NULL, 0 },
        { 1, &scenario_atmosphere_palette_block, 0x548, 0x18, NULL, 0 },
        { 1, &scenario_camera_fx_palette_block, 0x554, 0x24, NULL, 0 },
        { 1, &scenario_weather_palette_block, 0x560, 0x30, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition sound_scenery_resource_private_definition =
{
    _scenario_resource_sound_scenery, '*sce',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x70, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_sound_scenery_block, 0x1DC, 0x30, NULL, 0 },
        { 1, &scenario_sound_scenery_palette_block, 0x1E8, 0x24, NULL, 0 },
        { 4, &scenario_cluster_data_block, 0x56C, 0x40, match_cluster_data_reference, 0 },
        { 4, &scenario_acoustics_palette_block_definition, 0x53C, 0x4C, NULL, 0 },
        { 1, &scenario_acoustic_sector_block, 0x294, 0x58, NULL, 0 },
        { 1, &scenario_acoustic_transition_block, 0x2A0, 0x64, NULL, 0 },
        { 7, NULL, 0x59C, 0x3C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition comments_resource_private_definition =
{
    _scenario_resource_comments, '/**/',
    {
        { 1, &editor_comment_block, 0x0EC, 0x00, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition creature_resource_private_definition =
{
    _scenario_resource_creatures, '*rea',
    {
        { 5, &scenario_object_names_block, 0x104, 0x00, match_scenario_object_name_reference, 0 },
        { 3, &dont_use_me_scenario_environment_object_block, 0x0F8, 0x0C, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x40, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 1, &scenario_creature_block, 0x654, 0x30, NULL, 0 },
        { 1, &scenario_creature_palette_block, 0x660, 0x24, NULL, 0 },
        { 7, NULL, 0x5A4, 0x3C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition structure_lighting_resource_private_definition =
{
    _scenario_resource_structure_lighting, 'sslt',
    {
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition decorators_resource_private_definition =
{
    _scenario_resource_decorators, 'dc*s',
    {
        { 1, &scenario_decorator_block, 0x784, 0x00, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition sky_reference_resource_private_definition =
{
    _scenario_resource_sky_references, 'sky*',
    {
        { 1, &scenario_sky_reference_block, 0x084, 0x00, NULL, 0 },
        { 5, &scenario_object_names_block, 0x104, 0x0C, match_scenario_object_name_reference, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x18, match_structure_reference, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition scenario_cubemap_resource_private_definition =
{
    _scenario_resource_cubemap, 'cub*',
    {
        { 1, &scenario_cubemap_block, 0x7E4, 0x00, NULL, 0 },
        { 4, &scenario_structure_bsp_reference_block, 0x04C, 0x0C, match_structure_reference, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition performances_resource_private_definition =
{
    _scenario_resource_performances, 'prf*',
    {
        { 4, &character_palette_block, 0x400, 0x00, NULL, 0 },
        { 3, &cs_script_data_block, 0x474, 0x0C, NULL, 0 },
        { 1, &scenario_performances_block, 0x814, 0x18, NULL, 0 },
        { 3, &g_scenario_editor_folder_block, 0x678, 0x24, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

scenario_resource_private_definition dumplings_resource_private_definition =
{
    _scenario_resource_dumplings, 'dmp*',
    {
        { 1, &scenario_atmosphere_dumpling_block, 0x2AC, 0x00, NULL, 0 },
        { 1, &scenario_weather_dumpling_block, 0x2B8, 0x0C, NULL, 0 },
        { 8, NULL, 0, 0, NULL, 0 }
    }
};

static scenario_resource_field_definition const ai_resource_fields[] =
{
    { _scenario_resource_block_master_by_index, &scenario_structure_bsp_reference_block,
        offsetof(scenario, structure_bsp_references), 0x6C, match_structure_reference, 0 },
    { _scenario_resource_block_master_by_index, &scenario_weapon_palette_block,
        offsetof(scenario, weapon_palette), 0x78, match_scenario_palette_reference, 0 },
    { _scenario_resource_block_master_by_index, &scenario_vehicle_palette_block,
        offsetof(scenario, vehicle_palette), 0x84, match_scenario_palette_reference, 0 },
    { _scenario_resource_block_master_by_index, &scenario_vehicle_block,
        offsetof(scenario, vehicles), 0x90, match_scenario_datum_reference, 0 },
    { _scenario_resource_block_master_by_index, &scenario_trigger_volume_block,
        offsetof(scenario, trigger_volumes), 0xC0, match_scenario_trigger_volume_reference, 0 },
    { _scenario_resource_block_object_names, &g_scenario_editor_folder_block,
        offsetof(scenario, editor_folders), 0xD8, NULL, 0 },
    { _scenario_resource_field_end, NULL, 0, 0, NULL, 0 }
};

static s_tag_block_definition const * ai_struct_blocks[] =
{
    &cs_script_data_block
};

bool match_scenario_trigger_volume_reference(void * left, void * right)
{
    scenario_trigger_volume const * source = static_cast<scenario_trigger_volume const *>(left);
    scenario_trigger_volume const * destination = static_cast<scenario_trigger_volume const *>(right);
    return source->name == destination->name;
}

scenario_resource_field_definition const * master_block_start[k_scenario_resource_type_count];

bool scenario_resource_can_edit_block_definition(long scenario_index,
    s_tag_block_definition const * block_definition, bool * block_in_resource)
{
    bool result = true;
    long type = scenario_resource_type_from_block_definition(block_definition);
    assert_tag_debug_untracked_jul_11_2011(2672, block_in_resource);
    *block_in_resource = false;
    if (type != NONE)
    {
        result = scenario_resource_type_can_edit(scenario_index, type, block_in_resource);
    }
    else if (scenario_has_split_ai_resources(scenario_index))
    {
        s_tag_group const * group = tag_group_get('ai**');
        if (block_definition_has_block_definition_recursive(group->header_block_definition, block_definition))
        {
            result = scenario_active_ai_resource_editable(scenario_index);
            *block_in_resource = true;
        }
    }
    return result;
}

long scenario_resource_type_from_block_definition(s_tag_block_definition const * block_definition)
{
    long limit = k_scenario_resource_type_count;
    long index;
    for (index = 0; index < limit; ++index)
    {
        scenario_resource_private_definition const * definition = get_resource_definition(index);
        for (scenario_resource_field_definition const * field = definition->fields; field->type != 8; ++field)
        {
            if (TEST_BIT(FLAG(0) | FLAG(1) | FLAG(6), field->type) &&
                block_definition_has_block_definition_recursive(field->block_definition, block_definition))
            {
                goto done;
            }
        }
    }

done:
    if (index == k_scenario_resource_type_count)
        index = NONE;
    return index;
}

bool scenario_resource_type_can_edit(long scenario_index, long resource_type, bool * block_in_resource)
{
    bool allowed = true;
    scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    *block_in_resource = false;
    if (data->scenario_resources.count)
    {
        scenario_resources_definition const * definition = static_cast<scenario_resources_definition const *>(
            tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(scenario_resources_definition)));
        scenario_resource_reference * reference = scenario_resources_try_to_get_resource(definition, resource_type);
        if (reference && reference_points_somewhere(&reference->reference))
        {
            allowed = !tag_file_read_only(reference->reference.group_tag, reference->reference.name);
            *block_in_resource = true;
        }
    }
    return allowed;
}

bool block_definition_has_block_definition_recursive(s_tag_block_definition const * definition,
    s_tag_block_definition const * target)
{
    bool found = definition == target;
    if (!found)
    {
        c_tag_field_scanner scanner(definition, NULL);
        scanner.add_scan_type(_field_block);
        while (scanner.next())
        {
            s_tag_block_definition const * block = static_cast<s_tag_block_definition const *>(scanner.definition());
            if (block == target || block_definition_has_block_definition_recursive(block, target))
            {
                found = true;
                break;
            }
        }
    }
    return found;
}

void scenario_resources_initialize(void)
{
    for (long index = 0; index < k_scenario_resource_type_count; ++index)
    {
        scenario_resource_private_definition const * definition = get_resource_definition(index);
        long total_count = 0;
        while (definition->fields[total_count].type != 8)
            ++total_count;

        qsort_elements(const_cast<scenario_resource_field_definition *>(definition->fields),
            total_count, sizeof(scenario_resource_field_definition),
            reinterpret_cast<bool (*)(void const *, void const *, void const *)>(sort_resource_field), NULL);

        long block_index = 0;
        while (definition->fields[block_index].type < 4)
            ++block_index;
        master_block_start[index] = &definition->fields[block_index];

        // Retail scans the sorted fields through the terminator a second time.
        for (long field_index = 0; definition->fields[field_index].type != 8; ++field_index)
        {
        }
    }
}

bool scenario_load_scenario_resources_for_editing(long scenario_index)
{
    bool success = true;
    if (scenario_has_split_scenario_resources(scenario_index))
    {
        scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        scenario_resources_definition const * resource = static_cast<scenario_resources_definition const *>(
            tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(scenario_resources_definition)));
        scenario_prepare_for_resource_merge(data);
        long total_count = k_scenario_resource_type_count;
        long type;
        for (type = 0; type < total_count; ++type)
        {
            scenario_resource_reference * reference = scenario_resources_try_to_get_resource(resource, type);
            if (reference && reference_points_somewhere(&reference->reference))
            {
                reference->reference.index = tag_load(reference->reference.group_tag, reference->reference.name, 5);
                bool loaded = reference->reference.index != NONE;
                if (!loaded)
                {
                    generate_event(_event_warning, "scenario '%s' resource failed to load",
                        scenario_get_scenario_resource_name(static_cast<e_scenario_resource_type>(type)));
                }
                success = success && loaded;
            }
        }
    }
    return success;
}

void scenario_purge_resource_from_scenario(long scenario_index, e_scenario_resource_type type)
{
    scenario * target = static_cast<scenario *>(tag_get('scnr', scenario_index));
    scenario_resource_private_definition const * resource = get_resource_definition(type);
    scenario_resource_field_definition const * list = resource->fields;
    for (long field_index = 0; list[field_index].type != 8; ++field_index)
    {
        scenario_resource_field_definition const * field = &list[field_index];
        void * destination = offset_pointer(target, field->scenario_offset);
        switch (field->type)
        {
        case 0:
        case 1:
        {
            s_tag_block * block = static_cast<s_tag_block *>(destination);
            long type_index = scenario_block_get_designer_zone_palette_type(scenario_index, block);
            if (type_index == NONE)
                tag_block_delete_all_elements(block);
            break;
        }
        case 2:
        {
            s_tag_data * data = static_cast<s_tag_data *>(destination);
            tag_data_resize(data, 0);
            break;
        }
        case 7:
            *static_cast<long *>(destination) = 0;
            break;
        }
    }
}

bool scenario_merge_scenario_resources_internal(long scenario_index, bool resolve_children)
{
    bool success = true;
    if (scenario_has_split_scenario_resources(scenario_index))
    {
        scenario * tag = static_cast<scenario *>(tag_get('scnr', scenario_index));
        scenario_resources_definition const * element = static_cast<scenario_resources_definition const *>(
            tag_block_get_element_with_size(&tag->scenario_resources, 0, sizeof(scenario_resources_definition)));

        c_big_flags<2048> stale_object_names(true);
        c_big_flags<4096> flags(true);
        c_big_flags<32767> stale_editor_folders(true);

        for (long type = 0; type < k_scenario_resource_type_count; ++type)
        {
            scenario_resource_reference * reference = scenario_resources_try_to_get_resource(element, type);

            // The supplied build jumps straight past the overwrite diagnostic.
            goto purge_resource;
            {
                scenario_resource_private_definition const * resource = get_resource_definition(type);
                scenario_resource_field_definition const * list = resource->fields;
                for (long field_index = 0; list[field_index].type != 8; ++field_index)
                {
                    scenario_resource_field_definition const * field = &list[field_index];
                    void * destination = offset_pointer(tag, field->scenario_offset);
                    switch (field->type)
                    {
                    case 1:
                    {
                        s_tag_block * block = static_cast<s_tag_block *>(destination);
                        long type_index = scenario_block_get_designer_zone_palette_type(scenario_index, block);
                        if (type_index == NONE && reference && reference->reference.index != NONE && block->count != 0)
                        {
                            generate_event(_event_warning,
                                "'%s' referenced by resource '%s' that is about to be stomped over isn't empty!",
                                block->definition->get_block_name(),
                                tag_dump_name(reference->reference.index).get_string());
                        }
                        break;
                    }
                    }
                }
            }
        purge_resource:
            if (reference->reference.index != NONE)
                scenario_purge_resource_from_scenario(scenario_index, static_cast<e_scenario_resource_type>(type));
        }

        {
            c_wrapped_flags mask(&stale_editor_folders);
            c_wrapped_flags values(&flags);
            c_wrapped_flags bits(&stale_object_names);
            tag_process_block_references(scenario_index, &tag->editor_folders,
                mark_scenario_stale_block_reference, &mask);
            tag_process_block_references(scenario_index, &tag->environment_objects,
                mark_scenario_stale_block_reference, &values);
            tag_process_block_references(scenario_index, &tag->object_names,
                mark_scenario_stale_block_reference, &bits);
        }

        tag_remove_block_indices(scenario_index, &tag->object_names, stale_object_names.get_bits_direct());
        tag_remove_block_indices(scenario_index, &tag->environment_objects, flags.get_bits_direct());
        tag_remove_block_indices(scenario_index, &tag->editor_folders, stale_editor_folders.get_bits_direct());

        for (long type = 0; type < k_scenario_resource_type_count; ++type)
        {
            bool loaded = scenario_resource_load(scenario_index, element,
                static_cast<e_scenario_resource_type>(type), resolve_children);
            if (!loaded)
            {
                generate_event(_event_warning, "scenario '%s' resource failed to load",
                    scenario_get_scenario_resource_name(static_cast<e_scenario_resource_type>(type)));
            }
            success = success && loaded;
        }
    }
    return success;
}

void mark_scenario_stale_block_reference(s_tag_field const * field, void * address,
    s_tag_block * block, long element_index, void * context)
{
    assert_tag_debug_untracked_jul_11_2011(2860, context);
    c_wrapped_flags * flags = static_cast<c_wrapped_flags *>(context);
    switch (tag_field_get_base_type(field))
    {
    case _tag_field_base_type_block:
    case _tag_field_base_type_custom_block_index:
    {
        long index = tag_field_get_block_index(field, address);
        if (VALID_INDEX(index, flags->bit_count()))
            flags->set(index, false);
        break;
    }
    }
}

void scenario_resource_merge(long scenario_index, long resource_index,
    scenario_resource_field_definition const * resource_fields)
{
    scenario * parent = static_cast<scenario *>(tag_get('scnr', scenario_index));
    void * tag = tag_get(tag_get_group_tag(resource_index), resource_index);

    long previous_resource_type_check = 0;
    for (long field_index = 0; resource_fields[field_index].type != 8; ++field_index)
    {
        scenario_resource_field_definition const * resource_field = &resource_fields[field_index];
        assert_tag_debug_untracked_jul_11_2011(3402, resource_field->type>=previous_resource_type_check);
        previous_resource_type_check = resource_field->type;
        scenario_resource_prepare_block_for_merge(resource_field, resource_index, tag, parent);
    }

    previous_resource_type_check = 0;
    for (long field_index = 0; resource_fields[field_index].type != 8; ++field_index)
    {
        scenario_resource_field_definition const * resource_field = &resource_fields[field_index];
        assert_tag_debug_untracked_jul_11_2011(3418, resource_field->type>=previous_resource_type_check);
        previous_resource_type_check = resource_field->type;

        void * input = offset_pointer(tag, resource_field->resource_offset);
        void * destination = offset_pointer(parent, resource_field->scenario_offset);
        switch (resource_field->type)
        {
        case 0:
        case 1:
        {
            s_tag_block const * source_block = static_cast<s_tag_block const *>(input);
            vassert_tag_debug_untracked_jul_11_2011(3431,
                source_block->definition == resource_field->block_definition,
                "source_block->definition==resource_field->definition");

            s_tag_block * dest_block = static_cast<s_tag_block *>(destination);
            vassert_tag_debug_untracked_jul_11_2011(3434,
                dest_block->definition == resource_field->block_definition,
                "dest_block->definition==resource_field->definition");

            long palette_type = scenario_block_get_designer_zone_palette_type(scenario_index, dest_block);
            if (palette_type != NONE)
            {
                scenario_designer_zones_remap_merged_palette(scenario_index,
                    static_cast<e_scenario_designer_zone_palette_type>(palette_type), source_block);
            }
            tag_block_delete_all_elements(dest_block);
            duplicate_recursive_tag_block_elements(source_block, dest_block);
            break;
        }

        case 2:
        {
            s_tag_data const * source_data = static_cast<s_tag_data const *>(input);
            vassert_tag_debug_untracked_jul_11_2011(3453,
                static_cast<void const *>(source_data->definition) == resource_field->block_definition,
                "source_data->definition==resource_field->definition");

            s_tag_data * dest_data = static_cast<s_tag_data *>(destination);
            vassert_tag_debug_untracked_jul_11_2011(3456,
                static_cast<void const *>(dest_data->definition) == resource_field->block_definition,
                "dest_data->definition==resource_field->definition");

            s_tag_field field;
            field.name = "";
            field.type = _field_data;
            field.definition = source_data->definition;
            tag_field_copy(&field, dest_data, source_data);
            break;
        }

        case 3:
        {
            s_tag_block const * source_block = static_cast<s_tag_block const *>(input);
            vassert_tag_debug_untracked_jul_11_2011(3471,
                source_block->definition == resource_field->block_definition,
                "source_block->definition==resource_field->definition");

            s_tag_block * dest_block = static_cast<s_tag_block *>(destination);
            vassert_tag_debug_untracked_jul_11_2011(3474,
                dest_block->definition == resource_field->block_definition,
                "dest_block->definition==resource_field->definition");

            duplicate_recursive_tag_block_elements(source_block, dest_block);
            break;
        }

        case 4:
            // References were remapped during preparation.
            break;

        case 5:
        {
            s_tag_block const * source_block = static_cast<s_tag_block const *>(input);
            vassert_tag_debug_untracked_jul_11_2011(3489,
                source_block->definition == resource_field->block_definition,
                "source_block->definition==resource_field->definition");

            s_tag_block * dest_block = static_cast<s_tag_block *>(destination);
            vassert_tag_debug_untracked_jul_11_2011(3492,
                dest_block->definition == resource_field->block_definition,
                "dest_block->definition==resource_field->definition");

            long end_index = dest_block->count;
            for (long source_index = 0; source_index < source_block->count; ++source_index)
            {
                long match_index = tag_block_find_element_in_range(dest_block, 0, end_index,
                    source_block, source_index, resource_field->match_reference);
                if (match_index == NONE)
                {
                    long new_index = tag_block_add_element(dest_block);
                    if (new_index != NONE)
                        duplicate_recursive_tag_block(source_block, source_index, dest_block, new_index);
                }
            }
            break;
        }

        case 6:
        {
            s_tag_block const * source_block = static_cast<s_tag_block const *>(input);
            vassert_tag_debug_untracked_jul_11_2011(3517,
                source_block->definition == resource_field->block_definition,
                "source_block->definition==resource_field->definition");

            s_tag_block * dest_block = static_cast<s_tag_block *>(destination);
            vassert_tag_debug_untracked_jul_11_2011(3520,
                dest_block->definition == resource_field->block_definition,
                "dest_block->definition==resource_field->definition");

            for (long source_index = 0; source_index < source_block->count; ++source_index)
            {
                long match_index = tag_block_find_element(dest_block, source_block, source_index,
                    resource_field->match_reference);
                if (match_index != NONE)
                    duplicate_recursive_tag_block(source_block, source_index, dest_block, match_index);
            }
            break;
        }

        case 7:
            memcpy(destination, input, sizeof(long));
            break;

        default:
            dwarn(NULL);
            break;
        }
    }
}

// Retail 0x832E8158 stores the two arguments and immediately returns.
void scenario_resource_save_begin(scenario_resources_definition *, bool)
{
}

void scenario_resource_prepare_block_for_merge(
    scenario_resource_field_definition const * resource_field, long resource_index,
    void * resource_data, scenario * scenario_data)
{
    void * input = offset_pointer(resource_data, resource_field->resource_offset);
    void * destination = offset_pointer(scenario_data, resource_field->scenario_offset);
    switch (resource_field->type)
    {
    case 3:
    case 4:
    case 5:
    case 6:
        {
            s_tag_block * source_block = static_cast<s_tag_block *>(input);
            vassert_tag_debug_untracked_jul_11_2011(2530,
                source_block->definition == resource_field->block_definition,
                "source_block->definition==resource_field->definition");

            s_tag_block * dest_block = static_cast<s_tag_block *>(destination);
            vassert_tag_debug_untracked_jul_11_2011(2533,
                dest_block->definition == resource_field->block_definition,
                "dest_block->definition==resource_field->definition");

            if (resource_field->type == 4 && dest_block->count && !source_block->count)
                break;

            {
                long * old_to_new_block_index_map = static_cast<long *>(
                    _alloca(source_block->count * sizeof(long)));
                assert_tag_debug_untracked_jul_11_2011(2547, old_to_new_block_index_map);
                long next = dest_block->count;
                for (long source_index = 0; source_index < source_block->count; ++source_index)
                {
                    switch (resource_field->type)
                    {
                    case 3:
                        old_to_new_block_index_map[source_index] = source_index + dest_block->count;
                        break;
                    case 4:
                    case 6:
                        old_to_new_block_index_map[source_index] = tag_block_find_element(
                            dest_block, source_block, source_index, resource_field->match_reference);
                        break;
                    case 5:
                        {
                            long new_index = tag_block_find_element(
                                dest_block, source_block, source_index, resource_field->match_reference);
                            if (new_index == NONE)
                            {
                                new_index = next;
                                ++next;
                            }
                            old_to_new_block_index_map[source_index] = new_index;
                        }
                        break;
                    default:
                        dwarn(NULL);
                        break;
                    }
                }
                tag_block_indexes_adjust(resource_index, source_block, old_to_new_block_index_map, source_block->count);
            }
        }
        break;
    }
}

bool scenario_resource_load(long scenario_index, scenario_resources_definition const * resources_definition,
    e_scenario_resource_type type, bool resolve_children)
{
    vassert_tag_debug_untracked_jul_11_2011(3553,
        VALID_INDEX(type, k_scenario_resource_type_count),
        "VALID_INDEX(type, NUMBER_OF_SCENARIO_RESOURCE_TYPES)");

    bool success = false;
    scenario_resource_reference * resource = scenario_resources_try_to_get_resource(resources_definition, type);
    if (resource)
    {
        scenario_resource_private_definition const * definition = get_resource_definition(type);
        long tag_index = resource->reference.index;
        if (tag_index != NONE)
        {
            long loadable_tag_index = get_loadable_tag_index(tag_index, resolve_children);
            scenario_resource_merge(scenario_index, loadable_tag_index, definition->fields);
            unload_resource_tag_index(scenario_index, loadable_tag_index);
            resource->reference.index = NONE;
            success = true;
        }
        else if (resource->reference.group_tag == NONE)
        {
            success = true;
        }
        else
        {
            generate_event(_event_warning, "missing scenario resource '%s'", tag_group_get(definition->group_tag)->name);
        }
    }
    else if (scenario_resource_offsets[type] == -1)
    {
        success = true;
    }
    return success;
}

bool scenario_rebuild_hs_source(long scenario_index)
{
    bool active = true;
    bool success = true;
    struct scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    char path[256];
    char file_name[256];
    s_file_reference file;
    s_file_reference directory;
    hs_build_source_directory(tag_get_name(scenario_index), path, sizeof(path), file_name, sizeof(file_name));
    file_reference_create_from_path(&file, path, true);
    file_reference_create_from_path(&directory, "data\\globals", true);
    ai_fragments_handle_rebuild_hs_source(scenario_index, path);
    ai_performances_handle_rebuild_hs_source(scenario_index, path);

    active = !scenario_has_split_hs_source(scenario_index);
    if (active)
    {
        bool loaded = true;
        s_file_reference input[16];
        tag_block_delete_all_elements(&scenario->hs_source_files);
        file_reference_create_from_path(&input[0], "data\\globals\\global_scripts.hsc", false);
        short count = static_cast<short>(find_files(0, &file, 15, input + 1));
        qsort(&input[1], count, sizeof(s_file_reference), alphabetize_file_references);

        short i;
        for (i = 0; i < count + 1; ++i)
        {
            char extension[256];
            file_reference_get_name(&input[i], 8, extension);
            if (ascii_stricmp(extension, "hsc") == 0)
            {
                long source_index = tag_block_add_element(&scenario->hs_source_files);
                if (source_index != NONE)
                {
                    hs_source_file * source = static_cast<hs_source_file *>(tag_block_get_element_with_size(
                        &scenario->hs_source_files, source_index, sizeof(hs_source_file)));
                    if (!hs_initialize_source_file(source, &input[i]))
                    {
                        if (i == 0)
                        {
                            csstrnzcpy(source->name, "global_scripts", sizeof(source->name));
                            tag_data_resize(&source->source, 1);
                            *static_cast<char *>(tag_data_get_pointer(&source->source, 0, 1)) = '\0';
                        }
                        else
                        {
                            tag_block_delete_element(&scenario->hs_source_files, source_index);
                        }
                        loaded = i == 0 && !file_exists(&input[0]);
                    }
                }
                else
                {
                    loaded = false;
                }
            }
        }
    }
    else
    {
        success = scenario_save_split_hs_source(scenario_index);
        if (success)
            success = scenario_merge_hs_source(scenario_index);
    }
    return success;
}

int alphabetize_file_references(void const * left, void const * right)
{
    s_file_reference const * a = static_cast<s_file_reference const *>(left);
    s_file_reference const * b = static_cast<s_file_reference const *>(right);
    char title[256];
    char filename[256];
    file_reference_get_name(a, 4, title);
    file_reference_get_name(b, 4, filename);
    return ascii_stricmp(title, filename);
}

bool scenario_save_split_hs_source(long scenario_index)
{
    bool active = true;
    bool success = true;
    struct scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    char path[256];
    char file_name[256];
    s_file_reference reference;
    s_file_reference directory;
    hs_build_source_directory(tag_get_name(scenario_index), path, sizeof(path), file_name, sizeof(file_name));
    file_reference_create_from_path(&reference, path, true);
    file_reference_create_from_path(&directory, "data\\globals", true);

    active = scenario_has_split_hs_source(scenario_index);
    if (active)
    {
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&scenario->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        s_tag_block * block = &definition->hs_source_files;
        long reference_count = block->count;
        long reference_index;
        for (reference_index = 0; reference_index < reference_count; ++reference_index)
        {
            s_tag_reference * element = static_cast<s_tag_reference *>(
                tag_block_get_element_with_size(block, reference_index, sizeof(s_tag_reference)));
            if (element->index != NONE && !tag_file_read_only(element->group_tag, element->name))
            {
                hs_source_file * file = static_cast<hs_source_file *>(tag_get('hsc*', element->index));
                if (!(file->flags & 1UL))
                {
                    bool globals = csstristr(element->name, "globals\\") == element->name;
                    tag_block_delete_all_elements(&file->external_references);
                    bool result = hs_rebuild_source_file(file, globals ? &directory : &reference) &&
                        (globals ? true : duplicate_recursive_tag_block_elements(
                            &scenario->hs_references, &file->external_references)) &&
                        tag_save(element->index);
                    success = success && result;
                    if (result)
                    {
                        output_message("rebuilt '%s' successfully", tag_name_strip_path(element->name));
                    }
                    else
                    {
                        generate_event(_event_warning, "couldn't recompile source file '%s'", tag_name_strip_path(element->name));
                    }
                }
            }
        }
    }
    return success;
}

bool scenario_merge_hs_source(long scenario_index)
{
    bool success = true;
    struct scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    if (scenario_has_split_hs_source(scenario_index))
    {
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&scenario->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        s_tag_block * list = &definition->hs_source_files;
        long reference_count = list->count;
        s_tag_block * block = &scenario->hs_source_files;
        tag_block_delete_all_elements(block);

        long reference_index;
        for (reference_index = 0; reference_index < reference_count; ++reference_index)
        {
            s_tag_reference * reference = static_cast<s_tag_reference *>(
                tag_block_get_element_with_size(list, reference_index, sizeof(s_tag_reference)));
            if (reference->index != NONE || resolve_tag_reference_tracked(scenario_index, reference))
            {
                long new_index = tag_block_add_element(block);
                s_tag_block * source = tag_get_root_block(reference->index);
                if (new_index != NONE && duplicate_recursive_tag_block(source, 0, block, new_index))
                {
                    output_message("loaded script '%s'", tag_name_strip_path(reference->name));
                }
                else
                {
                    success = false;
                    break;
                }
            }
            else
            {
                generate_event(_event_warning, "missing script file '%s'", tag_name_strip_path(reference->name));
            }
        }
    }
    if (success)
        hs_scenario_clean(scenario);
    else
        generate_event(_event_warning, "couldn't merge script files");
    return success;
}

bool scenario_split_hs_source(long scenario_index)
{
    bool success = false;
    if (!tag_file_read_only(tag_get_group_tag(scenario_index), tag_get_name(scenario_index)))
    {
        scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        if (scenario_resource_make_valid_for_scenario(scenario_index))
        {
            s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
                tag_block_get_element_with_size(&scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
            s_tag_block * block = &definition->hs_source_files;
            if (block->count == 0)
            {
                s_tag_block * source = &scenario_data->hs_source_files;
                tag_block_resize(block, source->count);

                char file_path[256];
                char directory[256];
                hs_build_source_directory(tag_get_name(scenario_index), file_path, sizeof(file_path), directory, sizeof(directory));
                long total = block->count;
                long index;
                for (index = 0; index < total; ++index)
                {
                    s_tag_reference * reference = static_cast<s_tag_reference *>(
                        tag_block_get_element_with_size(block, index, sizeof(s_tag_reference)));
                    hs_source_file * script = static_cast<hs_source_file *>(
                        tag_block_get_element_with_size(&scenario_data->hs_source_files, index, sizeof(hs_source_file)));
                    char path[256];
                    if (index == 0)
                    {
                        csstrnzcpy(path, "globals\\global_scripts", sizeof(path));
                    }
                    else
                    {
                        csstrnzcpy(path, directory, sizeof(path));
                        csstrnzcat(path, "\\", sizeof(path));
                        csstrnzcat(path, script->name, sizeof(path));
                    }

                    tag_reference_set(reference, 'hsc*', path);
                    if (!resolve_tag_reference_tracked(scenario_index, reference))
                    {
                        if (index != 0 || script->source.size > 1)
                        {
                            reference->index = tag_new(reference->group_tag, reference->name);
                            if (reference->index != NONE)
                            {
                                s_tag_block * root = tag_get_root_block(reference->index);
                                hs_source_file * destination = static_cast<hs_source_file *>(
                                    tag_block_get_element_with_size(root, 0, sizeof(hs_source_file)));
                                tag_block_delete_all_elements(&destination->external_references);
                                bool result = duplicate_recursive_tag_block(source, index, root, 0)
                                    && (index == 0 ? true : duplicate_recursive_tag_block_elements(
                                        &scenario_data->hs_references, &destination->external_references))
                                    && tag_save(reference->index);
                                success = result || index == 0;
                                if (result)
                                    output_message("successfully split out script '%s'", tag_name_strip_path(path));
                                else
                                    output_message("could not create script tag for '%s'", tag_name_strip_path(path));
                            }
                            else
                            {
                                generate_event(_event_warning, "couldn't add another scripted resource file");
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "couldn't find global script resource");
                            success = true;
                        }
                    }
                    else
                    {
                        output_message("found existing script tag '%s'", tag_name_strip_path(path));
                        success = true;
                    }
                }

                if (!success)
                {
                    generate_event(_event_warning, "couldn't split out scripts");
                    tag_block_delete_all_elements(block);
                }
            }
            else
            {
                generate_event(_event_warning, "scripts already split out");
            }
        }
    }
    else
    {
        generate_event(_event_warning, "can't split scripts; scenario is read only");
    }

    if (success)
        scenario_rebuild_hs_source(scenario_index);
    return success;
}

bool scenario_add_hs_source(long scenario_index, char const * path, short * source_index, bool report_errors)
{
    bool success = false;
    struct scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    if (source_index)
        *source_index = NONE;

    if (scenario->scenario_resources.count != 0)
    {
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&scenario->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        s_tag_block * block = &definition->hs_source_files;
        if (block->count >= 1)
        {
            s_file_reference file;
            char directory[256];
            char file_path[256];
            char destination[256];
            file_reference_create_from_path(&file, path, false);
            file_reference_get_directory(&file, directory);
            hs_build_source_directory(tag_get_name(scenario_index), file_path, sizeof(file_path), destination, sizeof(destination));

            bool initialized = false;
            bool found = false;
            char name[256];
            char tag_name[256];
            file_reference_get_name(&file, 5, name);
            file_reference_get_name(&file, 4, tag_name);

            long end_index = block->count;
            long reference_count;
            for (reference_count = 0; reference_count < end_index; ++reference_count)
            {
                s_tag_reference * reference = static_cast<s_tag_reference *>(
                    tag_block_get_element_with_size(block, reference_count, sizeof(s_tag_reference)));
                if (csstristr(reference->name, "globals\\") != reference->name)
                    break;
            }

            long next_index;
            if (ascii_stricmp(file_path, directory) == 0)
            {
                initialized = true;
                for (next_index = reference_count; next_index < end_index; ++next_index)
                {
                    s_tag_reference * reference = static_cast<s_tag_reference *>(
                        tag_block_get_element_with_size(block, next_index, sizeof(s_tag_reference)));
                    long compare = ascii_stricmp(tag_name_strip_path(reference->name), tag_name);
                    if (compare > 0)
                        break;
                    else if (compare == 0)
                    {
                        if (source_index)
                            *source_index = static_cast<short>(next_index);
                        found = true;
                        break;
                    }
                }
            }
            else if (ascii_stricmp("data\\globals", directory) == 0)
            {
                initialized = true;
                for (next_index = 0; next_index < reference_count; ++next_index)
                {
                    s_tag_reference * reference = static_cast<s_tag_reference *>(
                        tag_block_get_element_with_size(block, next_index, sizeof(s_tag_reference)));
                    long compare = ascii_stricmp(tag_name_strip_path(reference->name), tag_name);
                    if (compare > 0)
                        break;
                    else if (compare == 0)
                    {
                        if (source_index)
                            *source_index = static_cast<short>(next_index);
                        found = true;
                        break;
                    }
                }
            }

            if (initialized)
            {
                if (!found)
                {
                    long new_index = tag_block_insert_element(block, next_index);
                    success = new_index != NONE && create_hs_source_file(&file, name + strlen("data\\"),
                        static_cast<s_tag_reference *>(tag_block_get_element_with_size(block, new_index, sizeof(s_tag_reference))));
                    if (success)
                    {
                        if (source_index)
                            *source_index = static_cast<short>(new_index);
                    }
                    else
                    {
                        if (report_errors)
                            generate_event(_event_warning, "couldn't add another script file");
                        if (new_index != NONE)
                            tag_block_delete_element(block, new_index);
                    }
                }
                else if (report_errors)
                {
                    generate_event(_event_warning, "script '%s' already part of scenario", tag_name_strip_path(tag_name));
                }
            }
            else if (report_errors)
            {
                generate_event(_event_warning, "script '%s' is not in the right place", tag_name);
            }
        }
        else if (report_errors)
        {
            generate_event(_event_warning, "scripts haven't been split");
        }
    }
    else if (report_errors)
    {
        generate_event(_event_warning, "scripts haven't been split");
    }

    return success;
}

bool create_hs_source_file(s_file_reference * file, char const * tag_name, s_tag_reference * reference)
{
    bool success = false;
    char filename[256];
    file_reference_get_name(file, 4, filename);
    if (strlen(filename) < 32)
    {
        tag_reference_set(reference, 'hsc*', tag_name);
        if (!tag_file_exists('hsc*', tag_name))
        {
            reference->index = tag_new('hsc*', tag_name);
            if (reference->index != NONE)
            {
                hs_source_file * source = static_cast<hs_source_file *>(tag_get('hsc*', reference->index));
                success = hs_initialize_source_file(source, file) && tag_save(reference->index);
            }
        }
        else
        {
            reference->index = tag_loaded('hsc*', tag_name);
            success = true;
        }
    }
    else
    {
        generate_event(_event_error,
            "design:hs: Unable to add script file %s to scenario because the script filename is too damn long!", filename);
    }

    return success;
}

bool scenario_set_active_ai_resource(long scenario_index, scenario_ai_resource_type type)
{
    bool success = false;
    if (type >= 0 && type < k_scenario_ai_resource_type_count && scenario_has_split_ai_resources(scenario_index))
    {
        scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        if (type < definition->ai_resources.count)
        {
            s_tag_reference * reference = static_cast<s_tag_reference *>(
                tag_block_get_element_with_size(&definition->ai_resources, type, sizeof(s_tag_reference)));
            if (resolve_tag_reference_tracked(scenario_index, reference))
            {
                long resource_index = get_loadable_tag_index(reference->index, true);
                success = scenario_update_split_ai(scenario_index, resource_index, _split_ai_load);
                unload_resource_tag_index(scenario_index, resource_index);
                reference->index = NONE;
            }

            if (success)
                default_scenario_ai_type = type;
            else
                generate_event(_event_warning, "couldn't load ai resource");
        }
        else
        {
            generate_event(_event_warning, "ai resource type '%d' out of range", type);
        }
    }
    return success;
}

bool scenario_save_ai_resource(long scenario_index, scenario_ai_resource_type type)
{
    bool success = false;
    if (type >= 0 && type < k_scenario_ai_resource_type_count && scenario_has_split_ai_resources(scenario_index))
    {
        long resource_index = tag_new('ai**', "");
        if (resource_index != NONE)
        {
            success = scenario_update_split_ai(scenario_index, resource_index, _split_ai_save);
            if (success)
            {
                scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
                s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
                    tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
                if (type < definition->ai_resources.count)
                {
                    s_tag_reference * reference = static_cast<s_tag_reference *>(
                        tag_block_get_element_with_size(&definition->ai_resources, type, sizeof(s_tag_reference)));
                    long tag_index = tag_loaded(reference->group_tag, reference->name);
                    if (tag_index != NONE)
                        tag_unload(tag_index);

                    success = tag_rename(resource_index, reference->name) && tag_save(resource_index);
                    if (!success)
                        generate_event(_event_warning, "couldn't save ai resource");
                }
                else
                {
                    generate_event(_event_warning, "ai resource type '%d' out of range", type);
                }
            }
            else
            {
                generate_event(_event_warning, "problem updating ai resource", type);
            }
            tag_unload(resource_index);
        }
    }
    return success;
}

void scenario_reset_ai_resource_names(long scenario_index)
{
    if (scenario_has_split_ai_resources(scenario_index))
    {
        scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        s_tag_block * list = &definition->ai_resources;
        for (long type_index = 0; type_index < MIN(list->count, k_scenario_ai_resource_type_count); ++type_index)
        {
            s_tag_reference * reference = static_cast<s_tag_reference *>(
                tag_block_get_element_with_size(list, type_index, sizeof(s_tag_reference)));
            char const * tag_name = tag_get_name(scenario_index);
            char path[256];
            csstrnzcpy(path, tag_name, sizeof(path));
            if (strrchr(path, '\\'))
                *strrchr(path, '\\') = 0;
            else
                path[0] = 0;
            csstrnzcat(path, "\\ai_resources\\", sizeof(path));
            csstrnzcat(path, tag_name_strip_path(tag_name), sizeof(path));
            csstrnzcat(path, "_", sizeof(path));
            csstrnzcat(path, scenario_ai_resource_names[type_index], sizeof(path));
            tag_reference_set(reference, 'ai**', path);
        }
    }
}

bool scenario_split_ai_resources(long scenario_index, scenario_ai_resource_type type)
{
    bool success = false;
    if (type >= 0 && type < k_scenario_ai_resource_type_count && scenario_resource_make_valid_for_scenario(scenario_index))
    {
        bool original = tag_exists(tag_get_group_tag(scenario_index), tag_get_name(scenario_index));
        scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        s_tag_block * list = &definition->ai_resources;
        if (list->count < k_scenario_ai_resource_type_count || !original)
        {
            long start_index = original ? list->count : 0;
            if (tag_block_resize(list, k_scenario_ai_resource_type_count))
            {
                for (long type_index = start_index; type_index < k_scenario_ai_resource_type_count; ++type_index)
                {
                    s_tag_reference * reference = static_cast<s_tag_reference *>(
                        tag_block_get_element_with_size(list, type_index, sizeof(s_tag_reference)));
                    char const * tag_name = tag_get_name(scenario_index);
                    char path[256];
                    csstrnzcpy(path, tag_name, sizeof(path));
                    if (strrchr(path, '\\'))
                        *strrchr(path, '\\') = 0;
                    else
                        path[0] = 0;
                    csstrnzcat(path, "\\ai_resources\\", sizeof(path));
                    csstrnzcat(path, tag_name_strip_path(tag_name), sizeof(path));
                    csstrnzcat(path, "_", sizeof(path));
                    csstrnzcat(path, scenario_ai_resource_names[type_index], sizeof(path));
                    tag_reference_set(reference, 'ai**', path);

                    if (!resolve_tag_reference_tracked(scenario_index, reference))
                    {
                        reference->index = tag_new('ai**', path);
                        if (!tag_save(reference->index))
                            generate_event(_event_warning, "couldn't save out ai resource '%s'", scenario_ai_resource_names[type_index]);
                    }
                    if (reference->index != NONE)
                    {
                        tag_unload(reference->index);
                        reference->index = NONE;
                    }
                }
            }
            else
            {
                generate_event(_event_warning, "couldn't resize ai resource block");
            }
        }

        if (scenario_save_ai_resource(scenario_index, type))
            success = true;
        else
            generate_event(_event_warning, "couldn't save out ai resource");
    }
    if (success)
        default_scenario_ai_type = type;
    return success;
}

bool scenario_merge_ai_resources(long scenario_index, bool active_only)
{
    bool success = true;
    if (scenario_has_split_ai_resources(scenario_index))
    {
        if (!active_only)
        {
            scenario * data = static_cast<scenario *>(tag_get('scnr', scenario_index));
            s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
                tag_block_get_element_with_size(&data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
            long index;
            for (index = 0; index < definition->ai_resources.count; ++index)
            {
                s_tag_reference * reference = static_cast<s_tag_reference *>(
                    tag_block_get_element_with_size(&definition->ai_resources, index, sizeof(s_tag_reference)));
                if (resolve_tag_reference_tracked(scenario_index, reference))
                {
                    long resource_index = get_loadable_tag_index(reference->index, true);
                    if (index == 0)
                    {
                        scenario_update_split_ai(scenario_index, resource_index, _split_ai_load);
                    }
                    else
                    {
                        scenario_update_split_ai(scenario_index, resource_index, _split_ai_adjust_indexes);
                        scenario_update_split_ai(scenario_index, resource_index, _split_ai_append);
                    }
                    unload_resource_tag_index(scenario_index, resource_index);
                    reference->index = NONE;
                }
            }
        }
        else
        {
            scenario_set_active_ai_resource(scenario_index, static_cast<scenario_ai_resource_type>(default_scenario_ai_type));
        }
    }
    return success;
}

bool scenario_update_split_ai(long scenario_index, long ai_resource_index, split_ai_action action)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(4627, action!=_split_ai_delete);
    assert_tag_debug_untracked_jul_11_2011(4628, scenario_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(4629, ai_resource_index!=NONE);

    if (action != _split_ai_save)
        scenario_ai_resource_update_references(scenario_index, ai_resource_index);

    success = scenario_update_split_ai_recursive(scenario_index, ai_resource_index,
        tag_get_root_block(scenario_index), tag_get_root_block(ai_resource_index), action);
    return success;
}

void scenario_ai_resource_update_references(long scenario_index, long ai_resource_index)
{
    void * data = tag_get('ai**', ai_resource_index);
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));

    for (long field_index = 0; field_index < NUMBEROF(ai_resource_fields); ++field_index)
    {
        scenario_resource_field_definition const * resource_field = &ai_resource_fields[field_index];
        if (resource_field->type != _scenario_resource_field_end)
        {
            assert_tag_debug_untracked_jul_11_2011(4492, resource_field->type==_scenario_resource_block_master_by_index || resource_field->type==_scenario_resource_block_object_names);
            s_tag_block * destination = static_cast<s_tag_block *>(offset_pointer(data, resource_field->resource_offset));
            s_tag_block * source = static_cast<s_tag_block *>(offset_pointer(scenario_data, resource_field->scenario_offset));
            if (destination->count == 0 && source->count > 0)
                duplicate_recursive_tag_block_elements(source, destination);
        }
    }

    scenario_resource_merge(scenario_index, ai_resource_index, ai_resource_fields);
}

bool scenario_update_split_ai_recursive(long scenario_index, long ai_resource_index,
    s_tag_block * scenario_block, s_tag_block * ai_block, split_ai_action action)
{
    bool success = true;
    c_tag_field_scanner scenario_scanner(scenario_block->definition, scenario_block->address);
    scenario_scanner.add_scan_type(_field_block);
    while (scenario_scanner.next())
    {
        s_tag_block_definition const * block_definition =
            static_cast<s_tag_block_definition const *>(scenario_scanner.definition());
        c_tag_field_scanner source(ai_block->definition, ai_block->address);
        source.add_scan_type(_field_block);
        while (source.next())
        {
            if (source.definition() == block_definition)
            {
                if (block_is_ai_struct_block(block_definition) &&
                    (action == _split_ai_append || (scenario_block->count && action == _split_ai_adjust_indexes)))
                {
                    s_tag_block * destination = static_cast<s_tag_block *>(const_cast<void *>(scenario_scanner.address()));
                    s_tag_block const * block = static_cast<s_tag_block const *>(source.address());
                    if (block->count > 0)
                    {
                        assert_tag_debug_untracked_jul_11_2011(4587, block_definition->maximum_element_count==1);
                        tag_block_resize(destination, 1);
                        success = scenario_update_split_ai_recursive(scenario_index, ai_resource_index,
                            static_cast<s_tag_block *>(const_cast<void *>(scenario_scanner.address())),
                            static_cast<s_tag_block *>(const_cast<void *>(source.address())), action);
                    }
                }
                else
                {
                    success = scenario_handle_split_ai_action(scenario_index, ai_resource_index,
                        static_cast<s_tag_block *>(const_cast<void *>(scenario_scanner.address())),
                        static_cast<s_tag_block *>(const_cast<void *>(source.address())), action);
                }

                if (!success)
                {
                    generate_event(_event_error, "couldn't copy ai block '%s'", source.name());
                    break;
                }
            }
        }
    }
    return success;
}

bool block_is_ai_struct_block(s_tag_block_definition const * block_definition)
{
    bool result = false;
    long index;
    for (index = 0; index < NUMBEROF(ai_struct_blocks); ++index)
    {
        if (ai_struct_blocks[index] == block_definition)
        {
            result = true;
            break;
        }
    }
    return result;
}

bool scenario_prepare_for_split_ai(scenario * scenario_data)
{
    bool success = false;
    s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
        tag_block_get_element_with_size(&scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
    if (VALID_INDEX(default_scenario_ai_type, definition->ai_resources.count))
    {
        s_tag_reference * reference = static_cast<s_tag_reference *>(tag_block_get_element_with_size(
            &definition->ai_resources, default_scenario_ai_type, sizeof(s_tag_reference)));
        if (reference_points_somewhere(reference) && tag_file_exists(reference->group_tag, reference->name))
        {
            s_tag_block root;
            tag_block_initialize(&root, scenario_group.header_block_definition);
            root.count = 1;
            root.address = scenario_data;

            s_tag_block resource;
            tag_block_initialize(&resource, scenario_ai_resource_group.header_block_definition);
            success = scenario_update_split_ai_recursive(NONE, NONE, &root, &resource, _split_ai_delete);
        }
    }
    return success;
}

bool scenario_handle_split_ai_action(long scenario_index, long ai_resource_index,
    s_tag_block * scenario_block, s_tag_block * ai_block, split_ai_action action)
{
    bool success = false;
    if (action != _split_ai_save && block_is_ignored_on_load_block(scenario_block->definition))
    {
        success = true;
    }
    else
    {
        switch (action)
        {
        case _split_ai_delete:
            tag_block_delete_all_elements(scenario_block);
            success = true;
            break;

        case _split_ai_load:
            tag_block_delete_all_elements(scenario_block);
            success = duplicate_recursive_tag_block_elements(ai_block, scenario_block);
            break;

        case _split_ai_save:
            tag_block_delete_all_elements(ai_block);
            success = duplicate_recursive_tag_block_elements(scenario_block, ai_block);
            break;

        case _split_ai_adjust_indexes:
            if (scenario_block->count && ai_block->count)
            {
                short index;
                long * data = static_cast<long *>(_alloca(sizeof(long) * ai_block->count));
                for (index = 0; index < ai_block->count; ++index)
                    data[index] = index + scenario_block->count;
                tag_block_indexes_adjust(ai_resource_index, ai_block, data, ai_block->count);
            }
            success = true;
            break;

        case _split_ai_append:
            success = duplicate_recursive_tag_block_elements(ai_block, scenario_block);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(4732, "unsupported split_ai_action");
            break;
        }
    }
    return success;
}

bool block_is_ignored_on_load_block(s_tag_block_definition const * block_definition)
{
    bool result = false;
    long index;
    for (index = 0; index < NUMBEROF(ai_resource_fields); ++index)
    {
        if (ai_resource_fields[index].block_definition == block_definition)
        {
            result = true;
            break;
        }
    }
    return result;
}

bool scenario_active_ai_resource_editable(long scenario_index)
{
    bool success = true;
    if (scenario_has_split_ai_resources(scenario_index))
    {
        scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
        s_scenario_split_resource * definition = static_cast<s_scenario_split_resource *>(
            tag_block_get_element_with_size(&scenario_data->scenario_resources, 0, sizeof(s_scenario_split_resource)));
        scenario_ai_resource_type type = scenario_get_active_ai_type();
        if (type < definition->ai_resources.count)
        {
            s_tag_reference * reference = static_cast<s_tag_reference *>(tag_block_get_element_with_size(
                &definition->ai_resources, type, sizeof(s_tag_reference)));
            success = !tag_file_read_only(reference->group_tag, reference->name);
        }
    }
    return success;
}

bool scenario_resource_make_valid_for_scenario(long scenario_index)
{
    scenario * scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
    if (!tag_file_read_only(tag_get_group_tag(scenario_index), tag_get_name(scenario_index)) &&
        scenario_data->scenario_resources.count == 0)
    {
        tag_block_add_element(&scenario_data->scenario_resources);
    }
    return scenario_data->scenario_resources.count > 0;
}

bool scenario_cluster_data_is_dirty(long scenario_index, long structure_bsp_index)
{
    c_tag_dependency_suppressor state;
    bool result = false;
    struct scenario const * scenario = static_cast<struct scenario const *>(tag_get('scnr', scenario_index));
    s_tag_reference const * reference = global_structure_bsp_tag_reference_get(scenario, structure_bsp_index);
    long index = tag_loaded(reference->group_tag, reference->name);
    if (index != NONE)
    {
        struct structure_bsp const * structure_bsp =
            static_cast<struct structure_bsp const *>(tag_get(STRUCTURE_BSP_TAG, index));
        s_scenario_cluster_data const * data = static_cast<s_scenario_cluster_data const *>(
            tag_block_get_element_with_size(&scenario->cluster_data, structure_bsp_index, sizeof(s_scenario_cluster_data)));
        result = result || data->cluster_centroids.count != structure_bsp->clusters.count;
        if (global_structure_bsp_tag_source_get(scenario, structure_bsp_index) == 0)
            result = result || data->bsp_checksum != structure_bsp->checksum;
    }
    return result;
}

void scenario_cluster_data_update(long scenario_index, long structure_bsp_index)
{
    struct scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', scenario_index));
    s_tag_reference const * reference = global_structure_bsp_tag_reference_get(scenario, structure_bsp_index);
    long index = reference->index;
    if (index != NONE)
    {
        struct structure_bsp const * structure_bsp =
            static_cast<struct structure_bsp const *>(tag_get(STRUCTURE_BSP_TAG, index));
        s_scenario_cluster_data * data = static_cast<s_scenario_cluster_data *>(
            tag_block_get_element_with_size(&scenario->cluster_data, structure_bsp_index, sizeof(s_scenario_cluster_data)));
        bool result = scenario_cluster_data_is_dirty(scenario_index, structure_bsp_index);
        if (result)
        {
            long count = structure_bsp->clusters.count;
            data->bsp_checksum = structure_bsp->checksum;
            tag_block_resize(&data->acoustics, count);
            tag_block_resize(&data->cluster_centroids, count);
            tag_block_resize(&data->atmospheric_properties, count);
            tag_block_resize(&data->camera_fx_properties, count);
            for (long cluster_index = 0; cluster_index < structure_bsp->clusters.count; ++cluster_index)
            {
                structure_cluster const * entry = static_cast<structure_cluster const *>(tag_block_get_element_with_size(
                    &structure_bsp->clusters, cluster_index, sizeof(structure_cluster)));
                s_scenario_cluster_property * acoustics = static_cast<s_scenario_cluster_property *>(
                    tag_block_get_element_with_size(&data->acoustics, cluster_index, sizeof(s_scenario_cluster_property)));
                s_scenario_cluster_property * property = static_cast<s_scenario_cluster_property *>(
                    tag_block_get_element_with_size(&data->atmospheric_properties, cluster_index, sizeof(s_scenario_cluster_property)));
                s_scenario_cluster_property * state = static_cast<s_scenario_cluster_property *>(
                    tag_block_get_element_with_size(&data->camera_fx_properties, cluster_index, sizeof(s_scenario_cluster_property)));
                s_scenario_cluster_property * settings = static_cast<s_scenario_cluster_property *>(
                    tag_block_get_element_with_size(&data->weather_properties, cluster_index, sizeof(s_scenario_cluster_property)));
                real_point3d * origin = static_cast<real_point3d *>(
                    tag_block_get_element_with_size(&data->cluster_centroids, cluster_index, sizeof(real_point3d)));
                acoustics->type = static_cast<short>(entry->acoustics_palette_index == data->default_acoustic_palette ?
                    -1 : entry->acoustics_palette_index);
                property->type = entry->atmosphere_index;
                state->type = entry->camera_fx_index;
                settings->type = entry->weather_index;
                if (entry->bounds.x0 != k_real_max && entry->bounds.x1 != k_real_max &&
                    entry->bounds.y0 != k_real_max && entry->bounds.y1 != k_real_max &&
                    entry->bounds.z0 != k_real_max && entry->bounds.z1 != k_real_max)
                {
                    rectangle3d_center(&entry->bounds, origin);
                }
                else
                {
                    set_real_point3d(origin, k_real_max, k_real_max, k_real_max);
                }
            }
        }
    }
}
