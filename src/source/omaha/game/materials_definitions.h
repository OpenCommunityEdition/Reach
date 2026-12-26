#pragma once
#ifndef __MATERIALS_DEFINITIONS_H__
#define __MATERIALS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\materials.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern char * global_material_object_drag_properties_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern bool material_physics_properties_postprocess(long tag_index, void * element, bool for_editor);
extern char * global_material_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern bool postprocess_material_block(long tag_index, void * element, bool for_editor);

/* ---------- globals */

extern s_tag_block_definition object_type_drag_properties_block;
extern s_tag_struct_definition object_type_drag_properties_block_struct_definition;
extern s_tag_struct_definition material_physics_properties_struct;
extern s_tag_struct_definition materials_sweeteners_struct;
extern s_tag_struct_definition wet_proxies_struct;

/* ---------- public code */

#endif // __MATERIALS_DEFINITIONS_H__

