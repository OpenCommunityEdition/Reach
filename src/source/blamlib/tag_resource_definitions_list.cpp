/* ---------- headers */

#include "blamlib\tag_resource_definitions_list.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- globals */

extern s_tag_resource_definition bitmap_texture_interop_resource;
extern s_tag_resource_definition sound_resource_definition;
extern s_tag_resource_definition facial_animation_resource_definition;
extern s_tag_resource_definition model_animation_tag_resource;
extern s_tag_resource_definition render_geometry_api_resource_definition;
extern s_tag_resource_definition bitmap_texture_interleaved_interop_resource;
extern s_tag_resource_definition structure_bsp_tag_resources;
extern s_tag_resource_definition structure_bsp_cache_file_tag_resources;
extern s_tag_resource_definition bink_resource;

s_tag_resource_definition const *g_resource_definition_list[] =
{
    &bitmap_texture_interop_resource,
    &sound_resource_definition,
    &facial_animation_resource_definition,
    &model_animation_tag_resource,
    &render_geometry_api_resource_definition,
    &bitmap_texture_interleaved_interop_resource,
    &structure_bsp_tag_resources,
    &structure_bsp_cache_file_tag_resources,
    &bink_resource,
};

/* ---------- public code */

c_wrapped_array<s_tag_resource_definition const *> tag_resources_get_definitions_global_list(void)
{
    return c_wrapped_array<s_tag_resource_definition const *>(g_resource_definition_list);
}
