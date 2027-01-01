#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpcollide\hkpGroupFilter.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkpcollide/hkpBvTreeAgent3.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Filter\\Group\\hkpGroupFilter.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpGroupFilter::hkpGroupFilter()
{
    m_type = HK_FILTER_GROUP;
    for (int i = 0; i < 32; ++i)
    {
        m_collisionLookupTable[i] = 0xffffffff;
    }
    m_nextFreeSystemGroup = 0;
}

hkpGroupFilter::~hkpGroupFilter()
{
}

hkBool hkpGroupFilter::isCollisionEnabled(unsigned int infoA, unsigned int infoB) const
{
    unsigned int systemGroup = (infoA ^ infoB) & 0xffff0000;
    if (systemGroup == 0 && (infoA & 0xffff0000))
    {
        int subSystemIdA = (infoA >> 5) & 31;
        int ignoreA = (infoB >> 10) & 31;
        if (subSystemIdA == ignoreA)
        {
            return false;
        }

        int subSystemIdB = (infoB >> 5) & 31;
        int ignoreB = (infoA >> 10) & 31;
        if (subSystemIdB == ignoreB)
        {
            return false;
        }
        return true;
    }

    unsigned int mask = 31;
    unsigned int layerA = m_collisionLookupTable[infoA & mask];
    unsigned int layerBit = 1u << (infoB & mask);
    return 0 != (layerA & layerBit);
}

hkBool hkpGroupFilter::isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const
{
    return isCollisionEnabled(a.getCollisionFilterInfo(), b.getCollisionFilterInfo());
}

hkBool hkpGroupFilter::isCollisionEnabled(hkpCollisionInput const &, hkpCdBody const & a, hkpCdBody const & b,
    hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const
{
    int infoA = containerA.getCollisionFilterInfo(keyA);
    if (infoA == -1)
    {
        infoA = a.getRootCollidable()->getCollisionFilterInfo();
    }
    int infoB = containerB.getCollisionFilterInfo(keyB);
    if (infoB == -1)
    {
        infoB = b.getRootCollidable()->getCollisionFilterInfo();
    }
    return isCollisionEnabled(infoA, infoB);
}

hkBool hkpGroupFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
    hkpShapeContainer const & containerB, unsigned int keyB) const
{
    int infoB = containerB.getCollisionFilterInfo(keyB);
    if (infoB == -1)
    {
        infoB = b.getRootCollidable()->getCollisionFilterInfo();
    }

    int infoA;
    if (!a.getParent())
    {
        infoA = a.getRootCollidable()->getCollisionFilterInfo();
    }
    else
    {
        hkpCdBody const * parent = a.getParent();
        hkpCdBody const * body = &a;
        for (;;)
        {
            hkpShapeType type = parent->getShape()->getType();
            if (input.m_dispatcher->hasAlternateType(type, HK_SHAPE_COLLECTION))
            {
                hkpShapeCollection const * collection = static_cast<hkpShapeCollection const *>(parent->getShape());
                infoA = collection->getCollisionFilterInfo(body->getShapeKey());
                break;
            }
            else if (input.m_dispatcher->hasAlternateType(type, HK_SHAPE_BV_TREE))
            {
                hkpShapeBuffer buffer;
                hkpShapeContainer const * container = hkBvTreeAgent3::getShapeContainerFrom(parent, buffer);
                infoA = container->getCollisionFilterInfo(body->getShapeKey());
                break;
            }
            else if (input.m_dispatcher->hasAlternateType(type, HK_SHAPE_MULTI_SPHERE))
            {
                infoA = a.getRootCollidable()->getCollisionFilterInfo();
                break;
            }
            else if (input.m_dispatcher->hasAlternateType(type, HK_SHAPE_CONVEX_LIST))
            {
                return true;
            }
            body = parent;
            parent = parent->getParent();
            if (parent)
            {
                continue;
            }
            infoA = static_cast<hkpCollidable const *>(body)->getCollisionFilterInfo();
            break;
        }
    }
    return isCollisionEnabled(infoA, infoB);
}

hkBool hkpGroupFilter::isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const &,
    hkpShapeContainer const & container, unsigned int key) const
{
    unsigned int info = container.getCollisionFilterInfo(key);
    return isCollisionEnabled(input.m_filterInfo, info);
}

hkBool hkpGroupFilter::isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const
{
    return isCollisionEnabled(input.m_filterInfo, collidable.getCollisionFilterInfo());
}

void hkpGroupFilter::enableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB)
{
#line 188
    HK_ASSERT2(0x3c3a0084, (layerBitsA|layerBitsB) != 0, "layer bits not set");
    for (int i = 0; i < 32; ++i)
    {
        unsigned int bit = 1u << i;
        if (bit & layerBitsA)
        {
            m_collisionLookupTable[i] |= layerBitsB;
        }
        if (bit & layerBitsB)
        {
            m_collisionLookupTable[i] |= layerBitsA;
        }
    }
}

