#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

/* ---------- headers */

#include "havok\hkpdynamics\hkpCachingShapePhantom.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Phantom\\hkpCachingShapePhantom.cpp"

hkpCachingShapePhantom::hkpCachingShapePhantom(hkpShape const * shape, hkTransform const & transform, unsigned int filterInfo)
    : hkpShapePhantom(shape, transform), m_orderDirty(false)
{
    m_collidable.setCollisionFilterInfo(filterInfo);
}

hkpCachingShapePhantom::~hkpCachingShapePhantom()
{
    hkpConstraintOwner owner;
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        hkpCollisionDetail & detail = m_collisionDetails[i];
        detail.m_agent->cleanup(owner);
    }
    m_collisionDetails.clear();
}

hkpPhantom * hkpCachingShapePhantom::clone() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    hkpCollidable const * sourceCollidable = getCollidable();
    hkpCachingShapePhantom * newPhantom = new hkpCachingShapePhantom(sourceCollidable->getShape(),
        m_motionState.getTransform(), sourceCollidable->getCollisionFilterInfo());
    newPhantom->m_overlapListeners = m_overlapListeners;
    newPhantom->m_phantomListeners = m_phantomListeners;
    newPhantom->copyProperties(this);
    return newPhantom;
}

hkpPhantomType hkpCachingShapePhantom::getType() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    return HK_PHANTOM_CACHING_SHAPE;
}

void hkpCachingShapePhantom::setPositionAndLinearCast(hkVector4 const & position, hkpLinearCastInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 119
    HK_ASSERT2(0x14a410e1, m_world != HK_NULL, "hkpCachingShapePhantom has not been added to an hkpWorld.");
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
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        hkpCollisionDetail & detail = m_collisionDetails[i];
        detail.m_agent->linearCast(m_collidable, *detail.m_collidable, castInput, collector, startCollector);
    }
}

void hkpCachingShapePhantom::setTransformAndLinearCast(hkTransform const & transform, hkpLinearCastInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 170
    HK_ASSERT2(0x14a410e1, m_world != HK_NULL, "hkpCachingShapePhantom has not been added to an hkpWorld.");
    m_motionState.getTransform().setRotation(transform.getRotation());
    hkpCachingShapePhantom::setPositionAndLinearCast(transform.getTranslation(), input, collector, startCollector);
}

void hkpCachingShapePhantom::getClosestPoints(hkpCdPointCollector & collector, hkpCollisionInput const * input)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 180
    HK_ASSERT2(0x14a410e1, m_world != HK_NULL, "hkpCachingShapePhantom has not been added to an hkpWorld.");
    if (!input)
    {
        input = m_world->getCollisionInput();
    }
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        hkpCollisionDetail & detail = m_collisionDetails[i];
        detail.m_agent->getClosestPoints(m_collidable, *detail.m_collidable, *input, collector);
    }
}

void hkpCachingShapePhantom::getPenetrations(hkpCdBodyPairCollector & collector, hkpCollisionInput const * input)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 196
    HK_ASSERT2(0x14a410e1, m_world != HK_NULL, "hkpCachingShapePhantom has not been added to an hkpWorld.");
    if (m_orderDirty)
    {
#line 198
        HK_WARN_ONCE(0x5fe59c18, "Phantom queried for collidables without call to ensureDeterministicOrder(). The result is potentially nondeterministic.");
    }
    if (!input)
    {
        input = m_world->getCollisionInput();
    }
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        hkpCollisionDetail & detail = m_collisionDetails[i];
        detail.m_agent->getPenetrations(m_collidable, *detail.m_collidable, *input, collector);
        if (collector.getEarlyOut())
        {
            break;
        }
    }
}

hkBool hkpCachingShapePhantom::isOverlappingCollidableAdded(hkpCollidable const * collidable)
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

void hkpCachingShapePhantom::addOverlappingCollidable(hkpCollidable * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (collidable->getShape())
    {
        hkpCollidableAccept accept = fireCollidableAdded(collidable);
        if (accept == HK_COLLIDABLE_ACCEPT)
        {
            hkpCollisionDetail & detail = m_collisionDetails.expandOne();
            hkpProcessCollisionInput input(*getWorld()->getCollisionInput());
            input.m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(1);
            input.m_createPredictiveAgents = 0;
            detail.m_agent = input.m_dispatcher->getNewCollisionAgent(m_collidable, *collidable, input, HK_NULL);
            detail.m_collidable = collidable;
            m_orderDirty = true;
        }
    }
}

