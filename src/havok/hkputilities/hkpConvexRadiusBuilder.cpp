/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkinternal/hkGeometryUtility.h"
#include "havok/hkvisualize/hkDisplayBox.h"
#include "havok/hkvisualize/hkDisplayCylinder.h"
#include "havok/hkvisualize/hkDisplayConvex.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpConvexPieceShape.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpTriangleUtil.h"
#include "havok/hkpcollide/hkpBvShapeClass.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpCylinderShapeClass.h"
#include "havok/hkpcollide/hkpBoxShapeClass.h"
#include "havok/hkpcollide/hkpTransformShapeClass.h"
#include "havok/hkpcollide/hkpConvexTranslateShapeClass.h"
#include "havok/hkpcollide/hkpConvexTransformShapeClass.h"
#include "havok/hkpcollide/hkpConvexVerticesShapeClass.h"

#include "havok\hkputilities\hkpConvexRadiusBuilder.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\VisualDebugger\\Viewer\\Collide\\hkpConvexRadiusBuilder.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename T>
inline hkSingleton<T>::hkSingleton()
{
}

template<typename T>
inline T & hkSingleton<T>::getInstance()
{
    return *s_instance;
}

template<>
hkpUserConvexRadiusBuilder * hkSingleton<hkpUserConvexRadiusBuilder>::s_instance = HK_NULL;

hkReferencedObject * hkpUserConvexRadiusBuildercreate()
{
    return new hkpUserConvexRadiusBuilder;
}

static hkSingletonInitNode hkSingletonRegisterhkpUserConvexRadiusBuilder("hkpUserConvexRadiusBuilder",
    hkpUserConvexRadiusBuildercreate, reinterpret_cast<void **>(&hkSingleton<hkpUserConvexRadiusBuilder>::s_instance));

hkpConvexRadiusBuilder::hkpConvexRadiusBuilderEnvironment::hkpConvexRadiusBuilderEnvironment()
    : m_minVisibleRadius(0.001f)
{
}

hkpConvexRadiusBuilder::hkpConvexRadiusBuilder(hkpConvexRadiusBuilderEnvironment const & environment)
    : m_environment(environment), m_currentRawGeometry(HK_NULL)
{
}

void hkpConvexRadiusBuilder::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

void hkpConvexRadiusBuilder::buildDisplayGeometries(hkpShape const * shape, hkArray<hkDisplayGeometry *> & geometries)
{
    hkTransform transform;
    transform.setIdentity();
    resetCurrentRawGeometry();
    geometries.clear();
    buildShapeDisplay(shape, transform, geometries);
}

hkDisplayConvex * _createConvexDisplayFromPlanes(hkArray<hkVector4> const & planes, hkTransform const & transform)
{
    hkArray<hkVector4> verticesIn;
    hkGeometryUtility::createVerticesFromPlaneEquations(planes, verticesIn);
    if (verticesIn.getSize() < 1)
        return HK_NULL;
    hkArray<hkVector4> transformedVertices;
    int numVertices = verticesIn.getSize();
    transformedVertices.setSize(numVertices);
    for (int i = 0; i < numVertices; ++i)
        transformedVertices[i].setTransformedPos(transform, verticesIn[i]);

    hkGeometry * geometry = new hkGeometry;
    hkStridedVertices input;
    input.m_numVertices = transformedVertices.getSize();
    input.m_striding = sizeof(hkVector4);
    input.m_vertices = &transformedVertices[0](0);
    hkGeometryUtility::createConvexGeometry(input, *geometry);
    return new hkDisplayConvex(geometry);
}

float _getPlaneToSurfaceDistance(hkpConvexVerticesShape const * shape)
{
    hkArray<hkVector4> const & planes = shape->getPlaneEquations();
    hkArray<hkVector4> vertices;
    shape->getOriginalVertices(vertices);
    int numVerts = vertices.getSize();
    int numPlanes = planes.getSize();
    float maxDist = -1000.0f;
    for (int i = 0; i < numVerts; ++i)
    {
        hkVector4 const & vertex = vertices[i];
        for (int j = 0; j < numPlanes; ++j)
        {
            float distance = float(vertex.dot3(planes[j])) + planes[j](3);
            if (distance > maxDist)
                maxDist = distance;
        }
    }
    return maxDist;
}

