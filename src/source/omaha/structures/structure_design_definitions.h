#pragma once
#ifndef __STRUCTURE_DESIGN_DEFINITIONS_H__
#define __STRUCTURE_DESIGN_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\geometry\geometry_definitions.h"
#include "omaha\structures\structure_physics_definitions.h"

/* ---------- constants */

enum
{
    STRUCTURE_DESIGN_TAG = 'sddt',
};

/* ---------- definitions */

enum e_tag_reload_stage;

struct s_structure_design
{
    unsigned char m_pad_00[0x30];
    s_structure_design_physics physics;
    unsigned char m_pad_70[0x7C - 0x70];
    s_tag_block mopp_codes;
    s_render_geometry render_geometry;
    unsigned char m_pad_124[0x0C];
    s_tag_block rain_sheets;
    s_tag_block rain_materials;
};

class c_structure_design_vtable
{
public:
    static bool postprocess_tag(long tag_index, bool new_tag);
    static bool valid_for_reload_stage(e_tag_reload_stage reload_stage);
};

/* ---------- prototypes */

extern void structure_design_fixup(long tag_index);

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURE_DESIGN_DEFINITIONS_H__

