#pragma once
#ifndef __EXPLICIT_SHADER_COMPONENT_H__
#define __EXPLICIT_SHADER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\shader_base_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

enum
{
    k_maximum_explicit_shader_properties = 14,
};

/* ---------- definitions */

struct s_cui_render_explicit_shader_constant;
template<typename t_element, long k_maximum_count> class c_static_sized_dynamic_array;

struct s_explicit_shader_constant_layout
{
    long register_index;
    vector4d value;
};

class c_explicit_shader_component :
    public c_shader_base_component
{
public:
    c_explicit_shader_component(void);

    bool set_shader_name(c_cui_string_id shader_name);
    c_cui_string_id get_shader_name(void) const;
    long get_shader_index(void) const;
    c_rasterizer_texture_ref get_additional_texture_ref(void) const;
    void get_outputs(c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> * out_outputs) const;

    long get_additional_bitmap_sequence_index(void) const;
    void set_additional_bitmap_sequence_index(long sequence_index);
    long get_additional_bitmap_frame_index(void) const;
    void set_additional_bitmap_frame_index(long frame_index);

    virtual long do_get_property_count(void) const;
    virtual long do_get_property_index(long property_id) const;
    virtual bool do_get_property_description(long property_index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long property_index) const;
    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value);

private:
    struct s_shader_property
    {
        s_cui_object_property_table_entry::s_description description;
        s_cui_property_value value;
        long register_index;
    };

    void make_shader_property(
        long property_index,
        long register_index,
        long property_name,
        e_cui_property_type property_type,
        char const * display_name,
        long flags,
        char const * description,
        char const * group_name);

    long m_shader_name;
    s_shader_property m_shader_properties[k_maximum_explicit_shader_properties];
    long m_shader_property_count;
    long m_additional_bitmap_sequence_index;
    long m_additional_bitmap_frame_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EXPLICIT_SHADER_COMPONENT_H__

