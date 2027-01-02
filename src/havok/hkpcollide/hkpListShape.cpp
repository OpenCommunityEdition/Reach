/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpListShape.h"

#include "havok/hkbase/hkBitField.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Compound\\Collection\\List\\hkpListShape.cpp"

hkpListShape::hkpListShape(hkpShape const * const * shapes, int numShapes, ReferencePolicy policy)
    : hkpShapeCollection(HK_SHAPE_LIST, COLLECTION_LIST)
{
    m_childInfo.reserve(4);
    setShapes(shapes, numShapes, HK_NULL, policy);
    for (int i = 0; i < 8; ++i)
    {
        m_enabledChildren[i] = 0xffffffff;
    }
    m_numDisabledChildren = 0;
    m_flags = ALL_FLAGS_CLEAR;
}

hkpListShape::hkpListShape(hkFinishLoadedObjectFlag flag)
    : hkpShapeCollection(flag), m_childInfo(flag)
{
    if (flag.m_finishing)
    {
        m_type = HK_SHAPE_LIST;
        m_collectionType = COLLECTION_LIST;
    }
}

hkpListShape::~hkpListShape()
{
    for (int i = 0; i < m_childInfo.getSize(); ++i)
    {
        m_childInfo[i].m_shape->removeReference();
    }
}

void hkpListShape::setShapes(hkpShape const * const * shapes, int numShapes, unsigned int const * filterInfo, ReferencePolicy policy)
{
#line 121
    HK_ASSERT2(0x282822c7, m_childInfo.getSize()==0, "You can only call setShapes once during construction.");
    HK_ASSERT2(0x221e5b17, numShapes, "You cannot create a hkpListShape with no child shapes");
    m_childInfo.setSize(numShapes);
    for (int i = 0; i < numShapes; ++i)
    {
        if (shapes[i])
        {
            m_childInfo[i].m_shape = shapes[i];
            m_childInfo[i].m_collisionFilterInfo = filterInfo ? filterInfo[i] : 0;
            m_childInfo[i].m_numChildShapes = numShapes;
            m_childInfo[i].m_shapeSize = 0;
        }
    }
    if (policy == REFERENCE_POLICY_INCREMENT)
    {
        hkReferencedObject::addReferences(&m_childInfo[0].m_shape, m_childInfo.getSize(), sizeof(ChildInfo));
    }
    recalcAabbExtents();
}

void hkpListShape::disableChild(hkpShapeKey index)
{
#line 147
    HK_ASSERT2(0xf0f34fe5, index < MAX_DISABLED_CHILDREN && int(index) < m_childInfo.getSize(), "You can only disable the first 256 children");
    int const bitMask = ~(1 << (index & 31));
    int const wordIndex = index >> 5;
    int const oldVal = m_enabledChildren[wordIndex];
    int const newVal = oldVal & bitMask;
    if (oldVal != newVal)
    {
        m_enabledChildren[wordIndex] = newVal;
        ++m_numDisabledChildren;
    }
}

void hkpListShape::enableChild(hkpShapeKey index)
{
#line 162
    HK_ASSERT2(0xf0f34fe6, index < MAX_DISABLED_CHILDREN && int(index) < m_childInfo.getSize(), "You can only disable the first 256 children");
    int const bitMask = 1 << (index & 31);
    int const wordIndex = index >> 5;
    int const oldVal = m_enabledChildren[wordIndex];
    int const newVal = oldVal | bitMask;
    if (oldVal != newVal)
    {
        m_enabledChildren[wordIndex] = newVal;
        --m_numDisabledChildren;
    }
}

void hkpListShape::setEnabledChildren(hkBitField const & enabledChildren)
{
#line 177
    HK_ASSERT2(0xf03465fe, enabledChildren.getSize() == m_childInfo.getSize(), "Your bitfield does not match the list shape");
    HK_ASSERT2(0xf03465fe, enabledChildren.getSize() <= 256, "Your bitfield is too large, you can only disable 256 children");
    for (int i = 0; i < enabledChildren.getNumWords(); ++i)
    {
        m_enabledChildren[i] = enabledChildren.getWord(i);
    }
    m_numDisabledChildren = static_cast<unsigned short>(m_childInfo.getSize() - hkBitField::countBits(enabledChildren.getWords(), enabledChildren.getNumWords()));
}

