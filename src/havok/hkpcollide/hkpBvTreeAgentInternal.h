#pragma once
#ifdef HK_HKPBVTREEAGENT_INTERNAL

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkpcollide/hkpBvTreeAgent.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpNullAgent.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpinternal/hkpGskCache.h"

class hkAgentDispatchUtilHelper
{
public:
    explicit hkAgentDispatchUtilHelper(hkpCdBody const & bodyB)
        : m_bodyB(&bodyB)
    {
    }

    hkpCdBody const * getBodyB(hkpCdBody const &, hkpCollisionInput const &, unsigned int key)
    {
        m_bodyB.setShape(m_shapeContainerB->getChildShape(key, m_shapeBuffer), key);
        return &m_bodyB;
    }

    hkpShapeContainer const * getShapeContainerB()
    {
        return m_shapeContainerB;
    }

    hkpShapeContainer const * m_shapeContainerB;
    hkpCdBody m_bodyB;
    char m_reserved[12];
    hkpShapeBuffer m_shapeBuffer;
};

template<typename KeyType, typename EntryType, typename HelperType>
class hkpAgentDispatchUtil
{
public:
    static void update(
        hkArray<EntryType> & entries,
        hkArray<KeyType> & hits,
        hkpCdBody const & bodyA,
        hkpCdBody const & bodyB,
        hkpCollisionInput const & input,
        hkpContactMgr * contactMgr,
        hkpConstraintOwner & constraintOwner,
        HelperType & helper)
    {
        EntryType * ptrEntry = entries.begin();
        EntryType * endEntry = entries.end();
        KeyType * itHit = hits.begin();
        KeyType * endHits = hits.end();

        hkLocalArray<EntryType> newEntries(hits.getSize());
        newEntries.setSize(hits.getSize());
        hkpShapeContainer const * container = helper.getShapeContainerB();
        EntryType * out = newEntries.begin();

        while (ptrEntry != endEntry && itHit != endHits)
        {
            if (*itHit == ptrEntry->getKey())
            {
                *out = *ptrEntry;
                ++out;
                ++ptrEntry;
                ++itHit;
                continue;
            }
            if (*itHit < ptrEntry->getKey())
            {
                hkpCdBody const & objA = bodyA;
                hkpCdBody const & objB = bodyB;
                hkpCdBody const * childB = helper.getBodyB(bodyB, input, *itHit);
                if (input.m_filter->isCollisionEnabled(input, objA, objB, *container, *itHit))
                {
                    out->m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(objA, *childB, input, contactMgr);
                }
                else
                {
                    out->m_collisionAgent = hkpNullAgent::getNullAgent();
                }
                out->setKey(*itHit);
                ++out;
                ++itHit;
                continue;
            }
            if (ptrEntry->m_collisionAgent)
            {
                ptrEntry->m_collisionAgent->cleanup(constraintOwner);
            }
            ++ptrEntry;
        }

        while (ptrEntry != endEntry)
        {
            if (ptrEntry->m_collisionAgent)
            {
                ptrEntry->m_collisionAgent->cleanup(constraintOwner);
            }
            ++ptrEntry;
        }

        while (itHit != endHits)
        {
            hkpCdBody const & objA = bodyA;
            hkpCdBody const & objB = bodyB;
            hkpCdBody const * childB = helper.getBodyB(bodyB, input, *itHit);
            if (input.m_filter->isCollisionEnabled(input, objA, objB, *container, *itHit))
            {
                out->m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(objA, *childB, input, contactMgr);
            }
            else
            {
                out->m_collisionAgent = hkpNullAgent::getNullAgent();
            }
            out->setKey(*itHit);
            ++out;
            ++itHit;
        }

        entries = newEntries;
    }

    static void fastUpdate(
        hkArray<EntryType> & entries,
        hkArray<KeyType> & hits,
        hkpCdBody const & bodyA,
        hkpCdBody const & bodyB,
        hkpCollisionInput const & input,
        hkpContactMgr * contactMgr,
        hkpConstraintOwner & constraintOwner,
        HelperType & helper)
    {
        EntryType * curEntry = entries.begin();
        EntryType * endEntry = entries.end();
        KeyType * curHit = hits.begin();
        KeyType * hEnd = hits.end();

        for (; curEntry != endEntry; ++curEntry)
        {
            if (curHit != hEnd && curEntry->getKey() == *curHit)
            {
                ++curHit;
                continue;
            }
            curHit = hits.begin();
            for (; curHit != hEnd; ++curHit)
            {
                if (curEntry->getKey() == *curHit)
                {
                    ++curHit;
                    goto found;
                }
            }
            curEntry->m_collisionAgent->cleanup(constraintOwner);
            entries.removeAtAndCopy(static_cast<int>(curEntry - entries.begin()));
            --curEntry;
            --endEntry;
        found:
            ;
        }

        hkpShapeContainer const * shapeContainerB = helper.getShapeContainerB();
        if (hits.getSize() != entries.getSize())
        {
            EntryType * entryIt = entries.begin();
            EntryType * entryEnd = entries.end();
            KeyType * curHit = hits.begin();
            KeyType * hEnd = hits.end();

            for (; curHit != hEnd; ++curHit)
            {
                if (entryIt != entryEnd && entryIt->getKey() == *curHit)
                {
                    ++entryIt;
                    continue;
                }
                int idx = static_cast<int>(curHit - hits.begin());
                entryIt = entries.expandAt(idx, 1);
                hkpCdBody const & objA = bodyA;
                hkpCdBody const & objB = bodyB;
                hkpCdBody const * childB = helper.getBodyB(bodyB, input, *curHit);
                if (input.m_filter->isCollisionEnabled(input, objA, objB, *shapeContainerB, *curHit))
                {
                    entryIt->m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(objA, *childB, input, contactMgr);
                }
                else
                {
                    entryIt->m_collisionAgent = hkpNullAgent::getNullAgent();
                }
                entryIt->m_key = *curHit;
                entryEnd = entries.end();
                ++entryIt;
            }
        }
    }
};

