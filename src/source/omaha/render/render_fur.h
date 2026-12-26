#pragma once
#ifndef __RENDER_FUR_H__
#define __RENDER_FUR_H__

/* ---------- headers */

#include "omaha\geometry\geometry_definitions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\render\render_mesh.h"
#include "omaha\render\render_objects.h"
#include "omaha\visibility\visibility_collection_items.h"
#include "omaha\visibility\visibility_iterators.h"

/* ---------- constants */

/* ---------- definitions */

struct s_render_fur_parts : s_visible_object_part_iterator<s_render_fur_parts>
{
    void setup(e_pass pass, e_specialized_render specialized_render);
    bool handle_object_mesh(s_mesh const * mesh) const;
    void handle_object_part(s_part const * part) const;

    e_pass m_pass;                               // 0x2C
    e_specialized_render m_specialized_render;   // 0x30
};

class c_render_fur
{
public:
    static void render_object(
        s_visible_object_render_visibility const * visibility_object,
        c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count, s_default_enum_string_resolver> entry_point_flags,
        e_pass pass,
        unsigned long part_ignore_flags);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_FUR_H__