void _addBoundingPlanes(hkpShape const * shape, float radius, hkArray<hkVector4> & planes)
{
    hkAabb aabb;
    shape->getAabb(hkTransform::getIdentity(), radius, aabb);
    planes.expandBy(6);
    int n = planes.getSize();
    planes[n - 6].set(1, 0, 0, -aabb.m_max(0));
    planes[n - 5].set(0, 1, 0, -aabb.m_max(1));
    planes[n - 4].set(0, 0, 1, -aabb.m_max(2));
    planes[n - 3].set(-1, 0, 0, aabb.m_min(0));
    planes[n - 2].set(0, -1, 0, aabb.m_min(1));
    planes[n - 1].set(0, 0, -1, aabb.m_min(2));
}

hkDisplayGeometry * hkpConvexRadiusBuilder::getCurrentRawGeometry(hkArray<hkDisplayGeometry *> & geometries)
{
    if (!m_currentRawGeometry)
    {
        hkGeometry * geometry = new hkGeometry;
        m_currentRawGeometry = new hkDisplayConvex(geometry);
        geometries.pushBack(m_currentRawGeometry);
    }
    return m_currentRawGeometry;
}

void hkpConvexRadiusBuilder::resetCurrentRawGeometry()
{
    m_currentRawGeometry = HK_NULL;
}

void hkpUserConvexRadiusBuilder::registerUserConvexRadiusDisplayBuilder(BuildFunction builder, hkpShapeType type)
{
    for (int i = 0; i < m_builders.getSize(); ++i)
    {
        if (m_builders[i].m_type == type)
        {
#line 461
            HK_WARN(0x7bbfa3c4, "You have registered two convex shape display builders for user type" << type << ". Do you have two different shapes with this type?");
            return;
        }
    }
    UserShapeBuilder entry;
    entry.m_builder = builder;
    entry.m_type = type;
    m_builders.pushBack(entry);
}

