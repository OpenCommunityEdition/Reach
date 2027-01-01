/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkpdynamics\hkpPhantom.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpdynamics/hkpEntityClass.h"
#include "havok/hkpdynamics/hkpKdTreeWorldManager.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Phantom\\hkpPhantom.cpp"

void hkpPhantom::removeNullOverlapListeners()
{
    for (int i = m_overlapListeners.getSize() - 1; i >= 0; --i)
    {
        if (!m_overlapListeners[i])
        {
            m_overlapListeners.removeAtAndCopy(i);
        }
    }
}

void hkpPhantom::removeNullPhantomListeners()
{
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; --i)
    {
        if (!m_phantomListeners[i])
        {
            m_phantomListeners.removeAtAndCopy(i);
        }
    }
}

void hkpPhantom::firePhantomDeleted()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; --i)
    {
        if (m_phantomListeners[i])
        {
            m_phantomListeners[i]->phantomDeletedCallback(this);
        }
    }
}

void hkpPhantom::firePhantomRemoved()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; --i)
    {
        if (m_phantomListeners[i])
        {
            m_phantomListeners[i]->phantomRemovedCallback(this);
        }
    }
    removeNullPhantomListeners();
}

void hkpPhantom::firePhantomAdded()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; --i)
    {
        if (m_phantomListeners[i])
        {
            m_phantomListeners[i]->phantomAddedCallback(this);
        }
    }
    removeNullPhantomListeners();
}

void hkpPhantom::firePhantomShapeSet()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; --i)
    {
        if (m_phantomListeners[i])
        {
            m_phantomListeners[i]->phantomShapeSetCallback(this);
        }
    }
    removeNullPhantomListeners();
}

void hkpBroadPhase::lock()
{
    if (m_criticalSection)
    {
        lockImplementation();
    }
    else
    {
        markForWrite();
    }
}

void hkpBroadPhase::unlock()
{
    if (m_criticalSection)
    {
        unlockImplementation();
    }
    else
    {
        unmarkForWrite();
    }
}

hkWorldOperation::UpdatePhantomBP::UpdatePhantomBP()
    : BaseOperation(static_cast<Type>(17))
{
}

void hkpPhantom::updateBroadPhase(hkAabb const & aabb)
{
    if (m_world)
    {
        if (m_world->areCriticalOperationsLockedForPhantoms())
        {
            hkWorldOperation::UpdatePhantomBP operation;
            operation.m_phantom = this;
            operation.m_aabb = &aabb;
            m_world->queueOperation(operation);
            return;
        }
        if (m_world)
        {
            m_world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
        }
        m_world->lockCriticalOperations();
        hkLocalArray<hkpBroadPhaseHandlePair> newPairs(m_world->m_broadPhaseUpdateSize);
        hkLocalArray<hkpBroadPhaseHandlePair> deletedPairs(m_world->m_broadPhaseUpdateSize);
        hkpBroadPhaseHandle * handle = m_collidable.getBroadPhaseHandle();
        m_world->getBroadPhase()->lock();
        m_world->getBroadPhase()->updateAabbs(&handle, &aabb, 1, newPairs, deletedPairs);
        if (newPairs.getSize() || deletedPairs.getSize())
        {
            hkpTypedBroadPhaseDispatcher::removeDuplicates(newPairs, deletedPairs);
            m_world->m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(deletedPairs.begin()), deletedPairs.getSize());
            m_world->m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(newPairs.begin()), newPairs.getSize(), m_world->getCollisionFilter());
            removeNullOverlapListeners();
        }
        m_world->getBroadPhase()->unlock();
        setBoundingVolumeData(aabb);
        if (m_world->m_kdTreeManager)
        {
            m_world->m_kdTreeManager->setUpToDate(false);
        }
        m_world->unlockAndAttemptToExecutePendingOperations();
    }
}

