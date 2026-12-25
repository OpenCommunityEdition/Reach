#pragma once
#ifndef __MATERIALS_H__
#define __MATERIALS_H__

/* ---------- headers */

/* ---------- constants */

enum e_material_usage_type
{
    _material_usage_type_none = -1,
    _material_usage_type_collision = 0,
};

/* ---------- definitions */

struct s_game_globals;

class c_global_material_type
{
public:
    c_global_material_type(void);
    c_global_material_type(s_game_globals const * game_globals, short material_index);
    c_global_material_type & operator=(c_global_material_type const & material_type);
    bool valid(void) const;

private:
    short m_index;
};

/* ---------- prototypes */

extern c_global_material_type global_material_name_resolve(long material_name, e_material_usage_type usage_type);

/* ---------- globals */

extern c_global_material_type const k_global_material_type_default;

/* ---------- public code */

#endif // __MATERIALS_H__

