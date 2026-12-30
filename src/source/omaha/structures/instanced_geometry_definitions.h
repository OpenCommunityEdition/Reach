#pragma once
#ifndef __INSTANCED_GEOMETRY_DEFINITIONS_H__
#define __INSTANCED_GEOMETRY_DEFINITIONS_H__

/* ---------- headers */

#include <math.h>
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

enum e_structure_instanced_geometry_instance_flags
{
    _structure_instanced_geometry_instance_unknown0_bit = 0,
    _structure_instanced_geometry_instance_render_only_bit,
};


enum e_instanced_geometry_definition_flag
{
    _instanced_geometry_definition_bit_0 = 0,
    _instanced_geometry_definition_bit_1,
    _instanced_geometry_definition_bit_2,
    _instanced_geometry_definition_bit_3,
    _instanced_geometry_definition_bit_4,
    k_instanced_geometry_definition_flag_count,
};
typedef c_flags_no_init<e_instanced_geometry_definition_flag, unsigned long, k_instanced_geometry_definition_flag_count> c_instanced_geometry_definition_flags;

/* ---------- definitions */

struct structure_instanced_geometry_instance
{
    unsigned char unknown_00[0x34];
    short definition_index;
    unsigned short flags;
    union
    {
    unsigned char unknown_38[0x3C - 0x38];
        struct
        {
            unsigned short mesh_index;
            short compression_index;
        };
    };
    c_big_flags_typed_no_init<long, 128> seam_flags;
    real_rectangle3d bounds;
    real_point3d bounding_sphere_center;
    float bounding_sphere_radius;
    union
    {
        unsigned char unknown_74[0xA0 - 0x74];
        struct
        {
            unsigned char unknown_74_to_bsp_physics[0x88 - 0x74];
            s_tag_block bsp_physics; // 0x88
        };
    };

    void push_single_pass_render_distance(float distance);
};

