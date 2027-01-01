#pragma once
#ifndef __HAVOK_H__
#define __HAVOK_H__

/* ---------- headers */

#include "omaha\physics\havok_base.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class hkpEntity;
class hkpSimulationIsland;
extern int hkpConstraintSolverSetup_calcBufferSize(hkpSimulationIsland const & island);

class hkpSimulationIsland
{
public:
    hkArray<hkpEntity *> const & getEntities(void) const;
    int getMemUsageForIntegration(void);

    unsigned char m_pad0[0x0C];
    int m_numConstraints;         // 0x0C
    unsigned char m_pad10[0x04];
    int m_numActions;             // 0x14
    unsigned char m_pad18[0x04];
    int m_numAgents;              // 0x1C
};

inline int hkpSimulationIsland::getMemUsageForIntegration(void)
{
    int constraintInfoSize = m_numActions * 4 + 8;
    int entitiesSize = getEntities().getSize() * 128 + 144;
    int agentInfoSize = m_numConstraints + 16;

    int slabCount = 0;
    int slabSize = 80;
    slabCount = m_numAgents / slabSize + 1;
    slabCount += 3;
    slabCount *= 2;
    agentInfoSize += slabCount * 16;
    constraintInfoSize += slabCount * 12;

    int totalMem = entitiesSize + ((constraintInfoSize + 15) & ~15) + agentInfoSize;
    int realSize = hkpConstraintSolverSetup_calcBufferSize(*this);
    if (realSize > totalMem)
    {
        char buf[512];
        hkErrStream errStream(buf, 512);
        errStream << "realSize <= totalSize" << "\n";
        errStream << "Inconsistent internal memory check. You can disable this warning but you should contact Havok support";
        if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT,
                0xf0462376,
                buf,
                "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Physics/Dynamics/World/hkpSimulationIsland.inl",
                76))
        {
            __debugbreak();
        }
    }
    return totalMem;
}

class hkpWorld
{
public:
    hkArray<hkpSimulationIsland *> const & getActiveSimulationIslands(void) const;
    hkArray<hkpSimulationIsland *> const & getInactiveSimulationIslands(void) const;
    float getCurrentTime(void) const;
    hkpSimulationIsland const * getFixedIsland(void) const;
};

class hkpCollidable;
class hkBool;
class hkAabb;
class hkVector4Comparison;
class hkSimdReal
{
public:
    static hkSimdReal create(float value);
    hkSimdReal(void);
    hkSimdReal(float const & r);
    operator float(void) const;
    __vector4 & getQuad(void);
    __vector4 const & getQuad(void) const;

    hkVector4 m_real;
};

class hkVector4Comparison
{
public:
    enum Mask
    {
        MASK_NONE = 0,
        MASK_W = 1,
        MASK_Z = 2,
        MASK_ZW = 3,
        MASK_Y = 4,
        MASK_YW = 5,
        MASK_YZ = 6,
        MASK_YZW = 7,
        MASK_X = 8,
        MASK_XW = 9,
        MASK_XZ = 10,
        MASK_XZW = 11,
        MASK_XY = 12,
        MASK_XYW = 13,
        MASK_XYZ = 14,
        MASK_XYZW = 15,
    };

    int anyIsSet(Mask m = MASK_XYZW) const;

    __vector4 m_mask;
    static __vector4 const s_maskFromBits[16];
};

class hkQuaternion
{
public:
    void operator=(hkQuaternion const & other);
    float getReal(void) const;
    hkQuaternion(void);
    float const & operator()(int i) const;
    hkVector4 const & getImag(void) const;
    void set(class hkRotation const & r);
    void setMulInverse(hkQuaternion const & q0, hkQuaternion const & q1);
    void normalize(void);
    float getAngle(void) const;
    hkBool hasValidAxis(void) const;
    void getAxis(hkVector4 & axis) const;

    hkVector4 m_vec;
};

namespace hkMath
{
    float fabs(float r);
    float sqrtInverse(float r);
    float acos(float r);
}

extern __vector4 const hkQuadRealMinusHalf;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
class hkpCdBody;
class hkpRayHitCollector;
class hkpCdVertex;


class hkpWorldObject
{
public:
    hkpWorld * getWorld(void) const;
    hkpCollidable const * getCollidable(void) const;
};

class hkpEntity : public hkpWorldObject
{
public:
    int getNumConstraints(void) const;
    hkBool isActive(void) const;
};

class hkpRigidBodyCinfo
{
public:
    hkpRigidBodyCinfo(void);

