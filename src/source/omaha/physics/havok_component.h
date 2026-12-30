#pragma once
#ifndef __HAVOK_COMPONENT_H__
#define __HAVOK_COMPONENT_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\physics\impacts.h"

/* ---------- constants */

enum e_rigid_body_size
{
    k_rigid_body_size_count = 0,
    _rigid_body_size_tiny = 1,
    _rigid_body_size_small = 2,
};

/* ---------- definitions */

class hkpWorldObject;
class hkpRigidBody;
struct s_data_array;

struct s_physics_model_constraint_reference
{
    short type;
    short index;
};

struct s_physics_model_powered_chain_constraint
{
    s_physics_model_constraint_reference constraint_reference; // 0x00
    unsigned char m_pad_04[0x10 - 0x04];
};

struct s_object_havok_component_data
{
    long heap_memory_a;
    long heap_memory_b;
    long heap_memory_c;
    long heap_memory_d;
    long object_index;
    short controlling_rigid_body_index;
    short controlling_node_index;
    bool has_dynamic_rigid_bodies;
    bool has_dynamic_object_position_controlling_rigid_body;
    bool is_connected_to_world;
    bool records_contact_points;
    bool was_constructed_active;
    bool is_keyframed;
    bool is_sentinal;
    bool is_constrained_to_world_bit;
    bool is_one_body_object_space_component;
    bool is_physics_model_havok_component;
    bool has_phantom_shape_in_at_least_one_rigid_body;
    bool using_rigid_body_no_phantom_power_version;
    long rigid_body_count;
    e_rigid_body_size maximum_rigid_body_size;
    long bodies_in_phantoms_count;
    long contact_point_count;
    long constraint_count;
};

struct s_rigid_body_data
{
    real_point3d center_of_mass;
    real_matrix4x3 transform;
    vector3d linear_velocity;
    vector3d angular_velocity;
    matrix3x3 inverse_inertia_tensor;
    float mass;
    long get_physics_model_rigid_body_index_count;
    long physics_model_rigid_body_indices[64];
    vector3d pre_simulation_linear_velocity;
    vector3d pre_simulation_angular_velocity;
    real_point3d pre_simulation_position;
    unsigned char m_unknown_1A8;
    bool has_infinite_inertia_tensor;
    bool is_fixed;
    bool is_keyframed;
    bool is_dynamic;
    float radius;
    bool active;
    unsigned char pad1B5[3];
};

struct s_bodies_in_phantom_info
{
    long value_0;
    long value_4;
    long value_8;
};

struct s_constraint_info
{
    s_physics_model_constraint_reference reference;
    long rigid_body_a;
    long rigid_body_c;
    long rigid_body_b;
    long rigid_body_d;
    real_point3d pivot_a;
    real_point3d pivot_b;
    bool is_powered;
    unsigned char pad2D[3];
};

enum e_havok_group;

class c_havok_component
{
public:
    void update_phantom_physics_version(void);
    void move_aabb_phantom(real_rectangle3d const * bounds);
    struct s_powered_chain_link_reference
    {
        short constraint_index;
        short link_index;
    };

