#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_collision_filter_definitions.cpp"

/* ---------- headers */

#include "omaha\physics\havok_collision_filter_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- prototypes */

extern void havok_collision_filter_build(s_havok_collision_filter_definition * definition);
extern void havok_collision_filter_fixup(s_havok_collision_filter_definition * definition);

/* ---------- globals */

char const * collision_filter_enum_strings[k_havok_group_count] =
{
    "everything",
    "environment",
    "environment only",
    "small crate",
    "crate",
    "huge crate",
    "item",
    "projectile",
    "machine",
    "early mover machine",
    "creature",
    "biped",
    "dead biped",
    "super collidable ragdoll",
    "ragdoll",
    "vehicle",
    "vehicle friction points",
    "forge dynamic scenary",
    "small expensive plant",
    "expensive plant",
    "proxy",
    "huge vehicle",
    "behemoth",
    "character posture",
    "item blocker",
    "user00",
    "user01",
};

static s_tag_struct_legacy_vtable const havok_collision_filter_group_block_struct_definition_legacy_vtable =
{
    0, 0, 0, 0, 0, havok_collision_filter_group_format, 0
};
static s_tag_struct_manual_fixup_definition const havok_collision_filter_group_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim havok_collision_filter_group_block_struct_definition_vtable_shim(&havok_collision_filter_group_block_struct_definition_legacy_vtable, &havok_collision_filter_group_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const havok_group_filter_filter_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const havok_group_filter_filter_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim havok_group_filter_filter_struct_vtable_shim(&havok_group_filter_filter_struct_legacy_vtable, &havok_group_filter_filter_struct_manual_fixup);

static s_tag_struct_legacy_vtable const havok_collision_filter_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const havok_collision_filter_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim havok_collision_filter_struct_definition_vtable_shim(&havok_collision_filter_struct_definition_legacy_vtable, &havok_collision_filter_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_havok_collision_filter_vtable = { havok_collision_filter_postprocess };
s_tag_group_stream_definition legacy_havok_collision_filter_stream_definition;
s_tag_group_sync_definition legacy_havok_collision_filter_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_havok_collision_filter_vtable_shim(&legacy_havok_collision_filter_vtable, &legacy_havok_collision_filter_stream_definition, &legacy_havok_collision_filter_xsync_declaration);

/* ---------- public code */

bool havok_collision_filter_postprocess(long tag_index, bool for_editor)
{
    s_havok_collision_filter_definition * definition = static_cast<s_havok_collision_filter_definition *>(tag_get(HAVOK_COLLISION_FILTER_DEFINITION_TAG, tag_index));
    tag_block_resize(&definition->groups, k_havok_group_count);
    if (definition->groups.count > 0)
    {
        s_havok_collision_filter_group * everything = static_cast<s_havok_collision_filter_group *>(tag_block_get_element_with_size(&definition->groups, 0, sizeof(s_havok_collision_filter_group)));
        everything->flags = static_cast<unsigned long>(FLAG_64(definition->groups.count) - 1);
    }

    for (long group_index = 0; group_index < definition->groups.count; ++group_index)
    {
        s_havok_collision_filter_group * group = static_cast<s_havok_collision_filter_group *>(tag_block_get_element_with_size(&definition->groups, group_index, sizeof(s_havok_collision_filter_group)));
        for (long other_group_index = 0; other_group_index < definition->groups.count; ++other_group_index)
        {
            s_havok_collision_filter_group * other_group = static_cast<s_havok_collision_filter_group *>(tag_block_get_element_with_size(&definition->groups, other_group_index, sizeof(s_havok_collision_filter_group)));
            if (TEST_BIT(group->flags, other_group_index))
            {
                SET_FLAG(other_group->flags, group_index, true);
            }
        }
    }

    if (!for_editor)
    {
        havok_collision_filter_build(definition);
    }
    return true;
}

char * havok_collision_filter_group_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(197, VALID_INDEX(element_index, k_havok_group_count));
    csnzprintf(buffer, buffer_size, "%s", collision_filter_enum_strings[element_index]);
    return buffer;
}

void havok_collision_filter_fixup(long tag_index)
{
    havok_collision_filter_fixup(static_cast<s_havok_collision_filter_definition *>(tag_get(HAVOK_COLLISION_FILTER_DEFINITION_TAG, tag_index)));
}
