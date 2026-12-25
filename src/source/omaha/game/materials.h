#pragma once
#ifndef __MATERIALS_H__
#define __MATERIALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_material_usage_type
{
    _material_usage_type_none = -1,
    _material_usage_type_collision = 0,
};

enum e_material_physics_drag_class
{
    _material_physics_drag_default = 0,
    _material_physics_drag_unit,
    k_material_physics_drag_count,
};

enum
{
    k_water_density_type_count = 7,
};

/* ---------- definitions */

struct s_game_globals;
struct s_global_material_definition;

class c_global_material_type
{
public:
    c_global_material_type(void);
    c_global_material_type(s_game_globals const * game_globals, short material_index);
    c_global_material_type & operator=(c_global_material_type const & material_type);
    bool valid(void) const;
    s_global_material_definition * get_material(s_game_globals const * game_globals) const;

private:
    short m_index;
};

struct s_material_water_drag_override
{
    s_tag_reference drag_properties;
};

struct s_material_physics_properties
{
    unsigned char m_pad_00[0x20];
    s_tag_reference water_drag_properties;
    s_tag_block water_drag_overrides;
    float water_densities[k_water_density_type_count];
};

struct s_global_material_definition
{
    long name;
    unsigned char m_pad_04[0x10 - 0x04];
    s_material_physics_properties physics_properties;
};

/* ---------- prototypes */

extern c_global_material_type global_material_name_resolve(long material_name, e_material_usage_type usage_type);

/* ---------- globals */

extern c_global_material_type const k_global_material_type_default;
extern c_global_material_type const k_global_material_type_invalid;

/* ---------- public code */

#endif // __MATERIALS_H__

