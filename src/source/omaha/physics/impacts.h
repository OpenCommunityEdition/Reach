#ifndef __IMPACTS_H__
#define __IMPACTS_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_water_effects_state;

struct s_physics_model_constraint_reference;

class c_impact
{
public:
    enum e_type
    {
        _type_water = 4,
    };

    enum e_states
    {
        _state_inactive = 0,
        _state_active,
    };

    struct s_contact_description
    {
        s_contact_description(void);

        long type;
        long object_index_a;
        long object_index_b;
        unsigned char m_pad_0C[0x1C - 0x0C];
        real_point3d position;
        vector3d normal;
        unsigned char m_pad_34[0x40 - 0x34];
    };

    e_type get_type(void) const;
    long get_reference_count(void) const;
    void add_reference(long impact_index);
    void remove_reference(long impact_index, bool immediate);
    void update_water_impact(long impact_index, float scale, bool fully_submerged);
    static float calculate_score(real_point3d const * position, e_states state);
    static void initialize_contact_description(s_contact_description * description, e_type type, bool a3, long object_index_a, long object_index_b, c_global_material_type material_type_a, long rigid_body_index_a, long rigid_body_index_b, c_global_material_type material_type_b, real_point3d const * position, vector3d const * normal, long constraint_index, s_physics_model_constraint_reference const * constraint_reference);
    c_opaque_data<s_water_effects_state, 4100, 4> * get_water_effects(void);
};

/* ---------- prototypes */

extern long impact_new(c_impact::s_contact_description const * description, c_impact::e_states state);
extern long impact_array_impact_count(long impact_array_index);
extern long impact_array_impact_get(long impact_array_index, long index);
extern long impacts_get_object_water_impact_index(long object_index);

/* ---------- globals */

extern __declspec(thread) s_data_array * g_impact_data;

/* ---------- public code */

#endif // __IMPACTS_H__