struct structure_instanced_geometry_definition
{
    union
    {
    unsigned char unknown_00[0x144];
        struct
        {
            unsigned char unknown_00_to_mopp_codes[0xEC];
            s_tag_block mopp_codes; // 0xEC
        };
        struct
        {
            unsigned char collision_data[0xE0];
            s_tag_block render_bsp;             // 0xE0
            unsigned char unknown_EC[0x140 - 0xEC];
            unsigned short mesh_index;          // 0x140
            short compression_index;
        };
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


/* ---------- instanced geometry definitions additions */

struct s_structure_bsp_resources;
struct structure_bsp;
struct s_instanced_geometry_physics_definition;
struct real_matrix4x3;
union real_rectangle3d;
struct s_tag_field;

enum e_instanced_geometry_imposter_policy
{
    _instanced_geometry_imposter_policy_polygon_default = 0,
    _instanced_geometry_imposter_policy_polygon_high,
    _instanced_geometry_imposter_policy_cards_or_extrude,
    _instanced_geometry_imposter_policy_none,
    k_instanced_geometry_imposter_policy_count
};

struct structure_instanced_geometry_instance_v2
{
    unsigned char base_transform[0x34];
    short definition_index;
    unsigned short flags;
    unsigned char legacy_fields[0x3C - 0x38];
    unsigned char legacy_reference[0x4C - 0x3C];
    long lightmap_index;
    unsigned char trailing[0x58 - 0x50];
};

extern bool instanced_geometry_definition_postprocess(long tag_index, structure_instanced_geometry_definition * definition, bool new_tag);
extern short instanced_geometry_get_lightmapping_policy(structure_instanced_geometry_instance const * instance, bool updated);
extern short lightmapping_policy_get_updated_policy(short policy, bool updated);
extern void structure_bsp_instance_geometry_definition_delete(void * address);
extern void instanced_geometry_definition_fixup_polyhedra_physics(structure_instanced_geometry_definition * definition);
extern void instanced_geometry_definition_build_mopp_code(s_structure_bsp_resources const * resources, long definition_index);
extern bool instanced_geometry_physics_build(s_instanced_geometry_physics_definition * physics_definition, s_tag_block * mopp_codes, structure_bsp const * bsp, long instance_index);
extern void instanced_geometry_physics_fixup(s_instanced_geometry_physics_definition * physics_definition, s_structure_bsp_resources const * resources, long definition_index);
extern void instanced_geometry_physics_initialize_for_new_bsp(s_instanced_geometry_physics_definition * physics_definition, long structure_bsp_index, long instance_index);
extern void instanced_geometry_physics_calculate_bounds(s_instanced_geometry_physics_definition const * physics_definition, real_matrix4x3 const * matrix, real_rectangle3d * bounds);
extern void push_single_pass_render_distance(float distance, long structure_bsp_index, long instance_index);
extern void reset_single_pass_render_distance(void);
extern float get_single_pass_render_distance(long structure_bsp_index, long instance_index);
extern long instanced_geometry_definition_get_physics_primitive_count(s_instanced_geometry_physics_definition const * physics_definition);
extern bool convert_instanced_geometry_instance(unsigned long version, s_tag_field const * old_fields, long old_element_count, long old_element_size, void * old_elements, s_tag_field const * new_fields, long new_element_count, long new_element_size, void * new_elements);

extern long build_index_of_global_instance_list(long structure_bsp_index, long instance_index);
extern void destroy_tag_reference(s_tag_reference * reference);

#ifdef __INSTANCED_GEOMETRY_DEFINITIONS_IMPLEMENTATION__

#include <ppcintrinsics.h>
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\physics\havok_memory.h"
#include "omaha\physics\havok_mopp_code_definitions.h"

struct s_instanced_geometry_definition_physics_view
{
    unsigned char header_fields[0x50];
    s_tag_block collision_bsp;
    unsigned char middle_fields[0xEC - 0x5C];
    s_tag_block mopp_codes;
    unsigned char pre_polyhedra_fields[0x104 - 0xF8];
    s_tag_block polyhedra;
    s_tag_block polyhedron_four_vectors;
    s_tag_block polyhedron_plane_equations;
    unsigned char trailing_fields[0x144 - 0x128];
};

struct s_instanced_geometry_instance_view
{
    float scale;
    unsigned char transform_fields[0x34 - 0x04];
    short definition_index;
    unsigned short flags;
    unsigned char mid_fields[0x78 - 0x38];
    long lightmap_index;
    unsigned char policy_prefix;
    unsigned char lightmapping_policy;
    unsigned char pre_distance_fields[0x84 - 0x7E];
    float single_pass_render_distance_squared;
    unsigned char trailing_fields[0xA0 - 0x88];
};

struct s_instanced_geometry_transform
{
    unsigned char data[0x34];
};

struct s_instanced_geometry_instance_v3_layout
{
    s_instanced_geometry_transform transform;
    short definition_index;
    unsigned short flags;
    unsigned char mid_fields[0x78 - 0x38];
    long lightmap_index;
    unsigned char trailing[0x9C - 0x7C];
};

class hkClass;
class hkStatisticsCollector;
class hkAabb;
class hkTransform;
class hkVector4Comparison;
class hkBool;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
class hkpCdBody;
class hkpRayHitCollector;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
struct hkpMoppCodeReindexedTerminal;
class hkpShapeContainer;

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(void);
    int m_finishing;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(void) {}
    void operator=(ENUM value) { m_storage = static_cast<STORAGE>(value); }

private:
    STORAGE m_storage;
};

template<typename t_type>
class hkArrayBase
{
public:
    int getSize(void) const { return m_size; }
    t_type const * begin(void) const { return m_data; }

