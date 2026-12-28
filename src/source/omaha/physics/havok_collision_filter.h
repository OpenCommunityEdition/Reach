#pragma once
#ifndef __HAVOK_COLLISION_FILTER_H__
#define __HAVOK_COLLISION_FILTER_H__

/* ---------- headers */

#include "omaha\physics\collision_bsp_physics_definitions.h"
#include "omaha\physics\havok_utilities.h"

/* ---------- constants */

enum e_soft_surface_sink_class
{
    _soft_surface_sink_class_none = 5,
};

/* ---------- definitions */

struct s_havok_collision_filter_definition;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;
class hkpBvTreeShape;
class hkAabb;

template<typename t_enum, typename t_storage>
class hkEnum
{
public:
    hkEnum(void);
    void operator=(t_enum e);

private:
    t_storage m_storage;
};

class hkpCollidableCollidableFilter
{
public:
    hkpCollidableCollidableFilter(void);
    virtual ~hkpCollidableCollidableFilter(void);
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const = 0;
};

class hkpShapeCollectionFilter
{
public:
    hkpShapeCollectionFilter(void);
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b, hkpShapeContainer const & bContainer, hkpShapeKey bKey) const = 0;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & collectionBodyA, hkpCdBody const & collectionBodyB, hkpShapeContainer const & containerShapeA, hkpShapeContainer const & containerShapeB, hkpShapeKey keyA, hkpShapeKey keyB) const = 0;
    virtual int numShapeKeyHitsLimitBreached(hkpCollisionInput const & input, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpBvTreeShape const * bvTreeB, hkAabb & aabb, hkpShapeKey * shapeKeysInOut, int shapeKeysCapacity) const = 0;
    virtual ~hkpShapeCollectionFilter(void);
};

class hkpRayShapeCollectionFilter
{
public:
    hkpRayShapeCollectionFilter(void);
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & aInput, hkpShape const & bShape, hkpShapeContainer const & bContainer, hkpShapeKey bKey) const = 0;
    virtual ~hkpRayShapeCollectionFilter(void);
};

class hkpRayCollidableFilter
{
public:
    hkpRayCollidableFilter(void);
    virtual ~hkpRayCollidableFilter(void);
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & aInput, hkpCollidable const & collidableB) const = 0;
};

class hkpCollisionFilter :
    public hkReferencedObject,
    public hkpCollidableCollidableFilter,
    public hkpShapeCollectionFilter,
    public hkpRayShapeCollectionFilter,
    public hkpRayCollidableFilter
{
public:
    enum hkpFilterType
    {
        HK_FILTER_UNKNOWN = 0,
        HK_FILTER_NULL = 1,
        HK_FILTER_GROUP = 2,
        HK_FILTER_LIST = 3,
        HK_FILTER_CUSTOM = 4,
        HK_FILTER_PAIR = 5,
        HK_FILTER_CONSTRAINT = 6,
    };

    static void * operator new(unsigned int size, void * address);
    static void operator delete(void * pointer);

    hkpCollisionFilter(hkFinishLoadedObjectFlag flag);

    virtual int numShapeKeyHitsLimitBreached(hkpCollisionInput const & input, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpBvTreeShape const * bvTreeB, hkAabb & aabb, hkpShapeKey * shapeKeysInOut, int shapeKeysCapacity) const;

    unsigned int m_prepad[2];
    hkEnum<hkpFilterType, unsigned int> m_type;
    unsigned int m_pad[3];
};

class hkpGroupFilter : public hkpCollisionFilter
{
public:
    hkpGroupFilter(void);
    hkpGroupFilter(hkFinishLoadedObjectFlag flag);
    virtual ~hkpGroupFilter(void);
    virtual int dummyUnused(void);

    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b, hkpShapeContainer const & bContainer, hkpShapeKey bKey) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & collectionBodyA, hkpCdBody const & collectionBodyB, hkpShapeContainer const & containerShapeA, hkpShapeContainer const & containerShapeB, hkpShapeKey keyA, hkpShapeKey keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & aInput, hkpShape const & bShape, hkpShapeContainer const & bContainer, hkpShapeKey bKey) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & aInput, hkpCollidable const & collidableB) const;

    hkBool isCollisionEnabled(unsigned int infoA, unsigned int infoB) const;
    void enableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB);
    void disableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB);

    static unsigned int calcFilterInfo(int layer, int systemGroup = 0, int subSystemId = 0, int subSystemDontCare = 0);
    static int getSystemGroupFromFilterInfo(unsigned int filterInfo);

    int m_nextFreeSystemGroup;
    unsigned int m_collisionLookupTable[32];
    hkVector4 m_pad256[4];
};

