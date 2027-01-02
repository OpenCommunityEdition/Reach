/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpConvexTransformShape.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpConvexShapeClass.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Convex\\ConvexTransform\\hkpConvexTransformShape.cpp"

hkpConvexTransformShape::hkpConvexTransformShape(hkpConvexShape const * childShape, hkTransform const & transform, hkpShapeContainer::ReferencePolicy ref)
    : hkpConvexTransformShapeBase(HK_SHAPE_CONVEX_TRANSFORM, childShape->getRadius(), childShape, ref)
{
#line 19
    HK_ASSERT2(0x6acf0520, childShape != HK_NULL, "Child shape cannot be NULL");
    m_transform = transform;
}

void hkpConvexTransformShape::setTransform(hkTransform const & transform)
{
    m_transform = transform;
}

void hkpConvexTransformShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpConvexTransformShape const * thisObj = this;
    hkTransform childTransform;
    childTransform.setMul(localToWorld, thisObj->m_transform);
    thisObj->getChildShape()->getAabb(childTransform, tolerance, out);
}

float hkpConvexTransformShape::getMaximumProjection(hkVector4 const & direction) const
{
    hkVector4 localDir;
    localDir._setRotatedInverseDir(m_transform.getRotation(), direction);
    float len = m_childShape->getMaximumProjection(localDir);
    hkVector4 localPos;
    localPos.setMul4(len, localDir);
    hkVector4 worldPos;
    worldPos._setTransformedPos(m_transform, localPos);
    return worldPos.dot3(direction);
}

hkBool hkpConvexTransformShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    hkpConvexTransformShape const * thisObj = this;
    HK_MONITOR_TIMER("TtrcConvTransl");
    hkpShapeRayCastInput newInput = input;
    newInput.m_from._setTransformedInversePos(thisObj->m_transform, input.m_from);
    newInput.m_to._setTransformedInversePos(thisObj->m_transform, input.m_to);
    results.changeLevel(1);
    hkBool hit = thisObj->getChildShape()->castRay(newInput, results);
    results.changeLevel(-1);
    if (hit)
    {
        hkVector4 normal;
        reinterpret_cast<__vector4 &>(normal) = reinterpret_cast<__vector4 const &>(results.m_normal);
        results.m_normal.setRotatedDir(thisObj->m_transform.getRotation(), normal);
        results.setKey(0);
    }
    HK_MONITOR_TIMER("Et");
    return hit;
}

void hkpConvexTransformShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    hkpConvexTransformShape const * obj = this;
    HK_MONITOR_TIMER("TtrcCxTransform");
    hkpShapeRayCastInput newInput = input;
    newInput.m_from._setTransformedInversePos(obj->m_transform, input.m_from);
    newInput.m_to._setTransformedInversePos(obj->m_transform, input.m_to);
    hkTransform childToWorld;
    childToWorld.setMul(cdBody.getTransform(), obj->m_transform);
    hkpCdBody childBody(&cdBody, &childToWorld);
    hkpShape const * childShape = obj->getChildShape();
    childBody.setShape(childShape, 0);
    childShape->castRayWithCollector(newInput, childBody, collector);
    HK_MONITOR_TIMER("Et");
}

void hkpConvexTransformShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    hkpConvexTransformShape const * thisObj = this;
    hkpCdVertex v;
    hkVector4 localDir;
    hkpCdVertex tmp;
    localDir._setRotatedInverseDir(thisObj->m_transform.getRotation(), direction);
    thisObj->getChildShape()->getSupportingVertex(localDir, tmp);
    v._setTransformedPos(thisObj->m_transform, tmp);
    v.setW(tmp);
    supportingVertexOut = v;
}

void hkpConvexTransformShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    hkpConvexTransformShape const * thisObj = this;
    thisObj->getChildShape()->convertVertexIdsToVertices(ids, numIds, verticesOut);
    hkVector4Util::transformSpheres(thisObj->m_transform, verticesOut, numIds, verticesOut);
}