    t_type * m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template<typename t_type, typename t_allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<t_type>
{
};

class hkBaseObject
{
public:
    hkBaseObject(void) {}
    virtual ~hkBaseObject(void);
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject(hkFinishLoadedObjectFlag flag) {}
    virtual ~hkReferencedObject(void);
    virtual hkClass const * getClassType(void) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    int getReferenceCount(void) const { return m_referenceCount; }
    void removeReference(void) const;

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

template<typename t_type>
class hkSingleton
{
public:
    static t_type & getInstance(void);
};

class hkError : public hkReferencedObject, public hkSingleton<hkError>
{
public:
    enum Message
    {
        MESSAGE_REPORT = 0,
        MESSAGE_WARNING,
        MESSAGE_ASSERT,
        MESSAGE_ERROR
    };

    virtual int message(Message message, int id, char const * description, char const * file, int line) = 0;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator(void);
    virtual void * blockAlloc(int size) = 0;
    virtual void blockFree(void * pointer, int size) = 0;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter & getInstance(void);
    hkMemoryAllocator & heap(void);
};

class __declspec(align(16)) hkVector4
{
public:
    hkVector4(void);
    hkVector4(hkVector4 const & other)
    {
        m_quad = other.m_quad;
    }

    void operator=(hkVector4 const & other);

    void setAll3(float value)
    {
        m_quad.v[0] = value;
        m_quad = __vspltw(m_quad, 0);
    }

    void add4(hkVector4 const & other)
    {
        m_quad = __vaddfp(m_quad, other.m_quad);
    }

    void setAdd4(hkVector4 const & a, hkVector4 const & b)
    {
        m_quad = __vaddfp(a.m_quad, b.m_quad);
    }

    void setMul4(hkVector4 const & a, hkVector4 const & b)
    {
        m_quad = __vmulfp(a.m_quad, b.m_quad);
    }

    void setNeg4(hkVector4 const & other)
    {
        static __declspec(align(16)) unsigned int const negateMask[4] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
        m_quad = __vxor(other.m_quad, *reinterpret_cast<__vector4 const *>(negateMask));
    }

    void setAbs4(hkVector4 const & other)
    {
        static __declspec(align(16)) unsigned int const positiveMask[4] = { 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF };
        m_quad = __vand(other.m_quad, *reinterpret_cast<__vector4 const *>(positiveMask));
    }

    void _setTransformedPos(hkTransform const & transform, hkVector4 const & vector);

    void setBroadcast3clobberW(hkVector4 const & other, int i)
    {
        setBroadcast(other, i);
    }

    void setBroadcast(hkVector4 const & other, int i)
    {
        if (i < 0 || i >= 4)
        {
            if (hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT,
                0x22D97E3C,
                "i>=0 && i<4",
                "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Math/Vector/Xbox360/hkXbox360Vector4.inl",
                654))
            {
                __debugbreak();
            }
        }

        if (i == 0)
        {
            m_quad = __vspltw(other.m_quad, 0);
        }
        else if (i == 1)
        {
            m_quad = __vspltw(other.m_quad, 1);
        }
        else if (i == 2)
        {
            m_quad = __vspltw(other.m_quad, 2);
        }
        else
        {
            m_quad = __vspltw(other.m_quad, 3);
        }
    }

    __vector4 m_quad;
};

class hkMatrix3
{
public:
    hkMatrix3(void)
    {
    }

    hkVector4 const & getColumn(int i) const
    {
        return (&m_col0)[i];
    }

    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
};

class hkRotation : public hkMatrix3
{
public:
    hkRotation(void)
    {
    }
};

class hkTransform
{
public:
    hkTransform(void)
    {
    }

    hkVector4 const & getTranslation(void) const
    {
        return m_translation;
    }

    hkRotation const & getRotation(void) const
    {
        return m_rotation;
    }

    hkRotation m_rotation;
    hkVector4 m_translation;
};

inline void hkVector4::_setTransformedPos(hkTransform const & transform, hkVector4 const & vector)
{
    __vector4 x_splat = __vspltw(vector.m_quad, 0);
    __vector4 coord_y = __vspltw(vector.m_quad, 1);
    __vector4 hz = __vspltw(vector.m_quad, 2);
    hkRotation const & rot = transform.getRotation();
    __vector4 term_x = __vmulfp(rot.getColumn(0).m_quad, x_splat);
    __vector4 part1 = __vmaddfp(rot.getColumn(1).m_quad, coord_y, term_x);
    __vector4 term_z = __vmaddfp(rot.getColumn(2).m_quad, hz, part1);
    m_quad = __vaddfp(term_z, transform.getTranslation().m_quad);
}

class hkAabb
{
public:
    hkAabb(void)
    {
    }

