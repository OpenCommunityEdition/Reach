/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpConvexListShape.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Misc\\ConvexList\\hkpConvexListShape.cpp"

hkpConvexListShape::hkpConvexListShape(hkpConvexShape const * const * shapeArray, int numShapes)
    : hkpConvexShape(HK_SHAPE_CONVEX_LIST, 0.0f)
{
    m_minDistanceToUseConvexHullForGetClosestPoints = 1.0f;
    float radius = shapeArray[0]->getRadius();
    for (int i = 1; i < numShapes; ++i)
    {
#line 28
        HK_ASSERT2(0xf032da3a, hkMath::equal( radius, shapeArray[i]->getRadius(), .1f ), "All child shapes of a hkpConvexListShape must have identical radius");
        if (!hkMath::equal(radius, shapeArray[i]->getRadius(), .01f))
        {
            HK_WARN(0xf032da3a, "All child shapes of a hkpConvexListShape must have identical radius");
        }
    }
    setShapesAndRadius(shapeArray, numShapes);
    setUseCachedAabb(true);
}

hkpConvexListShape::~hkpConvexListShape()
{
    for (int i = 0; i < m_childShapes.getSize(); ++i)
    {
        m_childShapes[i]->removeReference();
    }
}

void hkpConvexListShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & vertex) const
{
    float bestDot = -3.40282e+38f;
    int childIndex = 0;
    for (int i = 0; i < m_childShapes.getSize(); ++i)
    {
        float dot;
        hkpCdVertex candidate;
        {
            hkpConvexShape const * shape = m_childShapes[i];
            shape->getSupportingVertex(direction, candidate);
            dot = candidate.dot3(direction);
        }
        if (dot > bestDot)
        {
            bestDot = dot;
            vertex = candidate;
            childIndex = i;
        }
    }

    int id = vertex.getId();
#line 71
    HK_ASSERT2(0xf0ad12f4, id < 256, "The convex list shape can only use child shapes with vertex ids < 256");
    id += childIndex << 8;
    vertex.setInt24W(id);
}

void hkpConvexListShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int count, hkpCdVertex * vertices) const
{
    for (int i = 0; i < count; ++i)
    {
        unsigned short id = *ids;
        int childIndex = id >> 8;
        id &= 0xff;
        hkpConvexShape const * child = m_childShapes[childIndex];
        child->convertVertexIdsToVertices(&id, 1, vertices);
        int vertexId = vertices->getId();
        vertexId += childIndex << 8;
        vertices->setInt24W(vertexId);
        ++ids;
        ++vertices;
    }
}

void hkpConvexListShape::getFirstVertex(hkVector4 & vertex) const
{
    hkpConvexShape const * shape = m_childShapes[0];
    shape->getFirstVertex(vertex);
}

int hkpConvexListShape::getNumCollisionSpheresImpl() const
{
    int count = 0;
    for (int i = 0; i < m_childShapes.getSize(); ++i)
    {
        hkpConvexShape const * shape = m_childShapes[i];
        count += shape->getNumCollisionSpheres();
    }
    return count;
}

hkSphere const * hkpConvexListShape::getCollisionSpheresImpl(hkSphere * buffer) const
{
    hkSphere * current = buffer;
    for (int i = 0; i < m_childShapes.getSize(); ++i)
    {
        hkpConvexShape const * shape = m_childShapes[i];
        shape->getCollisionSpheres(current);
        int count = shape->getNumCollisionSpheres();
        current += count;
    }
    return buffer;
}

void hkpConvexListShape::setShapesAndRadius(hkpConvexShape const * const * shapeArray, int numShapes)
{
#line 136
    HK_ASSERT2(0x282822c7, m_childShapes.getSize()==0, "You can only call setShapes once during construction.");
    HK_ASSERT2(0x221e5b17, numShapes, "You cannot create a hkpConvexListShape with no child shapes");
    m_childShapes.setSize(numShapes);
    m_radius = shapeArray[0]->getRadius();
    for (int i = 0; i < numShapes; ++i)
    {
#line 144
        HK_ASSERT2(0xfeaf9625, shapeArray[i] != HK_NULL, "You cannot create a hkpConvexListShape with a shapeArray containing NULL pointers");
        HK_ASSERT2(0xa456bdbd, hkMath::equal(m_radius, shapeArray[i]->getRadius()), "You cannot create a hkpConvexListShape with child shapes of different radii");
        m_childShapes[i] = shapeArray[i];
        shapeArray[i]->addReference();
    }
}

