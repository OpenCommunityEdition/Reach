/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpdynamics\hkpPhysicsSystem.h"

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkpdynamics/hkpAabbPhantom.h"
#include "havok/hkpdynamics/hkpShapePhantom.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpActionClass.h"

#define __FILE_HAVOK__ ".\\World\\hkpPhysicsSystem.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPhysicsSystem::hkpPhysicsSystem()
    : m_name(HK_NULL), m_userData(0), m_active(true)
{
}

void hkpPhysicsSystem::removeAll()
{
    int numEntities = m_rigidBodies.getSize();
    for (int i = 0; i < numEntities; ++i)
    {
        if (m_rigidBodies[i])
        {
            m_rigidBodies[i]->removeReference();
        }
    }
    m_rigidBodies.clear();
    int numSystemPhantoms = m_phantoms.getSize();
    for (int i = 0; i < numSystemPhantoms; ++i)
    {
        if (m_phantoms[i])
        {
            m_phantoms[i]->removeReference();
        }
    }
    m_phantoms.clear();
    int numConstraints = m_constraints.getSize();
    for (int i = 0; i < numConstraints; ++i)
    {
        if (m_constraints[i])
        {
            m_constraints[i]->removeReference();
        }
    }
    m_constraints.clear();
    int numActions = m_actions.getSize();
    for (int i = 0; i < numActions; ++i)
    {
        if (m_actions[i])
        {
            m_actions[i]->removeReference();
        }
    }
    m_actions.clear();
}

hkpPhysicsSystem::~hkpPhysicsSystem()
{
    removeAll();
}

void hkpPhysicsSystem::copy(hkpPhysicsSystem const & system)
{
    m_rigidBodies = system.m_rigidBodies;
    m_phantoms = system.m_phantoms;
    m_constraints = system.m_constraints;
    m_actions = system.m_actions;
    m_name = system.m_name;
    m_userData = system.m_userData;
    m_active = system.m_active;
}

hkpPhysicsSystem * hkpPhysicsSystem::clone() const
{
    hkpPhysicsSystem * system = new hkpPhysicsSystem;
    system->m_name = m_name;
    system->m_userData = m_userData;
    system->m_active = m_active;
    system->m_rigidBodies.setSize(m_rigidBodies.getSize());
    system->m_phantoms.setSize(m_phantoms.getSize());
    system->m_constraints.setSize(m_constraints.getSize());
    system->m_actions.setSize(m_actions.getSize());

    for (int i = 0; i < m_rigidBodies.getSize(); ++i)
    {
#line 116
        HK_ASSERT2(0x374076ab, m_rigidBodies[i] != HK_NULL, "You cannot have a NULL rigidbody pointer in a physics system - remove the element from the array instead.");
        system->m_rigidBodies[i] = m_rigidBodies[i]->clone();
    }
    for (int i = 0; i < m_phantoms.getSize(); ++i)
    {
#line 121
        HK_ASSERT2(0x374076ac, m_phantoms[i] != HK_NULL, "You cannot have a NULL phantom pointer in a physics system - remove the element from the array instead.");
        system->m_phantoms[i] = m_phantoms[i]->clone();
    }
    for (int i = 0; i < m_constraints.getSize(); ++i)
    {
        hkpConstraintInstance * c = m_constraints[i];
#line 130
        HK_ASSERT2(0x374076ad, c != HK_NULL, "You cannot have a NULL constraint pointer in a physics system - remove the element from the array instead.");
        int newBodyAIndex = m_rigidBodies.indexOf(static_cast<hkpRigidBody *>(c->getEntityA()));
#line 133
        HK_ASSERT2(0x374076ae, (newBodyAIndex > -1), "Rigidbodies are referenced by a constraint in the physics system that are not in the physics system.");
        hkpRigidBody * newBodyA = system->m_rigidBodies[newBodyAIndex];
        hkpRigidBody * secondBody;
        if (c->isConstrainedToWorld())
        {
            secondBody = HK_NULL;
        }
        else
        {
            int newBodyBIndex = m_rigidBodies.indexOf(static_cast<hkpRigidBody *>(c->getEntityB()));
#line 146
            HK_ASSERT2(0x374076ae, (newBodyBIndex > -1), "Rigidbodies are referenced by a constraint in the physics system that are not in the physics system.");
            secondBody = system->m_rigidBodies[newBodyBIndex];
        }
        system->m_constraints[i] = c->clone(newBodyA, secondBody);
    }
    for (int i = 0; i < m_actions.getSize(); ++i)
    {
        hkpAction * a = m_actions[i];
        if (!a)
        {
            system->m_actions[i] = HK_NULL;
            continue;
        }
        hkArray<hkpEntity *> originalEntities;
        a->getEntities(originalEntities);
        hkArray<hkpEntity *> newBodies;
        int numEntities = originalEntities.getSize();
        newBodies.setSize(numEntities);
        int j = 0;
        for (j = 0; j < numEntities; ++j)
        {
            hkpRigidBody * body = static_cast<hkpRigidBody *>(originalEntities[j]);
            int newBodyIndex = m_rigidBodies.indexOf(body);
#line 174
            HK_ASSERT2(0x374076ae, newBodyIndex >= 0, "Rigid bodies not in the physics system are referenced by an action in the physics system.");
            newBodies[j] = system->m_rigidBodies[newBodyIndex];
        }
        hkArray<hkpPhantom *> oldPhantoms;
        a->getPhantoms(oldPhantoms);
        hkArray<hkpPhantom *> newPhantoms;
        int nump = oldPhantoms.getSize();
        newPhantoms.setSize(nump);
        for (j = 0; j < nump; ++j)
        {
            hkpPhantom * phantom = oldPhantoms[j];
            int newPhantomIndex = m_phantoms.indexOf(phantom);
#line 188
            HK_ASSERT2(0x3cebe3c4, newPhantomIndex >= 0, "Phantoms not in the physics system are referenced by an action in the physics system.");
            newPhantoms[j] = system->m_phantoms[newPhantomIndex];
        }
        system->m_actions[i] = a->clone(newBodies, newPhantoms);
    }
    return system;
}