hkBool hkpListShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    hkpListShape const * list = this;
    HK_MONITOR_TIMER("TtrcList");
    output.changeLevel(1);
    hkpShapeKey hitKey = HK_INVALID_SHAPE_KEY;
    if (!input.m_rayShapeCollectionFilter)
    {
        for (int i = 0; i < list->m_childInfo.getSize(); ++i)
        {
            if (list->isChildEnabled(i))
            {
                hkpShape const * shape = list->m_childInfo[i].m_shape;
                if (shape->castRay(input, output))
                {
                    hitKey = i;
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < list->m_childInfo.getSize(); ++i)
        {
            if (list->isChildEnabled(i) &&
                input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *list, *list, i))
            {
                hkpShape const * shape = list->m_childInfo[i].m_shape;
                if (shape->castRay(input, output))
                {
                    hitKey = i;
                }
            }
        }
    }
    output.changeLevel(-1);
    if (hitKey != HK_INVALID_SHAPE_KEY)
    {
        output.setKey(hitKey);
    }
    HK_MONITOR_TIMER("Et");
    return hitKey != HK_INVALID_SHAPE_KEY;
}

void hkpListShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const
{
    hkpListShape const * list = this;
    HK_MONITOR_TIMER("TtrcList");
    if (!input.m_rayShapeCollectionFilter)
    {
        for (int i = 0; i < list->m_childInfo.getSize(); ++i)
        {
            if (list->isChildEnabled(i))
            {
                hkpShape const * shape = list->m_childInfo[i].m_shape;
                __declspec(align(16)) hkpCdBody child(&body);
                child.setShape(shape, i);
                shape->castRayWithCollector(input, child, collector);
            }
        }
    }
    else
    {
        for (int i = 0; i < list->m_childInfo.getSize(); ++i)
        {
            if (list->isChildEnabled(i) &&
                input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *list, *list, i))
            {
                hkpShape const * shape = list->m_childInfo[i].m_shape;
                __declspec(align(16)) hkpCdBody child(&body);
                child.setShape(shape, i);
                shape->castRayWithCollector(input, child, collector);
            }
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpListShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    hkpListShape const * list = this;
    if (list->m_aabbHalfExtents.compareLessThanEqual4(hkVector4::getZero()).allAreSet())
    {
        const_cast<hkpListShape *>(list)->recalcAabbExtents();
    }
    bounds.m_min.setAll(1.70141e+38f);
    bounds.m_max.setNeg4(bounds.m_min);
    {
        hkAabb child;
        for (int i = 0; i < list->m_childInfo.getSize(); ++i)
        {
            hkpShape const * shape = list->m_childInfo[i].m_shape;
            shape->getAabb(transform, tolerance, child);
            bounds.m_min.setMin4(bounds.m_min, child.m_min);
            bounds.m_max.setMax4(bounds.m_max, child.m_max);
        }
    }
}

void hkpListShape::recalcAabbExtents()
{
    hkAabb bounds;
    recalcAabbExtents(bounds);
}

void hkpListShape::recalcAabbExtents(hkAabb & bounds)
{
    m_childInfo[0].m_shape->getAabb(hkTransform::getIdentity(), 0.0f, bounds);
    hkAabb child;
    for (int i = 1; i < m_childInfo.getSize(); ++i)
    {
        m_childInfo[i].m_shape->getAabb(hkTransform::getIdentity(), 0.0f, child);
        bounds.m_min.setMin4(bounds.m_min, child.m_min);
        bounds.m_max.setMax4(bounds.m_max, child.m_max);
    }
    bounds.getCenter(m_aabbCenter);
    bounds.getHalfExtents(m_aabbHalfExtents);
}

hkpShape const * hkpListShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    hkpListShape const * list = this;
    return list->m_childInfo[key].m_shape;
}