void hkpCachingShapePhantom::removeOverlappingCollidable(hkpCollidable * collidable)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpConstraintOwner owner;
    if (collidable->getShape())
    {
        for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
        {
            if (m_collisionDetails[i].m_collidable == collidable)
            {
                fireCollidableRemoved(collidable, true);
                hkpCollisionAgent * agent = m_collisionDetails[i].m_agent;
                if (agent)
                {
                    agent->cleanup(owner);
                }
                m_collisionDetails.removeAt(i);
                m_orderDirty = true;
                return;
            }
        }
        fireCollidableRemoved(collidable, false);
    }
}

void hkpCachingShapePhantom::updateShapeCollectionFilter()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 289
    HK_ASSERT2(0x14a410e1, m_world != HK_NULL, "hkpCachingShapePhantom has not been added to an hkpWorld.");
    hkpCollisionInput collisionInput = *getWorld()->getCollisionInput();
    hkpConstraintOwner constraintOwner;
    for (int i = 0; i < m_collisionDetails.getSize(); ++i)
    {
        m_collisionDetails[i].m_agent->updateShapeCollectionFilter(m_collidable,
            *m_collisionDetails[i].m_collidable, collisionInput, constraintOwner);
    }
}

void hkpCachingShapePhantom::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    hkpPhantom::calcContentStatistics(collector, &hkpPhantomClass);
    collector->addArray("AgentPtr", m_collisionDetails);
    collector->pushDir("agents");
    for (int i = 0; i < m_collisionDetails.getSize(); ++i)
    {
        collector->addReferencedObject(HK_NULL, m_collisionDetails[i].m_agent, 0);
    }
    collector->popDir();
}

void hkpCachingShapePhantom::deallocateInternalArrays()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (!m_collisionDetails.getSize())
    {
        m_collisionDetails.clearAndDeallocate();
    }
    else
    {
#line 328
        HK_WARN(0x234f224e, "Phantom at address " << this << " has non-zero m_collisionDetails array.\nPlease call in-place destructor to deallocate.\n");
    }
    hkpShapePhantom::deallocateInternalArrays();
}

void hkpCachingShapePhantom::ensureDeterministicOrder()
{
    if (m_orderDirty)
    {
        hkAlgorithm::quickSort(m_collisionDetails.begin(), m_collisionDetails.getSize(), OrderByUid());
        m_orderDirty = false;
    }
}

/* ---------- reverse engineering */

// const hkpConstraintOwner::`RTTI Complete Object Locator'; // "??_R4hkpConstraintOwner@@6B@"
// hkpConstraintOwner::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintOwner@@8"
// hkpConstraintOwner::`RTTI Base Class Array'; // "??_R2hkpConstraintOwner@@8"
// hkpConstraintOwner::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintOwner@@8"
// class hkpConstraintOwner::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintOwner@@@8"

