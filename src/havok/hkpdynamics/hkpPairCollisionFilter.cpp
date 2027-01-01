/* ---------- headers */

#include "havok\hkpdynamics\hkpPairCollisionFilter.h"

#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\Filter\\Pair\\hkpPairCollisionFilter.cpp"
#define HK_ACCESS_CHECK_WORLD(world, access) \
    do { if (world) { (world)->m_multiThreadCheck.accessCheck(access); } } while (0)

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPairCollisionFilter::hkpPairCollisionFilter(hkpCollisionFilter const * childFilter)
    : m_childFilter(childFilter)
{
    m_type = HK_FILTER_PAIR;
    if (m_childFilter)
    {
        m_childFilter->addReference();
    }
}

hkpPairCollisionFilter::~hkpPairCollisionFilter()
{
    if (m_childFilter)
    {
        m_childFilter->removeReference();
    }
}

hkBool hkpPairCollisionFilter::isCollisionEnabled(hkpEntity const * entityA, hkpEntity const * entityB) const
{
    if (!entityA || !entityB)
    {
        return true;
    }

    PairKey key;
    calcKey(entityA, entityB, key);
    if (m_disabledPairs.hasKey(key))
    {
        return false;
    }
    else
    {
        return true;
    }
}

hkBool hkpPairCollisionFilter::isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const
{
    if (m_childFilter && !m_childFilter->isCollisionEnabled(a, b))
    {
        return false;
    }

    hkpRigidBody * bodyA = hkGetRigidBody(&a);
    hkpRigidBody * bodyB = hkGetRigidBody(&b);
    return isCollisionEnabled(bodyA, bodyB);
}

hkBool hkpPairCollisionFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const
{
    return !m_childFilter || m_childFilter->isCollisionEnabled(input, a, b, containerB, keyB);
}

hkBool hkpPairCollisionFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const
{
    return !m_childFilter || m_childFilter->isCollisionEnabled(input, a, b, containerA, containerB, keyA, keyB);
}

hkBool hkpPairCollisionFilter::isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const
{
    return !m_childFilter || m_childFilter->isCollisionEnabled(input, shape, container, key);
}

hkBool hkpPairCollisionFilter::isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const
{
    return !m_childFilter || m_childFilter->isCollisionEnabled(input, collidable);
}

int hkpPairCollisionFilter::enableCollisionsBetween(hkpEntity const * entityA, hkpEntity const * entityB)
{
#line 96
    HK_ASSERT2(0xaf25142e, entityA && entityB, "You cannot pass in HK_NULL for an entity.");
    if (entityA->getWorld())
    {
        HK_ACCESS_CHECK_WORLD(entityA->getWorld(), hkMultiThreadCheck::HK_ACCESS_RW);
    }

    PairKey key;
    calcKey(entityA, entityB, key);
    unsigned __int64 count = m_disabledPairs.getWithDefault(key, 0);
    if (!count)
    {
        return 0;
    }
    --count;
    if (count > 0)
    {
        m_disabledPairs.insert(key, count);
    }
    else
    {
        m_disabledPairs.remove(key);
    }
    return static_cast<int>(count);
}

int hkpPairCollisionFilter::disableCollisionsBetween(hkpEntity const * entityA, hkpEntity const * entityB)
{
#line 127
    HK_ASSERT2(0xaf25142f, entityA && entityB, "You cannot pass in HK_NULL for an entity.");
    if (entityA->getWorld())
    {
        HK_ACCESS_CHECK_WORLD(entityA->getWorld(), hkMultiThreadCheck::HK_ACCESS_RW);
    }

    PairKey key;
    calcKey(entityA, entityB, key);
    unsigned __int64 count = m_disabledPairs.getWithDefault(key, 0);
    ++count;
    m_disabledPairs.insert(key, count);
    return static_cast<int>(count);
}

