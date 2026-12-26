/* ---------- headers */

#include "omaha\lightmapper\lightmapper_globals.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const structure_lighting_generic_light_definition_block_struct_definition_vtable =
{
    NULL, s_lightmap_quality::postprocess_proc
};
static s_tag_struct_manual_fixup_definition const structure_lighting_generic_light_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim structure_lighting_generic_light_definition_block_struct_definition_vtable_shim(
    &structure_lighting_generic_light_definition_block_struct_definition_vtable,
    &structure_lighting_generic_light_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const lightmapper_globals_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const lightmapper_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim lightmapper_globals_struct_definition_vtable_shim(
    &lightmapper_globals_struct_definition_vtable,
    &lightmapper_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_lightmapper_globals_vtable;
s_tag_group_stream_definition legacy_lightmapper_globals_stream_definition;
s_tag_group_sync_definition legacy_lightmapper_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_lightmapper_globals_vtable_shim(
    &legacy_lightmapper_globals_vtable,
    &legacy_lightmapper_globals_stream_definition,
    &legacy_lightmapper_globals_xsync_declaration);

/* ---------- public code */

bool s_lightmap_quality::postprocess_proc(long tag_index, void * element, bool for_editor)
{
    return true;
}

s_lightmap_quality const * s_lightmapper_globals::find_quality_setting(char const * name)
{
    for (long index = 0; index < quality_settings.count; ++index)
    {
        s_lightmap_quality const * quality = static_cast<s_lightmap_quality const *>(
            tag_block_get_element_with_size(&quality_settings, index, sizeof(s_lightmap_quality)));
        if (csstricmp(quality->name, name) == 0)
            return quality;
    }

    return NULL;
}