    long calculate_heap_memory_usage(long *, long *, long *, long *) const;
    long const get_object_index(void) const;
    short const get_object_postion_controlling_rigid_body_index(void) const;
    short const get_object_postion_controlling_node_index(void) const;
    bool has_dynamic_rigid_bodies(void) const;
    bool has_dynamic_object_position_controlling_rigid_body(void) const;
    bool is_connected_to_world(void) const;
    bool const records_contact_points(void) const;
    bool const was_constructed_active(void) const;
    bool const is_keyframed(void) const;
    bool const is_sentinal(void) const;
    bool const is_constrained_to_world_bit(void) const;
    bool const is_one_body_object_space_component(void) const;
    bool const is_physics_model_havok_component(void) const;
    bool const has_phantom_shape_in_at_least_one_rigid_body(void) const;
    bool const using_rigid_body_no_phantom_power_version(void) const;
    long get_rigid_body_count(void) const;
    bool fix_rigid_body_position_along_vector(long body_index, e_havok_group group, real_matrix4x3 const * transform, vector3d const * offset, long iterations, long * score, real_matrix4x3 * result) const;
    hkpRigidBody * DEBUG_get_rigid_body(long rigid_body_index);
    hkpRigidBody * get_havok_rigid_body(long rigid_body_index);
    void get_system_center_of_mass(real_point3d * center_of_mass) const;
    void rigid_body_apply_hard_keyframe(long rigid_body_index, real_matrix4x3 const * transform);
    void rigid_body_apply_soft_keyframe(long rigid_body_index, real_matrix4x3 const * transform, float strength);
    e_rigid_body_size get_maximum_rigid_body_size(void) const;
    void wake_all_bodies_in_phantoms(void);
    long get_bodies_in_phantoms_count(void) const;
    long get_constraint_count(void) const;
    void get_rigid_body_center_of_mass(long rigid_body_index, real_point3d * center_of_mass) const;
    void get_rigid_body_transform(long rigid_body_index, real_matrix4x3 * transform) const;
    void get_rigid_body_transform_direct(long rigid_body_index, real_matrix4x3 * transform) const;
    hkpRigidBody * construct_proxy_rigid_body(long rigid_body_index);
    void get_rigid_body_linear_velocity(long rigid_body_index, vector3d * linear_velocity) const;
    void get_rigid_body_angular_velocity(long rigid_body_index, vector3d * angular_velocity) const;
    void get_rigid_body_inverse_inertia_tensor(long rigid_body_index, matrix3x3 * inverse_inertia_tensor) const;
    float get_rigid_body_mass(long rigid_body_index) const;
    long get_physics_model_rigid_body_index_count(long rigid_body_index) const;
    long get_physics_model_rigid_body_index(long rigid_body_index, long index) const;
    vector3d const * get_rigid_body_pre_simulation_linear_velocity(long rigid_body_index) const;
    vector3d const * get_rigid_body_pre_simulation_angular_velocity(long rigid_body_index) const;
    real_point3d const * get_rigid_body_pre_simulation_position(long rigid_body_index) const;
    bool get_rigid_body_has_infinite_inertia_tensor(long rigid_body_index) const;
    bool get_rigid_body_is_fixed(long rigid_body_index) const;
    bool get_rigid_body_is_keyframed(long rigid_body_index) const;
    bool get_rigid_body_is_dynamic(long rigid_body_index) const;
    bool get_rigid_body_is_in_simulation_island_with_active_rigid_bodies_of_other_objects(long rigid_body_index, long other_object_index) const;
    float rigid_body_calculate_radius(long rigid_body_index) const;
    bool is_active(void) const;
    void scale_constraint_motor_power(long constraint_index, float scale);
    void keyframe_limited_hinge_constraint(long constraint_index, float angle, bool wrap_angle);
    void disable_limited_hinge_constraint_limits(long constraint_index);
    float get_limited_hinge_constraint_angle(long constraint_index) const;
    bool is_active(long rigid_body_index) const;
    void get_bodies_in_phantom_info(long index, long * out1, long * out2, long * out3) const;
    s_physics_model_constraint_reference get_physics_model_constraint_reference(long constraint_index) const;
    void get_constraint_rigid_bodies(long constraint_index, long * rb1, long * rb2, long * rb3, long * rb4) const;
    void get_constraint_pivots(long constraint_index, real_point3d * pivot_a, real_point3d * pivot_b) const;
    bool is_constraint_powered(long constraint_index) const;
    s_powered_chain_link_reference find_powered_chain_reference_connecting_nodes(long parent_node_index, long child_node_index) const;
    void keyframe_powered_chain_link(s_powered_chain_link_reference link_reference, matrix3x3 const * rotation);
    bool calculate_local_space_physics_bounding_box(long rigid_body_index, real_rectangle3d * bounding_box) const;
    void calculate_object_transform(real_matrix4x3 * transform) const;
    void set_rigid_body_linear_velocity(long rigid_body_index, vector3d const * linear_velocity);
    c_global_material_type get_rigid_body_material_type(long rigid_body_index) const;
    void get_rigid_body_linear_velocity_at_point(long rigid_body_index, vector3d * linear_velocity, real_point3d const * point) const;
    void set_rigid_body_angular_velocity(long rigid_body_index, vector3d const * angular_velocity);
    void rigid_body_apply_acceleration_at_point(long rigid_body_index, real_point3d const * point, vector3d const * acceleration, float scale);
    bool make_space_for_new_impact(float score, long object_index);
    void add_impact(long impact_index);
    long find_impact_which_includes_contact(c_impact::s_contact_description const * description, bool exact) const;
    bool get_rigid_body_exceeded_broadbase(long rigid_body_index) const;
    void set_rigid_body_exceeded_broadbase(long rigid_body_index, bool exceeded);
    long notify_contact_point_added(long havok_component_index, unsigned short contact_point_id, long structure_bsp_index, bool is_new, unsigned int shape_key, long surface_index, long object_index_b, unsigned char surface_flags, hkpRigidBody * rigid_body_a, hkpRigidBody * rigid_body_b, float friction, float restitution, c_global_material_type material_a, c_global_material_type material_b);
    void notify_contact_point_removed(struct hkpContactPointRemovedEvent const * event, hkpRigidBody const * rigid_body_a, hkpRigidBody const * rigid_body_b);
    void notify_contact_point_process(struct hkpContactProcessEvent * event, long structure_bsp_index, long havok_component_index_a, long havok_component_index_b, long rigid_body_index_a, long rigid_body_index_b);

    void update_phantoms(bool active);

    long get_impact_count(void) const
    {
        long impact_count;
        if (m_impact_array_index == NONE)
        {
            impact_count = 0;
        }
        else
        {
            impact_count = impact_array_impact_count(m_impact_array_index);
        }
        return impact_count;
    }

    long get_impact_datum_index(long index) const
    {
        return impact_array_impact_get(m_impact_array_index, index);
    }

private:
    union
    {
    unsigned char m_data[0x1C];
        struct
        {
            unsigned char m_data_00[0x14];
            long m_object_index;
        };
    };
    long m_impact_array_index; // 0x1C
    unsigned char m_data_20[144 - 0x20];
};

inline long const c_havok_component::get_object_index(void) const
{
    return m_object_index;
}

/* ---------- prototypes */

extern bool havok_object_has_contact_points(long object_index);

extern c_havok_component * get_havok_component(long havok_component_index);
extern s_data_array * havok_components_get_data_array(void);
extern long havok_entity_get_havok_component_index(hkpWorldObject const * world_object);
extern long havok_entity_get_havok_component_rigid_body_index(hkpWorldObject const * world_object);
extern long havok_entity_get_structure_bsp_index(hkpWorldObject const * world_object);

/* ---------- globals */

extern c_havok_component::s_powered_chain_link_reference const k_invalid_powered_chain_link_reference;

#endif // __HAVOK_COMPONENT_H__
