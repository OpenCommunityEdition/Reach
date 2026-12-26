#pragma once
#ifndef __DAMAGE_RESPONSE_DEFINITIONS_H__
#define __DAMAGE_RESPONSE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\function_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_damage_response_directional_flash_definition
{
    float duration;
    short fade_function;
    unsigned short pad;
    float center_size;
    float offscreen_size;
    float center_alpha;
    float offscreen_alpha;
    float inner_alpha;
    float outer_alpha;
    argb_color flash_color;
    argb_color arrow_color;
};

struct s_area_control_scalar_function
{
    c_function_definition mapping;
};

struct s_area_control_scalar_object_function
{
    long input_variable;
    long range_variable;
    c_function_definition mapping;
};

struct s_area_control_definition
{
    unsigned short flags;
    unsigned short pad;
    float maximum_distance;
    s_area_control_scalar_function distance_falloff;
    s_area_control_scalar_function angle_falloff;
    s_area_control_scalar_object_function object_falloff;
};

class c_area_control_definition_vtable
{
public:
    static bool postprocess_proc(long tag_index, void * address, bool new_tag);
    static bool on_new_proc(void * address);
};

/* ---------- prototypes */

extern bool postprocess_damage_response_directional_flash(long tag_index, void * address, bool new_tag);

/* ---------- globals */

extern s_tag_group_legacy_vtable legacy_damage_response_definition_vtable;
extern s_tag_group_stream_definition legacy_damage_response_definition_stream_definition;
extern s_tag_group_sync_definition legacy_damage_response_definition_xsync_declaration;
extern c_tag_struct_vtable<c_area_control_definition_vtable> area_control_block_struct_struct_vtable;
extern c_tag_struct_vtable<c_null_tag_vtable> damage_response_global_sound_effect_block_struct_struct_vtable;
extern c_legacy_tag_group_vtable_shim legacy_damage_response_definition_vtable_shim;

/* ---------- public code */

#endif // __DAMAGE_RESPONSE_DEFINITIONS_H__

