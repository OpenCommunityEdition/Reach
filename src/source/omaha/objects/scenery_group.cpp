#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\scenery_group.cpp"

/* ---------- headers */

#include "omaha\objects\scenery_group.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\models\model_definitions.h"
#include "omaha\physics\collision_model_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * old_pathfinding_policy_enum_strings[k_pathfinding_policy_old_count] =
{
    "Pathfinding DYNAMIC",
    "Pathfinding CUT-OUT",
    "Pathfinding STATIC",
    "Pathfinding NONE",
};

static s_string_list_definition old_pathfinding_policy_enum =
{
    "old_pathfinding_policy_enum",
    NUMBEROF(old_pathfinding_policy_enum_strings),
    old_pathfinding_policy_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 35 },
};

char const * pathfinding_policy_enum_strings[k_pathfinding_policy_count] =
{
    "Pathfinding CUT-OUT",
    "Pathfinding STATIC",
    "Pathfinding DYNAMIC",
    "Pathfinding NONE",
};

s_string_list_definition pathfinding_policy_enum =
{
    "pathfinding_policy_enum",
    NUMBEROF(pathfinding_policy_enum_strings),
    pathfinding_policy_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 43 },
};

static char const * lightmapping_policy_enum_old_strings[k_lightmapping_policy_old_count] =
{
    "Dynamic",
    "Per-Vertex",
};

static s_string_list_definition lightmapping_policy_enum_old =
{
    "lightmapping_policy_enum_old",
    NUMBEROF(lightmapping_policy_enum_old_strings),
    lightmapping_policy_enum_old_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 52 },
};

static char const * lightmapping_policy_enum_strings[k_lightmapping_policy_count] =
{
    "Per-Vertex",
    "Per-Pixel (not implemented)",
    "Dynamic",
};

static s_string_list_definition lightmapping_policy_enum =
{
    "lightmapping_policy_enum",
    NUMBEROF(lightmapping_policy_enum_strings),
    lightmapping_policy_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 58 },
};

static char const * scenery_flags_strings[2] =
{
    "not physical#has no havok representation; will not build physics from collision",
    "use complex activation#tests all clusters for activation instead of just the origin",
};

static s_string_list_definition scenery_flags =
{
    "scenery_flags",
    NUMBEROF(scenery_flags_strings),
    scenery_flags_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 65 },
};

