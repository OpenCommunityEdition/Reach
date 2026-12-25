#pragma once
#ifndef __MODEL_RESOURCES_H__
#define __MODEL_RESOURCES_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct render_model_definition;
struct render_model_permutation;
struct render_model_region;
struct s_model_variant;
struct s_model_variant_region;
class c_tag_marker;

template<typename t_type>
struct array_template
{
    unsigned int size(void) const;
    t_type * get_element(long index);
};

struct s_variant_map
{
    long model_tag_index;
    long variant_name;
};

/* ---------- prototypes */

extern void model_definition_mark_permutation_materials(render_model_definition const * render_model, render_model_permutation const * permutation, c_wrapped_flags out_used_materials);
extern void model_definition_get_variant_used_materials(long model_index, long variant_index, c_wrapped_flags out_used_materials);
extern s_model_variant_region * model_variant_find_region_by_name(s_model_variant * variant, long name);
extern render_model_region * render_model_find_region_by_name(render_model_definition * render_model, long name);
extern render_model_permutation * render_model_find_permutation_by_name(render_model_region * region, long name);
extern void render_model_collect_resources_for_permutation(render_model_definition * render_model, render_model_permutation * permutation, c_wrapped_flags out_used_materials);
extern void render_model_collect_resources_for_model_variant(long render_model_tag_index, s_model_variant * variant, c_wrapped_flags out_used_materials);
extern void render_model_delete_unused_variants_from_object_tag(long object_tag_index, array_template<s_variant_map> * variant_maps, c_tag_marker * marker);

/* ---------- globals */

extern bool variant_culling_enabled;
extern bool material_culling_enabled;

/* ---------- public code */

#endif // __MODEL_RESOURCES_H__
