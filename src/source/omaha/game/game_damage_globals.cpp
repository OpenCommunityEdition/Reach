#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_damage_globals.cpp"

/* ---------- headers */

#include "omaha\game\game_damage_globals.h"

#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable damage_decay_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition damage_decay_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim damage_decay_struct_vtable_shim(&damage_decay_struct_legacy_vtable, &damage_decay_struct_manual_fixup);

static s_tag_struct_legacy_vtable damage_globals_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition damage_globals_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim damage_globals_block_struct_definition_vtable_shim(&damage_globals_block_struct_definition_legacy_vtable, &damage_globals_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable shield_boost_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition shield_boost_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim shield_boost_block_struct_definition_vtable_shim(&shield_boost_block_struct_definition_legacy_vtable, &shield_boost_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable armor_modifier_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition armor_modifier_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim armor_modifier_block_struct_definition_vtable_shim(&armor_modifier_block_struct_definition_legacy_vtable, &armor_modifier_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable damage_group_block_struct_definition_legacy_vtable =
{
    NULL,
    game_globals_damage_group_postprocess,
};
static s_tag_struct_manual_fixup_definition damage_group_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim damage_group_block_struct_definition_vtable_shim(&damage_group_block_struct_definition_legacy_vtable, &damage_group_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable game_globals_damage_block_struct_definition_legacy_vtable =
{
    NULL,
    game_globals_damage_globals_postprocess,
};
static s_tag_struct_manual_fixup_definition game_globals_damage_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim game_globals_damage_block_struct_definition_vtable_shim(&game_globals_damage_block_struct_definition_legacy_vtable, &game_globals_damage_block_struct_definition_manual_fixup);

/* ---------- public code */

bool game_globals_damage_group_postprocess(long tag_index, void * element, bool for_editor)
{
    bool success = true;

    if (!for_editor)
    {
        s_damage_group_definition * damage_group = static_cast<s_damage_group_definition *>(element);

        qsort_elements(damage_group->armor_modifiers.address, damage_group->armor_modifiers.count, sizeof(s_armor_modifier_definition), damage_armor_modifier_compare_proc, NULL);
    }

    return success;
}

bool damage_armor_modifier_compare_proc(void const * a, void const * b, void const * context)
{
    return static_cast<s_armor_modifier_definition const *>(a)->name > static_cast<s_armor_modifier_definition const *>(b)->name;
}

bool game_globals_damage_globals_postprocess(long tag_index, void * element, bool for_editor)
{
    bool success = true;

    if (!for_editor)
    {
        s_damage_globals_definition * damage_table = static_cast<s_damage_globals_definition *>(element);

        qsort_elements(damage_table->damage_groups.address, damage_table->damage_groups.count, sizeof(s_damage_group_definition), damage_group_compare_proc, NULL);
    }

    return success;
}

bool damage_group_compare_proc(void const * a, void const * b, void const * context)
{
    return static_cast<s_damage_group_definition const *>(a)->name > static_cast<s_damage_group_definition const *>(b)->name;
}