void hkpPhysicsSystem::addRigidBody(hkpRigidBody * body)
{
    if (body)
    {
        body->addReference();
        m_rigidBodies.pushBack(body);
    }
}

void hkpPhysicsSystem::removeRigidBody(int index)
{
    m_rigidBodies[index]->removeReference();
    m_rigidBodies.removeAt(index);
}

void hkpPhysicsSystem::addPhantom(hkpPhantom * phantom)
{
    if (phantom)
    {
        phantom->addReference();
        m_phantoms.pushBack(phantom);
    }
}

void hkpPhysicsSystem::removePhantom(int index)
{
    m_phantoms[index]->removeReference();
    m_phantoms.removeAt(index);
}

void hkpPhysicsSystem::addConstraint(hkpConstraintInstance * constraint)
{
    if (constraint)
    {
        constraint->addReference();
        m_constraints.pushBack(constraint);
    }
}

void hkpPhysicsSystem::removeConstraint(int index)
{
    m_constraints[index]->removeReference();
    m_constraints.removeAt(index);
}

void hkpPhysicsSystem::addAction(hkpAction * action)
{
    if (action)
    {
        action->addReference();
        m_actions.pushBack(action);
    }
}

void hkpPhysicsSystem::removeAction(int index)
{
    m_actions[index]->removeReference();
    m_actions.removeAt(index);
}

void hkpPhysicsSystem::removeNullPhantoms()
{
    for (int i = m_phantoms.getSize() - 1; i >= 0; --i)
    {
        if (!m_phantoms[i])
        {
            m_phantoms.removeAtAndCopy(i);
        }
    }
}

