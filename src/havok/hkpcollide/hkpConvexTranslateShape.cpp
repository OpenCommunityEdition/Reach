/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpConvexTranslateShape.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpConvexShapeClass.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Convex\\ConvexTranslate\\hkpConvexTranslateShape.cpp"

void hkpConvexTranslateShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpConvexTranslateShape const * thisObj = this;
    thisObj->getChildShape()->getAabb(localToWorld, tolerance, out);
    hkVector4 trans;
    trans._setRotatedDir(localToWorld.getRotation(), thisObj->m_translation);
    out.m_min.add4(trans);
    out.m_max.add4(trans);
}

float hkpConvexTranslateShape::getMaximumProjection(hkVector4 const & direction) const
{
    float childProj = m_childShape->getMaximumProjection(direction);
    float transProj = direction.dot3(m_translation);
    return childProj + transProj;
}

int hkpConvexTranslateShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    int remaining = spuBufferSizeLeft - sizeof(hkpConvexTranslateShape);
    int childSize = m_childShape.getChild()->calcSizeForSpu(input, remaining);
    if (childSize < 0)
    {
#line 84
        HK_WARN(0xdbc05911, "hkpConvexTranslateShape child (" << hkGetShapeTypeName(getChildShape()->getType()) << ") cannot be processed on SPU.");
        return -1;
    }
    if (childSize > remaining)
    {
#line 91
        HK_WARN(0xdbc05911, "hkpConvexTranslateShape child (" << hkGetShapeTypeName(getChildShape()->getType()) << ") will not fit on SPU.");
        return -1;
    }

    if (m_childShape.getChild() == reinterpret_cast<hkpShape const *>(this + 1))
    {
        const_cast<hkpConvexTranslateShape *>(this)->m_childShapeSize = 0;
        return childSize + sizeof(hkpConvexTranslateShape);
    }
    const_cast<hkpConvexTranslateShape *>(this)->m_childShapeSize = childSize;
    return sizeof(hkpConvexTranslateShape);
}

hkBool hkpConvexTranslateShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    hkpConvexTranslateShape const * thisObj = this;
    HK_MONITOR_TIMER("TtrcConvTransl");
    hkpShapeRayCastInput newInput = input;
    newInput.m_from.setSub4(input.m_from, thisObj->m_translation);
    newInput.m_to.setSub4(input.m_to, thisObj->m_translation);
    results.changeLevel(1);
    hkBool hit = thisObj->getChildShape()->castRay(newInput, results);
    results.changeLevel(-1);
    if (hit)
    {
        results.setKey(0);
    }
    HK_MONITOR_TIMER("Et");
    return hit;
}

void hkpConvexTranslateShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    hkpConvexTranslateShape const * thisShape = this;
#line 140
    HK_ASSERT2(0x7f1735a0, cdBody.getShape() == thisShape, "inconsistent cdBody, shapePointer is wrong");
    hkpShapeRayCastInput newInput = input;
    newInput.m_from.setSub4(input.m_from, thisShape->m_translation);
    newInput.m_to.setSub4(input.m_to, thisShape->m_translation);
    hkTransform childTransform;
    childTransform.setIdentity();
    childTransform.setTranslation(thisShape->m_translation);
    hkTransform childToWorld;
    childToWorld.setMul(cdBody.getTransform(), childTransform);
    __declspec(align(16)) hkpCdBody childBody(&cdBody, &childToWorld);
    hkpShape const * childShape = thisShape->getChildShape();
    childBody.setShape(childShape, 0);
    childShape->castRayWithCollector(newInput, childBody, collector);
}

void hkpConvexTranslateShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    hkpConvexTranslateShape const * thisObj = this;
#line 159
    HK_ASSERT2(0x4835a45e, thisObj->m_translation(3) == 0.0f, "The w component of hkpConvexTranslateShape::m_translation must be zero.");
    thisObj->getChildShape()->getSupportingVertex(direction, supportingVertexOut);
    int id = supportingVertexOut.getId();
    supportingVertexOut.add3clobberW(thisObj->m_translation);
#line 163
    HK_ASSERT2(0xf019fe43, id == supportingVertexOut.getId(), "The supporting vertex ID was changed while applying the translation in hkpConvexTranslateShape::getSupportingVertex().");
}

void hkpConvexTranslateShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    hkpConvexTranslateShape const * thisObj = this;
    thisObj->getChildShape()->convertVertexIdsToVertices(ids, numIds, verticesOut);
    for (int i = 0; i < numIds; ++i)
    {
        verticesOut[i].add3clobberW(thisObj->m_translation);
    }
}

void hkpConvexTranslateShape::getCentreImpl(hkVector4 & centreOut) const
{
    hkpConvexTranslateShape const * thisObj = this;
    thisObj->getChildShape()->getCentre(centreOut);
    centreOut.add4(thisObj->m_translation);
}

void hkpConvexTranslateShape::getFirstVertex(hkVector4 & v) const
{
    getChildShape()->getFirstVertex(v);
    v.add4(m_translation);
}

