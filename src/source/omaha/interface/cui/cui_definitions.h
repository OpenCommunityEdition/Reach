#ifndef __CUI_DEFINITIONS_H__
#define __CUI_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

enum e_cui_screen_category
{
    _cui_screen_category_none = -1,
    _cui_screen_category_default = 0,
    _cui_screen_category_scoreboard = 1,
    _cui_screen_category_console = 6,
    _cui_screen_category_0 = 0,
    _cui_screen_category_1 = 1,
    _cui_screen_category_2 = 2,
    _cui_screen_category_3 = 3,
    _cui_screen_category_10 = 10,
    _cui_screen_category_17 = 17,
    k_cui_screen_category_count = 18
};

enum e_window_index;

/* ---------- definitions */

class c_cui_string_id
{
public:
    c_cui_string_id(long value);
    operator long() const;

private:
    long m_value;
};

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

/* ---------- prototypes */

s_cui_overlay_definition const * cui_definitions_find_overlay(s_tag_block const * overlays, long resolution, long theme);
s_cui_component_properties_definition const * cui_definitions_find_component_properties(s_tag_block const * properties, long name);

extern long cui_get_window_resolution_name(e_window_index window_index);
extern s_cui_overlay_camera_definition const * cui_definitions_find_overlay_camera(s_tag_block const * overlay_cameras, long resolution_name);

/* ---------- globals */

extern long const k_cui_default_resolution;
extern long const k_cui_default_theme;

/* ---------- public code */

#endif // __CUI_DEFINITIONS_H__