// Inline definitions normally coming from Havok .inl headers
inline void * hkpCollisionAgent::operator new(unsigned int size)
{
    extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkpCollisionAgent * obj = static_cast<hkpCollisionAgent *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    obj->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return obj;
}

inline void hkpCollisionAgent::operator delete(void * p)
{
    hkReferencedObject * obj = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, obj->m_memSizeAndFlags);
}

inline hkpCollisionAgent::hkpCollisionAgent(hkpContactMgr * contactMgr)
    : m_contactMgr(contactMgr)
{
}

inline hkpCollisionAgent::~hkpCollisionAgent()
{
}

inline void hkpCollisionAgent::updateShapeCollectionFilter(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpConstraintOwner &)
{
}

inline hkMotionState const * hkpCdBody::getMotionState() const
{
    return static_cast<hkMotionState const *>(m_motion);
}

inline hkVector4 & hkContactPoint::getSeparatingNormal()
{
    return m_separatingNormal;
}

inline void hkContactPoint::setFlipped(hkContactPoint const & other)
{
    hkVector4 dist;
    dist.setBroadcast(other.m_separatingNormal, 3);
    m_position.setAddMul4(other.m_position, other.m_separatingNormal, dist);
    m_separatingNormal.setNeg3(other.m_separatingNormal);
}

inline void hkpGskCache::flip()
{
    hkUint8 h;
    h = m_maxDimA;
    m_maxDimA = m_maxDimB;
    m_maxDimB = h;

    h = m_dimA;
    m_dimA = m_dimB;
    m_dimB = h;

    int last = m_dimA + m_dimB - 1;
    hkUint16 k;
    k = m_vertices[0];
    m_vertices[0] = m_vertices[last];
    m_vertices[last] = k;

    if ((m_dimA & m_dimB) == 2)
    {
        k = m_vertices[1];
        m_vertices[1] = m_vertices[2];
        m_vertices[2] = k;
    }
}

inline void hkpProcessCollisionData::ToiInfo::flip()
{
    hkVector4 & normal = m_contactPoint.getSeparatingNormal();
    normal.setNeg3(normal);
    m_gskCache.flip();
}

inline hkpSymmetricAgentFlipCollector::hkpSymmetricAgentFlipCollector(hkpCdPointCollector & collector)
    : m_collector(collector)
{
}

inline void hkpSymmetricAgentFlipCollector::add_phantom_callback_shape(hkpCdBody const & body)
{
    m_collector.add_phantom_callback_shape(body);
}

inline void hkpSymmetricAgentFlipCollector::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpCdPointCollector));
    }
}

inline hkpSymmetricAgentFlipCastCollector::hkpSymmetricAgentFlipCastCollector(hkVector4 const & path, hkpCdPointCollector & collector)
    : m_collector((reinterpret_cast<__vector4 &>(m_path) = reinterpret_cast<__vector4 const &>(path), collector))
{
}

inline void hkpSymmetricAgentFlipCastCollector::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSymmetricAgentFlipCastCollector));
    }
}

inline hkpSymmetricAgentFlipBodyCollector::hkpSymmetricAgentFlipBodyCollector(hkpCdBodyPairCollector & collector)
    : m_collector(collector)
{
}

inline void hkpSymmetricAgentFlipBodyCollector::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSymmetricAgentFlipBodyCollector));
    }
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/SweptTransform/hkSweptTransformUtil.inl"

inline void hkSweptTransformUtil::calcTimInfo(hkMotionState const & ms0, hkMotionState const & ms1, float deltaTime, hkVector4 & timOut)
{
    hkSweptTransform const & st0 = ms0.getSweptTransform();
    hkSweptTransform const & st1 = ms1.getSweptTransform();

    hkVector4 diff0;
    diff0.setSub4(st0.m_centerOfMass0, st0.m_centerOfMass1);
    hkVector4 diff1;
    diff1.setSub4(st1.m_centerOfMass1, st1.m_centerOfMass0);

    float f0 = deltaTime * st0.getInvDeltaTime();
    float f1 = deltaTime * st1.getInvDeltaTime();
#line 247
    HK_ASSERT2(0xad56daaa, f0 <= 1.01f && f1 <= 1.01f, "Internal error: input for TIM calculation may be corrupted.");

    timOut.setMul4(f0, diff0);
    timOut.addMul4(f1, diff1);
    timOut(3) = (f0 * ms0.m_deltaAngle(3)) * ms0.m_objectRadius + (f1 * ms1.m_deltaAngle(3)) * ms1.m_objectRadius;
}

#pragma pop_macro("__FILE_HAVOK__")

#endif // HK_HKPBVTREEAGENT_INTERNAL
