#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

/* ---------- headers */

#include "havok\hkputilities\hkpDisableEntityCollisionFilter.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

hkpDisableEntityCollisionFilter::hkpDisableEntityCollisionFilter()
{
    char buffer[512];
    hkErrStream stream(buffer, sizeof(buffer));
    stream << "hkpDisableEntityCollisionFilter is deprecated, please do not use";
    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x1e56ab3c, buffer,
        ".\\Deprecated\\DisableEntity\\hkpDisableEntityCollisionFilter.cpp", 15);
}

hkpDisableEntityCollisionFilter::~hkpDisableEntityCollisionFilter()
{
    for (int i = 0; i < m_disabledEntities.getSize(); ++i)
    {
        if (m_disabledEntities[i]->getEntityListeners().indexOf(this) >= 0)
        {
            m_disabledEntities[i]->removeEntityListener(this);
        }
    }
}

hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const
{
    for (int i = 0; i < m_disabledEntities.getSize(); ++i)
    {
        hkpCollidable const * collidable = m_disabledEntities[i]->getCollidable();
        if (collidable == &a || collidable == &b)
        {
            return false;
        }
    }
    return true;
}

hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const
{
    return true;
}

hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const
{
    return true;
}

hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const
{
    return true;
}

hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const
{
    return true;
}

hkBool hkpDisableEntityCollisionFilter::addEntityToFilter(hkpEntity * entity)
{
    if (!entity)
    {
        return false;
    }
    for (int i = 0; i < m_disabledEntities.getSize(); ++i)
    {
        if (m_disabledEntities[i] == entity)
        {
            return false;
        }
    }
    m_disabledEntities.pushBack(entity);
    if (entity->getEntityListeners().indexOf(this) < 0)
    {
        entity->addEntityListener(this);
    }
    return true;
}

hkBool hkpDisableEntityCollisionFilter::removeEntityFromFilter(hkpEntity * entity)
{
    if (!entity)
    {
        return false;
    }
    int i = 0;
    while (i < m_disabledEntities.getSize())
    {
        hkpEntity * disabled = m_disabledEntities[i];
        if (disabled == entity)
        {
            m_disabledEntities.removeAt(i);
            return true;
        }
        else
        {
            ++i;
        }
    }
    return false;
}

void hkpDisableEntityCollisionFilter::entityRemovedCallback(hkpEntity * entity)
{
    if (entity)
    {
        removeEntityFromFilter(entity);
        entity->removeEntityListener(this);
    }
}

void hkpDisableEntityCollisionFilter::entityDeletedCallback(hkpEntity *)
{
    // The entity has already been removed from the filter when it left the world.
}

/* ---------- reverse engineering */

// public: hkpDisableEntityCollisionFilter::hkpDisableEntityCollisionFilter(void);
// public: virtual hkpDisableEntityCollisionFilter::~hkpDisableEntityCollisionFilter(void);
// public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const;
// public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const;
// public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const;
// public: class hkBool hkpDisableEntityCollisionFilter::addEntityToFilter(class hkpEntity *);
// public: class hkBool hkpDisableEntityCollisionFilter::removeEntityFromFilter(class hkpEntity *);
// public: virtual void hkpDisableEntityCollisionFilter::entityRemovedCallback(class hkpEntity *);
// public: virtual void hkpDisableEntityCollisionFilter::entityDeletedCallback(class hkpEntity *);
// public: class hkSmallArray<class hkpEntityListener *> const & hkpEntity::getEntityListeners(void) const;
// public: static void * hkpEntity::ExtendedListeners::operator new(unsigned int);
// public: hkpEntity::ExtendedListeners::ExtendedListeners(void);
// public: hkSmallArray<class hkpEntityActivationListener *>::hkSmallArray<class hkpEntityActivationListener *>(void);
// public: hkSmallArray<class hkpEntityListener *>::hkSmallArray<class hkpEntityListener *>(void);
// public: int hkSmallArray<class hkpEntityListener *>::indexOf(class hkpEntityListener *const &) const;
// public: void hkArrayBase<class hkpEntity *>::removeAt(int);

//public: hkpDisableEntityCollisionFilter::hkpDisableEntityCollisionFilter(void)
//{
//    mangled_ppc("??0hkpDisableEntityCollisionFilter@@QAA@XZ");
//};

//public: virtual hkpDisableEntityCollisionFilter::~hkpDisableEntityCollisionFilter(void)
//{
//    mangled_ppc("??1hkpDisableEntityCollisionFilter@@UAA@XZ");
//};

//public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpDisableEntityCollisionFilter@@UBA?AVhkBool@@ABVhkpCollidable@@0@Z");
//};

//public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpDisableEntityCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpDisableEntityCollisionFilter@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@ABVhkpShape@@ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpDisableEntityCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@2II@Z");
//};

//public: virtual class hkBool hkpDisableEntityCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpDisableEntityCollisionFilter@@UBA?AVhkBool@@ABUhkpWorldRayCastInput@@ABVhkpCollidable@@@Z");
//};

//public: class hkBool hkpDisableEntityCollisionFilter::addEntityToFilter(class hkpEntity *)
//{
//    mangled_ppc("?addEntityToFilter@hkpDisableEntityCollisionFilter@@QAA?AVhkBool@@PAVhkpEntity@@@Z");
//};

//public: class hkBool hkpDisableEntityCollisionFilter::removeEntityFromFilter(class hkpEntity *)
//{
//    mangled_ppc("?removeEntityFromFilter@hkpDisableEntityCollisionFilter@@QAA?AVhkBool@@PAVhkpEntity@@@Z");
//};

//public: virtual void hkpDisableEntityCollisionFilter::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpDisableEntityCollisionFilter@@UAAXPAVhkpEntity@@@Z");
//};

//public: virtual void hkpDisableEntityCollisionFilter::entityDeletedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityDeletedCallback@hkpDisableEntityCollisionFilter@@UAAXPAVhkpEntity@@@Z");
//};

//public: class hkSmallArray<class hkpEntityListener *> const & hkpEntity::getEntityListeners(void) const
//{
//    mangled_ppc("?getEntityListeners@hkpEntity@@QBAABV?$hkSmallArray@PAVhkpEntityListener@@@@XZ");
//};

//public: static void * hkpEntity::ExtendedListeners::operator new(unsigned int)
//{
//    mangled_ppc("??2ExtendedListeners@hkpEntity@@SAPAXI@Z");
//};

//public: hkpEntity::ExtendedListeners::ExtendedListeners(void)
//{
//    mangled_ppc("??0ExtendedListeners@hkpEntity@@QAA@XZ");
//};

//public: hkSmallArray<class hkpEntityActivationListener *>::hkSmallArray<class hkpEntityActivationListener *>(void)
//{
//    mangled_ppc("??0?$hkSmallArray@PAVhkpEntityActivationListener@@@@QAA@XZ");
//};

//public: hkSmallArray<class hkpEntityListener *>::hkSmallArray<class hkpEntityListener *>(void)
//{
//    mangled_ppc("??0?$hkSmallArray@PAVhkpEntityListener@@@@QAA@XZ");
//};

//public: int hkSmallArray<class hkpEntityListener *>::indexOf(class hkpEntityListener *const &) const
//{
//    mangled_ppc("?indexOf@?$hkSmallArray@PAVhkpEntityListener@@@@QBAHABQAVhkpEntityListener@@@Z");
//};

//public: void hkArrayBase<class hkpEntity *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAVhkpEntity@@@@QAAXH@Z");
//};