class c_group_filter : public hkpGroupFilter
{
public:
    c_group_filter(void);
    c_group_filter(hkFinishLoadedObjectFlag flag);

    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & collectionBodyA, hkpCdBody const & collectionBodyB, hkpShapeContainer const & containerShapeA, hkpShapeContainer const & containerShapeB, hkpShapeKey keyA, hkpShapeKey keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b, hkpShapeContainer const & bContainer, hkpShapeKey bKey) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & aInput, hkpShape const & bShape, hkpShapeContainer const & bContainer, hkpShapeKey bKey) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & aInput, hkpCollidable const & collidableB) const;

private:
    bool colllision_early_out_asymetrical(hkpCollidable const * collidable_a, hkpCollidable const * collidable_b, hkpCdBody const & body_a, hkpCdBody const & body_b, hkpShapeContainer const & container_b, unsigned int shape_key_b) const;
    bool is_mopp_vs_mopp_collision(hkpCdBody const & body_a, hkpCdBody const & body_b, hkpShapeContainer const & container_b, unsigned int shape_key_b) const;
    bool is_mopp_vs_mopp_collision(hkpCollidable const & collidable_a, hkpCollidable const & collidable_b) const;
    static bool is_dead_sink_surface(e_havok_group group, hkpShape const & shape, unsigned int shape_key);
    static bool is_dead_environment_shape_key(e_havok_group group, hkpShape const & shape, unsigned int shape_key);
    bool collidable_b_evalulate_primitive_collision_group(hkpCdBody const & body_a, hkpCdBody const & body_b, hkpShapeContainer const & container_b, unsigned int shape_key_b, bool * is_collision_enabled) const;
    bool collidable_b_evalulate_primitive_collision_group(hkpCdBody const & body_a, hkpCdBody const & body_b, hkpShape const * shape_a, hkpShape const * shape_b, bool * is_collision_enabled) const;
    static bool is_phantom_shape_versus_environment_collision(hkpCdBody const & body_a, hkpCdBody const & body_b, hkpShapeContainer const & container_b, unsigned int shape_key_b);
    bool is_phantom_shape_versus_phantom_collision(hkpCollidable const * collidable_a, hkpCollidable const * collidable_b, bool * is_collision_enabled) const;
    static bool is_phantom_shape_a_versus_phantom_b_collision(hkpCollidable const * collidable_a, hkpCollidable const * collidable_b, bool * is_collision_enabled);
    static bool is_disabled_shape_vs_phantom_collision(hkpCollidable const * collidable_a, hkpCollidable const * collidable_b, hkpCdBody const & body_a, hkpCdBody const & body_b, hkpShapeContainer const & container_b, unsigned int shape_key_b);
};

class hkpCdBody
{
public:
    hkpShape const * getShape(void) const;
    hkpCollidable const * getRootCollidable(void) const;
};

struct hkpShapeRayCastInput
{
    unsigned char m_data_00[0x20];
    unsigned int m_filterInfo;
};

struct s_physics_model_primitive
{
    unsigned char m_data_00[0x1F];
    char havok_group;
};

class c_environment_mopp_bv_tree_shape : public hkpMoppBvTreeShape
{
public:
    c_environment_surface_shape const * get_environment_surface_shape(void) const;
};

class c_phantom_shape : public hkpShape
{
public:
    long get_phantom_material_index(void) const;
};

/* ---------- prototypes */

extern hkpGroupFilter * havok_initialize_collision_filter(void);
extern void havok_collision_filter_build(s_havok_collision_filter_definition * definition);
extern void havok_collision_filter_fixup(s_havok_collision_filter_definition * definition);
extern e_havok_group havok_entity_get_default_group_safe(hkpRigidBody const * rigid_body);
extern e_havok_group havok_group_from_havok_group_mask_build(unsigned long havok_group_mask);

extern hkpRigidBody * hkGetRigidBody(hkpCollidable const * collidable);
extern hkpWorldObject * hkGetWorldObject(hkpCollidable const * collidable);
extern bool is_havok_environment_rigid_body(hkpRigidBody const * rigid_body);
extern s_physics_model_primitive const * physics_model_primitive_get(hkpShape const * shape);
extern long havok_entity_get_havok_component_rigid_body_index(hkpWorldObject const * world_object);
extern e_havok_group havok_entity_get_default_group(hkpWorldObject const * world_object);
extern bool entity_belongs_in_phantom(long phantom_component_index, long entity_component_index, long entity_rigid_body_index, long phantom_material_index);
extern e_soft_surface_sink_class havok_group_soft_surface_sink_class_get(e_havok_group havok_group);
extern void update_referenced_object_definition_reference_count_and_user_data(hkReferencedObject * referenced_object);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_COLLISION_FILTER_H__