    hkVector4 m_min;
    hkVector4 m_max;
};

class hkAabbUtil
{
public:
    static void calcAabb(hkTransform const & localToWorld, hkVector4 const & halfExtents, hkVector4 const & center, float extraRadius, hkAabb & aabbOut)
    {
        hkVector4 comp_x;
        comp_x.setBroadcast3clobberW(halfExtents, 0);
        hkVector4 ey;
        ey.setBroadcast3clobberW(halfExtents, 1);
        hkVector4 he2;
        he2.setBroadcast3clobberW(halfExtents, 2);

        hkVector4 rotated_x;
        rotated_x.setMul4(comp_x, localToWorld.getRotation().getColumn(0));
        hkVector4 transformedY;
        transformedY.setMul4(ey, localToWorld.getRotation().getColumn(1));
        hkVector4 world_z;
        world_z.setMul4(he2, localToWorld.getRotation().getColumn(2));

        rotated_x.setAbs4(rotated_x);
        transformedY.setAbs4(transformedY);
        world_z.setAbs4(world_z);

        hkVector4 max_pt(aabbOut.m_max);
        hkVector4 vmin(aabbOut.m_min);

        hkVector4 extra;
        extra.setAll3(extraRadius);
        world_z.add4(extra);

        max_pt.setAdd4(rotated_x, transformedY);
        max_pt.add4(world_z);
        vmin.setNeg4(max_pt);

        hkVector4 center_in_world;
        center_in_world._setTransformedPos(localToWorld, center);
        max_pt.add4(center_in_world);
        vmin.add4(center_in_world);

        aabbOut.m_max = max_pt;
        aabbOut.m_min = vmin;
    }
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
};

typedef unsigned int hkpShapeKey;

class hkpShape : public hkReferencedObject
{
public:
    struct CalcSizeForSpuInput
    {
        bool m_midphaseAgent3Registered;
        bool m_isFixedOrKeyframed;
        bool m_hasDynamicMotion;
    };

    static void * operator new(unsigned int size, void * address);
    static void operator delete(void * pointer)
    {
        hkpShape * shape = static_cast<hkpShape *>(pointer);
        hkMemoryRouter::getInstance().heap().blockFree(pointer, shape->m_memSizeAndFlags);
    }

    hkpShape(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_INVALID;
        }
    }

    virtual ~hkpShape(void);
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkpShapeContainer const * getContainer(void) const { return 0; }
    virtual bool isConvex(void) const { return false; }
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSize) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const = 0;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const = 0;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const = 0;
protected:
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;

public:
    unsigned long m_userData;
    hkEnum<hkpShapeType, unsigned int> m_type;
};

class hkpShapeContainer
{
public:
    struct __declspec(align(16)) ShapeBuffer
    {
        char m_storage[512];
    };

    hkpShapeContainer(void) {}
    virtual ~hkpShapeContainer(void);
    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const = 0;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const = 0;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (& buffer)[512]) const = 0;
    virtual bool isWeldingEnabled(void) const;
};

class hkpSingleShapeContainer : public hkpShapeContainer
{
public:
    static void * operator new(unsigned int size, void * address) { return address; }

    hkpSingleShapeContainer(hkFinishLoadedObjectFlag flag) {}
    hkpSingleShapeContainer(hkFinishLoadedObjectFlag flag, hkpShape const * child) : m_childShape(child) {}

    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (& buffer)[512]) const;

    hkpShape const * getChild(void) const;

    hkpShape const * m_childShape;
};

class hkpShapeCollection : public hkpShape, public hkpShapeContainer
{
public:
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
};

