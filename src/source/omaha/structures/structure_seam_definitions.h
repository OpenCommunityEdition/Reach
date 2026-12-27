#pragma once
#ifndef __STRUCTURE_SEAM_DEFINITIONS_H__
#define __STRUCTURE_SEAM_DEFINITIONS_H__

/* ---------- headers */

#include "foundation\baselib\system\system_identity_xenon.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    STRUCTURE_SEAMS_TAG = 'stse'
};

/* ---------- definitions */

struct s_structure_seam_identifier
{
    s_system_global_unique_identifier identifier;
};

struct s_structure_seams
{
    union
    {
    char pad_00[0x58];
        struct
        {
            unsigned char pad_to_error_geometry[0x40];
            s_tag_block error_geometry; // 0x40
        };
    };
    s_tag_block collision_mopp_codes; // 0x58
};

/* ---------- prototypes */

extern bool structure_seams_postprocess(long tag_index, bool for_editor);
extern bool structure_seam_identifiers_are_equal(s_structure_seam_identifier const * structure_seam_identifier0, s_structure_seam_identifier const * structure_seam_identifier1);

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURE_SEAM_DEFINITIONS_H__
