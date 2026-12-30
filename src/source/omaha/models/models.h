#pragma once
#ifndef __MODELS_H__
#define __MODELS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- definitions */

struct render_model_definition;

struct s_model_definition
{
    s_tag_reference render_model;       // index at 0x0C
    s_tag_reference collision_model;    // index at 0x1C
    s_tag_reference animation;          // index at 0x2C
    s_tag_reference physics_model;      // index at 0x3C
    unsigned char pad40[0x44];
    s_tag_block variants;               // 0x84 (132)
    unsigned char pad90[0x0C];
    s_tag_block instance_groups;        // 0x9C (156)
    unsigned char padA8[0xDD - 0xA8];
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count> damage_reporting_type; // 0xDD
    unsigned char padDE[0x120 - 0xDE];
    s_tag_block runtime_regions;        // 0x120 (288)
    s_tag_block runtime_nodes;          // 0x12C (300)
    union
    {
        unsigned char pad138[0x2C];
        struct
        {
            unsigned char pad138_dialogue[0x04];
            s_tag_reference default_dialogue;        // 0x13C (index at 0x148)
            s_tag_reference default_dialogue_female; // 0x14C (index at 0x158)
            unsigned char pad15C[0x04];
            long default_dialogue_sound_effect_id;   // 0x160
        };
        struct
        {
            unsigned char pad138_to_15C[0x15C - 0x138];
            unsigned long flags;                     // 0x15C
        };
    };
    c_big_flags_typed_no_init<long, 256> active_nodes; // 0x164 (356)
    unsigned char pad184[0x1C8 - 0x184];
    unsigned char prt_shadow_detail;     // 0x1C8
};

struct s_model_node
{
    long name;                          // 0x00
    short parent_node_index;            // 0x04
    short first_child_node_index;       // 0x06
    short next_sibling_node_index;      // 0x08
    unsigned char padA[0x52];
};

extern long model_get_variant_name(long model_definition_index, long variant_index);

/* ---------- prototypes */

extern render_model_definition * model_get_render_model(long model_index);
extern void model_adjust_node_matrices_children_recursive(render_model_definition const * render_model, real_matrix4x3 const * change_matrix, long node_index, long node_matrices_count, real_matrix4x3 * node_matrices);
extern long model_find_variant_by_name(long model_index, long variant_name);

#endif // __MODELS_H__
