#pragma once

#include "omaha\render\render_mesh.h"
#include "omaha\render\render_objects.h"
#include "omaha\visibility\visibility_iterators.h"

struct s_render_shield_parts : s_visible_object_part_iterator<s_visible_object_instance_iterator<s_render_shield_parts> >
{
    void setup(e_pass pass, e_specialized_render specialized_render, s_shield_parameters const * parameters);
    bool handle_object_mesh(s_mesh const * mesh) const;
    void handle_object_part(s_part const * part) const;

    e_pass m_pass;
    e_specialized_render m_specialized_render;
    s_shield_parameters const * m_parameters;
};

struct s_shield_function_state
{
    long object_index;
    float recent_damage;
    float current_damage;
    float intensity;
    float vitality;
    float time;
    float scale;
};

struct s_render_type_imposter
{
    static void render_imposter_meshes(s_visible_object_render_visibility const * visibility_object, long imposter_index);
};