// public: hkpCachingShapePhantom::hkpCachingShapePhantom(class hkpShape const *, class hkTransform const &, unsigned int);
// public: virtual hkpCachingShapePhantom::~hkpCachingShapePhantom(void);
// public: virtual class hkpPhantom * hkpCachingShapePhantom::clone(void) const;
// public: virtual enum hkpPhantomType hkpCachingShapePhantom::getType(void) const;
// public: virtual void hkpCachingShapePhantom::setPositionAndLinearCast(class hkVector4const &, struct hkpLinearCastInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: virtual void hkpCachingShapePhantom::setTransformAndLinearCast(class hkTransform const &, struct hkpLinearCastInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);
// public: virtual void hkpCachingShapePhantom::getClosestPoints(class hkpCdPointCollector &, struct hkpCollisionInput const *);
// public: virtual void hkpCachingShapePhantom::getPenetrations(class hkpCdBodyPairCollector &, struct hkpCollisionInput const *);
// public: virtual class hkBool hkpCachingShapePhantom::isOverlappingCollidableAdded(class hkpCollidable const *);
// public: virtual void hkpCachingShapePhantom::addOverlappingCollidable(class hkpCollidable *);
// public: virtual void hkpCachingShapePhantom::removeOverlappingCollidable(class hkpCollidable *);
// public: virtual void hkpCachingShapePhantom::updateShapeCollectionFilter(void);
// public: virtual void hkpCachingShapePhantom::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual void hkpCachingShapePhantom::deallocateInternalArrays(void);
// public: virtual void hkpCachingShapePhantom::ensureDeterministicOrder(void);
// public: hkpConstraintOwner::hkpConstraintOwner(void);
// public: virtual void hkpConstraintOwner::addConstraintToCriticalLockedIsland(class hkpConstraintInstance *);
// public: virtual void hkpConstraintOwner::removeConstraintFromCriticalLockedIsland(class hkpConstraintInstance *);
// public: virtual void hkpConstraintOwner::addCallbackRequest(class hkpConstraintInstance *, int);
// public: virtual void hkpConstraintOwner::checkAccessRw(void);
// public: virtual hkpConstraintOwner::~hkpConstraintOwner(void);
// merged_8467A2B8;
// public: static void hkpConstraintOwner::operator delete(void *);
// public: void hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: struct hkpCachingShapePhantom::hkpCollisionDetail & hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::expandOne(void);
// public: struct hkpCachingShapePhantom::hkpCollisionDetail const & hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::operator[](int) const;
// public: struct hkpCachingShapePhantom::hkpCollisionDetail & hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::operator[](int);
// public: int hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::getSize(void) const;
// public: void hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::clear(void);
// public: void hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::removeAt(int);
// public: struct hkpCachingShapePhantom::hkpCollisionDetail & hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::_expandOne(class hkMemoryAllocator &);
// public: struct hkpCachingShapePhantom::hkpCollisionDetail * hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::begin(void);
// public: hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::~hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::~hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>(void);
// public: void hkStatisticsCollector::addArray<struct hkpCachingShapePhantom::hkpCollisionDetail>(char const *, class hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator> const &);
// void hkAlgorithm::quickSort<struct hkpCachingShapePhantom::hkpCollisionDetail, class hkpCachingShapePhantom::OrderByUid>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, class hkpCachingShapePhantom::OrderByUid);
// public: int hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::getCapacity(void) const;
// public: struct hkpCachingShapePhantom::hkpCollisionDetail const * hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::begin(void) const;
// public: static void hkArrayUtil::destruct<struct hkpCachingShapePhantom::hkpCollisionDetail>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkpCachingShapePhantom::hkpCollisionDetail>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, struct hkTraitBool<0>);
// void hkAlgorithm::quickSortRecursive<struct hkpCachingShapePhantom::hkpCollisionDetail, class hkpCachingShapePhantom::OrderByUid>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, int, class hkpCachingShapePhantom::OrderByUid);
// public: class hkBool hkpCachingShapePhantom::OrderByUid::operator()(struct hkpCachingShapePhantom::hkpCollisionDetail const &, struct hkpCachingShapePhantom::hkpCollisionDetail const &);

//public: hkpCachingShapePhantom::hkpCachingShapePhantom(class hkpShape const *, class hkTransform const &, unsigned int)
//{
//    mangled_ppc("??0hkpCachingShapePhantom@@QAA@PBVhkpShape@@ABVhkTransform@@I@Z");
//};

//public: virtual hkpCachingShapePhantom::~hkpCachingShapePhantom(void)
//{
//    mangled_ppc("??1hkpCachingShapePhantom@@UAA@XZ");
//};

//public: virtual class hkpPhantom * hkpCachingShapePhantom::clone(void) const
//{
//    mangled_ppc("?clone@hkpCachingShapePhantom@@UBAPAVhkpPhantom@@XZ");
//};

//public: virtual enum hkpPhantomType hkpCachingShapePhantom::getType(void) const
//{
//    mangled_ppc("?getType@hkpCachingShapePhantom@@UBA?AW4hkpPhantomType@@XZ");
//};