    unsigned long m_collisionFilterInfo;
    class hkpShape const * m_shape;
    signed char m_collisionResponse;
    unsigned short m_processContactCallbackDelay;
    hkVector4 m_position;
    hkVector4 m_rotation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_inertiaTensor[3];
    hkVector4 m_centerOfMass;
    float m_mass;
    float m_linearDamping;
    float m_angularDamping;
    float m_friction;
    float m_restitution;
    float m_maxLinearVelocity;
    float m_maxAngularVelocity;
    float m_allowedPenetrationDepth;
    signed char m_motionType;
    signed char m_rigidBodyDeactivatorType;
    signed char m_solverDeactivation;
    signed char m_qualityType;
    signed char m_autoRemoveLevel;
    signed char m_numUserDatasInContactPointProperties;
    bool m_forceCollideOntoPpu;
};

class hkRotation
{
public:
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
};

class hkTransform
{
public:
    hkTransform(void);
    hkVector4 const & getTranslation(void) const;
    hkVector4 & getTranslation(void);
    hkRotation & getRotation(void);

    hkRotation m_rotation;
    hkVector4 m_translation;
};

class hkSweptTransform
{
public:
    float getBaseTime(void) const;
    float getInvDeltaTime(void) const;

    hkVector4 m_centerOfMass0;
    hkVector4 m_centerOfMass1;
    hkQuaternion m_rotation0;
    hkQuaternion m_rotation1;
    hkVector4 m_centerOfMassLocal;
};

class hkMotionState
{
public:
    hkTransform const & getTransform(void) const
    {
        return m_transform;
    }

    hkSweptTransform & getSweptTransform(void);
    hkTransform m_transform;
    hkSweptTransform m_sweptTransform;

};

class hkpMotion : public hkReferencedObject
{
public:
    hkVector4 const & getPosition(void) const
    {
        return m_motionState.getTransform().getTranslation();
    }

    hkTransform const & getTransform(void) const
    {
        return m_motionState.getTransform();
    }

    unsigned char m_type;
    enum MotionType
    {
        MOTION_INVALID = 0,
        MOTION_DYNAMIC = 1,
        MOTION_SPHERE_INERTIA = 2,
        MOTION_BOX_INERTIA = 3,
        MOTION_KEYFRAMED = 4,
        MOTION_FIXED = 5,
        MOTION_THIN_BOX_INERTIA = 6,
        MOTION_CHARACTER = 7,
        MOTION_MAX_ID = 8,
    };
    hkMotionState m_motionState; // 0x10
};

class hkpRigidBody : public hkpEntity
{
public:
    hkpMotion * getRigidMotion(void) const;

    hkVector4 const & getPosition(void) const
    {
        return getRigidMotion()->getPosition();
    }

    hkTransform const & getTransform(void) const
    {
        return getRigidMotion()->getTransform();
    }

    void setPositionAndRotation(hkVector4 const & position, hkQuaternion const & rotation);
    void getCinfo(hkpRigidBodyCinfo & info) const;
    hkVector4 const & getLinearVelocity(void) const;
    hkVector4 const & getAngularVelocity(void) const;
    hkpMotion::MotionType getMotionType(void) const;
    void setTransform(hkTransform const & transform);
    void setLinearVelocity(hkVector4 const & newVel);
    void setAngularVelocity(hkVector4 const & newVel);
    hkVector4 const & getCenterOfMassLocal(void) const;
    hkVector4 const & getCenterOfMassInWorld(void) const;
    hkQuaternion const & getRotation(void) const;
};

enum hkpShapeType
{
    HK_SHAPE_INVALID = 0,
    HK_SHAPE_SPHERE = 1,
    HK_SHAPE_CYLINDER = 2,
    HK_SHAPE_TRIANGLE = 3,
    HK_SHAPE_BOX = 4,
    HK_SHAPE_CAPSULE = 5,
    HK_SHAPE_CONVEX_VERTICES = 6,
    HK_SHAPE_LIST = 7,
    HK_SHAPE_MOPP = 8,
    HK_SHAPE_CONVEX_LIST = 9,
    HK_SHAPE_MOPP_CODE = 10,
    HK_SHAPE_CONVEX_TRANSLATE = 11,
    HK_SHAPE_CONVEX_TRANSFORM = 12,
    HK_SHAPE_TRANSFORM = 15,
    HK_SHAPE_COLLISION_SURFACE = 18,
    HK_SHAPE_BV = 28,
    HK_SHAPE_COLLISION_SURFACE_COLLECTION = 31,
    HK_SHAPE_NULL = 33
};

