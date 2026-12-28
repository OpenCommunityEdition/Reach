#pragma once
#ifndef __MESH_MOPP_H__
#define __MESH_MOPP_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_mesh_shape_type
{
    _mesh_shape_type_subpart = 0,
    _mesh_shape_type_part,
    k_number_of_mesh_shape_types,
};

enum e_per_mesh_raw_data_flags
{
    _per_mesh_raw_data_stripified_bit = 0,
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

#ifndef HK_INVALID_SHAPE_KEY
#define HK_INVALID_SHAPE_KEY 0xffffffff
#endif

/* ---------- definitions */

struct s_render_geometry;

struct s_raw_vertex
{
    real_point3d position;
    unsigned char vertex_attributes[0x60 - sizeof(real_point3d)];
};

struct s_per_mesh_raw_data
{
    s_tag_block raw_vertices;
    s_tag_block raw_indices;
    s_tag_block raw_indices32;
    unsigned char raw_data_attributes[0x50 - 0x24];
    unsigned long flags;

    bool is_index32(void) const;
    long get_vertex_index(long index) const;
};

class hkBool
{
public:
    hkBool(void);
    hkBool & operator=(bool value);
    char m_bool;
};

template<typename t_enum, typename t_storage>
class hkEnum
{
public:
    hkEnum(void);
    void operator=(t_enum value);
    t_storage m_storage;
};

class __declspec(align(16)) hkVector4
{
public:
    hkVector4(void);
    void set(float x, float y, float z, float w);
    float & operator()(int i);

    float m_quad[4];
};

class hkClass;
class hkStatisticsCollector;
class hkTransform;
class hkAabb;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
class hkVector4Comparison;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShapeContainer;

class hkpWeldingUtility
{
public:
    enum WeldingType
    {
        WELDING_TYPE_ANTICLOCKWISE = 0,
    };
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject(void);
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject(void);
    virtual hkClass const * getClassType(void) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpShape : public hkReferencedObject
{
public:
    struct CalcSizeForSpuInput;

    static void * operator new(unsigned int size, void * address);
    static void operator delete(void * address);

    hkpShape(hkpShapeType type);
    virtual ~hkpShape(void);
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkpShapeContainer const * getContainer(void) const;
    virtual bool isConvex(void) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
protected:
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;
public:
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType weldingType);
    virtual void setWeldingInfo(hkpShapeKey key, short weldingInfo);
    virtual void getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;

    unsigned long m_userData;
    hkpShapeType m_type;
};

class hkpShapeContainer
{
public:
    virtual ~hkpShapeContainer(void);
    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const = 0;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const = 0;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (&buffer)[512]) const = 0;
    virtual bool isWeldingEnabled(void) const;
};

class hkpShapeCollection : public hkpShape, public hkpShapeContainer
{
public:
    enum CollectionType
    {
        COLLECTION_LIST = 0,
        COLLECTION_EXTENDED_MESH,
        COLLECTION_TRISAMPLED_HEIGHTFIELD,
        COLLECTION_USER,
        COLLECTION_SIMPLE_MESH,
        COLLECTION_MESH_SHAPE,
        COLLECTION_COMPRESSED_MESH,
        COLLECTION_MAX,
    };

    hkpShapeCollection(hkpShapeType type, CollectionType collectionType);
    virtual ~hkpShapeCollection(void);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkpShapeContainer const * getContainer(void) const;
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType weldingType);
    virtual void setWeldingInfo(hkpShapeKey key, short weldingInfo);
    virtual bool isWeldingEnabled(void) const;

    hkBool m_disableWelding;
    hkEnum<CollectionType, unsigned char> m_collectionType;
};

class hkpSphereRepShape : public hkpShape
{
};

class hkpConvexShape : public hkpSphereRepShape
{
public:
    float m_radius;
};

class hkpTriangleShape : public hkpConvexShape
{
public:
    hkpTriangleShape(hkVector4 const & v0, hkVector4 const & v1, hkVector4 const & v2, float radius);

    unsigned char m_triangle_storage[96 - sizeof(hkpConvexShape)];
};

class hkAabbUtil
{
public:
    static void calcAabb(hkTransform const & localToWorld, hkVector4 const & halfExtents, hkVector4 const & center, float extraRadius, hkAabb & aabbOut);
};

class c_mesh_shape : public hkpShapeCollection
{
public:
    c_mesh_shape(s_render_geometry * geometry, int mesh_index, e_mesh_shape_type shape_type, real_matrix4x3 const * transform);
    virtual ~c_mesh_shape(void);
    virtual void getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual bool isValidKey(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (&buffer)[512]) const;

protected:
    s_render_geometry * m_geometry;
    int m_mesh_index;
    e_mesh_shape_type m_shape_type;
    real_matrix4x3 m_transform;
    int m_num_child_shapes;
    unsigned int m_max_key;
    bool m_stripified;
};

class c_mesh_subpart_shape : public c_mesh_shape
{
public:
    c_mesh_subpart_shape(s_render_geometry * geometry, int mesh_index, long subpart_index, real_matrix4x3 const * transform);
    virtual ~c_mesh_subpart_shape(void);
    virtual void getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual bool isValidKey(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (&buffer)[512]) const;
    virtual float getMaximumProjection(hkVector4 const & direction) const;

protected:
    long m_subpart_index;
};

class c_mesh_part_shape : public c_mesh_shape
{
public:
    c_mesh_part_shape(s_render_geometry * geometry, int mesh_index, long part_index, real_matrix4x3 const * transform);
    virtual ~c_mesh_part_shape(void);
    virtual void getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual bool isValidKey(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, char (&buffer)[512]) const;
    virtual float getMaximumProjection(hkVector4 const & direction) const;

protected:
    long m_part_index;
};

/* ---------- prototypes */

extern void enclose_subpart_bounds(s_render_geometry const * geometry, int mesh_index, int subpart_index, real_rectangle3d * bounds);
extern void enclose_part_bounds(s_render_geometry const * geometry, int mesh_index, int part_index, real_rectangle3d * bounds);

extern void count_strip_triangles(unsigned short const * indices, long index_count, long * out_triangle_count, long * out_degenerate_count);
extern long find_next_valid_strip_triangle(unsigned short const * indices, long index_count, long current_index);

/* ---------- globals */

extern float hkConvexShapeDefaultRadius;

/* ---------- public code */

#endif // __MESH_MOPP_H__