void hkpConvexListShape::setUseCachedAabb(bool useCachedAabb)
{
    m_useCachedAabb = useCachedAabb;
    if (useCachedAabb)
    {
        hkAabb bounds;
        bounds.m_min.setAll(3.40282e+38f);
        bounds.m_max.setAll(-3.40282e+38f);
        for (int i = 0; i < m_childShapes.getSize(); ++i)
        {
            hkAabb child;
            m_childShapes[i]->getAabb(hkTransform::getIdentity(), 0.0f, child);
            bounds.m_min.setMin4(bounds.m_min, child.m_min);
            bounds.m_max.setMax4(bounds.m_max, child.m_max);
        }
        bounds.getCenter(m_aabbCenter);
        bounds.getHalfExtents(m_aabbHalfExtents);
    }
}

bool hkpConvexListShape::getUseCachedAabb()
{
    return m_useCachedAabb;
}

void hkpConvexListShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    if (m_useCachedAabb)
    {
        hkAabbUtil::calcAabb(transform, m_aabbHalfExtents, m_aabbCenter, tolerance + m_radius, bounds);
    }
    else
    {
        m_childShapes[0]->getAabb(transform, tolerance, bounds);
        hkAabb child;
        for (int i = 1; i < m_childShapes.getSize(); ++i)
        {
            m_childShapes[i]->getAabb(transform, tolerance, child);
            bounds.m_min.setMin4(bounds.m_min, child.m_min);
            bounds.m_max.setMax4(bounds.m_max, child.m_max);
        }
    }
}

int hkpConvexListShape::getNumChildShapes() const
{
    return m_childShapes.getSize();
}

hkpShapeKey hkpConvexListShape::getFirstKey() const
{
    return 0;
}

hkpShapeKey hkpConvexListShape::getNextKey(hkpShapeKey oldKey) const
{
    if (static_cast<int>(oldKey + 1) < m_childShapes.getSize())
    {
        return oldKey + 1;
    }
    else
    {
        return HK_INVALID_SHAPE_KEY;
    }
}

hkpShape const * hkpConvexListShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    hkpConvexListShape const * list = this;
    return list->m_childShapes[key];
}

unsigned int hkpConvexListShape::getCollisionFilterInfo(hkpShapeKey key) const
{
#line 233
    HK_WARN_ONCE(0xeaab8764, "Collision filtering does not work for hkConvexListShapes");
    return 0;
}

void hkpConvexListShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("ChildPtrs", m_childShapes);
    for (int i = 0; i < m_childShapes.getSize(); ++i)
    {
        collector->addReferencedObject(HK_NULL, m_childShapes[i], 0);
    }
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

hkBool hkpConvexListShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    HK_MONITOR_TIMER("TtrcCxList");
    hkTimeFunctionHelper timer;
    output.changeLevel(1);
    hkpShapeKey hitKey = HK_INVALID_SHAPE_KEY;
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
    {
        hkpShape const * shape = getChildShape(key, buffer);
        if (shape->castRay(input, output))
        {
            hitKey = key;
        }
    }
    output.changeLevel(-1);
    if (hitKey != HK_INVALID_SHAPE_KEY)
    {
        output.setKey(hitKey);
    }
    return hitKey != HK_INVALID_SHAPE_KEY;
}

void hkpConvexListShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    HK_MONITOR_TIMER("TtrcShpCollect");
    hkTimeFunctionHelper functionTimer;
#line 286
    HK_ASSERT2(0x5c50f827, cdBody.getShape() == this, "inconsistent cdBody, shapePointer is wrong");
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
    {
        hkpShape const * shape = getChildShape(key, buffer);
        __declspec(align(16)) hkpCdBody child(&cdBody);
        child.setShape(shape, key);
        shape->castRayWithCollector(input, child, collector);
    }
}

