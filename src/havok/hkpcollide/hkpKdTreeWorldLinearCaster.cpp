/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpKdTreeWorldLinearCaster.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Collector\\KdTreeCollector\\hkpKdTreeWorldLinearCaster.cpp"

hkBool hkpKdTreeWorldLinearCaster::addMidPhaseHit(unsigned long primitiveId)
{
    hkpCollidable const * target = reinterpret_cast<hkpCollidable const *>(primitiveId);
    hkpShape const * targetShape = target->getShape();
    if (!targetShape || m_collidable == target)
    {
        return false;
    }
    if (m_filter->isCollisionEnabled(*m_collidable, *target))
    {
        hkpShapeType targetType = targetShape->getType();
        hkpCollisionDispatcher::LinearCastFunc castFunc = m_castInput.m_dispatcher->getLinearCastFunc(m_shapeType, targetType);
        castFunc(*m_collidable, *target, m_castInput, *m_castCollector, m_startCollector);
        return true;
    }
    return false;
}

hkBool hkpKdTreeWorldLinearCaster::hasHit()
{
    return m_castCollector->getEarlyOutDistance() < 1.0f;
}

float hkpKdTreeWorldLinearCaster::getHitFraction()
{
    return m_castCollector->getEarlyOutDistance();
}

void hkpKdTreeWorldLinearCaster::linearCast(hkKdTree const * tree, hkpCollidable const * collidable, hkpLinearCastInput const & input,
    hkpCollidableCollidableFilter const * filter, hkpCollisionInput const & collisionInput, hkpCollisionAgentConfig * config,
    hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector)
{
#line 64
    HK_ASSERT2(0x4e6207e1, filter, "You need to specify a valid filter");
    HK_ASSERT2(0x1bd63818, castCollector.getEarlyOutDistance() >= 1.0f, "Your collector has not been reset");
    m_castCollector = &castCollector;
    m_startCollector = startCollector;
    m_input = &input;
    m_collidable = collidable;
    m_filter = filter;
    m_shapeType = collidable->getShape()->getType();
    hkpCollisionInput & base = m_castInput;
    base = collisionInput;
    m_castInput.m_config = config;

    hkKdTreeAabbCastUtils::hkCastAabbInput cast;
    {
        hkVector4 path;
        path.setSub4(input.m_to, collidable->getTransform().getTranslation());
        m_castInput.setPathAndTolerance(path, input.m_startPointTolerance);
        hkAabb aabb;
        collidable->getShape()->getAabb(collidable->getTransform(), input.m_startPointTolerance, aabb);
        cast.m_from.setInterpolate4(aabb.m_min, aabb.m_max, 0.5f);
        cast.m_to.setAdd4(cast.m_from, path);
        cast.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
        cast.m_halfExtents.mul4(0.5f);
    }
    m_castInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
    hkKdTreeAabbCastUtils::castAabb(tree, cast, this, config->m_iterativeLinearCastEarlyOutDistance);
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: virtual class hkBool hkpKdTreeWorldLinearCaster::addMidPhaseHit(unsigned long);
// protected: virtual class hkBool hkpKdTreeWorldLinearCaster::hasHit(void);
// protected: virtual float hkpKdTreeWorldLinearCaster::getHitFraction(void);
// public: void hkpKdTreeWorldLinearCaster::linearCast(class hkKdTree const *, class hkpCollidable const *, struct hkpLinearCastInput const &, class hkpCollidableCollidableFilter const *, struct hkpCollisionInput const &, struct hkpCollisionAgentConfig *, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: hkKdTreeAabbCastUtils::hkCastAabbInput::hkCastAabbInput(void);
// public: enum hkpShapeType hkEnum<enum hkpShapeType, int>::operator enum hkpShapeType(void) const;
// public: void hkEnum<enum hkpShapeType, int>::operator=(enum hkpShapeType);

//protected: virtual class hkBool hkpKdTreeWorldLinearCaster::addMidPhaseHit(unsigned long)
//{
//    mangled_ppc("?addMidPhaseHit@hkpKdTreeWorldLinearCaster@@MAA?AVhkBool@@K@Z");
//};

//protected: virtual class hkBool hkpKdTreeWorldLinearCaster::hasHit(void)
//{
//    mangled_ppc("?hasHit@hkpKdTreeWorldLinearCaster@@MAA?AVhkBool@@XZ");
//};

//protected: virtual float hkpKdTreeWorldLinearCaster::getHitFraction(void)
//{
//    mangled_ppc("?getHitFraction@hkpKdTreeWorldLinearCaster@@MAAMXZ");
//};

//public: void hkpKdTreeWorldLinearCaster::linearCast(class hkKdTree const *, class hkpCollidable const *, struct hkpLinearCastInput const &, class hkpCollidableCollidableFilter const *, struct hkpCollisionInput const &, struct hkpCollisionAgentConfig *, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?linearCast@hkpKdTreeWorldLinearCaster@@QAAXPBVhkKdTree@@PBVhkpCollidable@@ABUhkpLinearCastInput@@PBVhkpCollidableCollidableFilter@@ABUhkpCollisionInput@@PAUhkpCollisionAgentConfig@@AAVhkpCdPointCollector@@PAV8@@Z");
//};

//public: hkKdTreeAabbCastUtils::hkCastAabbInput::hkCastAabbInput(void)
//{
//    mangled_ppc("??0hkCastAabbInput@hkKdTreeAabbCastUtils@@QAA@XZ");
//};

//public: enum hkpShapeType hkEnum<enum hkpShapeType, int>::operator enum hkpShapeType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4hkpShapeType@@H@@QBA?AW4hkpShapeType@@XZ");
//};

//public: void hkEnum<enum hkpShapeType, int>::operator=(enum hkpShapeType)
//{
//    mangled_ppc("??4?$hkEnum@W4hkpShapeType@@H@@QAAXW4hkpShapeType@@@Z");
//};

