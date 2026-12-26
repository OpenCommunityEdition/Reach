#pragma once
#ifndef __MATERIALS_H__
#define __MATERIALS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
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

enum e_global_material_bit
{
    _global_material_flammable_bit = 0,
    _global_material_biomass_bit,
    _global_material_radiance_transfer_interior_bit,
    _global_material_used_directly_bit,
    _global_material_used_by_children_bit,
    k_number_of_global_material_bits,
};

enum e_global_material_sweetener_types
{
    _global_material_sweeteners_types_first = 0,
    _global_material_sweeteners_sound_small = 0,
    _global_material_sweeteners_sound_medium,
    _global_material_sweeteners_sound_large,
    _global_material_sweeteners_sound_rolling,
    _global_material_sweeteners_sound_grinding,
    _global_material_sweeteners_sound_melee_small,
    _global_material_sweeteners_sound_melee_medium,
    _global_material_sweeteners_sound_melee_large,
    _global_material_sweeteners_effect_small,
    _global_material_sweeteners_effect_medium,
    _global_material_sweeteners_effect_large,
    _global_material_sweeteners_effect_rolling,
    _global_material_sweeteners_effect_grinding,
    _global_material_sweeteners_effect_melee,
    _global_material_sweeteners_water_ripple_small,
    _global_material_sweeteners_water_ripple_medium,
    _global_material_sweeteners_water_ripple_large,
    k_global_material_sweeteners_inheritance_flags_count,
};

/* ---------- definitions */

struct s_game_globals;
struct s_global_material_definition;
struct s_tag_struct_definition;

class c_global_material_type
{
public:
    c_global_material_type(void);
    c_global_material_type(s_game_globals const * game_globals, short material_index);
    c_global_material_type & operator=(c_global_material_type const & material_type);
    bool operator==(c_global_material_type const & material_type) const;
    bool operator!=(c_global_material_type const & material_type) const;
    bool valid(void) const;
    short get_raw_material_index(void) const
    {
        return m_index;
    }
    void set_raw_material_index(s_game_globals const * game_globals, short material_index);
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
    long flags;
    float friction;
    float restitution;
    float density;
    s_tag_reference water_drag_properties;
    s_tag_block water_drag_overrides;
    float water_densities[k_water_density_type_count];
};

struct s_global_material_wet_proxy
{
    long wet_material;
    c_global_material_type runtime_proxy_material_type;
    unsigned char pad_06[2];
};

struct s_global_material_sweeteners_definition
{
    s_tag_reference sweeteners[k_global_material_sweeteners_inheritance_flags_count];
    c_flags_no_init<e_global_material_sweetener_types, long, k_global_material_sweeteners_inheritance_flags_count> inheritance_flags;
};

struct s_global_material_underwater_proxy
{
    long underwater_material;
    long proxy_material;
    c_global_material_type underwater_material_type;
    c_global_material_type proxy_material_type;
};

struct s_global_material_definition
{
    long name;
    long parent_name;
    c_global_material_type runtime_material_type;
    c_flags_no_init<e_global_material_bit, unsigned short, k_number_of_global_material_bits> flags;
    long general_armor;
    long specific_armor;
    s_global_material_wet_proxy wet_proxies;
    c_global_material_type runtime_dry_base_material_type;
    unsigned char pad_1E[2];
    s_material_physics_properties physics_properties;
    s_tag_reference breakable_surface;
    s_global_material_sweeteners_definition sweeteners;
    s_tag_reference material_effects;
    s_tag_block underwater_proxies;
};

/* ---------- prototypes */

extern c_global_material_type global_material_name_resolve(long material_name, e_material_usage_type usage_type);
extern c_global_material_type global_material_name_resolve_internal(s_game_globals const * game_globals, long material_name, e_material_usage_type usage_type);

extern e_global_material_sweetener_types operator++(e_global_material_sweetener_types & value, int);

/* ---------- globals */

extern c_global_material_type const k_global_material_type_default;
extern c_global_material_type const k_global_material_type_invalid;

/* ---------- public code */

#endif // __MATERIALS_H__