static s_tag_field scenery_fields_v1[] =
{
    { _field_enum, "pathfinding policy", &old_pathfinding_policy_enum, NULL },
    { _field_word_flags, "flags", &scenery_flags, NULL },
    { _field_enum, "lightmapping policy", &lightmapping_policy_enum_old, NULL },
    { _field_pad, "COV", (void const *)2, NULL },
    { _field_useless_pad, NULL, (void const *)120, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field scenery_fields_v2[] =
{
    { _field_explanation, "Pathfinding", "Indicate whether, by default, we should create pathfinding data for this type of scenery", NULL },
    { _field_enum, "pathfinding policy", &old_pathfinding_policy_enum, NULL },
    { _field_word_flags, "flags", &scenery_flags, NULL },
    { _field_explanation, "Lightmapping", "Indicate whether, by default, how we should lightmap this type of scenery", NULL },
    { _field_enum, "lightmapping policy", &lightmapping_policy_enum, NULL },
    { _field_pad, "QLVY", (void const *)2, NULL },
    { _field_useless_pad, NULL, (void const *)120, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field scenery_fields_v3[] =
{
    { _field_explanation, "Pathfinding", "Indicate whether, by default, we should create pathfinding data for this type of scenery", NULL },
    { _field_enum, "pathfinding policy", &pathfinding_policy_enum, NULL },
    { _field_word_flags, "flags", &scenery_flags, NULL },
    { _field_explanation, "Lightmapping", "Indicate whether, by default, how we should lightmap this type of scenery", NULL },
    { _field_enum, "lightmapping policy", &lightmapping_policy_enum, NULL },
    { _field_pad, "WGW", (void const *)2, NULL },
    { _field_useless_pad, NULL, (void const *)120, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenery_field_set[] =
{
    declare_legacy_field_set(scenery_fields_v1, "scenery_fields_v1", sizeof(s_scenery_definition_fields), 0, NONE, scenery_conversion_func_v1_v3),
    declare_legacy_field_set(scenery_fields_v2, "scenery_fields_v2", sizeof(s_scenery_definition_fields), 0, NONE, scenery_conversion_func_v2_v3),
    declare_legacy_field_set(scenery_fields_v3, "scenery_fields_v3", sizeof(s_scenery_definition_fields), 0, NONE, NULL),
};

s_tag_group_legacy_vtable legacy_scenery_vtable = { scenery_postprocess, handle_missing_scenery, NULL, NULL };
s_tag_group_stream_definition legacy_scenery_stream_definition = { NULL, NULL };
s_tag_group_sync_definition legacy_scenery_xsync_declaration = { 0, 0, NULL };
c_legacy_tag_group_vtable_shim legacy_scenery_vtable_shim(
    &legacy_scenery_vtable,
    &legacy_scenery_stream_definition,
    &legacy_scenery_xsync_declaration);

static s_tag_struct_legacy_vtable scenery_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenery_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenery_block_struct_definition_vtable_shim(
    &scenery_block_struct_definition_legacy_vtable,
    &scenery_block_struct_definition_manual_fixup);

static s_tag_struct_definition scenery_block_struct_definition =
{
    "scenery",
    "scenery_group",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    220,
    { 0x8ef5ac73, 0xe1c843b9, 0xa15cc8aa, 0xc9f15e5c },
    scenery_field_set[NUMBEROF(scenery_field_set) - 1].fields,
    scenery_field_set[NUMBEROF(scenery_field_set) - 1].struct_size,
    scenery_field_set[NUMBEROF(scenery_field_set) - 1].size_string,
    scenery_field_set[NUMBEROF(scenery_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenery_field_set) - 1,
    scenery_field_set,
    NUMBEROF(scenery_field_set),
    NUMBEROF(scenery_field_set) > 1 ? &scenery_field_set[NUMBEROF(scenery_field_set) - 2] : NULL,
    false,
    &scenery_block_struct_definition_vtable_shim,
};

static s_tag_block_definition scenery_block =
{
    "scenery",
    "scenery_block",
    1,
    "1",
    &scenery_block_struct_definition,
};

s_tag_group scenery_group =
{
    "scenery",
    3,
    SCENERY_DEFINITION_TAG,
    OBJECT_DEFINITION_TAG,
    1,
    false,
    &legacy_scenery_vtable_shim,
    &scenery_block,
};

/* ---------- public code */

bool scenery_postprocess(long tag_index, bool for_editor)
{
    bool result = true;

    if (!for_editor)
    {
        scenery_definition_fixup(tag_index);
    }

    return result;
}

void scenery_definition_fixup(long tag_index)
{
    s_scenery_definition * scenery = static_cast<s_scenery_definition *>(tag_get(SCENERY_DEFINITION_TAG, tag_index));

    if (scenery->object.object.model.index != NONE)
    {
        s_model_definition * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, scenery->object.object.model.index));

        if (model->physics_model.index == NONE && model->collision_model.index != NONE)
        {
            collision_model_fixup(model->collision_model.index, scenery->object.object.model.index);
        }
    }
}

bool scenery_conversion_func_v1_v3(
    unsigned long group_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements)
{
    s_scenery_definition * old_definition = static_cast<s_scenery_definition *>(old_elements);
    s_scenery_definition * new_definition = static_cast<s_scenery_definition *>(new_elements);

    new_definition->object = old_definition->object;

    new_definition->scenery.flags = old_definition->scenery.flags;

    switch (old_definition->scenery.lightmapping_policy)
    {
    case _lightmapping_policy_old_dynamic:
        new_definition->scenery.lightmapping_policy = _lightmapping_policy_dynamic;
        break;
    case _lightmapping_policy_old_per_vertex:
        new_definition->scenery.lightmapping_policy = _lightmapping_policy_per_vertex;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(149, "unreachable");
        break;
    }

    switch (old_definition->scenery.pathfinding_policy)
    {
    case _pathfinding_policy_old_dynamic:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_dynamic;
        break;
    case _pathfinding_policy_old_cut_out:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_cut_out;
        break;
    case _pathfinding_policy_old_static:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_static;
        break;
    case _pathfinding_policy_old_none:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_none;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(167, "unreachable");
        break;
    }

    return true;
}

bool scenery_conversion_func_v2_v3(
    unsigned long group_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements)
{
    s_scenery_definition * old_definition = static_cast<s_scenery_definition *>(old_elements);
    s_scenery_definition * new_definition = static_cast<s_scenery_definition *>(new_elements);

    new_definition->object = old_definition->object;

    new_definition->scenery.flags = old_definition->scenery.flags;
    new_definition->scenery.lightmapping_policy = old_definition->scenery.lightmapping_policy;

    switch (old_definition->scenery.pathfinding_policy)
    {
    case _pathfinding_policy_old_dynamic:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_dynamic;
        break;
    case _pathfinding_policy_old_cut_out:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_cut_out;
        break;
    case _pathfinding_policy_old_static:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_static;
        break;
    case _pathfinding_policy_old_none:
        new_definition->scenery.pathfinding_policy = _pathfinding_policy_none;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(208, "unreachable");
        break;
    }

    return true;
}

/* ---------- private code */