void hkpPhantom::setBoundingVolumeData(hkAabb const & aabb)
{
#line 173
    HK_ASSERT2(0x7f7a2b8a, (((hkUlong)&getCollidableRw()->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
    hkAabbUint32 * aabbOut = reinterpret_cast<hkAabbUint32 *>(&getCollidableRw()->m_boundingVolumeData);
    hkpCollisionInput const * input = m_world->getCollisionInput();
    hkVector4Util::convertAabbToUint32(aabb, input->m_aabb32Info.m_bitOffsetLow,
        input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, *aabbOut);
    hkVector4Util::compressExpandedAabbUint32(*aabbOut, *aabbOut);
}

void hkpPhantom::addPhantomListener(hkpPhantomListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 185
    HK_ASSERT2(0x782c270a, m_phantomListeners.indexOf( el ) < 0, "You cannot add a listener twice to a phantom");
    m_phantomListeners.pushBack(el);
}

void hkpPhantom::removePhantomListener(hkpPhantomListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    int i = m_phantomListeners.indexOf(el);
#line 193
    HK_ASSERT2(0x5b2f9aa5, i>=0, "Tried to remove a listener which was never added");
    m_phantomListeners.removeAtAndCopy(i);
}

void hkpPhantom::addPhantomOverlapListener(hkpPhantomOverlapListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
#line 201
    HK_ASSERT2(0x5d027d23, m_overlapListeners.indexOf( el ) < 0, "You cannot add a listener twice to a phantom");
    m_overlapListeners.pushBack(el);
}

void hkpPhantom::removePhantomOverlapListener(hkpPhantomOverlapListener * el)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    int i = m_overlapListeners.indexOf(el);
#line 209
    HK_ASSERT2(0x5478016a, i>=0, "Tried to remove a listener which was never added");
    m_overlapListeners.removeAtAndCopy(i);
}

hkpPhantom::~hkpPhantom()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    firePhantomDeleted();
}

void hkpPhantom::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    hkpWorldObject::calcContentStatistics(collector, &hkpWorldObjectClass);
    collector->addArray("OvrlapLisPtr", m_overlapListeners);
    collector->addArray("PhantmLisPtr", m_phantomListeners);
}

