#ifndef __STRUCTURE_BSP_DEFINITIONS_H__
#define __STRUCTURE_BSP_DEFINITIONS_H__
#pragma once

#include "omaha\tag_files\tag_groups.h"

struct s_structure_material
{
    unsigned char unknown_00[0x14];
    short seam_mapping_index;
    short unknown_16;
};

struct structure_bsp
{
    unsigned char unknown_00[0x58];
    s_tag_block materials;
};

#endif // __STRUCTURE_BSP_DEFINITIONS_H__
