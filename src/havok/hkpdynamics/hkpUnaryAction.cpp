/* ---------- headers */

#include "havok\hkpdynamics\hkpUnaryAction.h"

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpEntity.h"
#define __FILE_HAVOK__ ".\\Action\\hkpUnaryAction.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpUnaryAction::hkpUnaryAction(hkpEntity * entity, unsigned long userData)
    : hkpAction(userData), m_entity(entity)
{
    if (m_entity)
    {
        m_entity->addReference();
    }
}

void hkpUnaryAction::entityRemovedCallback(hkpEntity * entity)
{
    if (getWorld())
    {
        getWorld()->removeActionImmediately(this);
    }
}

hkpUnaryAction::~hkpUnaryAction()
{
    if (m_entity)
    {
        m_entity->removeReference();
        m_entity = HK_NULL;
    }
}

void hkpUnaryAction::setEntity(hkpEntity * entity)
{
#line 50
    HK_ASSERT2(0x5163bcc3, entity != HK_NULL, "entity is a NULL pointer. You can use hkpWorld::getFixedRigidBody().");
    if (m_entity)
    {
        {
            char buffer[512];
            hkErrStream message(buffer, sizeof(buffer));
            message << "m_entity is not NULL. This hkpUnaryAction already had an hkpEntity.";
#line 53
            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x17aaa816, buffer, __FILE_HAVOK__, __LINE__);
        }
        if (getWorld())
        {
            getWorld()->detachActionFromEntity(this, m_entity);
        }
        m_entity->removeReference();
        m_entity = HK_NULL;
    }

    m_entity = entity;
    m_entity->addReference();
    if (getWorld())
    {
        getWorld()->attachActionToEntity(this, m_entity);
    }
}

void hkpUnaryAction::getEntities(hkArray<hkpEntity *> & entities)
{
    entities.pushBack(m_entity);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpUnaryAction::hkpUnaryAction(class hkpEntity *, unsigned long);
// public: virtual void hkpUnaryAction::entityRemovedCallback(class hkpEntity *);
// public: virtual hkpUnaryAction::~hkpUnaryAction(void);
// public: void hkpUnaryAction::setEntity(class hkpEntity *);
// public: virtual void hkpUnaryAction::getEntities(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> &);

//public: hkpUnaryAction::hkpUnaryAction(class hkpEntity *, unsigned long)
//{
//    mangled_ppc("??0hkpUnaryAction@@QAA@PAVhkpEntity@@K@Z");
//};

//public: virtual void hkpUnaryAction::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpUnaryAction@@UAAXPAVhkpEntity@@@Z");
//};

//public: virtual hkpUnaryAction::~hkpUnaryAction(void)
//{
//    mangled_ppc("??1hkpUnaryAction@@UAA@XZ");
//};

//public: void hkpUnaryAction::setEntity(class hkpEntity *)
//{
//    mangled_ppc("?setEntity@hkpUnaryAction@@QAAXPAVhkpEntity@@@Z");
//};

//public: virtual void hkpUnaryAction::getEntities(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getEntities@hkpUnaryAction@@UAAXAAV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@@Z");
//};

