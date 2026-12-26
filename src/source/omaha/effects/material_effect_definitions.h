#pragma once
#ifndef __MATERIAL_EFFECT_DEFINITIONS_H__
#define __MATERIAL_EFFECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\materials.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

enum
{
    k_material_effects_tag = 'foot',
    k_effect_tag = 'effe',
    k_sound_tag = 'snd!',
    k_looping_sound_tag = 'lsnd',
    k_maximum_material_effect_blocks = 500,
    k_material_effect_default_material_name = 391,
    k_material_effect_invalid_material_name = 0,
};

enum e_sweetener_mode
{
    _sweetener_mode_sweetener_default = 0,
    _sweetener_mode_sweetener_enabled,
    _sweetener_mode_sweetener_disabled,
    k_sweetener_mode_count,
};

/* ---------- definitions */

struct s_material_effect_material_v1
{
    s_tag_reference tag;
    long material_name;
    c_global_material_type runtime_material_index;
    unsigned char sweetener_mode;
    unsigned char unused_17;
};

struct s_material_effect_material_old
{
    s_tag_reference tag;
    s_tag_reference secondary_tag;
    long material_name;
    c_global_material_type runtime_material_index;
    unsigned char unused_26[0x30 - 0x26];
};

struct s_material_effect_material
{
    s_tag_reference tag;
    s_tag_reference secondary_tag;
    long material_name;
    c_global_material_type runtime_material_index;
    unsigned char sweetener_mode;
    unsigned char unused_27;
    float max_visibility_distance;
};

struct s_material_effect_v1
{
    s_tag_block materials;
    unsigned char unused_0C[0x10];
};

struct s_material_effect
{
    s_tag_block old_materials;
    s_tag_block sounds;
    s_tag_block effects;
};

struct s_material_effects_definition_v1
{
    s_tag_block effects;
    unsigned char unused_0C[0x80];
};

struct s_material_effects_definition
{
    s_tag_block effects;
};

class c_material_effects_definition_vtable
{
public:
    static bool postprocess_tag(long tag_index, bool for_editor);
    static bool can_group_ever_load_in_game(void);
};

/* ---------- prototypes */

char * material_effect_format(long tag_index, __int64 block_index, s_tag_block * block, long element_index, char * buffer, long buffer_size);
bool material_effect_material_compare_function(void const * a, void const * b, void const * sort_data);
bool material_effect_block_postprocess(long tag_index, void * element, bool for_editor);
bool material_effect_material_convert_from_v1(unsigned long struct_tag, s_tag_field const * old_fields, long old_element_count, long old_element_size, void * old_elements, s_tag_field const * new_fields, long new_element_count, long new_element_size, void * new_elements);
bool load_old_material_effects_v1(unsigned long struct_tag, s_tag_field const * old_fields, long old_element_count, long old_element_size, void * old_elements, s_tag_field const * new_fields, long new_element_count, long new_element_size, void * new_elements);
void copy_old_material_effect_to_new_material_effect(s_material_effect * new_material_effect, s_material_effect_v1 const * old_material_effect);
bool material_effect_tag_postprocess(long tag_index, bool for_editor);
bool material_effect_postprocess_single_block(long tag_index, enum e_effect_type effect_type, void * data, bool for_editor);
void material_effect_postprocess_single_block_sort(long tag_index, enum e_effect_type effect_type, void * data, bool for_editor);
void material_effect_postprocess_single_block_sounds(long tag_index, enum e_effect_type effect_type, void * data, bool for_editor);
void material_effect_postprocess_single_block_effects(long tag_index, enum e_effect_type effect_type, void * data, bool for_editor);

/* ---------- globals */

extern s_tag_reference_definition global_material_effects_reference;
extern char const * material_effect_names_v2[];
extern bool prune_global_material_effects;
extern c_tag_group_vtable<c_material_effects_definition_vtable> material_effects_vtable;
extern c_tag_struct_vtable<c_material_effects_definition_vtable> material_effects_block_struct_struct_vtable;

/* ---------- public code */

#endif // __MATERIAL_EFFECT_DEFINITIONS_H__

