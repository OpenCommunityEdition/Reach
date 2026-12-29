#ifndef __CUI_DEFINITIONS_H__
#define __CUI_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
#include "omaha\math\color_math.h"

#include "omaha/math/function_definitions.h"

/* ---------- constants */

enum e_cui_screen_category
{
    _cui_screen_category_none = -1,
    _cui_screen_category_default = 0,
    _cui_screen_category_start_menu = 0,
    _cui_screen_category_scoreboard = 1,
    _cui_screen_category_saved_film_control_pad = 5,
    _cui_screen_category_console = 6,
    _cui_screen_category_pause_overlay = 6,
    _cui_screen_category_0 = 0,
    _cui_screen_category_1 = 1,
    _cui_screen_category_2 = 2,
    _cui_screen_category_3 = 3,
    _cui_screen_category_7 = 7,
    _cui_screen_category_8 = 8,
    _cui_screen_category_10 = 10,
    _cui_screen_category_13 = 13,
    _cui_screen_category_17 = 17,
    k_cui_screen_category_count = 18
};

enum e_window_index;

/* ---------- definitions */

#ifndef __C_CUI_STRING_ID_DEFINED__
#define __C_CUI_STRING_ID_DEFINED__
class c_cui_string_id
{
public:
    c_cui_string_id(void);
    c_cui_string_id(long value);
    operator long() const;

private:
    long m_value;
};
#endif

struct s_cui_screen_reference_definition
{
    long name;
    s_tag_reference screen;
};

struct s_cui_component_definition
{
    long type;
    long name;
    long parent;
    short flags;
    short template_index;
};

struct s_cui_property_definition
{
    long name;
};

template<class t_value>
struct s_cui_typed_property_definition : s_cui_property_definition
{
    t_value value;
};

struct s_cui_properties_definition
{
    s_tag_block long_properties;
    s_tag_block real_properties;
    s_tag_block string_id_properties;
    s_tag_block tag_reference_properties;
    s_tag_block string_properties;
    s_tag_block argb_color_properties;
};

struct s_cui_component_properties_definition
{
    long name;
    s_cui_properties_definition properties;
};

struct s_cui_overlay_definition
{
    long resolution;
    long theme;
    s_tag_block component_properties;
    s_tag_block animations;
};

struct s_cui_static_data
{
    s_tag_block columns;
    s_tag_block rows;
};

struct s_cui_static_data_definition
{
    long name;
    long mock_data_for_component;
    s_cui_static_data table;
};

struct s_cui_expression_definition
{
    long name;
    char expression_text[256];
    s_tag_block steps;
};

struct s_tag_block;
struct s_cui_overlay_camera_definition;

struct s_cui_component_screen_definition
{
    union
    {
    long data[31]; // 0x7C bytes
        struct
        {
            long screen_data[4];
            s_tag_block templates;
            s_tag_block components;
            s_tag_block component_data;
            s_tag_block overlays;
            s_tag_block overlay_data;
            s_tag_block bindings;
            s_tag_block binding_data;
            s_tag_block static_data;
            s_tag_block expressions;
        };
    };
};

struct s_cui_static_data_column_definition
{
    long name;
    short type;
};

struct s_cui_static_data_group_definition
{
    s_cui_static_data static_data;
};

struct s_cui_expression_step_definition
{
    enum { k_maximum_step_count = 32 };

    char step_type;
    char step_operator;
    char variable;
    float real_value;
    long string_id_value;
};

struct s_cui_animation_scalar_function
{
    c_function_definition scalar_function;
};

struct s_cui_property_editor_only_definition
{
    long name;
    unsigned char flags;
};

struct s_cui_component_editor_only_definition
{
    long name;
    s_tag_block properties;
};

struct s_cui_animation_editor_only_definition
{
    long name;
    s_tag_block components;
};

struct s_cui_template_instantiation_definition
{
    s_tag_reference screen_reference;
};

struct s_cui_component_index_definition
{
    long name;
    short component_definition_index;
};

struct s_cui_overlay_editor_only_definition
{
    long resolution;
    long theme;
    unsigned char flags;
    s_tag_block components;
    s_tag_block animations;
};

struct s_cui_binding_conversion_long_comparison_definition
{
    long target_component_name;
    long target_property_name;
    char comparison_operator;
    long comparison_value;
};

struct s_cui_animation_definition
{
    long name;
    s_tag_block components;
};

struct s_cui_animation_component_definition
{
    long name;
    long total_milliseconds;
    s_tag_block real_properties;
    s_tag_block argb_color_properties;
};

struct s_cui_property_value_long_definition : s_cui_typed_property_definition<long>
{
};

struct s_cui_property_value_real_definition : s_cui_typed_property_definition<float>
{
};

struct s_cui_property_value_string_id_definition : s_cui_typed_property_definition<long>
{
};