void hkpPhantom::deallocateInternalArrays()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (m_overlapListeners.getSize() == 0)
    {
        m_overlapListeners.clearAndDeallocate();
    }
    else
    {
#line 242
        HK_WARN(0x234f224e, "Phantom at address " << this << " has non-zero m_overlapListeners array.\nPlease call in-place destructor to deallocate.\n");
    }
    if (m_phantomListeners.getSize() == 0)
    {
        m_phantomListeners.clearAndDeallocate();
    }
    else
    {
#line 252
        HK_WARN(0x234f224f, "Phantom at address " << this << " has non-zero m_phantomListeners array.\nPlease call in-place destructor to deallocate.\n");
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/hkVector4Util.inl"

void hkVector4Util::compressExpandedAabbUint32(hkAabbUint32 const & expanded, hkAabbUint32 & result)
{
    int dxMin, dxMax;
    {
        dxMin = result.m_min[0] - expanded.m_min[0];
        int dyMin = result.m_min[1] - expanded.m_min[1];
        int dzMin = result.m_min[2] - expanded.m_min[2];
        dxMax = expanded.m_max[0] - result.m_max[0];
        int dyMax = expanded.m_max[1] - result.m_max[1];
        int dzMax = expanded.m_max[2] - result.m_max[2];
        int m = (dxMin | dyMin) | (dzMin | dxMax) | (dyMax | dzMax);
#line 461
        HK_ASSERT2(0xf0ed3454, m >= 0, "Your expanded Aabb is smaller than the unexpanded AABB");
        int shift = 0;
        while (m >= 2048)
        {
            shift += 4;
            m = static_cast<unsigned int>(m) >> 4;
        }
        while (m >= 256)
        {
            ++shift;
            m = static_cast<unsigned int>(m) >> 1;
        }
        result.m_expansionShift = static_cast<hkUint8>(shift);
        result.m_expansionMin[0] = static_cast<hkUint8>(dxMin >> shift);
        result.m_expansionMin[1] = static_cast<hkUint8>(dyMin >> shift);
        result.m_expansionMin[2] = static_cast<hkUint8>(dzMin >> shift);
        result.m_expansionMax[0] = static_cast<hkUint8>(dxMax >> shift);
        result.m_expansionMax[1] = static_cast<hkUint8>(dyMax >> shift);
        result.m_expansionMax[2] = static_cast<hkUint8>(dzMax >> shift);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: void hkpPhantom::removeNullOverlapListeners(void);
// protected: void hkpPhantom::removeNullPhantomListeners(void);
// protected: void hkpPhantom::firePhantomDeleted(void);
// public: void hkpPhantom::firePhantomRemoved(void);
// public: void hkpPhantom::firePhantomAdded(void);
// public: void hkpPhantom::firePhantomShapeSet(void);
// public: void hkpPhantom::updateBroadPhase(class hkAabb const &);
// public: void hkpPhantom::setBoundingVolumeData(class hkAabb const &);
// public: void hkpPhantom::addPhantomListener(class hkpPhantomListener *);
// public: void hkpPhantom::removePhantomListener(class hkpPhantomListener *);
// public: void hkpPhantom::addPhantomOverlapListener(class hkpPhantomOverlapListener *);
// public: void hkpPhantom::removePhantomOverlapListener(class hkpPhantomOverlapListener *);
// public: virtual hkpPhantom::~hkpPhantom(void);
// public: virtual void hkpPhantom::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual void hkpPhantom::deallocateInternalArrays(void);
// public: void hkpBroadPhase::lock(void);
// public: void hkpBroadPhase::unlock(void);
// public: hkWorldOperation::UpdatePhantomBP::UpdatePhantomBP(void);
// void hkVector4Util::compressExpandedAabbUint32(struct hkAabbUint32const &, struct hkAabbUint32&);
// public: void hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::pushBack(class hkpPhantomOverlapListener *const &);
// public: void hkArrayBase<class hkpPhantomOverlapListener *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkpPhantomOverlapListener *>::removeAtAndCopy(int);
// public: int hkArrayBase<class hkpPhantomOverlapListener *>::indexOf(class hkpPhantomOverlapListener *const &, int, int) const;
// public: void hkArrayBase<class hkpPhantomOverlapListener *>::_pushBack(class hkMemoryAllocator &, class hkpPhantomOverlapListener *const &);
// public: hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::~hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpPhantomOverlapListener *>::~hkArrayBase<class hkpPhantomOverlapListener *>(void);
// public: void hkArrayBase<class hkpPhantomListener *>::removeAtAndCopy(int);
// public: void hkStatisticsCollector::addArray<class hkpPhantomOverlapListener *>(char const *, class hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator> const &);
// public: void hkArrayBase<class hkpPhantomOverlapListener *>::clear(void);
// public: class hkpPhantomOverlapListener *const * hkArrayBase<class hkpPhantomOverlapListener *>::begin(void) const;
// public: static void hkArrayUtil::destruct<class hkpPhantomOverlapListener *>(class hkpPhantomOverlapListener **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<class hkpPhantomOverlapListener *>(class hkpPhantomOverlapListener **, int, class hkpPhantomOverlapListener *const &, struct hkTraitBool<1>);

//protected: void hkpPhantom::removeNullOverlapListeners(void)
//{
//    mangled_ppc("?removeNullOverlapListeners@hkpPhantom@@IAAXXZ");
//};

//protected: void hkpPhantom::removeNullPhantomListeners(void)
//{
//    mangled_ppc("?removeNullPhantomListeners@hkpPhantom@@IAAXXZ");
//};

//protected: void hkpPhantom::firePhantomDeleted(void)
//{
//    mangled_ppc("?firePhantomDeleted@hkpPhantom@@IAAXXZ");
//};

//public: void hkpPhantom::firePhantomRemoved(void)
//{
//    mangled_ppc("?firePhantomRemoved@hkpPhantom@@QAAXXZ");
//};

//public: void hkpPhantom::firePhantomAdded(void)
//{
//    mangled_ppc("?firePhantomAdded@hkpPhantom@@QAAXXZ");
//};

//public: void hkpPhantom::firePhantomShapeSet(void)
//{
//    mangled_ppc("?firePhantomShapeSet@hkpPhantom@@QAAXXZ");
//};

//public: void hkpPhantom::updateBroadPhase(class hkAabb const &)
//{
//    mangled_ppc("?updateBroadPhase@hkpPhantom@@QAAXABVhkAabb@@@Z");
//};

//public: void hkpPhantom::setBoundingVolumeData(class hkAabb const &)
//{
//    mangled_ppc("?setBoundingVolumeData@hkpPhantom@@QAAXABVhkAabb@@@Z");
//};

//public: void hkpPhantom::addPhantomListener(class hkpPhantomListener *)
//{
//    mangled_ppc("?addPhantomListener@hkpPhantom@@QAAXPAVhkpPhantomListener@@@Z");
//};

//public: void hkpPhantom::removePhantomListener(class hkpPhantomListener *)
//{
//    mangled_ppc("?removePhantomListener@hkpPhantom@@QAAXPAVhkpPhantomListener@@@Z");
//};

//public: void hkpPhantom::addPhantomOverlapListener(class hkpPhantomOverlapListener *)
//{
//    mangled_ppc("?addPhantomOverlapListener@hkpPhantom@@QAAXPAVhkpPhantomOverlapListener@@@Z");
//};

//public: void hkpPhantom::removePhantomOverlapListener(class hkpPhantomOverlapListener *)
//{
//    mangled_ppc("?removePhantomOverlapListener@hkpPhantom@@QAAXPAVhkpPhantomOverlapListener@@@Z");
//};

//public: virtual hkpPhantom::~hkpPhantom(void)
//{
//    mangled_ppc("??1hkpPhantom@@UAA@XZ");
//};

//public: virtual void hkpPhantom::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpPhantom@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual void hkpPhantom::deallocateInternalArrays(void)
//{
//    mangled_ppc("?deallocateInternalArrays@hkpPhantom@@UAAXXZ");
//};

//public: void hkpBroadPhase::lock(void)
//{
//    mangled_ppc("?lock@hkpBroadPhase@@QAAXXZ");
//};

//public: void hkpBroadPhase::unlock(void)
//{
//    mangled_ppc("?unlock@hkpBroadPhase@@QAAXXZ");
//};

//public: hkWorldOperation::UpdatePhantomBP::UpdatePhantomBP(void)
//{
//    mangled_ppc("??0UpdatePhantomBP@hkWorldOperation@@QAA@XZ");
//};

//void hkVector4Util::compressExpandedAabbUint32(struct hkAabbUint32const &, struct hkAabbUint32&)
//{
//    mangled_ppc("?compressExpandedAabbUint32@hkVector4Util@@YAXABUhkAabbUint32@@AAU2@@Z");
//};

//public: void hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkpPhantomOverlapListener@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::pushBack(class hkpPhantomOverlapListener *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAVhkpPhantomOverlapListener@@UhkContainerHeapAllocator@@@@QAAXABQAVhkpPhantomOverlapListener@@@Z");
//};

//public: void hkArrayBase<class hkpPhantomOverlapListener *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkpPhantomOverlapListener *>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QAAXH@Z");
//};

//public: int hkArrayBase<class hkpPhantomOverlapListener *>::indexOf(class hkpPhantomOverlapListener *const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QBAHABQAVhkpPhantomOverlapListener@@HH@Z");
//};

//public: void hkArrayBase<class hkpPhantomOverlapListener *>::_pushBack(class hkMemoryAllocator &, class hkpPhantomOverlapListener *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QAAXAAVhkMemoryAllocator@@ABQAVhkpPhantomOverlapListener@@@Z");
//};

//public: hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>::~hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkpPhantomOverlapListener@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpPhantomOverlapListener *>::~hkArrayBase<class hkpPhantomOverlapListener *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QAA@XZ");
//};

//public: void hkArrayBase<class hkpPhantomListener *>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@PAVhkpPhantomListener@@@@QAAXH@Z");
//};

//public: void hkStatisticsCollector::addArray<class hkpPhantomOverlapListener *>(char const *, class hkArray<class hkpPhantomOverlapListener *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@PAVhkpPhantomOverlapListener@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@PAVhkpPhantomOverlapListener@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkArrayBase<class hkpPhantomOverlapListener *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QAAXXZ");
//};

//public: class hkpPhantomOverlapListener *const * hkArrayBase<class hkpPhantomOverlapListener *>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAVhkpPhantomOverlapListener@@@@QBAPBQAVhkpPhantomOverlapListener@@XZ");
//};

//public: static void hkArrayUtil::destruct<class hkpPhantomOverlapListener *>(class hkpPhantomOverlapListener **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkpPhantomOverlapListener@@@hkArrayUtil@@SAXPAPAVhkpPhantomOverlapListener@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<class hkpPhantomOverlapListener *>(class hkpPhantomOverlapListener **, int, class hkpPhantomOverlapListener *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAVhkpPhantomOverlapListener@@@hkArrayUtil@@SAXPAPAVhkpPhantomOverlapListener@@HABQAV1@U?$hkTraitBool@$00@@@Z");
//};