unsigned int hkpListShape::getCollisionFilterInfo(hkpShapeKey key) const
{
    hkpListShape const * list = this;
    return list->m_childInfo[key].m_collisionFilterInfo;
}

void hkpListShape::setCollisionFilterInfo(hkpShapeKey key, unsigned int info)
{
    m_childInfo[key].m_collisionFilterInfo = info;
}

void hkpListShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("ChildPtrs", m_childInfo);
    for (int i = 0; i < m_childInfo.getSize(); ++i)
    {
        collector->addReferencedObject("Child", m_childInfo[i].m_shape, 0);
    }
    hkpShapeCollection::calcContentStatistics(collector, &hkpShapeCollectionClass);
}

int hkpListShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    if (input.m_useCollectionCollectionAgent && m_childInfo.getSize() > 252)
    {
#line 885
        HK_WARN(0x0f0345d7, "This ListShape has too many children to be processed on the SPU using the collection collection agent");
        return -1;
    }
    if (m_childInfo.getSize() >= 4095)
    {
#line 891
        HK_WARN(0x0f0345d1, "This ListShape has too many children to be processed on the SPU");
        return -1;
    }
    for (int i = 0; i < m_childInfo.getSize(); ++i)
    {
        const_cast<ChildInfo &>(m_childInfo[i]).m_shapeSize = m_childInfo[i].m_shape->calcSizeForSpu(input, 256);
        const_cast<ChildInfo &>(m_childInfo[i]).m_numChildShapes = m_childInfo.getSize();
        if (m_childInfo[i].m_shapeSize == -1)
        {
#line 902
            HK_WARN(0xdbc05911, "Listshape child " << i << " cannot be processed on SPU.");
            return -1;
        }
    }
    return sizeof(hkpListShape);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpListShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpListShape@@6BhkpShapeContainer@@@"
// const hkpListShape::`vftable'{for `hkpShape'}; // "??_7hkpListShape@@6BhkpShape@@@"
// const hkpListShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpListShape@@6BhkpShape@@@"
// hkpListShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpListShape@@8"
// hkpListShape::`RTTI Base Class Array'; // "??_R2hkpListShape@@8"
// hkpListShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpListShape@@8"
// const hkpListShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpListShape@@6BhkpShapeContainer@@@"
// class hkpListShape::`RTTI Type Descriptor'; // "??_R0?AVhkpListShape@@@8"