typedef unsigned int hkpShapeKey;

#define HK_INVALID_SHAPE_KEY 0xffffffff

class hkpShape : public hkReferencedObject
{
public:
    static void * operator new(unsigned int size, void * address);
    hkpShapeType getType(void) const;
    void setUserData(unsigned long data);
    unsigned long getUserData(void) const;

    unsigned long m_userData;
    hkpShapeType m_type;
    struct CalcSizeForSpuInput;
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual class hkpShapeContainer const * getContainer(void) const;
    virtual bool isConvex(void) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSize) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
protected:
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;
public:
};

class hkpShapeContainer
{
public:
    enum ReferencePolicy
    {
        REFERENCE_POLICY_IGNORE = 0,
        REFERENCE_POLICY_INCREMENT = 1,
    };

    struct __declspec(align(16)) ShapeBuffer
    {
        char m_storage[512];
    };

    virtual ~hkpShapeContainer(void);
    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const = 0;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const = 0;
    virtual unsigned long getCollisionFilterInfo(hkpShapeKey key) const = 0;
    virtual hkpShape const * getChildShape(hkpShapeKey key, ShapeBuffer & buffer) const = 0;
};

class hkpShapeCollection : public hkpShape, public hkpShapeContainer
{
};

class hkpCollidable
{
public:
    hkpShape const * getShape(void) const;
    int getType(void) const;
    unsigned int getCollisionFilterInfo(void) const;
};

class hkpBvShape : public hkpShape
{
public:
    hkpShape const * getBoundingVolumeShape(void) const;
    hkpShape const * getChildShape(void) const;
};

class hkpMoppCode : public hkReferencedObject
{
public:
    int getCodeSize(void) const;

    hkVector4 m_info;
    hkArray<unsigned char> m_data;
};

class hkpMoppPrimitiveInfo
{
public:
    unsigned int ID;
};

class hkpMoppVirtualMachine
{
public:
    hkpMoppVirtualMachine(void)
    {
    }

    ~hkpMoppVirtualMachine(void)
    {
    }

protected:
    hkArray<hkpMoppPrimitiveInfo> * m_primitives_out;
};

class hkpMoppRayVirtualMachine : public hkpMoppVirtualMachine
{
public:
    hkpMoppRayVirtualMachine(void)
    {
    }

    ~hkpMoppRayVirtualMachine(void)
    {
    }

    void queryRay(hkpMoppCode const * code, hkVector4 const & start, hkVector4 const & end, float radius, hkArray<hkpMoppPrimitiveInfo> * primitives_out);

protected:
    unsigned long m_query[11];
};

class hkpMoppBvTreeShape : public hkpShape
{
public:
    hkpMoppCode const * getMoppCode(void) const { return m_code; }
    hkpShapeCollection const * getShapeCollection(void) const;

    unsigned long m_bvTreeType;
    hkpMoppCode const * m_code;
};

class hkpSphereRepShape : public hkpShape
{
public:
    virtual int getNumCollisionSpheresImpl(void) const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * sphereBuf) const;
};

class hkpConvexShape : public hkpSphereRepShape
{
public:
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual bool isConvex(void) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual void getFirstVertex(hkVector4 & v) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const;

    float m_radius;
};

class hkpSphereShape : public hkpConvexShape
{
public:
    hkpSphereShape(float radius);
    unsigned long m_pad16[3];
};

class hkpBoxShape : public hkpConvexShape
{
public:
    hkVector4 m_halfExtents;
};

class hkpCapsuleShape : public hkpConvexShape
{
public:
    hkpCapsuleShape(hkVector4 const & vertex_a, hkVector4 const & vertex_b, float radius);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSize) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual int getNumCollisionSpheresImpl(void) const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * sphereBuf) const;
    virtual void getFirstVertex(hkVector4 & v) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const;
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

class hkpConvexVerticesShape : public hkpConvexShape
{
public:
    struct FourVectors
    {
        hkVector4 m_x;
        hkVector4 m_y;
        hkVector4 m_z;
    };

    hkArray<hkVector4> const & getPlaneEquations(void) const;

    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    hkArray<FourVectors> m_rotatedVertices;
    int m_numVertices;
    void * m_externalObject;
    hkArray<hkVector4> m_planeEquations;
    void const * m_connectivity;
};

class hkpSingleShapeContainer : public hkpShapeContainer
{
public:
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual unsigned long getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, ShapeBuffer & buffer) const;

    hkpShape const * m_childShape;
};