hkpShapeContainer const * hkpConvexListShape::getContainer() const
{
    return this;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpConvexListShape::hkpConvexListShape(class hkpConvexShape const *const *, int);
// public: virtual hkpConvexListShape::~hkpConvexListShape(void);
// public: virtual void hkpConvexListShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const;
// public: virtual void hkpConvexListShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const;
// public: virtual void hkpConvexListShape::getFirstVertex(class hkVector4&) const;
// public: virtual int hkpConvexListShape::getNumCollisionSpheresImpl(void) const;
// public: virtual class hkSphere const * hkpConvexListShape::getCollisionSpheresImpl(class hkSphere *) const;
// protected: void hkpConvexListShape::setShapesAndRadius(class hkpConvexShape const *const *, int);
// public: void hkpConvexListShape::setUseCachedAabb(bool);
// public: bool hkpConvexListShape::getUseCachedAabb(void);
// public: virtual void hkpConvexListShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual int hkpConvexListShape::getNumChildShapes(void) const;
// public: virtual unsigned int hkpConvexListShape::getFirstKey(void) const;
// public: virtual unsigned int hkpConvexListShape::getNextKey(unsigned int) const;
// public: virtual class hkpShape const * hkpConvexListShape::getChildShape(unsigned int, char (&)[512]) const;
// public: virtual unsigned int hkpConvexListShape::getCollisionFilterInfo(unsigned int) const;
// public: virtual void hkpConvexListShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual class hkBool hkpConvexListShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpConvexListShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual class hkpShapeContainer const * hkpConvexListShape::getContainer(void) const;
// public: hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::setSize(int);
// public: hkArrayBase<class hkpConvexShape const *>::hkArrayBase<class hkpConvexShape const *>(void);
// public: class hkpConvexShape const *const & hkArrayBase<class hkpConvexShape const *>::operator[](int) const;
// public: class hkpConvexShape const *& hkArrayBase<class hkpConvexShape const *>::operator[](int);
// public: void hkArrayBase<class hkpConvexShape const *>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::~hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpConvexShape const *>::~hkArrayBase<class hkpConvexShape const *>(void);
// public: void hkStatisticsCollector::addArray<class hkpConvexShape const *>(char const *, class hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator> const &);
// public: void hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<class hkpConvexShape const *>::getCapacity(void) const;
// public: void hkArrayBase<class hkpConvexShape const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkpConvexShape const *>::_reserve(class hkMemoryAllocator &, int);
// public: class hkpConvexShape const *const * hkArrayBase<class hkpConvexShape const *>::begin(void) const;
// public: static void hkArrayUtil::destruct<class hkpConvexShape const *>(class hkpConvexShape const **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::construct<class hkpConvexShape const *>(class hkpConvexShape const **, int, struct hkTraitBool<1>);
// public: void hkArrayBase<class hkpConvexShape const *>::clear(void);

//public: hkpConvexListShape::hkpConvexListShape(class hkpConvexShape const *const *, int)
//{
//    mangled_ppc("??0hkpConvexListShape@@QAA@PBQBVhkpConvexShape@@H@Z");
//};

//public: virtual hkpConvexListShape::~hkpConvexListShape(void)
//{
//    mangled_ppc("??1hkpConvexListShape@@UAA@XZ");
//};

//public: virtual void hkpConvexListShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const
//{
//    mangled_ppc("?getSupportingVertexImpl@hkpConvexListShape@@UBAXABVhkVector4@@AAVhkpCdVertex@@@Z");
//};

//public: virtual void hkpConvexListShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const
//{
//    mangled_ppc("?convertVertexIdsToVerticesImpl@hkpConvexListShape@@UBAXPBGHPAVhkpCdVertex@@@Z");
//};

//public: virtual void hkpConvexListShape::getFirstVertex(class hkVector4&) const
//{
//    mangled_ppc("?getFirstVertex@hkpConvexListShape@@UBAXAAVhkVector4@@@Z");
//};

//public: virtual int hkpConvexListShape::getNumCollisionSpheresImpl(void) const
//{
//    mangled_ppc("?getNumCollisionSpheresImpl@hkpConvexListShape@@UBAHXZ");
//};

//public: virtual class hkSphere const * hkpConvexListShape::getCollisionSpheresImpl(class hkSphere *) const
//{
//    mangled_ppc("?getCollisionSpheresImpl@hkpConvexListShape@@UBAPBVhkSphere@@PAV2@@Z");
//};

//protected: void hkpConvexListShape::setShapesAndRadius(class hkpConvexShape const *const *, int)
//{
//    mangled_ppc("?setShapesAndRadius@hkpConvexListShape@@IAAXPBQBVhkpConvexShape@@H@Z");
//};

//public: void hkpConvexListShape::setUseCachedAabb(bool)
//{
//    mangled_ppc("?setUseCachedAabb@hkpConvexListShape@@QAAX_N@Z");
//};

//public: bool hkpConvexListShape::getUseCachedAabb(void)
//{
//    mangled_ppc("?getUseCachedAabb@hkpConvexListShape@@QAA_NXZ");
//};

//public: virtual void hkpConvexListShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpConvexListShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual int hkpConvexListShape::getNumChildShapes(void) const
//{
//    mangled_ppc("?getNumChildShapes@hkpConvexListShape@@UBAHXZ");
//};

//public: virtual unsigned int hkpConvexListShape::getFirstKey(void) const
//{
//    mangled_ppc("?getFirstKey@hkpConvexListShape@@UBAIXZ");
//};

//public: virtual unsigned int hkpConvexListShape::getNextKey(unsigned int) const
//{
//    mangled_ppc("?getNextKey@hkpConvexListShape@@UBAII@Z");
//};

//public: virtual class hkpShape const * hkpConvexListShape::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpConvexListShape@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//public: virtual unsigned int hkpConvexListShape::getCollisionFilterInfo(unsigned int) const
//{
//    mangled_ppc("?getCollisionFilterInfo@hkpConvexListShape@@UBAII@Z");
//};

//public: virtual void hkpConvexListShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpConvexListShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual class hkBool hkpConvexListShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpConvexListShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpConvexListShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpConvexListShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual class hkpShapeContainer const * hkpConvexListShape::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpConvexListShape@@UBAPBVhkpShapeContainer@@XZ");
//};

//public: hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PBVhkpConvexShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@PBVhkpConvexShape@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArrayBase<class hkpConvexShape const *>::hkArrayBase<class hkpConvexShape const *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PBVhkpConvexShape@@@@QAA@XZ");
//};

//public: class hkpConvexShape const *const & hkArrayBase<class hkpConvexShape const *>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@PBVhkpConvexShape@@@@QBAABQBVhkpConvexShape@@H@Z");
//};

//public: class hkpConvexShape const *& hkArrayBase<class hkpConvexShape const *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PBVhkpConvexShape@@@@QAAAAPBVhkpConvexShape@@H@Z");
//};

//public: void hkArrayBase<class hkpConvexShape const *>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@PBVhkpConvexShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::~hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBVhkpConvexShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpConvexShape const *>::~hkArrayBase<class hkpConvexShape const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBVhkpConvexShape@@@@QAA@XZ");
//};

//public: void hkStatisticsCollector::addArray<class hkpConvexShape const *>(char const *, class hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@PBVhkpConvexShape@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@PBVhkpConvexShape@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkArray<class hkpConvexShape const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBVhkpConvexShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkpConvexShape const *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PBVhkpConvexShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpConvexShape const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBVhkpConvexShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkpConvexShape const *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PBVhkpConvexShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkpConvexShape const *const * hkArrayBase<class hkpConvexShape const *>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@PBVhkpConvexShape@@@@QBAPBQBVhkpConvexShape@@XZ");
//};

//public: static void hkArrayUtil::destruct<class hkpConvexShape const *>(class hkpConvexShape const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PBVhkpConvexShape@@@hkArrayUtil@@SAXPAPBVhkpConvexShape@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkpConvexShape const *>(class hkpConvexShape const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@PBVhkpConvexShape@@@hkArrayUtil@@SAXPAPBVhkpConvexShape@@HU?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<class hkpConvexShape const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBVhkpConvexShape@@@@QAAXXZ");
//};