// public: hkpListShape::hkpListShape(class hkpShape const *const *, int, enum hkpShapeContainer::ReferencePolicy);
// public: hkpListShape::hkpListShape(class hkFinishLoadedObjectFlag);
// public: virtual hkpListShape::~hkpListShape(void);
// protected: void hkpListShape::setShapes(class hkpShape const *const *, int, unsigned int const *, enum hkpShapeContainer::ReferencePolicy);
// public: void hkpListShape::disableChild(unsigned int);
// public: void hkpListShape::enableChild(unsigned int);
// public: void hkpListShape::setEnabledChildren(class hkBitField const &);
// public: virtual class hkBool hkpListShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpListShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual void hkpListShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: void hkpListShape::recalcAabbExtents(void);
// public: void hkpListShape::recalcAabbExtents(class hkAabb &);
// public: virtual class hkpShape const * hkpListShape::getChildShape(unsigned int, char (&)[512]) const;
// public: virtual unsigned int hkpListShape::getCollisionFilterInfo(unsigned int) const;
// public: void hkpListShape::setCollisionFilterInfo(unsigned int, unsigned int);
// public: virtual void hkpListShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual int hkpListShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const;
// merged_83F9D4E0;
// public: int hkBitField::getNumWords(void) const;
// public: unsigned int hkBitField::getWord(int) const;
// public: unsigned int const * hkBitField::getWords(void) const;
// public: int hkBitField::getSize(void) const;
// public: int hkVector4Comparison::allAreSet(void) const;
// public: hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: void hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::reserve(int);
// public: void hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::setSize(int);
// public: hkArrayBase<struct hkpListShape::ChildInfo>::hkArrayBase<struct hkpListShape::ChildInfo>(class hkFinishLoadedObjectFlag);
// public: unsigned int const & hkArrayBase<unsigned int>::operator[](int) const;
// public: unsigned int const * hkArrayBase<unsigned int>::begin(void) const;
// public: hkArrayBase<struct hkpListShape::ChildInfo>::hkArrayBase<struct hkpListShape::ChildInfo>(void);
// public: void hkArrayBase<struct hkpListShape::ChildInfo>::_reserve(class hkMemoryAllocator &, int);
// public: void hkArrayBase<struct hkpListShape::ChildInfo>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::~hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpListShape::ChildInfo>::~hkArrayBase<struct hkpListShape::ChildInfo>(void);
// public: static void hkReferencedObject::addReferences<class hkpShape>(class hkpShape const *const *, int, int);
// public: void hkStatisticsCollector::addArray<struct hkpListShape::ChildInfo>(char const *, class hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator> const &);
// public: void hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkpListShape::ChildInfo>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpListShape::ChildInfo>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: struct hkpListShape::ChildInfo const * hkArrayBase<struct hkpListShape::ChildInfo>::begin(void) const;
// public: static void hkArrayUtil::destruct<struct hkpListShape::ChildInfo>(struct hkpListShape::ChildInfo *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkpListShape::ChildInfo>(struct hkpListShape::ChildInfo *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<struct hkpListShape::ChildInfo>::clear(void);
// [thunk]: public: virtual void * hkpListShape::`vector deleting destructor'(unsigned int);
// public: class hkReferencedObject const * hkpShape::iMustBeDerivedFromReferencedObject(void) const;

//public: hkpListShape::hkpListShape(class hkpShape const *const *, int, enum hkpShapeContainer::ReferencePolicy)
//{
//    mangled_ppc("??0hkpListShape@@QAA@PBQBVhkpShape@@HW4ReferencePolicy@hkpShapeContainer@@@Z");
//};

//public: hkpListShape::hkpListShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpListShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual hkpListShape::~hkpListShape(void)
//{
//    mangled_ppc("??1hkpListShape@@UAA@XZ");
//};

//protected: void hkpListShape::setShapes(class hkpShape const *const *, int, unsigned int const *, enum hkpShapeContainer::ReferencePolicy)
//{
//    mangled_ppc("?setShapes@hkpListShape@@IAAXPBQBVhkpShape@@HPBIW4ReferencePolicy@hkpShapeContainer@@@Z");
//};

//public: void hkpListShape::disableChild(unsigned int)
//{
//    mangled_ppc("?disableChild@hkpListShape@@QAAXI@Z");
//};

//public: void hkpListShape::enableChild(unsigned int)
//{
//    mangled_ppc("?enableChild@hkpListShape@@QAAXI@Z");
//};

//public: void hkpListShape::setEnabledChildren(class hkBitField const &)
//{
//    mangled_ppc("?setEnabledChildren@hkpListShape@@QAAXABVhkBitField@@@Z");
//};

//public: virtual class hkBool hkpListShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpListShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpListShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpListShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual void hkpListShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpListShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: void hkpListShape::recalcAabbExtents(void)
//{
//    mangled_ppc("?recalcAabbExtents@hkpListShape@@QAAXXZ");
//};

//public: void hkpListShape::recalcAabbExtents(class hkAabb &)
//{
//    mangled_ppc("?recalcAabbExtents@hkpListShape@@QAAXAAVhkAabb@@@Z");
//};

//public: virtual class hkpShape const * hkpListShape::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpListShape@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//public: virtual unsigned int hkpListShape::getCollisionFilterInfo(unsigned int) const
//{
//    mangled_ppc("?getCollisionFilterInfo@hkpListShape@@UBAII@Z");
//};

