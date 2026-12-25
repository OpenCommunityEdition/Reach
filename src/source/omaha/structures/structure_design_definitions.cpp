#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\structure_design_definitions.cpp"

/* ---------- headers */

#include "omaha\structures\structure_design_definitions.h"
#include "omaha\physics\havok_mopp_code_definitions.h"
#include "omaha\structures\structure_physics_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_tag_group_vtable<c_structure_design_vtable> structure_design_vtable;
c_tag_struct_vtable<c_structure_design_vtable> structure_design_block_struct_struct_vtable;

/* ---------- public code */

void structure_design_fixup(long tag_index)
{
    s_structure_design * structure_design = static_cast<s_structure_design *>(tag_get(STRUCTURE_DESIGN_TAG, tag_index));

    structure_physics_design_fixup(&structure_design->physics);
    havok_mopp_code_definitions_fixup(&structure_design->mopp_codes);
}

bool c_structure_design_vtable::postprocess_tag(long tag_index, bool new_tag)
{
    s_structure_design * structure_design = static_cast<s_structure_design *>(tag_get(STRUCTURE_DESIGN_TAG, tag_index));

    havok_mopp_code_definitions_fixup(&structure_design->mopp_codes);

    return true;
}

bool c_structure_design_vtable::valid_for_reload_stage(e_tag_reload_stage reload_stage)
{
    return reload_stage >= 1;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_group structure_design_group; // "?structure_design_group@@3Us_tag_group@@A"
