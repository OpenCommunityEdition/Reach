/* ---------- headers */

#include "havok\hkpdynamics\hkpBinaryAction.h"

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpEntity.h"
#define __FILE_HAVOK__ ".\\Action\\hkpBinaryAction.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpBinaryAction::hkpBinaryAction(hkpEntity * entityA, hkpEntity * entityB, unsigned long userData)
    : hkpAction(userData), m_entityA(entityA), m_entityB(entityB)
{
    if (entityB || entityA)
    {
        _referenceBodies();
    }
}

void hkpBinaryAction::_referenceBodies()
{
#line 26
    HK_ASSERT2(0xf0ff0089, !getWorld(), "This function is only to be used in an action constructor");

    if (!m_entityA)
    {
        char buffer[512];
        hkErrStream message(buffer, sizeof(buffer));
        message << "hkpBinaryAction: bodyA is a NULL pointer, you can use hkpWorld::getFixedRigidBody()";
#line 29
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x7d2cd135, buffer, __FILE_HAVOK__, __LINE__);
    }
    else
    {
        m_entityA->addReference();
    }

    if (!m_entityB)
    {
        char buffer[512];
        hkErrStream message(buffer, sizeof(buffer));
        message << "hkpBinaryAction: bodyB is a NULL pointer, you can use hkpWorld::getFixedRigidBody()";
#line 38
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x4a40a3fb, buffer, __FILE_HAVOK__, __LINE__);
    }
    else
    {
        m_entityB->addReference();
    }
}

void hkpBinaryAction::entityRemovedCallback(hkpEntity * entity)
{
    if (getWorld())
    {
        if (!(m_entityA->getWorld() && m_entityB->getWorld()))
        {
#line 51
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad000225, "m_entityA->getWorld() && m_entityB->getWorld()", __FILE_HAVOK__, __LINE__))
            {
                __debugbreak();
            }
        }
        getWorld()->removeActionImmediately(this);
    }
}

void hkpBinaryAction::getEntities(hkArray<hkpEntity *> & entities)
{
    entities.pushBack(m_entityA);
    entities.pushBack(m_entityB);
}

void hkpBinaryAction::setEntityA(hkpEntity * entityA)
{
#line 65
    HK_ASSERT2(0x3deafe13, entityA != HK_NULL, "entityA is a NULL pointer. You can use hkpWorld::getFixedRigidBody().");
    entityA->addReference();
    if (m_entityA)
    {
        if (getWorld())
        {
            getWorld()->detachActionFromEntity(this, m_entityA);
        }
        m_entityA->removeReference();
        m_entityA = HK_NULL;
    }
    m_entityA = entityA;
    if (getWorld())
    {
        getWorld()->attachActionToEntity(this, m_entityA);
    }
}

void hkpBinaryAction::setEntityB(hkpEntity * entityB)
{
#line 97
    HK_ASSERT2(0x571ab0a2, entityB != HK_NULL, "entityB is a NULL pointer. You can use hkpWorld::getFixedRigidBody().");
    entityB->addReference();
    if (m_entityB)
    {
        if (getWorld())
        {
            getWorld()->detachActionFromEntity(this, m_entityB);
        }
        m_entityB->removeReference();
        m_entityB = HK_NULL;
    }
    m_entityB = entityB;
    if (getWorld())
    {
        getWorld()->attachActionToEntity(this, m_entityB);
    }
}

hkpBinaryAction::~hkpBinaryAction()
{
    if (m_entityA)
    {
        m_entityA->removeReference();
        m_entityA = HK_NULL;
    }
    if (m_entityB)
    {
        m_entityB->removeReference();
        m_entityB = HK_NULL;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpBinaryAction::hkpBinaryAction(class hkpEntity *, class hkpEntity *, unsigned long);
// protected: void hkpBinaryAction::_referenceBodies(void);
// public: virtual void hkpBinaryAction::entityRemovedCallback(class hkpEntity *);
// public: virtual void hkpBinaryAction::getEntities(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> &);
// public: void hkpBinaryAction::setEntityA(class hkpEntity *);
// public: void hkpBinaryAction::setEntityB(class hkpEntity *);
// protected: virtual hkpBinaryAction::~hkpBinaryAction(void);

//public: hkpBinaryAction::hkpBinaryAction(class hkpEntity *, class hkpEntity *, unsigned long)
//{
//    mangled_ppc("??0hkpBinaryAction@@QAA@PAVhkpEntity@@0K@Z");
//};

//protected: void hkpBinaryAction::_referenceBodies(void)
//{
//    mangled_ppc("?_referenceBodies@hkpBinaryAction@@IAAXXZ");
//};

//public: virtual void hkpBinaryAction::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpBinaryAction@@UAAXPAVhkpEntity@@@Z");
//};

//public: virtual void hkpBinaryAction::getEntities(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getEntities@hkpBinaryAction@@UAAXAAV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkpBinaryAction::setEntityA(class hkpEntity *)
//{
//    mangled_ppc("?setEntityA@hkpBinaryAction@@QAAXPAVhkpEntity@@@Z");
//};

//public: void hkpBinaryAction::setEntityB(class hkpEntity *)
//{
//    mangled_ppc("?setEntityB@hkpBinaryAction@@QAAXPAVhkpEntity@@@Z");
//};

//protected: virtual hkpBinaryAction::~hkpBinaryAction(void)
//{
//    mangled_ppc("??1hkpBinaryAction@@MAA@XZ");
//};

