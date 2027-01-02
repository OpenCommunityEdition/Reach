/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkpdynamics\hkpAabbPhantom.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpWorld.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Phantom\\hkpAabbPhantom.cpp"

hkpAabbPhantom::hkpAabbPhantom(hkAabb const & aabb, unsigned int collisionFilterInfo)
    : hkpPhantom(HK_NULL), m_orderDirty(false)
{
    m_aabb = aabb;
#line 35
    HK_ASSERT(0x16b2d783, m_aabb.isValid());
    m_collidable.setCollisionFilterInfo(collisionFilterInfo);
    ensureSpuAlignment();
}

hkpAabbPhantom::~hkpAabbPhantom()
{
}

hkpPhantomType hkpAabbPhantom::getType() const
{
    return HK_PHANTOM_AABB;
}

hkpPhantom * hkpAabbPhantom::clone() const
{
    hkpCollidable const * collidable = getCollidable();
    hkpAabbPhantom * phantom = new hkpAabbPhantom(m_aabb, collidable->getCollisionFilterInfo());
    phantom->m_overlapListeners = m_overlapListeners;
    phantom->m_phantomListeners = m_phantomListeners;
    phantom->copyProperties(this);
    return phantom;
}

void hkpAabbPhantom::calcAabb(hkAabb & aabb)
{
    aabb = m_aabb;
}

void hkpAabbPhantom::setAabb(hkAabb const & newAabb)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    m_aabb = newAabb;
#line 73
    HK_ASSERT(0x270ca8e7, m_aabb.isValid());
    updateBroadPhase(m_aabb);
}

void hkpAabbPhantom::castRay(hkpWorldRayCastInput const & input, hkpRayHitCollector & collector) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 82
    HK_ASSERT2(0x5fc4e16f, collector.m_earlyOutHitFraction == 1.0f, "Your collector is not reset");
#line 83
    HK_ASSERT2(0x16656fd2, input.m_from.isOk3(), "Input 'from' vector is invalid.");
#line 84
    HK_ASSERT2(0x1d9b6f86, input.m_to.isOk3(), "Input 'to' vector is invalid.");
    {
        hkAabb rayAabb;
        rayAabb.m_min.setMin4(input.m_from, input.m_to);
        rayAabb.m_max.setMax4(input.m_from, input.m_to);
#line 94
        HK_ASSERT2(0x7a3770bc, m_aabb.contains(rayAabb ), "The aabb of the hkpAabbPhantom does not include the ray. Did you forget to call setAabb");
    }
    HK_MONITOR_TIMER("TtrcPhantom");
    hkpShapeRayCastInput shapeInput;
    shapeInput.m_filterInfo = input.m_filterInfo;
    if (input.m_enableShapeCollectionFilter)
    {
        shapeInput.m_rayShapeCollectionFilter = m_world->getCollisionFilter();
    }
    else
    {
        shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }
    hkpCollidable * const * collidable = m_overlappingCollidables.begin();
    for (int i = m_overlappingCollidables.getSize() - 1; i >= 0; --i)
    {
        hkpShape const * shape = (*collidable)->getShape();
        if (shape)
        {
            hkTransform const & transform = (*collidable)->getTransform();
            shapeInput.m_from._setTransformedInversePos(transform, input.m_from);
            shapeInput.m_to._setTransformedInversePos(transform, input.m_to);
            hkpCdBody const & cdBody = **collidable;
            shape->castRayWithCollector(shapeInput, cdBody, collector);
        }
        ++collidable;
    }
    HK_MONITOR_TIMER("Et");
}

void hkpAabbPhantom::castRay(hkpWorldRayCastInput const & input, hkpWorldRayCastOutput & output) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 136
    HK_ASSERT2(0x1344cc46, output.m_rootCollidable == HK_NULL, "Your output has not been reset");
#line 137
    HK_ASSERT2(0x16656fd2, input.m_from.isOk3(), "Input 'from' vector is invalid.");