void hkpPairCollisionFilter::calcKey(hkpEntity const * entityA, hkpEntity const * entityB, PairKey & key) const
{
    PairKey a = reinterpret_cast<PairKey>(entityA);
    PairKey b = reinterpret_cast<PairKey>(entityB);
    if (a < b)
    {
        key = (a << 32) + b;
    }
    else
    {
        key = (b << 32) + a;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpPairCollisionFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpPairCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpPairCollisionFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpPairCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpPairCollisionFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpPairCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpPairCollisionFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpPairCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpPairCollisionFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpPairCollisionFilter@@6BhkReferencedObject@@@"
// const hkpPairCollisionFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpPairCollisionFilter@@6BhkReferencedObject@@@"
// const hkpPairCollisionFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpPairCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpPairCollisionFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpPairCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpPairCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpPairCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpPairCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpPairCollisionFilter@@6BhkpRayCollidableFilter@@@"

// public: hkpPairCollisionFilter::hkpPairCollisionFilter(class hkpCollisionFilter const *);
// public: virtual hkpPairCollisionFilter::~hkpPairCollisionFilter(void);
// public: class hkBool hkpPairCollisionFilter::isCollisionEnabled(class hkpEntity const *, class hkpEntity const *) const;
// public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const;
// public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const;
// public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const;
// public: int hkpPairCollisionFilter::enableCollisionsBetween(class hkpEntity const *, class hkpEntity const *);
// public: int hkpPairCollisionFilter::disableCollisionsBetween(class hkpEntity const *, class hkpEntity const *);
// merged_846C3F78;
// private: void hkpPairCollisionFilter::calcKey(class hkpEntity const *, class hkpEntity const *, unsigned __int64&) const;
// [thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int);

//public: hkpPairCollisionFilter::hkpPairCollisionFilter(class hkpCollisionFilter const *)
//{
//    mangled_ppc("??0hkpPairCollisionFilter@@QAA@PBVhkpCollisionFilter@@@Z");
//};

//public: virtual hkpPairCollisionFilter::~hkpPairCollisionFilter(void)
//{
//    mangled_ppc("??1hkpPairCollisionFilter@@UAA@XZ");
//};

//public: class hkBool hkpPairCollisionFilter::isCollisionEnabled(class hkpEntity const *, class hkpEntity const *) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpPairCollisionFilter@@QBA?AVhkBool@@PBVhkpEntity@@0@Z");
//};

//public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpPairCollisionFilter@@UBA?AVhkBool@@ABVhkpCollidable@@0@Z");
//};

//public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpPairCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpPairCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@2II@Z");
//};

//public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpPairCollisionFilter@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@ABVhkpShape@@ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpPairCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpPairCollisionFilter@@UBA?AVhkBool@@ABUhkpWorldRayCastInput@@ABVhkpCollidable@@@Z");
//};

//public: int hkpPairCollisionFilter::enableCollisionsBetween(class hkpEntity const *, class hkpEntity const *)
//{
//    mangled_ppc("?enableCollisionsBetween@hkpPairCollisionFilter@@QAAHPBVhkpEntity@@0@Z");
//};

//public: int hkpPairCollisionFilter::disableCollisionsBetween(class hkpEntity const *, class hkpEntity const *)
//{
//    mangled_ppc("?disableCollisionsBetween@hkpPairCollisionFilter@@QAAHPBVhkpEntity@@0@Z");
//};

//merged_846C3F78
//{
//    mangled_ppc("merged_846C3F78");
//};

//private: void hkpPairCollisionFilter::calcKey(class hkpEntity const *, class hkpEntity const *, unsigned __int64&) const
//{
//    mangled_ppc("?calcKey@hkpPairCollisionFilter@@ABAXPBVhkpEntity@@0AA_K@Z");
//};

//[thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPairCollisionFilter@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPairCollisionFilter@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPairCollisionFilter@@WBA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpPairCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPairCollisionFilter@@WBE@AAPAXI@Z");
//};

