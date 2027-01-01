/* ---------- headers */

#include "havok\hkputilities\hkpGroupCollisionFilter.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpGroupCollisionFilter::hkpGroupCollisionFilter()
    : m_noGroupCollisionEnabled(true)
{
    for (int i = 0; i < 32; ++i)
    {
        m_collisionGroups[i] = 0;
    }

    if (hkSingleton<hkError>::getInstance().isEnabled(0x74653015))
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "hkpGroupCollisionFilter is deprecated, please use hkcollide/util/filter/group/hkpGroupFilter instead";
        hkSingleton<hkError>::getInstance().message(hkSingleton<hkError>::getInstance().MESSAGE_WARNING, 0x74653015,
            buffer, ".\\Deprecated\\H1Group\\hkpGroupCollisionFilter.cpp", 24);
        hkSingleton<hkError>::getInstance().setEnabled(0x74653015, false);
    }
}

hkBool hkpGroupCollisionFilter::isCollisionEnabled(unsigned int infoA, unsigned int infoB) const
{
    if (infoA == 0 || infoB == 0)
    {
        return m_noGroupCollisionEnabled;
    }

    unsigned int mask = 0;
#define HK_ADD_GROUP(index) mask |= (infoA & (1u << (index))) ? m_collisionGroups[index] : 0
    if (infoA & 0x000000ffu)
    {
        HK_ADD_GROUP(0);
        HK_ADD_GROUP(1);
        HK_ADD_GROUP(2);
        HK_ADD_GROUP(3);
        HK_ADD_GROUP(4);
        HK_ADD_GROUP(5);
        HK_ADD_GROUP(6);
        HK_ADD_GROUP(7);
    }
    if (infoA & 0x0000ff00u)
    {
        HK_ADD_GROUP(8);
        HK_ADD_GROUP(9);
        HK_ADD_GROUP(10);
        HK_ADD_GROUP(11);
        HK_ADD_GROUP(12);
        HK_ADD_GROUP(13);
        HK_ADD_GROUP(14);
        HK_ADD_GROUP(15);
    }
    if (infoA & 0x00ff0000u)
    {
        HK_ADD_GROUP(16);
        HK_ADD_GROUP(17);
        HK_ADD_GROUP(18);
        HK_ADD_GROUP(19);
        HK_ADD_GROUP(20);
        HK_ADD_GROUP(21);
        HK_ADD_GROUP(22);
        HK_ADD_GROUP(23);
    }
    if (infoA & 0xff000000u)
    {
        HK_ADD_GROUP(24);
        HK_ADD_GROUP(25);
        HK_ADD_GROUP(26);
        HK_ADD_GROUP(27);
        HK_ADD_GROUP(28);
        HK_ADD_GROUP(29);
        HK_ADD_GROUP(30);
        HK_ADD_GROUP(31);
    }
#undef HK_ADD_GROUP
    return (mask & infoB) != 0;
}

hkBool hkpGroupCollisionFilter::isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const
{
    return isCollisionEnabled(a.getCollisionFilterInfo(), b.getCollisionFilterInfo());
}

hkBool hkpGroupCollisionFilter::isCollisionEnabled(hkpCollisionInput const &, hkpCdBody const & a, hkpCdBody const &,
    hkpShapeContainer const & containerB, unsigned int keyB) const
{
    unsigned int infoB = containerB.getCollisionFilterInfo(keyB);
    return isCollisionEnabled(a.getRootCollidable()->getCollisionFilterInfo(), infoB);
}

hkBool hkpGroupCollisionFilter::isCollisionEnabled(hkpCollisionInput const &, hkpCdBody const &, hkpCdBody const &,
    hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const
{
    unsigned int infoA = containerA.getCollisionFilterInfo(keyA);
    unsigned int infoB = containerB.getCollisionFilterInfo(keyB);
    return isCollisionEnabled(infoA, infoB);
}

hkBool hkpGroupCollisionFilter::isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const &,
    hkpShapeContainer const & container, unsigned int key) const
{
    unsigned int info = container.getCollisionFilterInfo(key);
    return isCollisionEnabled(input.m_filterInfo, info);
}

hkBool hkpGroupCollisionFilter::isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const
{
    return isCollisionEnabled(input.m_filterInfo, collidable.getCollisionFilterInfo());
}

void hkpGroupCollisionFilter::enableCollisionGroups(unsigned int groupsA, unsigned int groupsB)
{
    if (groupsA == 0 && groupsB == 0)
    {
        m_noGroupCollisionEnabled = true;
        return;
    }

    for (int i = 0; i < 32; ++i)
    {
        unsigned int bit = 1u << i;
        if (bit & groupsA)
        {
            m_collisionGroups[i] |= groupsB;
        }
        if (bit & groupsB)
        {
            m_collisionGroups[i] |= groupsA;
        }
    }
}

void hkpGroupCollisionFilter::disableCollisionGroups(unsigned int groupsA, unsigned int groupsB)
{
    if (groupsA == 0 && groupsB == 0)
    {
        m_noGroupCollisionEnabled = false;
        return;
    }

    for (int i = 0; i < 32; ++i)
    {
        unsigned int bit = 1u << i;
        if (bit & groupsA)
        {
            m_collisionGroups[i] &= ~groupsB;
        }
        if (bit & groupsB)
        {
            m_collisionGroups[i] &= ~groupsA;
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpGroupCollisionFilter::hkpGroupCollisionFilter(void);
// public: class hkBool hkpGroupCollisionFilter::isCollisionEnabled(unsigned int, unsigned int) const;
// public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const;
// public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const;
// public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const;
// public: void hkpGroupCollisionFilter::enableCollisionGroups(unsigned int, unsigned int);
// public: void hkpGroupCollisionFilter::disableCollisionGroups(unsigned int, unsigned int);

//public: hkpGroupCollisionFilter::hkpGroupCollisionFilter(void)
//{
//    mangled_ppc("??0hkpGroupCollisionFilter@@QAA@XZ");
//};

//public: class hkBool hkpGroupCollisionFilter::isCollisionEnabled(unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupCollisionFilter@@QBA?AVhkBool@@II@Z");
//};

//public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupCollisionFilter@@UBA?AVhkBool@@ABVhkpCollidable@@0@Z");
//};

//public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@2II@Z");
//};

//public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupCollisionFilter@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@ABVhkpShape@@ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpGroupCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpGroupCollisionFilter@@UBA?AVhkBool@@ABUhkpWorldRayCastInput@@ABVhkpCollidable@@@Z");
//};

//public: void hkpGroupCollisionFilter::enableCollisionGroups(unsigned int, unsigned int)
//{
//    mangled_ppc("?enableCollisionGroups@hkpGroupCollisionFilter@@QAAXII@Z");
//};

//public: void hkpGroupCollisionFilter::disableCollisionGroups(unsigned int, unsigned int)
//{
//    mangled_ppc("?disableCollisionGroups@hkpGroupCollisionFilter@@QAAXII@Z");
//};