class hkpMoppCode : public hkReferencedObject
{
public:
    int getCodeSize(void) const { return m_data.getSize(); }

    hkVector4 m_info;
    hkArray<unsigned char> m_data;
};

class hkpBvTreeShape : public hkpShape
{
public:
    enum BvTreeType
    {
        BVTREE_MOPP = 0,
        BVTREE_TRISAMPLED_HEIGHTFIELD,
        BVTREE_USER
    };

    hkpBvTreeShape(hkFinishLoadedObjectFlag flag) : hkpShape(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_MOPP;
            m_bvTreeType = BVTREE_USER;
        }
    }

    virtual hkpShapeContainer const * getContainer(void) const = 0;
    virtual void queryObb(hkTransform const & obbTransform, hkVector4 const & obbExtent, float tolerance, hkArray<unsigned int> & hits) const = 0;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const = 0;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxNumKeys) const = 0;

    hkEnum<BvTreeType, unsigned char> m_bvTreeType;
};

class hkMoppBvTreeShapeBase : public hkpBvTreeShape
{
public:
    hkMoppBvTreeShapeBase(hkFinishLoadedObjectFlag flag) : hkpBvTreeShape(flag)
    {
        if (flag.m_finishing)
        {
            m_bvTreeType = BVTREE_MOPP;
        }
    }

    virtual ~hkMoppBvTreeShapeBase(void)
    {
        m_code->removeReference();
    }

    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const = 0;
    virtual void queryObb(hkTransform const & obbTransform, hkVector4 const & obbExtent, float tolerance, hkArray<unsigned int> & hits) const;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxNumKeys) const;

    hkpMoppCode const * m_code;
    unsigned char const * m_moppData;
    unsigned int m_moppDataSize;
    hkVector4 m_codeInfo;
};

class hkpMoppBvTreeShape : public hkMoppBvTreeShapeBase
{
public:
    hkpMoppBvTreeShape(hkpShapeCollection const * collection, hkpMoppCode const * code);
    hkpMoppBvTreeShape(hkFinishLoadedObjectFlag flag) : hkMoppBvTreeShapeBase(flag), m_child(flag)
    {
        if (flag.m_finishing == 1)
        {
            m_type = HK_SHAPE_MOPP_CODE;
            m_codeInfo = m_code->m_info;
            m_moppData = m_code->m_data.begin();
            m_moppDataSize = m_code->getCodeSize();
        }
    }

    virtual ~hkpMoppBvTreeShape(void);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpShapeContainer const * getContainer(void) const
    {
        return getShapeCollection()->getContainer();
    }
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSize) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;

    hkpShapeCollection const * getShapeCollection(void) const
    {
        return static_cast<hkpShapeCollection const *>(m_child.getChild());
    }

    hkpSingleShapeContainer m_child;
};

class hkpSphereRepShape : public hkpShape
{
public:
    virtual int getNumCollisionSpheresImpl(void) const = 0;
};

class hkpConvexShape : public hkpSphereRepShape
{
public:
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual bool isConvex(void) const { return true; }
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;

    float m_radius;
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

    hkpConvexVerticesShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexVerticesShape(void);
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSize) const { return 112; }
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual int getNumCollisionSpheresImpl(void) const;

    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    hkArray<FourVectors> m_rotatedVertices;
    int m_numVertices;
    void * m_externalObject;
    hkArray<hkVector4> m_planeEquations;
    void const * m_connectivity;
};

class c_convex_vertices_shape : public hkpConvexVerticesShape
{
public:
    c_convex_vertices_shape(hkFinishLoadedObjectFlag flag, long user_data, FourVectors * rotated_vertices, hkVector4 * plane_equations);
    virtual ~c_convex_vertices_shape(void);

    unsigned char m_material_padding[0x80 - sizeof(hkpConvexVerticesShape)];
};

class c_convex_vertices_shape_with_material : public c_convex_vertices_shape
{
public:
    c_convex_vertices_shape_with_material(hkFinishLoadedObjectFlag flag, long user_data, FourVectors * rotated_vertices, hkVector4 * plane_equations);
};