//public: virtual void hkpCachingShapePhantom::setPositionAndLinearCast(class hkVector4const &, struct hkpLinearCastInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?setPositionAndLinearCast@hkpCachingShapePhantom@@UAAXABVhkVector4@@ABUhkpLinearCastInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

//public: virtual void hkpCachingShapePhantom::setTransformAndLinearCast(class hkTransform const &, struct hkpLinearCastInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?setTransformAndLinearCast@hkpCachingShapePhantom@@UAAXABVhkTransform@@ABUhkpLinearCastInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

//public: virtual void hkpCachingShapePhantom::getClosestPoints(class hkpCdPointCollector &, struct hkpCollisionInput const *)
//{
//    mangled_ppc("?getClosestPoints@hkpCachingShapePhantom@@UAAXAAVhkpCdPointCollector@@PBUhkpCollisionInput@@@Z");
//};

//public: virtual void hkpCachingShapePhantom::getPenetrations(class hkpCdBodyPairCollector &, struct hkpCollisionInput const *)
//{
//    mangled_ppc("?getPenetrations@hkpCachingShapePhantom@@UAAXAAVhkpCdBodyPairCollector@@PBUhkpCollisionInput@@@Z");
//};

//public: virtual class hkBool hkpCachingShapePhantom::isOverlappingCollidableAdded(class hkpCollidable const *)
//{
//    mangled_ppc("?isOverlappingCollidableAdded@hkpCachingShapePhantom@@UAA?AVhkBool@@PBVhkpCollidable@@@Z");
//};

//public: virtual void hkpCachingShapePhantom::addOverlappingCollidable(class hkpCollidable *)
//{
//    mangled_ppc("?addOverlappingCollidable@hkpCachingShapePhantom@@UAAXPAVhkpCollidable@@@Z");
//};

//public: virtual void hkpCachingShapePhantom::removeOverlappingCollidable(class hkpCollidable *)
//{
//    mangled_ppc("?removeOverlappingCollidable@hkpCachingShapePhantom@@UAAXPAVhkpCollidable@@@Z");
//};

//public: virtual void hkpCachingShapePhantom::updateShapeCollectionFilter(void)
//{
//    mangled_ppc("?updateShapeCollectionFilter@hkpCachingShapePhantom@@UAAXXZ");
//};

//public: virtual void hkpCachingShapePhantom::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpCachingShapePhantom@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual void hkpCachingShapePhantom::deallocateInternalArrays(void)
//{
//    mangled_ppc("?deallocateInternalArrays@hkpCachingShapePhantom@@UAAXXZ");
//};

//public: virtual void hkpCachingShapePhantom::ensureDeterministicOrder(void)
//{
//    mangled_ppc("?ensureDeterministicOrder@hkpCachingShapePhantom@@UAAXXZ");
//};

//public: hkpConstraintOwner::hkpConstraintOwner(void)
//{
//    mangled_ppc("??0hkpConstraintOwner@@QAA@XZ");
//};

//public: virtual void hkpConstraintOwner::addConstraintToCriticalLockedIsland(class hkpConstraintInstance *)
//{
//    mangled_ppc("?addConstraintToCriticalLockedIsland@hkpConstraintOwner@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//public: virtual void hkpConstraintOwner::removeConstraintFromCriticalLockedIsland(class hkpConstraintInstance *)
//{
//    mangled_ppc("?removeConstraintFromCriticalLockedIsland@hkpConstraintOwner@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//public: virtual void hkpConstraintOwner::addCallbackRequest(class hkpConstraintInstance *, int)
//{
//    mangled_ppc("?addCallbackRequest@hkpConstraintOwner@@UAAXPAVhkpConstraintInstance@@H@Z");
//};

//public: virtual void hkpConstraintOwner::checkAccessRw(void)
//{
//    mangled_ppc("?checkAccessRw@hkpConstraintOwner@@UAAXXZ");
//};

//public: virtual hkpConstraintOwner::~hkpConstraintOwner(void)
//{
//    mangled_ppc("??1hkpConstraintOwner@@UAA@XZ");
//};

//merged_8467A2B8
//{
//    mangled_ppc("merged_8467A2B8");
//};