#line 138
    HK_ASSERT2(0x1d9b6f86, input.m_to.isOk3(), "Input 'to' vector is invalid.");
    {
        hkAabb rayAabb;
        rayAabb.m_min.setMin4(input.m_from, input.m_to);
        rayAabb.m_max.setMax4(input.m_from, input.m_to);
#line 148
        HK_ASSERT2(0x26c49b67, m_aabb.contains(rayAabb ), "The aabb of the hkpAabbPhantom does not include the ray. Did you forget to call setAabb");
    }
    HK_MONITOR_TIMER("TtrcPhantom");
    hkpShapeRayCastOutput soutput;
    hkpShapeRayCastInput shapeInput;
    shapeInput.m_filterInfo = input.m_filterInfo;
    if (input.m_enableShapeCollectionFilter)
    {
        shapeInput.m_rayShapeCollectionFilter = m_world->getCollisionFilter();
    }
    else
    {
        shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }
    hkpCollidable * const * collidable = m_overlappingCollidables.begin();
    for (int i = m_overlappingCollidables.getSize() - 1; i >= 0; --i)
    {
        hkpShape const * shape = (*collidable)->getShape();
        if (shape)
        {
            hkTransform const & transform = (*collidable)->getTransform();
            shapeInput.m_from._setTransformedInversePos(transform, input.m_from);
            shapeInput.m_to._setTransformedInversePos(transform, input.m_to);
            hkBool hit = shape->castRay(shapeInput, output);
            if (hit)
            {
                output.m_rootCollidable = *collidable;
            }
        }
        ++collidable;
    }
    if (output.m_rootCollidable != HK_NULL)
    {
        hkTransform const & transform = output.m_rootCollidable->getTransform();
        output.m_normal.setRotatedDir(transform.getRotation(), output.m_normal);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpAabbPhantom::linearCast(hkpCollidable const * const toBeCast, hkpLinearCastInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
#line 198
    HK_ASSERT2(0xdbc00004, toBeCast, "hkpCollidable toBeCast is null.");
    HK_MONITOR_TIMER("TthkpAabbPhantom::linearCast");
    hkTimeFunctionHelper timeHelper;
    hkVector4 path;
    path.setSub4(input.m_to, toBeCast->getTransform().getTranslation());
    hkpLinearCastCollisionInput lCastColInput;
    lCastColInput.set(*m_world->getCollisionInput());
    lCastColInput.setPathAndTolerance(path, input.m_startPointTolerance);
    lCastColInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
    hkpCollisionDispatcher * dispatcher = m_world->getCollisionDispatcher();
    hkpCollisionFilter const * filter = m_world->getCollisionFilter();
#line 214
    HK_ASSERT2(0xdbc00001, dispatcher, "World's collision dispatcher is null.");
#line 215
    HK_ASSERT2(0xdbc00002, filter, "World's collision filter is null");
    int numCollidables = m_overlappingCollidables.getSize();
    for (int i = 0; i < numCollidables; ++i)
    {
        hkpCollidable * target = m_overlappingCollidables[i];
#line 221
        HK_ASSERT2(0xdbc00003, target, "An overlapping collidable is null.");
        const bool filterOk = filter->isCollisionEnabled(*toBeCast, *target);
        const bool isNotSame = (target != toBeCast);
        if (target->getShape() && filterOk && isNotSame)
        {
            hkpShapeType typeA = toBeCast->getShape()->getType();
            hkpShapeType typeB = target->getShape()->getType();
            hkpCollisionDispatcher::LinearCastFunc func = dispatcher->getLinearCastFunc(typeA, typeB);
            func(*toBeCast, *target, lCastColInput, collector, startCollector);
        }
    }
}

hkBool hkpAabbPhantom::isOverlappingCollidableAdded(hkpCollidable const * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    for (int i = 0; i < m_overlappingCollidables.getSize(); ++i)
    {
        if (m_overlappingCollidables[i] == collidable)
        {
            return true;
        }
    }
    return false;
}

void hkpAabbPhantom::addOverlappingCollidable(hkpCollidable * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpCollidableAccept accept = fireCollidableAdded(collidable);
    if (accept == HK_COLLIDABLE_ACCEPT)
    {
        m_overlappingCollidables.pushBack(collidable);
        m_orderDirty = true;
    }
}

void hkpAabbPhantom::removeOverlappingCollidable(hkpCollidable * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    int index = m_overlappingCollidables.indexOf(collidable);
    fireCollidableRemoved(collidable, index >= 0);
    if (index >= 0)
    {
        m_overlappingCollidables.removeAt(index);
        m_orderDirty = true;
    }
}

void hkpAabbPhantom::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    collector->addArray("OvrlpCollPtr", m_overlappingCollidables);
    hkpPhantom::calcContentStatistics(collector, &hkpPhantomClass);
}

void hkpAabbPhantom::deallocateInternalArrays()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (m_overlappingCollidables.getSize() == 0)
    {
        m_overlappingCollidables.clearAndDeallocate();
    }
    else
    {
#line 305
        HK_WARN(0x234f224e, "Phantom at address " << this << " has non-zero m_overlappingCollidables array.\nPlease call in-place destructor to deallocate.\n");
    }
    hkpPhantom::deallocateInternalArrays();
}

void hkpAabbPhantom::ensureDeterministicOrder()
{
    if (m_orderDirty)
    {
        hkAlgorithm::quickSort(m_overlappingCollidables.begin(), m_overlappingCollidables.getSize(), OrderByUid());
        m_orderDirty = false;
    }
}