void tranformPhantom(hkpPhantom * phantom, hkTransform const & transform)
{
    hkpPhantomType type = phantom->getType();
    switch (type)
    {
    case HK_PHANTOM_AABB:
    {
        hkpAabbPhantom * aabbPhantom = static_cast<hkpAabbPhantom *>(phantom);
        hkAabb aabb = aabbPhantom->getAabb();
        aabb.m_min.add4(transform.getTranslation());
        aabb.m_max.add4(transform.getTranslation());
        aabbPhantom->setAabb(aabb);
        hkRotation rotation = transform.getRotation();
        if (rotation.isOk() && !rotation.isApproximatelyEqual(hkMatrix3::getIdentity(), 0.001f))
        {
            char buffer[512];
            hkErrStream stream(buffer, sizeof(buffer));
            stream << "Rotations of AABB phantoms is not supported. You would have to manaully handle this operation.";
#line 290
            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x0606a478, buffer, __FILE_HAVOK__, __LINE__);
        }
        break;
    }
    case HK_PHANTOM_SIMPLE_SHAPE:
    case HK_PHANTOM_CACHING_SHAPE:
    {
        hkpShapePhantom * shapePhantom = static_cast<hkpShapePhantom *>(phantom);
        hkTransform result = shapePhantom->getTransform();
        result.setMulEq(transform);
        shapePhantom->setTransform(result);
        break;
    }
    default:
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "Don't know how to transform this phantom";
#line 310
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x0606a578, buffer, __FILE_HAVOK__, __LINE__);
    }
    }
}

