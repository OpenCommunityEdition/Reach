#pragma once
#ifndef __STRUCTURE_MANIFEST_DEFINITIONS_H__
#define __STRUCTURE_MANIFEST_DEFINITIONS_H__

/* ---------- headers */

#include "foundation\baselib\system\system_identity_xenon.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_scenario_content_source;

/* ---------- definitions */

struct s_structure_manifest_build_identifier_definition
{
    s_system_global_unique_identifier manifest_id;
    long build_index;
    long structure_importer_version;
};

struct s_structure_manifest_bsp_definition
{
    unsigned char unknown_00[0x30];
    char name[256];
};

struct s_structure_manifest_definition
{
    s_structure_manifest_build_identifier_definition build_identifier;
    unsigned char unknown_18[0x30 - 0x18];
    s_tag_block bsps;
};

/* ---------- prototypes */

extern s_structure_manifest_bsp_definition const * structure_manifest_find_bsp_manifest(s_structure_manifest_definition const * manifest, char const * bsp_name);
extern void structure_manifest_build_identifier_initialize(s_structure_manifest_build_identifier_definition * build_identifier);
extern bool structure_manifest_build_identifiers_match(s_structure_manifest_build_identifier_definition const * build_identifier0, s_structure_manifest_build_identifier_definition const * build_identifier1);
extern char const * structure_manifest_build_content_source_structure_seam_path(e_scenario_content_source content_source, char const * scenario_path, char * buffer, long buffer_size);
extern char const * structure_manifest_build_content_source_bsp_path(e_scenario_content_source content_source, char const * bsp_path, char * buffer, long buffer_size);
extern char const * structure_manifest_build_content_source_structure_design_path(e_scenario_content_source content_source, char const * structure_design_path, char * buffer, long buffer_size);
extern char const * structure_manifest_build_content_source_lighting_info_tag_path(e_scenario_content_source content_source, char const * lighting_info_path, char * buffer, long buffer_size);

extern char const * scenario_content_source_sub_directory_get(e_scenario_content_source content_source);
extern long structure_bsp_get_import_version(void);

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURE_MANIFEST_DEFINITIONS_H__