class c_mopp_bv_tree_shape : public hkpMoppBvTreeShape
{
public:
    c_mopp_bv_tree_shape(hkpShapeCollection const * collection, hkpMoppCode const * code, float scale, bool in_tag);
    c_mopp_bv_tree_shape(hkFinishLoadedObjectFlag flag, long user_data, hkpShapeCollection const * collection, hkpMoppCode const * code);
    c_mopp_bv_tree_shape(hkFinishLoadedObjectFlag flag);
    virtual ~c_mopp_bv_tree_shape(void);
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual void queryObb(hkTransform const & obbTransform, hkVector4 const & obbExtent, float tolerance, hkArray<unsigned int> & hits) const;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxNumKeys) const;

    float m_scale;
};

class c_collision_geometry_shape : public hkpShapeCollection
{
public:
    enum e_collision_geometry_shape_type
    {
        _collision_geometry_shape_type_collision_bsp = 0
    };

    c_collision_geometry_shape(
        e_collision_geometry_shape_type type,
        c_collision_bsp_reference bsp,
        long region_index,
        long permutation_index,
        long model_index,
        float scale,
        bool in_tag,
        hkVector4 const * center,
        hkVector4 const * half_extents);
    c_collision_geometry_shape(hkFinishLoadedObjectFlag flag, c_collision_bsp_reference bsp);

    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (& buffer)[512]) const;

    hkVector4 m_aabb_center;
    hkVector4 m_aabb_half_extents;
    long m_model_index;
    c_collision_bsp_reference m_bsp;
    signed char m_bsp_index;
    signed char m_type;
    short m_region_index;
    float m_scale;
};

class c_decomposed_poop_shape : public hkpShapeCollection
{
public:
    c_decomposed_poop_shape(structure_instanced_geometry_definition const * definition, float scale);
    c_decomposed_poop_shape(hkFinishLoadedObjectFlag flag, structure_instanced_geometry_definition const * definition);

    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (& buffer)[512]) const;

    hkVector4 m_aabb_center;
    hkVector4 m_aabb_half_extents;
    unsigned char m_poop_fields[0x50 - 0x40];
};

struct s_instanced_geometry_physics_definition
{
    c_mopp_bv_tree_shape mopp_bv_tree_shape;
    s_tag_block collision_geometry_shapes;
    s_tag_block decomposed_poop_shapes;
};

class hkpMoppCompilerInput
{
public:
    hkpMoppCompilerInput(void);
    void setAbsoluteFitToleranceOfTriangles(float tolerance);

private:
    hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;
    float m_relativeFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfTriangles;
    bool m_useShapeKeys;
    bool m_enablePrimitiveSplitting;
    bool m_enableInterleavedBuilding;
    bool m_enablePrimitiveExtentCaching;
    bool m_enableChunkSubdivision;
};

class hkpMoppUtility
{
public:
    static hkpMoppCode * buildCode(hkpShapeContainer const * container, hkpMoppCompilerInput const & input, hkArray<hkpMoppCodeReindexedTerminal> * reindexed_terminals);
};

extern hkFinishLoadedObjectFlag const finish_loaded_object_flag_get(bool finishing);
extern void update_shape_definition_reference_count_and_user_data(hkpShape * shape, long user_data);
extern bool pointer_is_aligned(void const * pointer, long alignment_bits);
extern void havok_prepare_fpu_for_update(void);
extern void havok_restore_fpu_from_update(void);
extern void havok_can_modify_state_allow(void);
extern void havok_can_modify_state_disallow(void);
extern void hkTransform_from_matrix4x3(hkTransform * transform, real_matrix4x3 const * matrix);
extern void real_rectangle3d_from_hkAabb(real_rectangle3d * bounds, hkAabb const * aabb);

#endif // __INSTANCED_GEOMETRY_DEFINITIONS_IMPLEMENTATION__

#endif // __INSTANCED_GEOMETRY_DEFINITIONS_H__

