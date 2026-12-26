/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"

#include "omaha\game\game_globals.h"
#include "omaha\render\render_blurs.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const default_textures_refs_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const default_textures_refs_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim default_textures_refs_block_struct_definition_vtable_shim(
    &default_textures_refs_block_struct_definition_vtable,
    &default_textures_refs_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const material_textures_refs_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const material_textures_refs_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim material_textures_refs_block_struct_definition_vtable_shim(
    &material_textures_refs_block_struct_definition_vtable,
    &material_textures_refs_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const atmosphere_textures_refs_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const atmosphere_textures_refs_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim atmosphere_textures_refs_block_struct_definition_vtable_shim(
    &atmosphere_textures_refs_block_struct_definition_vtable,
    &atmosphere_textures_refs_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const explicit_shader_refs_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const explicit_shader_refs_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim explicit_shader_refs_block_struct_definition_vtable_shim(
    &explicit_shader_refs_block_struct_definition_vtable,
    &explicit_shader_refs_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const rasterizer_globals_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const rasterizer_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim rasterizer_globals_struct_definition_vtable_shim(
    &rasterizer_globals_struct_definition_vtable,
    &rasterizer_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_rasterizer_globals_vtable =
{
    c_rasterizer_globals::rasterizer_globals_postprocess
};
s_tag_group_stream_definition legacy_rasterizer_globals_stream_definition;
s_tag_group_sync_definition legacy_rasterizer_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_rasterizer_globals_vtable_shim(
    &legacy_rasterizer_globals_vtable,
    &legacy_rasterizer_globals_stream_definition,
    &legacy_rasterizer_globals_xsync_declaration);

/* ---------- public code */

char const * c_rasterizer_globals::get_explicit_shader_name(long shader_index)
{
    if (scenario_get_game_globals())
    {
        c_rasterizer_globals const * globals = scenario_get_game_globals()->rasterizer_globals.index != NONE
            ? static_cast<c_rasterizer_globals const *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;
        if (globals)
        {
            s_explicit_shader const * shader = globals->get_explicit_shaders(shader_index);
            if (shader)
                return string_id_get_string_const(shader->name);
        }
    }
    return "UNKNOWN";
}

bool c_rasterizer_globals::rasterizer_globals_postprocess(long tag_index, bool new_tag)
{
    c_rasterizer_globals * globals = static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, tag_index));
    if (!new_tag)
    {
        for (long bitmap_index = 0; bitmap_index < globals->m_default_bitmaps.count; ++bitmap_index)
        {
            s_global_bitmaps * bitmap = static_cast<s_global_bitmaps *>(
                tag_block_get_element_with_size(&globals->m_default_bitmaps, bitmap_index, sizeof(s_global_bitmaps)));
            if (!TEST_BIT(bitmap->options, _global_bitmap_dont_load_by_default_bit))
                resolve_tag_reference_tracked(tag_index, &bitmap->bitmap);
        }
    }
    update_motion_blur_globals(globals);
    return true;
}