//public: void hkpListShape::setCollisionFilterInfo(unsigned int, unsigned int)
//{
//    mangled_ppc("?setCollisionFilterInfo@hkpListShape@@QAAXII@Z");
//};

//public: virtual void hkpListShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpListShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual int hkpListShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const
//{
//    mangled_ppc("?calcSizeForSpu@hkpListShape@@UBAHABUCalcSizeForSpuInput@hkpShape@@H@Z");
//};

//merged_83F9D4E0
//{
//    mangled_ppc("merged_83F9D4E0");
//};

//public: int hkBitField::getNumWords(void) const
//{
//    mangled_ppc("?getNumWords@hkBitField@@QBAHXZ");
//};

//public: unsigned int hkBitField::getWord(int) const
//{
//    mangled_ppc("?getWord@hkBitField@@QBAIH@Z");
//};

//public: unsigned int const * hkBitField::getWords(void) const
//{
//    mangled_ppc("?getWords@hkBitField@@QBAPBIXZ");
//};

//public: int hkBitField::getSize(void) const
//{
//    mangled_ppc("?getSize@hkBitField@@QBAHXZ");
//};

//public: int hkVector4Comparison::allAreSet(void) const
//{
//    mangled_ppc("?allAreSet@hkVector4Comparison@@QBAHXZ");
//};

//public: hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::reserve(int)
//{
//    mangled_ppc("?reserve@?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArrayBase<struct hkpListShape::ChildInfo>::hkArrayBase<struct hkpListShape::ChildInfo>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UChildInfo@hkpListShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: unsigned int const & hkArrayBase<unsigned int>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@I@@QBAABIH@Z");
//};

//public: unsigned int const * hkArrayBase<unsigned int>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@I@@QBAPBIXZ");
//};

//public: hkArrayBase<struct hkpListShape::ChildInfo>::hkArrayBase<struct hkpListShape::ChildInfo>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UChildInfo@hkpListShape@@@@QAA@XZ");
//};

//public: void hkArrayBase<struct hkpListShape::ChildInfo>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UChildInfo@hkpListShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void hkArrayBase<struct hkpListShape::ChildInfo>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UChildInfo@hkpListShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::~hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpListShape::ChildInfo>::~hkArrayBase<struct hkpListShape::ChildInfo>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UChildInfo@hkpListShape@@@@QAA@XZ");
//};

//public: static void hkReferencedObject::addReferences<class hkpShape>(class hkpShape const *const *, int, int)
//{
//    mangled_ppc("??$addReferences@VhkpShape@@@hkReferencedObject@@SAXPBQBVhkpShape@@HH@Z");
//};

//public: void hkStatisticsCollector::addArray<struct hkpListShape::ChildInfo>(char const *, class hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@UChildInfo@hkpListShape@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkArray<struct hkpListShape::ChildInfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UChildInfo@hkpListShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkpListShape::ChildInfo>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UChildInfo@hkpListShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpListShape::ChildInfo>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UChildInfo@hkpListShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: struct hkpListShape::ChildInfo const * hkArrayBase<struct hkpListShape::ChildInfo>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@UChildInfo@hkpListShape@@@@QBAPBUChildInfo@hkpListShape@@XZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpListShape::ChildInfo>(struct hkpListShape::ChildInfo *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UChildInfo@hkpListShape@@@hkArrayUtil@@SAXPAUChildInfo@hkpListShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkpListShape::ChildInfo>(struct hkpListShape::ChildInfo *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UChildInfo@hkpListShape@@@hkArrayUtil@@SAXPAUChildInfo@hkpListShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<struct hkpListShape::ChildInfo>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UChildInfo@hkpListShape@@@@QAAXXZ");
//};

//[thunk]: public: virtual void * hkpListShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpListShape@@WBA@AAPAXI@Z");
//};

//public: class hkReferencedObject const * hkpShape::iMustBeDerivedFromReferencedObject(void) const
//{
//    mangled_ppc("?iMustBeDerivedFromReferencedObject@hkpShape@@QBAPBVhkReferencedObject@@XZ");
//};