void hkpConvexRadiusBuilder::buildShapeDisplay(hkpShape const * shape,
    hkTransform const & transform, hkArray<hkDisplayGeometry *> & geometries)
{
    switch (shape->getType())
    {
    case HK_SHAPE_SPHERE:
    case HK_SHAPE_CAPSULE:
    case HK_SHAPE_SAMPLED_HEIGHT_FIELD:
    case HK_SHAPE_MULTI_SPHERE:
    case HK_SHAPE_MULTI_RAY:
    case HK_SHAPE_PLANE:
        break;
    case HK_SHAPE_CONVEX_TRANSLATE:
    {
        hkpConvexTranslateShape const * translateShape = static_cast<hkpConvexTranslateShape const *>(shape);
        hkTransform local;
        local.setIdentity();
        local.setTranslation(translateShape->getTranslation());
        hkTransform combined;
        combined.setMul(transform, local);
        buildShapeDisplay(translateShape->getChildShape(), combined, geometries);
        break;
    }
    case HK_SHAPE_CONVEX_TRANSFORM:
    {
        hkpConvexTransformShape const * transformShape = static_cast<hkpConvexTransformShape const *>(shape);
        hkTransform combined;
        combined.setMul(transform, transformShape->getTransform());
        buildShapeDisplay(transformShape->getChildShape(), combined, geometries);
        break;
    }
    case HK_SHAPE_TRANSFORM:
    {
        hkpTransformShape const * transformShape = static_cast<hkpTransformShape const *>(shape);
        hkTransform combined;
        combined.setMul(transform, transformShape->getTransform());
        buildShapeDisplay(transformShape->getChildShape(), combined, geometries);
        break;
    }
    case HK_SHAPE_BV:
    {
        hkpBvShape const * bv = static_cast<hkpBvShape const *>(shape);
        buildShapeDisplay(bv->getBoundingVolumeShape(), transform, geometries);
        break;
    }
    case HK_SHAPE_BV_TREE:
    case HK_SHAPE_MOPP:
    {
        hkpBvTreeShape const * tree = static_cast<hkpBvTreeShape const *>(shape);
        hkpShapeContainer const * container = tree->getContainer();
        __declspec(align(16)) hkpShapeBuffer buffer;
        for (hkpShapeKey key = container->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
        {
            hkpShape const * child = container->getChildShape(key, buffer);
            buildShapeDisplay(child, transform, geometries);
        }
        break;
    }
    case HK_SHAPE_COLLECTION:
    case HK_SHAPE_LIST:
    case HK_SHAPE_CONVEX_LIST:
    case HK_SHAPE_TRIANGLE_COLLECTION:
    {
        hkpShapeContainer const * container = shape->getContainer();
        __declspec(align(16)) hkpShapeBuffer buffer;
        for (hkpShapeKey key = container->getFirstKey(); container && key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
        {
            hkpShape const * child = container->getChildShape(key, buffer);
            buildShapeDisplay(child, transform, geometries);
        }
        break;
    }
    case HK_SHAPE_CONVEX_PIECE:
    {
        hkpConvexPieceShape const * piece = static_cast<hkpConvexPieceShape const *>(shape);
        if (piece->getRadius() > m_environment.m_minVisibleRadius)
        {
            __declspec(align(16)) hkpShapeBuffer buffer;
            for (int i = 0; i < piece->m_numDisplayShapeKeys; ++i)
            {
                hkpShape const * child = piece->m_displayMesh->getChildShape(piece->m_displayShapeKeys[i], buffer);
                buildShapeDisplay(child, transform, geometries);
            }
        }
        break;
    }
    case HK_SHAPE_CYLINDER:
    {
        hkpCylinderShape const * cylinder = static_cast<hkpCylinderShape const *>(shape);
        float cylinderRadius = cylinder->getCylinderRadius();
        float radius = cylinder->getRadius();
        if (radius > m_environment.m_minVisibleRadius)
        {
            hkVector4 top;
            top.setTransformedPos(transform, cylinder->getVertex(1));
            hkVector4 bottom;
            bottom.setTransformedPos(transform, cylinder->getVertex(0));
            hkVector4 axis;
            axis.setSub4(top, bottom);
            axis.normalize3();
            axis.mul4(radius);
            top.add4(axis);
            bottom.sub4(axis);
            float displayRadius = cylinderRadius + radius;
            hkDisplayCylinder * displayCylinder = new hkDisplayCylinder(top, bottom, displayRadius, 9, 1);
            displayCylinder->getTransform() = transform;
            geometries.pushBack(displayCylinder);
        }
        break;
    }
    case HK_SHAPE_BOX:
    {
        hkpBoxShape const * boxShape = static_cast<hkpBoxShape const *>(shape);
        float radius = boxShape->getRadius();
        if (radius > m_environment.m_minVisibleRadius)
        {
            hkVector4 halfExtents;
            halfExtents.setAll(radius);
            halfExtents.add4(boxShape->getHalfExtents());
            hkDisplayBox * display = new hkDisplayBox(halfExtents);
            display->getTransform() = transform;
            geometries.pushBack(display);
        }
        break;
    }
    case HK_SHAPE_TRIANGLE:
    {
        hkpTriangleShape const * triangleShape = static_cast<hkpTriangleShape const *>(shape);
        float radius = triangleShape->getRadius();
        if (radius > m_environment.m_minVisibleRadius)
        {
            hkVector4 const & vertA = triangleShape->getVertex(0);
            hkVector4 const & p1 = triangleShape->getVertex(1);
            hkVector4 const & endVertex = triangleShape->getVertex(2);
            if (hkpTriangleUtil::isDegenerate(vertA, p1, endVertex, 0.001f))
                break;

            hkVector4 edge01;
            edge01.setSub4(p1, vertA);
            edge01.normalize3();
            hkVector4 edge12;
            edge12.setSub4(endVertex, p1);
            edge12.normalize3();
            hkVector4 edge02;
            edge02.setSub4(endVertex, vertA);
            edge02.normalize3();
            hkVector4 normal;
            normal.setCross(edge01, edge02);

            hkArray<hkVector4> equations(8);
            equations.setSize(8);
            hkVector4 offset, position;
            equations[0] = normal;
            offset.setMul4(radius, equations[0]);
            position.setAdd4(offset, vertA);
            equations[0](3) = -equations[0].dot3(position);

            equations[1].setNeg4(normal);
            offset.setMul4(radius, equations[1]);
            position.setAdd4(offset, vertA);
            equations[1](3) = -equations[1].dot3(position);

            equations[2].setCross(edge01, normal);
            offset.setMul4(radius, equations[2]);
            position.setAdd4(offset, vertA);
            equations[2](3) = -equations[2].dot3(position);

            equations[3].setCross(edge12, normal);
            offset.setMul4(radius, equations[3]);
            position.setAdd4(offset, p1);
            equations[3](3) = -equations[3].dot3(position);

            equations[4].setCross(normal, edge02);
            offset.setMul4(radius, equations[4]);
            position.setAdd4(offset, endVertex);
            equations[4](3) = -equations[4].dot3(position);

            equations[5].setAdd4(equations[2], equations[3]);
            equations[5].normalize3();
            offset.setMul4(radius, equations[5]);
            position.setAdd4(offset, p1);
            equations[5](3) = -equations[5].dot3(position);

            equations[6].setAdd4(equations[3], equations[4]);
            equations[6].normalize3();
            offset.setMul4(radius, equations[6]);
            position.setAdd4(offset, endVertex);
            equations[6](3) = -equations[6].dot3(position);

            equations[7].setAdd4(equations[4], equations[2]);
            equations[7].normalize3();
            offset.setMul4(radius, equations[7]);
            position.setAdd4(offset, vertA);
            equations[7](3) = -equations[7].dot3(position);

            hkDisplayConvex * display = _createConvexDisplayFromPlanes(equations, transform);
            if (display)
                geometries.pushBack(display);
            else
            {
#line 374
                HK_WARN(0x3236452a, "Could not create shape representing the convex radius around a triangle!");
            }
        }
        break;
    }
    case HK_SHAPE_CONVEX_VERTICES:
    {
        hkpConvexVerticesShape const * convexVerticesShape = static_cast<hkpConvexVerticesShape const *>(shape);
        float convexRadius = convexVerticesShape->getRadius();
        if (convexRadius > m_environment.m_minVisibleRadius)
        {
            float planeDistance;
            {
                hkArray<hkVector4> const & original = convexVerticesShape->getPlaneEquations();
                planeDistance = _getPlaneToSurfaceDistance(convexVerticesShape);
                hkDisplayConvex * display = HK_NULL;
                float tolerance = 0.005f;
                hkArray<hkVector4> planeEquations;
                planeEquations = original;
                if (planeDistance > tolerance - convexRadius)
                {
                    int count = original.getSize();
                    for (int i = 0; i < count; ++i)
                        planeEquations[i](3) -= convexRadius;
                }
                _addBoundingPlanes(convexVerticesShape, convexRadius, planeEquations);
                display = _createConvexDisplayFromPlanes(planeEquations, transform);
                if (display)
                    geometries.pushBack(display);
                else
                {
#line 416
                    HK_WARN(0x3236452a, "Could not create shape representing the convex radius around a convex shape!");
                }
            }
        }
        break;
    }
    default:
        for (int i = 0; i < hkpUserConvexRadiusBuilder::getInstance().m_builders.getSize(); ++i)
        {
            if (hkpUserConvexRadiusBuilder::getInstance().m_builders[i].m_type == shape->getType())
            {
                hkpUserConvexRadiusBuilder::getInstance().m_builders[i].m_builder(shape, transform, geometries, this);
                continue;
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConvexRadiusBuilder::`RTTI Complete Object Locator'; // "??_R4hkpConvexRadiusBuilder@@6B@"
// hkpConvexRadiusBuilder::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexRadiusBuilder@@8"
// hkpConvexRadiusBuilder::`RTTI Base Class Array'; // "??_R2hkpConvexRadiusBuilder@@8"
// hkpConvexRadiusBuilder::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexRadiusBuilder@@8"
// const hkpUserConvexRadiusBuilder::`RTTI Complete Object Locator'; // "??_R4hkpUserConvexRadiusBuilder@@6B@"
// hkpUserConvexRadiusBuilder::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpUserConvexRadiusBuilder@@8"
// hkpUserConvexRadiusBuilder::`RTTI Base Class Array'; // "??_R2hkpUserConvexRadiusBuilder@@8"
// hkpUserConvexRadiusBuilder::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpUserConvexRadiusBuilder@@8"
// hkSingleton<class hkpUserConvexRadiusBuilder>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@8"
// hkSingleton<class hkpUserConvexRadiusBuilder>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@8"
// hkSingleton<class hkpUserConvexRadiusBuilder>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@8"
// hkSingleton<class hkpUserConvexRadiusBuilder>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@8"
// class hkpConvexRadiusBuilder::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexRadiusBuilder@@@8"
// class hkpUserConvexRadiusBuilder::`RTTI Type Descriptor'; // "??_R0?AVhkpUserConvexRadiusBuilder@@@8"
// class hkSingleton<class hkpUserConvexRadiusBuilder>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@@8"
// public: static class hkpUserConvexRadiusBuilder *hkSingleton<class hkpUserConvexRadiusBuilder>::s_instance; // "?s_instance@?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@2PAVhkpUserConvexRadiusBuilder@@A"

// public: hkpConvexRadiusBuilder::hkpConvexRadiusBuilderEnvironment::hkpConvexRadiusBuilderEnvironment(void);
// public: hkpConvexRadiusBuilder::hkpConvexRadiusBuilder(struct hkpConvexRadiusBuilder::hkpConvexRadiusBuilderEnvironment const &);
// public: void hkpConvexRadiusBuilder::buildDisplayGeometries(class hkpShape const *, class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &);
// public: void hkpConvexRadiusBuilder::buildShapeDisplay(class hkpShape const *, class hkTransform const &, class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &);
// class hkDisplayConvex * _createConvexDisplayFromPlanes(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, class hkTransform const &);
// float _getPlaneToSurfaceDistance(class hkpConvexVerticesShape const *);
// void _addBoundingPlanes(class hkpShape const *, float, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// protected: class hkDisplayGeometry * hkpConvexRadiusBuilder::getCurrentRawGeometry(class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &);
// public: void hkpConvexRadiusBuilder::resetCurrentRawGeometry(void);
// public: void hkpUserConvexRadiusBuilder::registerUserConvexRadiusDisplayBuilder(void (*)(class hkpShape const *, class hkTransform const &, class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &, class hkpConvexRadiusBuilder *), enum hkpShapeType);
// class hkReferencedObject * hkpUserConvexRadiusBuildercreate(void);
// merged_83F623E8;
// public: static void hkpConvexRadiusBuilder::operator delete(void *);
// public: static class hkpUserConvexRadiusBuilder & hkSingleton<class hkpUserConvexRadiusBuilder>::getInstance(void);
// public: void hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::pushBack(struct hkpUserConvexRadiusBuilder::UserShapeBuilder const &);
// public: hkArray<class hkVector4, struct hkContainerHeapAllocator>::hkArray<class hkVector4, struct hkContainerHeapAllocator>(int);
// public: struct hkpUserConvexRadiusBuilder::UserShapeBuilder & hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::operator[](int);
// public: int hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::getSize(void) const;
// public: void hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::_pushBack(class hkMemoryAllocator &, struct hkpUserConvexRadiusBuilder::UserShapeBuilder const &);
// public: void hkArrayBase<class hkVector4>::setOwnedData(class hkVector4*, int, int);
// public: int hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::getCapacity(void) const;
// public: static void hkArrayUtil::constructWithCopy<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(struct hkpUserConvexRadiusBuilder::UserShapeBuilder *, int, struct hkpUserConvexRadiusBuilder::UserShapeBuilder const &, struct hkTraitBool<0>);
// public: hkpUserConvexRadiusBuilder::hkpUserConvexRadiusBuilder(void);
// merged_83F62A40;
// public: virtual hkpUserConvexRadiusBuilder::~hkpUserConvexRadiusBuilder(void);
// protected: hkSingleton<class hkpUserConvexRadiusBuilder>::hkSingleton<class hkpUserConvexRadiusBuilder>(void);
// public: hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(void);
// public: hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::~hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::~hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(void);
// public: void hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(struct hkpUserConvexRadiusBuilder::UserShapeBuilder *, int, struct hkTraitBool<0>);

//public: hkpConvexRadiusBuilder::hkpConvexRadiusBuilderEnvironment::hkpConvexRadiusBuilderEnvironment(void)
//{
//    mangled_ppc("??0hkpConvexRadiusBuilderEnvironment@hkpConvexRadiusBuilder@@QAA@XZ");
//};

//public: hkpConvexRadiusBuilder::hkpConvexRadiusBuilder(struct hkpConvexRadiusBuilder::hkpConvexRadiusBuilderEnvironment const &)
//{
//    mangled_ppc("??0hkpConvexRadiusBuilder@@QAA@ABUhkpConvexRadiusBuilderEnvironment@0@@Z");
//};

//public: void hkpConvexRadiusBuilder::buildDisplayGeometries(class hkpShape const *, class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?buildDisplayGeometries@hkpConvexRadiusBuilder@@QAAXPBVhkpShape@@AAV?$hkArray@PAVhkDisplayGeometry@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkpConvexRadiusBuilder::buildShapeDisplay(class hkpShape const *, class hkTransform const &, class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?buildShapeDisplay@hkpConvexRadiusBuilder@@QAAXPBVhkpShape@@ABVhkTransform@@AAV?$hkArray@PAVhkDisplayGeometry@@UhkContainerHeapAllocator@@@@@Z");
//};

//class hkDisplayConvex * _createConvexDisplayFromPlanes(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, class hkTransform const &)
//{
//    mangled_ppc("?_createConvexDisplayFromPlanes@@YAPAVhkDisplayConvex@@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@ABVhkTransform@@@Z");
//};

//float _getPlaneToSurfaceDistance(class hkpConvexVerticesShape const *)
//{
//    mangled_ppc("?_getPlaneToSurfaceDistance@@YAMPBVhkpConvexVerticesShape@@@Z");
//};

//void _addBoundingPlanes(class hkpShape const *, float, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?_addBoundingPlanes@@YAXPBVhkpShape@@MAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: class hkDisplayGeometry * hkpConvexRadiusBuilder::getCurrentRawGeometry(class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getCurrentRawGeometry@hkpConvexRadiusBuilder@@IAAPAVhkDisplayGeometry@@AAV?$hkArray@PAVhkDisplayGeometry@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkpConvexRadiusBuilder::resetCurrentRawGeometry(void)
//{
//    mangled_ppc("?resetCurrentRawGeometry@hkpConvexRadiusBuilder@@QAAXXZ");
//};

//public: void hkpUserConvexRadiusBuilder::registerUserConvexRadiusDisplayBuilder(void (*)(class hkpShape const *, class hkTransform const &, class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> &, class hkpConvexRadiusBuilder *), enum hkpShapeType)
//{
//    mangled_ppc("?registerUserConvexRadiusDisplayBuilder@hkpUserConvexRadiusBuilder@@QAAXP6AXPBVhkpShape@@ABVhkTransform@@AAV?$hkArray@PAVhkDisplayGeometry@@UhkContainerHeapAllocator@@@@PAVhkpConvexRadiusBuilder@@@ZW4hkpShapeType@@@Z");
//};

//class hkReferencedObject * hkpUserConvexRadiusBuildercreate(void)
//{
//    mangled_ppc("?hkpUserConvexRadiusBuildercreate@@YAPAVhkReferencedObject@@XZ");
//};

//merged_83F623E8
//{
//    mangled_ppc("merged_83F623E8");
//};

//public: static void hkpConvexRadiusBuilder::operator delete(void *)
//{
//    mangled_ppc("??3hkpConvexRadiusBuilder@@SAXPAX@Z");
//};

//public: static class hkpUserConvexRadiusBuilder & hkSingleton<class hkpUserConvexRadiusBuilder>::getInstance(void)
//{
//    mangled_ppc("?getInstance@?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@SAAAVhkpUserConvexRadiusBuilder@@XZ");
//};

//public: void hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::pushBack(struct hkpUserConvexRadiusBuilder::UserShapeBuilder const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@UhkContainerHeapAllocator@@@@QAAXABUUserShapeBuilder@hkpUserConvexRadiusBuilder@@@Z");
//};

//public: hkArray<class hkVector4, struct hkContainerHeapAllocator>::hkArray<class hkVector4, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: struct hkpUserConvexRadiusBuilder::UserShapeBuilder & hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QAAAAUUserShapeBuilder@hkpUserConvexRadiusBuilder@@H@Z");
//};

//public: int hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::_pushBack(class hkMemoryAllocator &, struct hkpUserConvexRadiusBuilder::UserShapeBuilder const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QAAXAAVhkMemoryAllocator@@ABUUserShapeBuilder@hkpUserConvexRadiusBuilder@@@Z");
//};

//public: void hkArrayBase<class hkVector4>::setOwnedData(class hkVector4*, int, int)
//{
//    mangled_ppc("?setOwnedData@?$hkArrayBase@VhkVector4@@@@QAAXPAVhkVector4@@HH@Z");
//};

//public: int hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QBAHXZ");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(struct hkpUserConvexRadiusBuilder::UserShapeBuilder *, int, struct hkpUserConvexRadiusBuilder::UserShapeBuilder const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@hkArrayUtil@@SAXPAUUserShapeBuilder@hkpUserConvexRadiusBuilder@@HABU12@U?$hkTraitBool@$0A@@@@Z");
//};

//public: hkpUserConvexRadiusBuilder::hkpUserConvexRadiusBuilder(void)
//{
//    mangled_ppc("??0hkpUserConvexRadiusBuilder@@QAA@XZ");
//};

//merged_83F62A40
//{
//    mangled_ppc("merged_83F62A40");
//};

//public: virtual hkpUserConvexRadiusBuilder::~hkpUserConvexRadiusBuilder(void)
//{
//    mangled_ppc("??1hkpUserConvexRadiusBuilder@@UAA@XZ");
//};

//protected: hkSingleton<class hkpUserConvexRadiusBuilder>::hkSingleton<class hkpUserConvexRadiusBuilder>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkpUserConvexRadiusBuilder@@@@IAA@XZ");
//};

//public: hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QAA@XZ");
//};

//public: hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::~hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::~hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpUserConvexRadiusBuilder::UserShapeBuilder, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpUserConvexRadiusBuilder::UserShapeBuilder>(struct hkpUserConvexRadiusBuilder::UserShapeBuilder *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UUserShapeBuilder@hkpUserConvexRadiusBuilder@@@hkArrayUtil@@SAXPAUUserShapeBuilder@hkpUserConvexRadiusBuilder@@HU?$hkTraitBool@$0A@@@@Z");
//};

