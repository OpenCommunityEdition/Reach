#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

/* ---------- headers */

#include "havok\hkpdynamics\hkpSimpleShapePhantom.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpWorld.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Phantom\\hkpSimpleShapePhantom.cpp"

hkpSimpleShapePhantom::hkpSimpleShapePhantom(hkpShape const * shape, hkTransform const & transform, unsigned int collisionFilterInfo)
    : hkpShapePhantom(shape, transform), m_orderDirty(false)
{
    m_collidable.setCollisionFilterInfo(collisionFilterInfo);
}

hkpSimpleShapePhantom::~hkpSimpleShapePhantom()
{
}

hkpPhantomType hkpSimpleShapePhantom::getType() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    return HK_PHANTOM_SIMPLE_SHAPE;
}

hkpPhantom * hkpSimpleShapePhantom::clone() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    hkpCollidable const * collidable = getCollidable();
    hkpSimpleShapePhantom * phantom = new hkpSimpleShapePhantom(collidable->getShape(),
        m_motionState.getTransform(), collidable->getCollisionFilterInfo());
    phantom->m_overlapListeners = m_overlapListeners;
    phantom->m_phantomListeners = m_phantomListeners;
    phantom->copyProperties(this);
    return phantom;
}

void hkpSimpleShapePhantom::setPositionAndLinearCast(hkVector4 const & position, hkpLinearCastInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 100
    HK_ASSERT2(0x2fe9081e, m_world != HK_NULL, "hkpSimpleShapePhantom has not been added to an hkpWorld.");
    m_motionState.getTransform().setTranslation(position);
    hkAabb aabb;
    hkVector4 path;
    {
        float halfTolerance = 0.5f * m_world->getCollisionInput()->getTolerance();
        m_collidable.getShape()->getAabb(m_motionState.getTransform(), halfTolerance + input.m_startPointTolerance, aabb);
        path.setSub4(input.m_to, position);
        hkVector4 zero, pathMin, pathMax;
        zero.setZero4();
        pathMin.setMin4(zero, path);
        pathMax.setMax4(zero, path);
        aabb.m_min.add4(pathMin);
        aabb.m_max.add4(pathMax);
    }
    updateBroadPhase(aabb);

    hkpLinearCastCollisionInput castInput;
    castInput.set(*m_world->getCollisionInput());
    castInput.setPathAndTolerance(path, input.m_startPointTolerance);
    castInput.m_maxExtraPenetration = input.m_maxExtraPenetration;

    {
        hkpCollisionDispatcher * dispatcher = m_world->getCollisionDispatcher();
        for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
        {
            CollisionDetail & detail = m_collisionDetails[i];
            hkpShapeType typeB = detail.m_collidable->getShape()->getType();
            hkpCollisionDispatcher::LinearCastFunc linearCastFunc = dispatcher->getLinearCastFunc(
                m_collidable.getShape()->getType(), typeB);
            linearCastFunc(m_collidable, *detail.m_collidable, castInput, collector, startCollector);
        }
    }
}

void hkpSimpleShapePhantom::setTransformAndLinearCast(hkTransform const & transform, hkpLinearCastInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 155
    HK_ASSERT2(0x2fe9081e, m_world != HK_NULL, "hkpSimpleShapePhantom has not been added to an hkpWorld.");
    m_motionState.getTransform().setRotation(transform.getRotation());
    hkpSimpleShapePhantom::setPositionAndLinearCast(transform.getTranslation(), input, collector, startCollector);
}

void hkpSimpleShapePhantom::getClosestPoints(hkpCdPointCollector & collector, hkpCollisionInput const * input)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 165
    HK_ASSERT2(0x2fe9081e, m_world != HK_NULL, "hkpSimpleShapePhantom has not been added to an hkpWorld.");
    if (!input)
    {
        input = m_world->getCollisionInput();
    }
    hkpCollisionDispatcher * dispatcher = input->m_dispatcher;
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        CollisionDetail & detail = m_collisionDetails[i];
        hkpShapeType typeB = detail.m_collidable->getShape()->getType();
        hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc = dispatcher->getGetClosestPointsFunc(
            m_collidable.getShape()->getType(), typeB);
        getClosestPointsFunc(m_collidable, *detail.m_collidable, *input, collector);
    }
}

