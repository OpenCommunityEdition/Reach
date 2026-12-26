#include "omaha/cseries/cseries.h"
#include "omaha/editor/editor_scenario_definitions.h"
#include "omaha/tag_files/tag_group_definitions.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\editor\\editor_scenario_definitions.cpp"

extern s_tag_block_definition g_scenario_editor_folder_block;

namespace
{
    extern s_tag_field scenario_editor_folder_fields[];
}

static s_tag_struct_legacy_vtable g_scenario_editor_folder_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition g_scenario_editor_folder_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim g_scenario_editor_folder_block_struct_definition_vtable_shim(
    &g_scenario_editor_folder_block_struct_definition_vtable,
    &g_scenario_editor_folder_block_struct_definition_manual_fixup);

s_tag_struct_definition g_scenario_editor_folder_block_struct_definition =
{
    "g_scenario_editor_folder_block", "g_scenario_editor_folder_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 12,
    { 0x0B9D6A59, 0x9A5741CB, 0xA1D7A5D1, 0x9F085A3D },
    scenario_editor_folder_fields, 260, "sizeof(s_scenario_editor_folder)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &g_scenario_editor_folder_block_struct_definition_vtable_shim
};

s_tag_block_definition g_scenario_editor_folder_block =
{
    "g_scenario_editor_folder_block", "g_scenario_editor_folder_block",
    32767, "k_maximum_scenario_editor_folders", &g_scenario_editor_folder_block_struct_definition
};

namespace
{
    s_tag_field scenario_editor_folder_fields[] =
    {
        { _field_long_block_index, "parent folder", &g_scenario_editor_folder_block },
        { _field_long_string, "name^" },
        { _field_terminator }
    };
}

s_tag_field folder_index_fields_v1[] =
{
    { _field_pad, "OG", (void const *)sizeof(short) },
    { _field_terminator }
};

s_tag_field folder_index_fields_v2[] =
{
    { (e_tag_field)46, "editor folder!", &g_scenario_editor_folder_block, (void const *)'ugly' },
    { _field_terminator }
};

bool load_v1_editor_folder_index(
    unsigned long version,
    s_tag_field const * old_fields, long old_count, long old_element_size, void * old_data,
    s_tag_field const * new_fields, long new_count, long new_element_size, void * new_data)
{
    assert_tag_debug_untracked_jul_11_2011(42, version==0);
    assert_tag_debug_untracked_jul_11_2011(43, old_count==1);
    assert_tag_debug_untracked_jul_11_2011(44, new_count==1);
    assert_tag_debug_untracked_jul_11_2011(45, old_fields==folder_index_fields_v1);
    assert_tag_debug_untracked_jul_11_2011(46, new_fields==folder_index_fields_v2);
    assert_tag_debug_untracked_jul_11_2011(47, old_element_size==sizeof(short));
    assert_tag_debug_untracked_jul_11_2011(48, new_element_size==sizeof(short));
    assert_tag_debug_untracked_jul_11_2011(49, old_data);
    assert_tag_debug_untracked_jul_11_2011(50, new_data);

    *static_cast<short *>(new_data) = -1;
    return true;
}

static s_tag_struct_definition g_scenario_editor_folder_index_overlay_struct_field_set[] =
{
    declare_legacy_field_set(folder_index_fields_v1, "folder_index_fields_v1", sizeof(short), 0, -1, load_v1_editor_folder_index),
    declare_legacy_field_set(folder_index_fields_v2, "folder_index_fields_v2", sizeof(short), 0, -1, 0)
};

static s_tag_struct_legacy_vtable g_scenario_editor_folder_index_overlay_struct_vtable = {};
static s_tag_struct_manual_fixup_definition g_scenario_editor_folder_index_overlay_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim g_scenario_editor_folder_index_overlay_struct_vtable_shim(
    &g_scenario_editor_folder_index_overlay_struct_vtable,
    &g_scenario_editor_folder_index_overlay_struct_manual_fixup);

enum { k_folder_index_version_count = sizeof(g_scenario_editor_folder_index_overlay_struct_field_set) / sizeof(s_tag_struct_definition) };

s_tag_struct_definition g_scenario_editor_folder_index_overlay_struct =
{
    "g_scenario_editor_folder_index_overlay_struct", "g_scenario_editor_folder_index_overlay_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 62,
    { 0xB847B7F0, 0xFBE44CFF, 0x9EB21F34, 0xD50DFF77 },
    g_scenario_editor_folder_index_overlay_struct_field_set[k_folder_index_version_count - 1].fields,
    g_scenario_editor_folder_index_overlay_struct_field_set[k_folder_index_version_count - 1].struct_size,
    g_scenario_editor_folder_index_overlay_struct_field_set[k_folder_index_version_count - 1].size_string,
    g_scenario_editor_folder_index_overlay_struct_field_set[k_folder_index_version_count - 1].alignment_bits,
    'fold', -1, 0, k_folder_index_version_count - 1,
    g_scenario_editor_folder_index_overlay_struct_field_set, k_folder_index_version_count,
    k_folder_index_version_count > 1 ? &g_scenario_editor_folder_index_overlay_struct_field_set[k_folder_index_version_count - 2] : 0,
    false, &g_scenario_editor_folder_index_overlay_struct_vtable_shim
};