void hkpGroupFilter::enableCollisionsBetween(int layerA, int layerB)
{
#line 205
    HK_ASSERT(0x66c2b6fd, 0 <= layerA && layerA < 32);
    HK_ASSERT(0x5a285631, 0 <= layerB && layerB < 32);
    m_collisionLookupTable[layerA] |= 1u << layerB;
    m_collisionLookupTable[layerB] |= 1u << layerA;
}

void hkpGroupFilter::disableCollisionsBetween(int layerA, int layerB)
{
#line 214
    HK_ASSERT(0x2a168aec, 0 <= layerA && layerA < 32);
    HK_ASSERT(0x234fb60b, 0 <= layerB && layerB < 32);
    HK_ASSERT2(0x4ab45935, layerA > 0, "You are not allowed to disable collision of layer 0");
    HK_ASSERT2(0x358c7ccd, layerB > 0, "You are not allowed to disable collision of layer 0");
    m_collisionLookupTable[layerA] &= ~(1u << layerB);
    m_collisionLookupTable[layerB] &= ~(1u << layerA);
}

void hkpGroupFilter::disableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB)
{
#line 225
    HK_ASSERT2(0x41c4fad2, (layerBitsA|layerBitsB) != 0, "layer bits not set");
    HK_ASSERT2(0x49059b77, (layerBitsA&1) == 0, "You are not allowed to disable collision of layer 0");
    HK_ASSERT2(0x371ca278, (layerBitsB&1) == 0, "You are not allowed to disable collision of layer 0");
    for (int i = 0; i < 32; ++i)
    {
        unsigned int bit = 1u << i;
        if (bit & layerBitsA)
        {
            m_collisionLookupTable[i] &= ~layerBitsB;
        }
        if (bit & layerBitsB)
        {
            m_collisionLookupTable[i] &= ~layerBitsA;
        }
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/hkpCollisionDispatcher.inl"

int hkpCollisionDispatcher::hasAlternateType(hkpShapeType type, hkpShapeType alternateType)
{
#line 184
    HK_ASSERT2(0x4fa8c66f, unsigned(type) < sizeof(m_hasAlternateType)/sizeof(m_hasAlternateType[0]), "You can only access types between [0.." << 31 << "]");
    HK_ASSERT2(0x135739e6, unsigned(alternateType) < sizeof(m_hasAlternateType)/sizeof(m_hasAlternateType[0]), "You can only access types between [0.." << 31 << "]");
    return m_hasAlternateType[type] & (1u << alternateType);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpGroupFilter::hkpGroupFilter(void);
// public: virtual hkpGroupFilter::~hkpGroupFilter(void);
// public: class hkBool hkpGroupFilter::isCollisionEnabled(unsigned int, unsigned int) const;
// public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const;
// public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const;
// public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const;
// public: void hkpGroupFilter::enableCollisionsUsingBitfield(unsigned int, unsigned int);
// public: void hkpGroupFilter::enableCollisionsBetween(int, int);
// public: void hkpGroupFilter::disableCollisionsBetween(int, int);
// public: void hkpGroupFilter::disableCollisionsUsingBitfield(unsigned int, unsigned int);
// public: int hkpCollisionDispatcher::hasAlternateType(enum hkpShapeType, enum hkpShapeType);

//public: hkpGroupFilter::hkpGroupFilter(void)
//{
//    mangled_ppc("??0hkpGroupFilter@@QAA@XZ");
//};

//public: virtual hkpGroupFilter::~hkpGroupFilter(void)
//{
//    mangled_ppc("??1hkpGroupFilter@@UAA@XZ");
//};

//public: class hkBool hkpGroupFilter::isCollisionEnabled(unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupFilter@@QBA?AVhkBool@@II@Z");
//};

//public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupFilter@@UBA?AVhkBool@@ABVhkpCollidable@@0@Z");
//};

//public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@2II@Z");
//};

//public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupFilter@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@ABVhkpShape@@ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpGroupFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupFilter@@UBA?AVhkBool@@ABUhkpWorldRayCastInput@@ABVhkpCollidable@@@Z");
//};

//public: void hkpGroupFilter::enableCollisionsUsingBitfield(unsigned int, unsigned int)
//{
//    mangled_ppc("?enableCollisionsUsingBitfield@hkpGroupFilter@@QAAXII@Z");
//};

//public: void hkpGroupFilter::enableCollisionsBetween(int, int)
//{
//    mangled_ppc("?enableCollisionsBetween@hkpGroupFilter@@QAAXHH@Z");
//};

//public: void hkpGroupFilter::disableCollisionsBetween(int, int)
//{
//    mangled_ppc("?disableCollisionsBetween@hkpGroupFilter@@QAAXHH@Z");
//};

//public: void hkpGroupFilter::disableCollisionsUsingBitfield(unsigned int, unsigned int)
//{
//    mangled_ppc("?disableCollisionsUsingBitfield@hkpGroupFilter@@QAAXII@Z");
//};

//public: int hkpCollisionDispatcher::hasAlternateType(enum hkpShapeType, enum hkpShapeType)
//{
//    mangled_ppc("?hasAlternateType@hkpCollisionDispatcher@@QAAHW4hkpShapeType@@0@Z");
//};

