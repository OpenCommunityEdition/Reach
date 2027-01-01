/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpAabbTreeWorldLinearCaster.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Collector\\AabbTreeCollector\\hkpAabbTreeWorldLinearCaster.cpp"

template<class Aabb>
void hkpAabbTreeWorldLinearCaster<Aabb>::linearCast(hkAabbTree<Aabb, unsigned short> const * tree,
    hkpCollidable const * collA, hkpLinearCastInput const & input,
    hkpCollidableCollidableFilter const * filter, hkpCollisionInput const & collisionInput,
    hkpCollisionAgentConfig * config, hkpCdPointCollector & castCollector,
    hkpCdPointCollector * startCollector)
{
#line 29
    HK_ASSERT2(0x4e6207e1, filter, "You need to specify a valid filter");
    m_castCollector = &castCollector;
    m_startCollector = startCollector;
    m_input = &input;
    m_collidable = collA;
    m_filter = filter;
    m_type = collA->getShape()->getType();
    hkAabb aabb;
    hkpCollisionInput & base = m_castInput;
    base = collisionInput;
    m_castInput.m_config = config;

    hkAabbTreeData::CastVolumeInput cast;
    {
        hkVector4 path;
        path.setSub4(input.m_to, collA->getTransform().getTranslation());
        m_castInput.setPathAndTolerance(path, input.m_startPointTolerance);
        collA->getShape()->getAabb(collA->getTransform(), input.m_startPointTolerance, aabb);

        cast.m_from.setInterpolate4(aabb.m_min, aabb.m_max, 0.5f);
        cast.m_to.setAdd4(cast.m_from, path);
        cast.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
        cast.m_halfExtents.mul4(0.5f);
    }

    m_castInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
    hkAabbTreeQueryUtils<Aabb, unsigned short>::castAabb(tree, aabb, cast, this, input.m_maxExtraPenetration, 0, 0);
}

template<class Aabb>
float hkpAabbTreeWorldLinearCaster<Aabb>::addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_castCollector->getEarlyOutDistance();
}

template<class Aabb>
float hkpAabbTreeWorldLinearCaster<Aabb>::addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_castCollector->getEarlyOutDistance();
}

template<class Aabb>
float hkpAabbTreeWorldLinearCaster<Aabb>::addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_castCollector->getEarlyOutDistance();
}

template<class Aabb>
float hkpAabbTreeWorldLinearCaster<Aabb>::addLeaf(typename hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_castCollector->getEarlyOutDistance();
}

template<class Aabb>
void hkpAabbTreeWorldLinearCaster<Aabb>::testCollidable(hkpCollidable const * collidable)
{
    hkpShape const * shapeB = collidable->getShape();
    if (!shapeB || m_collidable == collidable)
    {
        return;
    }
    if (m_filter->isCollisionEnabled(*m_collidable, *collidable))
    {
        hkpShapeType typeB = shapeB->getType();
        hkpCollisionDispatcher::LinearCastFunc castFunc = m_castInput.m_dispatcher->getLinearCastFunc(m_type, typeB);
        castFunc(*m_collidable, *collidable, m_castInput, *m_castCollector, m_startCollector);
    }
}

template class hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb>;
template void hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16>::linearCast(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const * tree, hkpCollidable const * collA,
    hkpLinearCastInput const & input, hkpCollidableCollidableFilter const * filter,
    hkpCollisionInput const & collisionInput, hkpCollisionAgentConfig * config,
    hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector);
template float hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16>::addLeaf(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf);
template float hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16>::addLeaf(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf);
template float hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16>::addLeaf(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf);
template float hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16>::addLeaf(
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf);
template void hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16>::testCollidable(
    hkpCollidable const * collidable);

/* ---------- private code */