int hkpConvexTranslateShape::getNumCollisionSpheresImpl() const
{
    hkpConvexTranslateShape const * thisObj = this;
    return thisObj->getChildShape()->getNumCollisionSpheres();
}

hkSphere const * hkpConvexTranslateShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkpConvexTranslateShape const * thisObj = this;
    hkSphere const * spheres = thisObj->getChildShape()->getCollisionSpheres(sphereBuffer);
    hkSphere * out = sphereBuffer;
    int numSpheres = thisObj->getChildShape()->getNumCollisionSpheres();
    for (int i = 0; i < numSpheres; ++i)
    {
        out->getPositionAndRadius().setAdd4(spheres->getPositionAndRadius(), thisObj->m_translation);
        ++spheres;
        ++out;
    }
    return sphereBuffer;
}

void hkpConvexTranslateShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addReferencedObject("Child", getChildShape(), 0);
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

hkpShapeContainer const * hkpConvexTranslateShape::getContainer() const
{
    return &m_childShape;
}

void hkVector4::add3clobberW(hkVector4 const & v)
{
    reinterpret_cast<__vector4 &>(*this) = __vaddfp(
        reinterpret_cast<__vector4 const &>(*this),
        reinterpret_cast<__vector4 const &>(v));
}

int hkpCdVertex::getId() const
{
    return getInt24W();
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpConvexTranslateShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual float hkpConvexTranslateShape::getMaximumProjection(class hkVector4const &) const;
// public: virtual int hkpConvexTranslateShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const;
// public: virtual class hkBool hkpConvexTranslateShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpConvexTranslateShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual void hkpConvexTranslateShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const;
// public: virtual void hkpConvexTranslateShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const;
// public: virtual void hkpConvexTranslateShape::getCentreImpl(class hkVector4&) const;
// public: virtual void hkpConvexTranslateShape::getFirstVertex(class hkVector4&) const;
// public: virtual int hkpConvexTranslateShape::getNumCollisionSpheresImpl(void) const;
// public: virtual class hkSphere const * hkpConvexTranslateShape::getCollisionSpheresImpl(class hkSphere *) const;
// public: virtual void hkpConvexTranslateShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual class hkpShapeContainer const * hkpConvexTranslateShape::getContainer(void) const;
// public: void hkVector4::add3clobberW(class hkVector4const &);
// public: int hkpCdVertex::getId(void) const;

//public: virtual void hkpConvexTranslateShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpConvexTranslateShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual float hkpConvexTranslateShape::getMaximumProjection(class hkVector4const &) const
//{
//    mangled_ppc("?getMaximumProjection@hkpConvexTranslateShape@@UBAMABVhkVector4@@@Z");
//};

//public: virtual int hkpConvexTranslateShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const
//{
//    mangled_ppc("?calcSizeForSpu@hkpConvexTranslateShape@@UBAHABUCalcSizeForSpuInput@hkpShape@@H@Z");
//};

//public: virtual class hkBool hkpConvexTranslateShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpConvexTranslateShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpConvexTranslateShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpConvexTranslateShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual void hkpConvexTranslateShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const
//{
//    mangled_ppc("?getSupportingVertexImpl@hkpConvexTranslateShape@@UBAXABVhkVector4@@AAVhkpCdVertex@@@Z");
//};

//public: virtual void hkpConvexTranslateShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const
//{
//    mangled_ppc("?convertVertexIdsToVerticesImpl@hkpConvexTranslateShape@@UBAXPBGHPAVhkpCdVertex@@@Z");
//};

//public: virtual void hkpConvexTranslateShape::getCentreImpl(class hkVector4&) const
//{
//    mangled_ppc("?getCentreImpl@hkpConvexTranslateShape@@UBAXAAVhkVector4@@@Z");
//};

//public: virtual void hkpConvexTranslateShape::getFirstVertex(class hkVector4&) const
//{
//    mangled_ppc("?getFirstVertex@hkpConvexTranslateShape@@UBAXAAVhkVector4@@@Z");
//};

//public: virtual int hkpConvexTranslateShape::getNumCollisionSpheresImpl(void) const
//{
//    mangled_ppc("?getNumCollisionSpheresImpl@hkpConvexTranslateShape@@UBAHXZ");
//};

//public: virtual class hkSphere const * hkpConvexTranslateShape::getCollisionSpheresImpl(class hkSphere *) const
//{
//    mangled_ppc("?getCollisionSpheresImpl@hkpConvexTranslateShape@@UBAPBVhkSphere@@PAV2@@Z");
//};

//public: virtual void hkpConvexTranslateShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpConvexTranslateShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual class hkpShapeContainer const * hkpConvexTranslateShape::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpConvexTranslateShape@@UBAPBVhkpShapeContainer@@XZ");
//};

//public: void hkVector4::add3clobberW(class hkVector4const &)
//{
//    mangled_ppc("?add3clobberW@hkVector4@@QAAXABV1@@Z");
//};

//public: int hkpCdVertex::getId(void) const
//{
//    mangled_ppc("?getId@hkpCdVertex@@QBAHXZ");
//};