void hkpSimpleShapePhantom::getPenetrations(hkpCdBodyPairCollector & collector, hkpCollisionInput const * input)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 184
    HK_ASSERT2(0x2fe9081e, m_world != HK_NULL, "hkpSimpleShapePhantom has not been added to an hkpWorld.");
    if (m_orderDirty)
    {
#line 186
        HK_WARN_ONCE(0x5fe59c18, "Phantom queried for collidables without call to ensureDeterministicOrder(). The result is potentially nondeterministic.");
    }
    if (!input)
    {
        input = m_world->getCollisionInput();
    }
    hkpCollisionDispatcher * dispatcher = input->m_dispatcher;
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        CollisionDetail & detail = m_collisionDetails[i];
        hkpShapeType typeB = detail.m_collidable->getShape()->getType();
        hkpCollisionDispatcher::GetPenetrationsFunc func = dispatcher->getGetPenetrationsFunc(
            m_collidable.getShape()->getType(), typeB);
        func(m_collidable, *detail.m_collidable, *input, collector);
        if (collector.getEarlyOut())
        {
            break;
        }
    }
}

hkBool hkpSimpleShapePhantom::isOverlappingCollidableAdded(hkpCollidable const * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    for (int i = 0; i < m_collisionDetails.getSize(); ++i)
    {
        if (m_collisionDetails[i].m_collidable == collidable)
        {
            return true;
        }
    }
    return false;
}

void hkpSimpleShapePhantom::addOverlappingCollidable(hkpCollidable * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (collidable->getShape())
    {
        hkpCollidableAccept accept = fireCollidableAdded(collidable);
        if (accept == HK_COLLIDABLE_ACCEPT)
        {
            CollisionDetail & detail = m_collisionDetails.expandOne();
            detail.m_collidable = collidable;
            m_orderDirty = true;
        }
    }
}

void hkpSimpleShapePhantom::removeOverlappingCollidable(hkpCollidable * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (collidable->getShape())
    {
        for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
        {
            if (m_collisionDetails[i].m_collidable == collidable)
            {
                fireCollidableRemoved(collidable, true);
                m_collisionDetails.removeAt(i);
                m_orderDirty = true;
                return;
            }
        }
        fireCollidableRemoved(collidable, false);
    }
}

void hkpSimpleShapePhantom::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    hkpPhantom::calcContentStatistics(collector, &hkpPhantomClass);
    collector->addArray("OverlapPtr", m_collisionDetails);
}

void hkpSimpleShapePhantom::deallocateInternalArrays()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (m_collisionDetails.getSize() == 0)
    {
        m_collisionDetails.clearAndDeallocate();
    }
    else
    {
#line 282
        HK_WARN(0x234f224e, "Phantom at address " << this << " has non-zero m_collisionDetails array.\nPlease call in-place destructor to deallocate.\n");
    }
    hkpShapePhantom::deallocateInternalArrays();
}

void hkpSimpleShapePhantom::ensureDeterministicOrder()
{
    if (m_orderDirty)
    {
        hkAlgorithm::quickSort(m_collisionDetails.begin(), m_collisionDetails.getSize(), OrderByUid());
        m_orderDirty = false;
    }
}

void hkpLinearCastCollisionInput::setPathAndTolerance(hkVector4 const & path, float tolerance)
{
    m_path = path;
    m_cachedPathLength = path.length3();
    m_tolerance = tolerance;
}

void hkpLinearCastCollisionInput::set(hkpProcessCollisionInput const & input)
{
    hkpCollisionInput & base = *this;
    base = input;
    m_config = input.m_config;
}

hkpCollidableAccept hkpPhantom::fireCollidableAdded(hkpCollidable const * collidable)
{
    hkpCollidableAddedEvent event;
    event.m_collidable = collidable;
    event.m_phantom = this;
    event.m_collidableAccept = HK_COLLIDABLE_ACCEPT;
    for (int i = m_overlapListeners.getSize() - 1; i >= 0; --i)
    {
        if (m_overlapListeners[i])
        {
            m_overlapListeners[i]->collidableAddedCallback(event);
        }
    }
    return event.m_collidableAccept;
}

void hkpPhantom::fireCollidableRemoved(hkpCollidable const * collidable, hkBool wasAdded)
{
    hkpCollidableRemovedEvent event;
    event.m_collidable = collidable;
    event.m_phantom = this;
    event.m_collidableWasAdded = wasAdded;
    for (int i = m_overlapListeners.getSize() - 1; i >= 0; --i)
    {
        if (m_overlapListeners[i])
        {
            m_overlapListeners[i]->collidableRemovedCallback(event);
        }
    }
}

void hkTransform::setRotation(hkRotation const & rotation)
{
    *reinterpret_cast<hkRotation *>(m_rotation) = rotation;
}