void hkpConvexTransformShape::getCentreImpl(hkVector4 & centreOut) const
{
    hkpConvexTransformShape const * thisObj = this;
    thisObj->getChildShape()->getCentre(centreOut);
    centreOut._setTransformedPos(thisObj->m_transform, centreOut);
}

void hkpConvexTransformShape::getFirstVertex(hkVector4 & v) const
{
    hkVector4 temp;
    getChildShape()->getFirstVertex(temp);
    v._setTransformedPos(m_transform, temp);
}

int hkpConvexTransformShape::getNumCollisionSpheresImpl() const
{
    hkpConvexTransformShape const * thisObj = this;
    return thisObj->getChildShape()->getNumCollisionSpheres();
}

hkSphere const * hkpConvexTransformShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkpConvexTransformShape const * thisObj = this;
    hkSphere const * s = thisObj->getChildShape()->getCollisionSpheres(sphereBuffer);
    int numSpheres = thisObj->getChildShape()->getNumCollisionSpheres();
    hkVector4 const * in = &s->getPositionAndRadius();
    hkVector4 * out = &sphereBuffer->getPositionAndRadius();
    hkVector4Util::transformSpheres(thisObj->m_transform, in, numSpheres, out);
    return sphereBuffer;
}

void hkpConvexTransformShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addReferencedObject("Child", getChildShape(), 0);
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

hkpShapeContainer const * hkpConvexTransformShape::getContainer() const
{
    return &m_childShape;
}

hkpShape const * hkpSingleShapeContainer::operator->() const
{
    return m_childShape;
}

hkpCdVertex & hkpCdVertex::operator=(hkpCdVertex const & other)
{
    hkVector4::operator=(other);
    return *this;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/hkVector4Util.inl"

void hkVector4Util::transformSpheres(hkTransform const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut)
{
#line 237
    HK_ASSERT2(0xf0237abf, numVectors > 0, "At least one element required");
    checkRegisters(0xf0000000);
    hkTransform unaliased = t;
    int i = numVectors - 1;
    do
    {
        hkVector4 v;
        v._setTransformedPos(unaliased, vectorsIn[i]);
        v.setW(vectorsIn[i]);
        vectorsOut[i] = v;
    } while (--i >= 0);
}

void hkpConvexShape::getCentre(hkVector4 & centre) const
{
    getCentreImpl(centre);
}

hkVector4 const & hkSphere::getPositionAndRadius() const
{
    return m_pos;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpConvexTransformShape::hkpConvexTransformShape(class hkpConvexShape const *, class hkTransform const &, enum hkpShapeContainer::ReferencePolicy);
// public: void hkpConvexTransformShape::setTransform(class hkTransform const &);
// public: virtual void hkpConvexTransformShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual float hkpConvexTransformShape::getMaximumProjection(class hkVector4const &) const;
// public: virtual class hkBool hkpConvexTransformShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpConvexTransformShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual void hkpConvexTransformShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const;
// public: virtual void hkpConvexTransformShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const;
// public: virtual void hkpConvexTransformShape::getCentreImpl(class hkVector4&) const;
// public: virtual void hkpConvexTransformShape::getFirstVertex(class hkVector4&) const;
// public: virtual int hkpConvexTransformShape::getNumCollisionSpheresImpl(void) const;
// public: virtual class hkSphere const * hkpConvexTransformShape::getCollisionSpheresImpl(class hkSphere *) const;
// public: virtual void hkpConvexTransformShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual class hkpShapeContainer const * hkpConvexTransformShape::getContainer(void) const;
// public: class hkpShape const * hkpSingleShapeContainer::operator->(void) const;
// public: class hkpCdVertex & hkpCdVertex::operator=(class hkpCdVertex const &);
// void hkVector4Util::transformSpheres(class hkTransform const &, class hkVector4const *, int, class hkVector4*);
// public: void hkpConvexShape::getCentre(class hkVector4&) const;
// public: class hkVector4const & hkSphere::getPositionAndRadius(void) const;
