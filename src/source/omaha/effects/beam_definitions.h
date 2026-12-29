#pragma once
#include "omaha\math\real_math.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\tag_files\tag_groups.h"
#ifndef __BEAM_DEFINITIONS_H__
#define __BEAM_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_beam_definition
{
public:
    unsigned long get_used_states(void) const;
    enum e_profile_type
    {
        _profile_ribbon = 0,
        _profile_cross,
        _profile_ngon,
        k_profile_type_count,
    };
    struct s_gpu_data
    {
        long get_property_count(void) const { return m_properties.count; }
        float const (* get_properties(void) const)[4] { return static_cast<float const (*)[4]>(m_properties.address); }
        long get_function_count(void) const { return m_functions.count; }
        float const (* get_functions(void) const)[16] { return static_cast<float const (*)[16]>(m_functions.address); }
        long get_color_count(void) const { return m_colors.count; }
        float const (* get_colors(void) const)[4] { return static_cast<float const (*)[4]>(m_colors.address); }
        s_tag_block m_properties;
        s_tag_block m_functions;
        s_tag_block m_colors;
    };
    c_render_method_shader_beam const * get_shader(void) const { return &m_shader; }
    unsigned long get_appearance_flags(void) const { return m_appearance_flags; }
    bool get_double_sided(void) const { return (m_appearance_flags & 1) != 0; }
    bool get_fogged(void) const { return (m_appearance_flags & 8) != 0; }
    unsigned char get_profile_type(void) const { return m_profile_type; }
    unsigned char get_ngon_sides(void) const { return m_ngon_sides; }
    vector2d const * get_uv_tiling_rate(void) const { return &m_uv_tiling_rate; }
    vector2d const * get_uv_scroll_rate(void) const { return &m_uv_scroll_rate; }
    float const get_angle_fade_range(void) const { return m_angle_fade_range; }
    float const get_angle_fade_cutoff(void) const { return m_angle_fade_cutoff; }
    float const get_origin_fade_range(void) const { return m_origin_fade_range; }
    float const get_origin_fade_cutoff(void) const { return m_origin_fade_cutoff; }
    float const get_edge_fade_range(void) const { return m_edge_fade_range; }
    float const get_edge_fade_cutoff(void) const { return m_edge_fade_cutoff; }
    unsigned long get_max_profile_count(void) const { return m_max_profile_count; }
    long get_gpu_property_count(void) const { return m_gpu_data.get_property_count(); }
    float const (* get_gpu_property_data(void) const)[4] { return m_gpu_data.get_properties(); }
    long get_gpu_function_count(void) const { return m_gpu_data.get_function_count(); }
    float const (* get_gpu_function_data(void) const)[16] { return m_gpu_data.get_functions(); }
    long get_gpu_color_count(void) const { return m_gpu_data.get_color_count(); }
    float const (* get_gpu_color_data(void) const)[4] { return m_gpu_data.get_colors(); }
private:
    long m_name;
    c_render_method_shader_beam m_shader;
    unsigned short m_appearance_flags;
    unsigned char m_profile_type;
    unsigned char m_ngon_sides;
    vector2d m_uv_tiling_rate;
    vector2d m_uv_scroll_rate;
    float m_angle_fade_range;
    float m_angle_fade_cutoff;
    short m_sort_bias;
    short m_unused_86;
    float m_origin_fade_range;
    float m_origin_fade_cutoff;
    float m_edge_fade_range;
    float m_edge_fade_cutoff;
    unsigned char m_properties[0x170];
    long m_constant_per_profile_properties;
    unsigned long m_used_states;
    unsigned long m_max_profile_count;
    s_gpu_data m_gpu_data;
};

class c_beam_system_definition
{
public:
    long get_beam_count(void) const;
    c_beam_definition const * get_beam_definition(long beam_index) const;
    static c_beam_system_definition const * get(long tag_index)
    {
        return static_cast<c_beam_system_definition const *>(tag_get('beam', tag_index));
    }
private:
    s_tag_block m_beams;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


inline unsigned long c_beam_definition::get_used_states(void) const
{
    return m_used_states;
}

inline c_beam_definition const * c_beam_system_definition::get_beam_definition(long beam_index) const
{
    return static_cast<c_beam_definition const *>(tag_block_get_element_with_size(&m_beams, beam_index, sizeof(c_beam_definition)));
}

#endif // __BEAM_DEFINITIONS_H__
