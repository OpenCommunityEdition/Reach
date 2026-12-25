/* ---------- headers */

#include "omaha\sound\sound_language_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable sound_permutation_language_info_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_permutation_language_info_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_permutation_language_info_struct_definition_vtable_shim(&sound_permutation_language_info_struct_definition_legacy_vtable, &sound_permutation_language_info_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable sound_pitch_range_language_info_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_pitch_range_language_info_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_pitch_range_language_info_struct_definition_vtable_shim(&sound_pitch_range_language_info_struct_definition_legacy_vtable, &sound_pitch_range_language_info_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable sound_language_info_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_language_info_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_language_info_block_struct_definition_vtable_shim(&sound_language_info_block_struct_definition_legacy_vtable, &sound_language_info_block_struct_definition_manual_fixup);

/* ---------- public code */

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition sound_language_info_block; // "?sound_language_info_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition sound_language_info_block_struct_definition; // "?sound_language_info_block_struct_definition@@3Us_tag_struct_definition@@A"