void hkpPhysicsSystem::transform(hkTransform const & transform)
{
    for (int i = 0; i < m_rigidBodies.getSize(); ++i)
    {
        hkTransform result(transform);
        result.setMulEq(m_rigidBodies[i]->getTransform());
        m_rigidBodies[i]->setTransform(result);
    }
    for (int i = 0; i < m_constraints.getSize(); ++i)
    {
#line 328
        HK_ASSERT2(0x0606a678, m_constraints[i], "Constraint Instance must be initialized.");
        m_constraints[i]->transform(transform);
    }
    for (int i = 0; i < m_phantoms.getSize(); ++i)
    {
        tranformPhantom(m_phantoms[i], transform);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpPhysicsSystem::hkpPhysicsSystem(void);
// public: void hkpPhysicsSystem::removeAll(void);
// public: virtual hkpPhysicsSystem::~hkpPhysicsSystem(void);
// public: void hkpPhysicsSystem::copy(class hkpPhysicsSystem const &);
// public: virtual class hkpPhysicsSystem * hkpPhysicsSystem::clone(void) const;
// public: void hkpPhysicsSystem::addRigidBody(class hkpRigidBody *);
// public: void hkpPhysicsSystem::addPhantom(class hkpPhantom *);
// public: void hkpPhysicsSystem::addConstraint(class hkpConstraintInstance *);
// public: void hkpPhysicsSystem::addAction(class hkpAction *);
// public: void hkpPhysicsSystem::removeRigidBody(int);
// public: void hkpPhysicsSystem::removePhantom(int);
// public: void hkpPhysicsSystem::removeConstraint(int);
// public: void hkpPhysicsSystem::removeAction(int);
// public: void hkpPhysicsSystem::removeNullPhantoms(void);
// public: void hkpPhysicsSystem::transform(class hkTransform const &);
// void tranformPhantom(class hkpPhantom *, class hkTransform const &);
// public: void hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>::setSize(int);
// public: hkArray<class hkpAction *, struct hkContainerHeapAllocator>::hkArray<class hkpAction *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArrayBase<class hkpRigidBody *>::_setSize(class hkMemoryAllocator &, int);
// public: class hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator> & hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator> const &);
// public: hkArrayBase<class hkpAction *>::hkArrayBase<class hkpAction *>(void);
// public: void hkArrayBase<class hkpAction *>::removeAt(int);
// public: class hkArray<class hkpAction *, struct hkContainerHeapAllocator> & hkArray<class hkpAction *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpAction *, struct hkContainerHeapAllocator> const &);
// public: void hkArrayBase<class hkpPhantom *>::removeAtAndCopy(int);
// public: void hkArrayBase<class hkpPhantom *>::_setSize(class hkMemoryAllocator &, int);
// public: class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> & hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &);
// public: class hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator> & hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator> const &);
// public: void hkArrayBase<class hkpConstraintInstance *>::removeAt(int);
// public: void hkArrayBase<class hkpRigidBody *>::_reserve(class hkMemoryAllocator &, int);
// protected: class hkArrayBase<class hkpRigidBody *> & hkArrayBase<class hkpRigidBody *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpRigidBody *> const &, struct hkTraitBool<1>);
// public: static void hkArrayUtil::construct<class hkpRigidBody *>(class hkpRigidBody **, int, struct hkTraitBool<1>);
// protected: class hkArrayBase<class hkpAction *> & hkArrayBase<class hkpAction *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpAction *> const &, struct hkTraitBool<1>);
// public: void hkArrayBase<class hkpPhantom *>::_reserve(class hkMemoryAllocator &, int);
// protected: class hkArrayBase<class hkpPhantom *> & hkArrayBase<class hkpPhantom *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpPhantom *> const &, struct hkTraitBool<1>);
// public: static void hkArrayUtil::construct<class hkpPhantom *>(class hkpPhantom **, int, struct hkTraitBool<1>);
// protected: class hkArrayBase<class hkpConstraintInstance *> & hkArrayBase<class hkpConstraintInstance *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpConstraintInstance *> const &, struct hkTraitBool<1>);
// public: static void hkArrayBase<class hkpRigidBody *>::copy(class hkpRigidBody **, class hkpRigidBody *const *, int);
// public: static void hkArrayBase<class hkpAction *>::copy(class hkpAction **, class hkpAction *const *, int);
// public: static void hkArrayBase<class hkpPhantom *>::copy(class hkpPhantom **, class hkpPhantom *const *, int);
// public: static void hkArrayBase<class hkpConstraintInstance *>::copy(class hkpConstraintInstance **, class hkpConstraintInstance *const *, int);

//public: hkpPhysicsSystem::hkpPhysicsSystem(void)
//{
//    mangled_ppc("??0hkpPhysicsSystem@@QAA@XZ");
//};

//public: void hkpPhysicsSystem::removeAll(void)
//{
//    mangled_ppc("?removeAll@hkpPhysicsSystem@@QAAXXZ");
//};

//public: virtual hkpPhysicsSystem::~hkpPhysicsSystem(void)
//{
//    mangled_ppc("??1hkpPhysicsSystem@@UAA@XZ");
//};

//public: void hkpPhysicsSystem::copy(class hkpPhysicsSystem const &)
//{
//    mangled_ppc("?copy@hkpPhysicsSystem@@QAAXABV1@@Z");
//};

//public: virtual class hkpPhysicsSystem * hkpPhysicsSystem::clone(void) const
//{
//    mangled_ppc("?clone@hkpPhysicsSystem@@UBAPAV1@XZ");
//};

//public: void hkpPhysicsSystem::addRigidBody(class hkpRigidBody *)
//{
//    mangled_ppc("?addRigidBody@hkpPhysicsSystem@@QAAXPAVhkpRigidBody@@@Z");
//};

//public: void hkpPhysicsSystem::addPhantom(class hkpPhantom *)
//{
//    mangled_ppc("?addPhantom@hkpPhysicsSystem@@QAAXPAVhkpPhantom@@@Z");
//};

//public: void hkpPhysicsSystem::addConstraint(class hkpConstraintInstance *)
//{
//    mangled_ppc("?addConstraint@hkpPhysicsSystem@@QAAXPAVhkpConstraintInstance@@@Z");
//};

//public: void hkpPhysicsSystem::addAction(class hkpAction *)
//{
//    mangled_ppc("?addAction@hkpPhysicsSystem@@QAAXPAVhkpAction@@@Z");
//};

//public: void hkpPhysicsSystem::removeRigidBody(int)
//{
//    mangled_ppc("?removeRigidBody@hkpPhysicsSystem@@QAAXH@Z");
//};

//public: void hkpPhysicsSystem::removePhantom(int)
//{
//    mangled_ppc("?removePhantom@hkpPhysicsSystem@@QAAXH@Z");
//};

//public: void hkpPhysicsSystem::removeConstraint(int)
//{
//    mangled_ppc("?removeConstraint@hkpPhysicsSystem@@QAAXH@Z");
//};

//public: void hkpPhysicsSystem::removeAction(int)
//{
//    mangled_ppc("?removeAction@hkpPhysicsSystem@@QAAXH@Z");
//};

//public: void hkpPhysicsSystem::removeNullPhantoms(void)
//{
//    mangled_ppc("?removeNullPhantoms@hkpPhysicsSystem@@QAAXXZ");
//};

//public: void hkpPhysicsSystem::transform(class hkTransform const &)
//{
//    mangled_ppc("?transform@hkpPhysicsSystem@@QAAXABVhkTransform@@@Z");
//};

//void tranformPhantom(class hkpPhantom *, class hkTransform const &)
//{
//    mangled_ppc("?tranformPhantom@@YAXPAVhkpPhantom@@ABVhkTransform@@@Z");
//};

//public: void hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@PAVhkpRigidBody@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArray<class hkpAction *, struct hkContainerHeapAllocator>::hkArray<class hkpAction *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpAction@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArrayBase<class hkpRigidBody *>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@PAVhkpRigidBody@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator> & hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PAVhkpRigidBody@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: hkArrayBase<class hkpAction *>::hkArrayBase<class hkpAction *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpAction@@@@QAA@XZ");
//};

//public: void hkArrayBase<class hkpAction *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAVhkpAction@@@@QAAXH@Z");
//};

//public: class hkArray<class hkpAction *, struct hkContainerHeapAllocator> & hkArray<class hkpAction *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpAction *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PAVhkpAction@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: void hkArrayBase<class hkpPhantom *>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@PAVhkpPhantom@@@@QAAXH@Z");
//};

//public: void hkArrayBase<class hkpPhantom *>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@PAVhkpPhantom@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> & hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: class hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator> & hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PAVhkpConstraintInstance@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: void hkArrayBase<class hkpConstraintInstance *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAVhkpConstraintInstance@@@@QAAXH@Z");
//};

//public: void hkArrayBase<class hkpRigidBody *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAVhkpRigidBody@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//protected: class hkArrayBase<class hkpRigidBody *> & hkArrayBase<class hkpRigidBody *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpRigidBody *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PAVhkpRigidBody@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkpRigidBody *>(class hkpRigidBody **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@PAVhkpRigidBody@@@hkArrayUtil@@SAXPAPAVhkpRigidBody@@HU?$hkTraitBool@$00@@@Z");
//};

//protected: class hkArrayBase<class hkpAction *> & hkArrayBase<class hkpAction *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpAction *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PAVhkpAction@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<class hkpPhantom *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAVhkpPhantom@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//protected: class hkArrayBase<class hkpPhantom *> & hkArrayBase<class hkpPhantom *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpPhantom *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PAVhkpPhantom@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkpPhantom *>(class hkpPhantom **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@PAVhkpPhantom@@@hkArrayUtil@@SAXPAPAVhkpPhantom@@HU?$hkTraitBool@$00@@@Z");
//};

//protected: class hkArrayBase<class hkpConstraintInstance *> & hkArrayBase<class hkpConstraintInstance *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpConstraintInstance *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PAVhkpConstraintInstance@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayBase<class hkpRigidBody *>::copy(class hkpRigidBody **, class hkpRigidBody *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PAVhkpRigidBody@@@@SAXPAPAVhkpRigidBody@@PBQAV2@H@Z");
//};

//public: static void hkArrayBase<class hkpAction *>::copy(class hkpAction **, class hkpAction *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PAVhkpAction@@@@SAXPAPAVhkpAction@@PBQAV2@H@Z");
//};

//public: static void hkArrayBase<class hkpPhantom *>::copy(class hkpPhantom **, class hkpPhantom *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PAVhkpPhantom@@@@SAXPAPAVhkpPhantom@@PBQAV2@H@Z");
//};

//public: static void hkArrayBase<class hkpConstraintInstance *>::copy(class hkpConstraintInstance **, class hkpConstraintInstance *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PAVhkpConstraintInstance@@@@SAXPAPAVhkpConstraintInstance@@PBQAV2@H@Z");
//};

