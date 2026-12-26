#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_cache_file_globals.cpp"

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_cache_file_globals.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cache\cache_file_builder.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static unsigned long const k_rasterizer_cache_file_globals_group_tag = 'draw';

/* ---------- globals */

static s_tag_struct_legacy_vtable const rasterizer_cache_file_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const rasterizer_cache_file_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim rasterizer_cache_file_globals_struct_definition_vtable_shim(
    &rasterizer_cache_file_globals_struct_definition_legacy_vtable,
    &rasterizer_cache_file_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_rasterizer_cache_file_globals_vtable;
s_tag_group_stream_definition legacy_rasterizer_cache_file_globals_stream_definition;
s_tag_group_sync_definition legacy_rasterizer_cache_file_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_rasterizer_cache_file_globals_vtable_shim(
    &legacy_rasterizer_cache_file_globals_vtable,
    &legacy_rasterizer_cache_file_globals_stream_definition,
    &legacy_rasterizer_cache_file_globals_xsync_declaration);

/* ---------- public code */

c_rasterizer_texture_ref rasterizer_cache_file_globals_allocate_texture_header(c_cache_file_global_tag_registry * global_tag_registry)
{
    assert_tag_debug_untracked_jul_11_2011(27, global_tag_registry);

    c_rasterizer_texture_ref texture_ref(NONE);
    long tag_index = global_tag_registry->create_global_tag(k_rasterizer_cache_file_globals_group_tag);
    if (tag_index != NONE)
    {
        s_rasterizer_cache_file_globals * globals = static_cast<s_rasterizer_cache_file_globals *>(
            tag_get(k_rasterizer_cache_file_globals_group_tag, tag_index));
        texture_ref = c_rasterizer_texture_ref(globals->texture_header_count);
        globals->texture_header_count++;
    }

    return texture_ref;
}
