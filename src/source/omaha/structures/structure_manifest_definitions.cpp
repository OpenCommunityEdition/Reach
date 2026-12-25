#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\structure_manifest_definitions.cpp"

/* ---------- headers */

#include "omaha\structures\structure_manifest_definitions.h"
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable structure_manifest_build_identifier_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_manifest_build_identifier_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_manifest_build_identifier_struct_vtable_shim(&structure_manifest_build_identifier_struct_legacy_vtable, &structure_manifest_build_identifier_struct_manual_fixup);

static s_tag_struct_legacy_vtable structure_manifest_bsp_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_manifest_bsp_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_manifest_bsp_block_struct_definition_vtable_shim(&structure_manifest_bsp_block_struct_definition_legacy_vtable, &structure_manifest_bsp_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable structure_manifest_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_manifest_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_manifest_struct_vtable_shim(&structure_manifest_struct_legacy_vtable, &structure_manifest_struct_manual_fixup);

/* ---------- public code */

s_structure_manifest_bsp_definition const * structure_manifest_find_bsp_manifest(s_structure_manifest_definition const * manifest, char const * bsp_name)
{
    char const * c = bsp_name;
    s_structure_manifest_bsp_definition const * result = NULL;

    while (*c)
    {
        if (*c == '\\')
        {
            bsp_name = c + 1;
        }
        c++;
    }

    for (long bsp_index = 0; bsp_index < manifest->bsps.count; bsp_index++)
    {
        s_structure_manifest_bsp_definition const * bsp = static_cast<s_structure_manifest_bsp_definition const *>(tag_block_get_element_with_size(&manifest->bsps, bsp_index, sizeof(s_structure_manifest_bsp_definition)));
        if (csstricmp(bsp->name, bsp_name) == 0)
        {
            result = bsp;
            break;
        }
    }

    return result;
}

void structure_manifest_build_identifier_initialize(s_structure_manifest_build_identifier_definition * build_identifier)
{
    build_identifier->build_index = NONE;
    build_identifier->structure_importer_version = structure_bsp_get_import_version();
    system_global_unique_identifier_create(&build_identifier->manifest_id);
}

bool structure_manifest_build_identifiers_match(s_structure_manifest_build_identifier_definition const * build_identifier0, s_structure_manifest_build_identifier_definition const * build_identifier1)
{
    return build_identifier0->build_index == build_identifier1->build_index && system_global_unique_identifiers_equal(&build_identifier0->manifest_id, &build_identifier1->manifest_id);
}

char const * structure_manifest_build_content_source_structure_seam_path(e_scenario_content_source content_source, char const * scenario_path, char * buffer, long buffer_size)
{
    char const * sub_directory = scenario_content_source_sub_directory_get(content_source);
    char const * result = scenario_path;

    if (sub_directory)
    {
        char const * current = scenario_path;
        char const * last_slash = NULL;

        while (*current)
        {
            if (*current == '\\')
            {
                last_slash = current;
            }
            current++;
        }

        if (last_slash)
        {
            char director_buffer[1024];
            unsigned long length = address_from_pointer(last_slash) - address_from_pointer(scenario_path);

            assert_tag_debug_untracked_jul_11_2011(126, length+1<NUMBEROF(director_buffer));
            memcpy(director_buffer, scenario_path, length);
            director_buffer[length] = 0;
            csnzprintf(buffer, buffer_size, "%s\\%s\\%s", director_buffer, sub_directory, last_slash + 1);
        }
        else
        {
            csnzprintf(buffer, buffer_size, "%s\\%s", sub_directory, scenario_path);
        }

        result = buffer;
    }

    return result;
}

char const * structure_manifest_build_content_source_bsp_path(e_scenario_content_source content_source, char const * bsp_path, char * buffer, long buffer_size)
{
    return structure_manifest_build_content_source_structure_seam_path(content_source, bsp_path, buffer, buffer_size);
}

char const * structure_manifest_build_content_source_structure_design_path(e_scenario_content_source content_source, char const * structure_design_path, char * buffer, long buffer_size)
{
    return structure_manifest_build_content_source_structure_seam_path(content_source, structure_design_path, buffer, buffer_size);
}

char const * structure_manifest_build_content_source_lighting_info_tag_path(e_scenario_content_source content_source, char const * lighting_info_path, char * buffer, long buffer_size)
{
    return structure_manifest_build_content_source_structure_seam_path(content_source, lighting_info_path, buffer, buffer_size);
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_struct_definition structure_manifest_build_identifier_struct; // "?structure_manifest_build_identifier_struct@@3Us_tag_struct_definition@@A"
// struct s_tag_struct_definition structure_manifest_struct; // "?structure_manifest_struct@@3Us_tag_struct_definition@@A"
