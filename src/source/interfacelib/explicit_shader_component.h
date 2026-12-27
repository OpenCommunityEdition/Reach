#pragma once
#ifndef __EXPLICIT_SHADER_COMPONENT_H__
#define __EXPLICIT_SHADER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\shader_base_component.h"
#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_render_explicit_shader_constant;
template<typename t_element, long k_maximum_count> class c_static_sized_dynamic_array;

class c_explicit_shader_component :
    public c_shader_base_component
{
public:
    long get_shader_index(void) const;
    c_rasterizer_texture_ref get_additional_texture_ref(void) const;
    void get_outputs(c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> * out_outputs) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EXPLICIT_SHADER_COMPONENT_H__