class hkpTransformShape : public hkpShape
{
public:
    hkpShape const * getChildShape(void) const;

    hkpSingleShapeContainer m_childShape;
    hkVector4 m_rotation;
    hkVector4 m_transform[4];
};

class hkpConvexTransformShape : public hkpConvexShape
{
public:
    hkpConvexShape const * getChildShape(void) const;

    hkpSingleShapeContainer m_childShape;
    hkVector4 m_transform[4];
};

class hkpConvexTranslateShape : public hkpConvexShape
{
public:
    static void * operator new(unsigned int size, void * address);
    hkpConvexTranslateShape(hkpConvexShape const * child_shape, hkVector4 const & translation, hkpShapeContainer::ReferencePolicy policy);
    hkVector4 & getTranslation(void);
    hkpConvexShape const * getChildShape(void) const;

    hkpSingleShapeContainer m_childShape;
    hkVector4 m_translation;
};

class c_environment_surface_shape : public hkpShapeCollection
{
public:
    enum e_identifier_key
    {
        _identifier_key_surface = 0,
        _identifier_key_instanced_geometry,
        _identifier_key_mopp
    };
    bool is_key_alive(hkpShapeKey key) const;
};

struct s_havok_constants
{
    s_havok_constants(void);

    float havok_collision_tolerance; // 0x0
    float havok_iterative_linear_cast_early_out_distance; // 0x4
    long havok_environment_type; // 0x8
    float havok_shape_radius; // 0xC
    bool havok_disable_deactivation; // 0x10
    float havok_deactivation_reference_distance; // 0x14
    bool havok_jumping_beans; // 0x18
    bool havok_weld_environment; // 0x19
    bool havok_shape_cache; // 0x1A
    bool havok_shape_cache_debug; // 0x1B
    bool havok_enable_back_stepping; // 0x1C
    bool havok_enable_sweep_shapes; // 0x1D
    bool havok_display_stats; // 0x1E
    bool havok_initialize_profiling; // 0x1F
    bool havok_render_impacts; // 0x20
    bool havok_render_proxies; // 0x21
    bool havok_render_collision_damage; // 0x22
    bool havok_play_impact_effects; // 0x23
    bool havok_play_biped_impact_effects; // 0x24
    bool havok_render_shape_properties; // 0x25
    bool havok_cleanup_inactive_agents; // 0x26
    bool havok_batch_add_entities_disabled; // 0x27
    float havok_maximum_linear_velocity; // 0x28
    float havok_minimum_maximum_penetration_depth; // 0x2C
    long havok_thread_count; // 0x30
};

/* ---------- prototypes */

extern void havok_can_modify_state_allow(void);
extern void havok_can_modify_state_disallow(void);

extern "C" void hkMoppSphereVirtualMachine_querySphere(hkpMoppCode const * code, hkSphere const & sphere, hkArray<unsigned int> & primitives_out);
extern s_havok_constants const * get_havok_constants(void);
extern void havok_prepare_fpu_for_update(void);
extern void havok_restore_fpu_from_update(void);
extern c_environment_surface_shape const * havok_get_environment_surface_shape(long structure_bsp_index);
extern void hkVector4_from_real_point3d(hkVector4 * vector, real_point3d const * point);
extern void hkVector4_from_real_vector3d(hkVector4 * out_vector, vector3d const * vector);
extern void values_from_shape_key(long * index, long * sub_index, long * identifier, unsigned int shape_key);
extern void havok_save_to_game_state(long game_state_proc_flags);
extern void havok_after_save_to_game_state(long game_state_proc_flags);
extern void havok_prepare_for_game_state_load(long game_state_proc_flags);
extern void havok_load_from_game_state(long game_state_proc_flags);
extern bool havok_must_rebuild_environment_when_tag_of_this_group_changes(long tag_index);
extern void havok_prepare_for_tag_reload(void);
extern void havok_recover_from_tag_reload(bool rebuild_environment);
extern long havok_last_state_reset_time_get(void);
extern void havok_component_force_acquire(long object_index);
extern void havok_object_rebuild_immediate(long object_index);
extern void havok_object_rebuild(long object_index);
extern void havok_object_delete(long object_index);

/* ---------- globals */

extern void havok_world_add_entity(hkpEntity * entity, bool start_asleep);
extern void havok_world_remove_entity(hkpEntity * entity);
extern hkpWorld * g_havok_world;

/* ---------- public code */

#endif // __HAVOK_H__