//public: static void hkpConstraintOwner::operator delete(void *)
//{
//    mangled_ppc("??3hkpConstraintOwner@@SAXPAX@Z");
//};

//public: void hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkpCollisionDetail@hkpCachingShapePhantom@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: struct hkpCachingShapePhantom::hkpCollisionDetail & hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UhkpCollisionDetail@hkpCachingShapePhantom@@UhkContainerHeapAllocator@@@@QAAAAUhkpCollisionDetail@hkpCachingShapePhantom@@XZ");
//};

//public: struct hkpCachingShapePhantom::hkpCollisionDetail const & hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QBAABUhkpCollisionDetail@hkpCachingShapePhantom@@H@Z");
//};

//public: struct hkpCachingShapePhantom::hkpCollisionDetail & hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAAAAUhkpCollisionDetail@hkpCachingShapePhantom@@H@Z");
//};

//public: int hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAAXH@Z");
//};

//public: struct hkpCachingShapePhantom::hkpCollisionDetail & hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAAAAUhkpCollisionDetail@hkpCachingShapePhantom@@AAVhkMemoryAllocator@@@Z");
//};

//public: struct hkpCachingShapePhantom::hkpCollisionDetail * hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAAPAUhkpCollisionDetail@hkpCachingShapePhantom@@XZ");
//};

//public: hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>::~hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkpCollisionDetail@hkpCachingShapePhantom@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::~hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QAA@XZ");
//};

//public: void hkStatisticsCollector::addArray<struct hkpCachingShapePhantom::hkpCollisionDetail>(char const *, class hkArray<struct hkpCachingShapePhantom::hkpCollisionDetail, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@UhkpCollisionDetail@hkpCachingShapePhantom@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@UhkpCollisionDetail@hkpCachingShapePhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

//void hkAlgorithm::quickSort<struct hkpCachingShapePhantom::hkpCollisionDetail, class hkpCachingShapePhantom::OrderByUid>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, class hkpCachingShapePhantom::OrderByUid)
//{
//    mangled_ppc("??$quickSort@UhkpCollisionDetail@hkpCachingShapePhantom@@VOrderByUid@2@@hkAlgorithm@@YAXPAUhkpCollisionDetail@hkpCachingShapePhantom@@HVOrderByUid@2@@Z");
//};

//public: int hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QBAHXZ");
//};

//public: struct hkpCachingShapePhantom::hkpCollisionDetail const * hkArrayBase<struct hkpCachingShapePhantom::hkpCollisionDetail>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@UhkpCollisionDetail@hkpCachingShapePhantom@@@@QBAPBUhkpCollisionDetail@hkpCachingShapePhantom@@XZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpCachingShapePhantom::hkpCollisionDetail>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkpCollisionDetail@hkpCachingShapePhantom@@@hkArrayUtil@@SAXPAUhkpCollisionDetail@hkpCachingShapePhantom@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkpCachingShapePhantom::hkpCollisionDetail>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UhkpCollisionDetail@hkpCachingShapePhantom@@@hkArrayUtil@@SAXPAUhkpCollisionDetail@hkpCachingShapePhantom@@HU?$hkTraitBool@$0A@@@@Z");
//};

//void hkAlgorithm::quickSortRecursive<struct hkpCachingShapePhantom::hkpCollisionDetail, class hkpCachingShapePhantom::OrderByUid>(struct hkpCachingShapePhantom::hkpCollisionDetail *, int, int, class hkpCachingShapePhantom::OrderByUid)
//{
//    mangled_ppc("??$quickSortRecursive@UhkpCollisionDetail@hkpCachingShapePhantom@@VOrderByUid@2@@hkAlgorithm@@YAXPAUhkpCollisionDetail@hkpCachingShapePhantom@@HHVOrderByUid@2@@Z");
//};

//public: class hkBool hkpCachingShapePhantom::OrderByUid::operator()(struct hkpCachingShapePhantom::hkpCollisionDetail const &, struct hkpCachingShapePhantom::hkpCollisionDetail const &)
//{
//    mangled_ppc("??ROrderByUid@hkpCachingShapePhantom@@QAA?AVhkBool@@ABUhkpCollisionDetail@1@0@Z");
//};