struct s_cui_property_value_tag_reference_definition : s_cui_typed_property_definition<s_tag_reference>
{
};

struct s_cui_property_value_text_definition : s_cui_typed_property_definition<char[256]>
{
};

struct s_cui_property_value_argb_color_definition : s_cui_typed_property_definition<argb_color>
{
};

struct s_cui_property_binding_definition;

struct s_component_index_definition_comparator
{
    typedef s_cui_component_index_definition t_element_type;

    long operator()(long key, t_element_type const * element) const
    {
        return key - element->name;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->name < b->name;
    }
};

struct s_component_properties_definition_comparator
{
    typedef s_cui_component_properties_definition t_element_type;

    long operator()(long key, t_element_type const * element) const
    {
        return key - element->name;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->name < b->name;
    }
};

struct s_animation_definition_comparator
{
    typedef s_cui_animation_definition t_element_type;

    long operator()(long key, t_element_type const * element) const
    {
        return key - element->name;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->name < b->name;
    }
};

struct s_animation_component_definition_comparator
{
    typedef s_cui_animation_component_definition t_element_type;

    long operator()(long key, t_element_type const * element) const
    {
        return key - element->name;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->name < b->name;
    }
};

struct s_overlay_camera_definition_comparator
{
    typedef s_cui_overlay_camera_definition t_element_type;

    long operator()(long key, t_element_type const * element) const;

    bool operator()(t_element_type const * a, t_element_type const * b) const;
};

template<typename t_type>
struct s_animation_component_property_definition_comparator
{
    typedef t_type t_element_type;

    long operator()(long key, t_element_type const * element) const
    {
        return key - element->property_name;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->property_name < b->property_name;
    }
};

struct s_overlay_definition_comparator
{
    typedef s_cui_overlay_definition t_element_type;

    struct s_key
    {
        long resolution;
        long theme;
    };

    long operator()(s_key const & key, t_element_type const * element) const
    {
        return key.resolution != element->resolution
            ? key.resolution - element->resolution
            : key.theme - element->theme;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->resolution < b->resolution ||
            (a->resolution == b->resolution && a->theme < b->theme);
    }
};

struct s_property_binding_definition_comparator
{
    typedef s_cui_property_binding_definition t_element_type;

    struct s_key
    {
        long target_component_name;
        long target_property_name;
    };

    long operator()(s_key const & key, t_element_type const * element) const;

    bool operator()(t_element_type const * a, t_element_type const * b) const;
};

template<typename t_type>
struct s_binding_conversion_definition_comparator
{
    typedef t_type t_element_type;

    struct s_key
    {
        long target_component_name;
        long target_property_name;
    };

    long operator()(s_key const & key, t_element_type const * element) const
    {
        return key.target_component_name != element->target_component_name
            ? key.target_component_name - element->target_component_name
            : key.target_property_name - element->target_property_name;
    }

    bool operator()(t_element_type const * a, t_element_type const * b) const
    {
        return a->target_component_name < b->target_component_name ||
            (a->target_component_name == b->target_component_name && a->target_property_name < b->target_property_name);
    }
};

/* ---------- prototypes */

s_cui_overlay_definition const * cui_definitions_find_overlay(s_tag_block const * overlays, long resolution, long theme);
s_cui_component_properties_definition const * cui_definitions_find_component_properties(s_tag_block const * properties, long name);

extern long cui_get_window_resolution_name(e_window_index window_index);
extern s_cui_overlay_camera_definition const * cui_definitions_find_overlay_camera(s_tag_block const * overlay_cameras, long resolution_name);

s_cui_component_definition const * cui_definitions_find_component(
    s_cui_component_screen_definition const * screen_definition,
    long component_name);

bool cui_definitions_get_component_template(
    s_cui_component_screen_definition const * screen_definition,
    s_cui_component_definition const * component_definition,
    s_cui_component_screen_definition const ** out_template_screen_definition,
    s_cui_component_definition const ** out_template_component_definition);

struct s_cui_animation_component_property_real_definition const * cui_definitions_find_animation_component_property_real(
    s_tag_block const * animation_component_property_reals_block,
    long name);

struct s_cui_animation_component_property_argb_color_definition const * cui_definitions_find_animation_component_property_argb_color(
    s_tag_block const * animation_component_property_argb_colors_block,
    long name);

s_cui_animation_component_definition const * cui_definitions_find_overlay_animation_component(
    s_tag_block const * overlays,
    long resolution_name,
    long theme_name,
    long animation_name,
    long component_name);

/* ---------- globals */

extern long const k_cui_default_resolution;
extern long const k_cui_default_theme;
extern s_tag_block_definition cui_static_data_block;
extern s_tag_group cui_static_data_group;
extern s_tag_block_definition cui_screen_block;
extern s_tag_group cui_screen_group;

/* ---------- public code */

#endif // __CUI_DEFINITIONS_H__
