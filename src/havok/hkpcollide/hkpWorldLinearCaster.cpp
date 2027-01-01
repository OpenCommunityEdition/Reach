/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpWorldLinearCaster.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpBroadPhaseHandle.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\CastUtil\\hkpWorldLinearCaster.cpp"

float hkpWorldLinearCaster::addBroadPhaseHandle(hkpBroadPhaseHandle const * broadphaseHandle, int castIndex)
{
    hkpTypedBroadPhaseHandle const * typedHandle = static_cast<hkpTypedBroadPhaseHandle const *>(broadphaseHandle);
    hkpCollidable * collidableB = static_cast<hkpCollidable *>(typedHandle->getOwner());
    hkpShape const * shapeB = collidableB->getShape();
    if (!shapeB || m_collidable == collidableB)
    {
        return m_castCollector->getEarlyOutDistance();
    }
    if (m_filter->isCollisionEnabled(*m_collidable, *collidableB))
    {
        hkpShapeType typeB = shapeB->getType();
        hkpCollisionDispatcher::LinearCastFunc castFunc = m_castInput.m_dispatcher->getLinearCastFunc(m_type, typeB);
        castFunc(*m_collidable, *collidableB, m_castInput, *m_castCollector, m_startCollector);
    }
    return m_castCollector->getEarlyOutDistance();
}

void hkpWorldLinearCaster::linearCast(hkpBroadPhase const & broadphase, hkpCollidable const * collA,
    hkpLinearCastInput const & input, hkpCollidableCollidableFilter const * filter,
    hkpCollisionInput const & collisionInput, hkpCollisionAgentConfig * config,
    char * aabbCacheInfo, hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector)
{
#line 47
    HK_ASSERT2(0x4e6207e1, filter, "You need to specify a valid filter");
    HK_ASSERT2(0x1bd63818, castCollector.getEarlyOutDistance() >= 1.0f, "Your collector has not been reset");
    m_castCollector = &castCollector;
    m_startCollector = startCollector;
    m_input = &input;
    m_collidable = collA;
    m_filter = filter;
    m_type = collA->getShape()->getType();
    hkpCollisionInput & base = m_castInput;
    base = collisionInput;
    m_castInput.m_config = config;

    hkpBroadPhase::hkpCastAabbInput cast;
    {
        hkVector4 path;
        path.setSub4(input.m_to, collA->getTransform().getTranslation());
        m_castInput.setPathAndTolerance(path, input.m_startPointTolerance);
        hkAabb aabb;
        collA->getShape()->getAabb(collA->getTransform(), input.m_startPointTolerance, aabb);
        cast.m_from.setInterpolate4(aabb.m_min, aabb.m_max, 0.5f);
        cast.m_to.setAdd4(cast.m_from, path);
        cast.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
        cast.m_halfExtents.mul4(0.5f);
    }
    cast.m_aabbCacheInfo = aabbCacheInfo;
    m_castInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
    broadphase.castAabb(cast, *this);
}

/* ---------- private code */
