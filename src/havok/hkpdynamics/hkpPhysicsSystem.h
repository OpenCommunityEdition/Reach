#pragma once
#ifndef __HKPPHYSICSSYSTEM_H__
#define __HKPPHYSICSSYSTEM_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkStringPtr.h"

#include "havok/hkbase/hkClass.h"

/* ---------- constants */

/* ---------- definitions */

class hkpRigidBody;
class hkpConstraintInstance;
class hkpAction;
class hkpPhantom;

class hkpPhysicsSystem : public hkReferencedObject
{
public:
    char const * getName() const { return m_name; }
    void setName(char const * name) { m_name = name; }
    unsigned long getUserData() const { return m_userData; }
    void setUserData(unsigned long data) { m_userData = data; }
    hkBool isActive() const { return m_active; }
    void setActive(hkBool active) { m_active = active; }

    hkpPhysicsSystem();
    static void * operator new(unsigned int size);
    void removeAll();
    hkArray<hkpRigidBody *> const & getRigidBodies() const;
    void addRigidBody(hkpRigidBody * body);
    void removeRigidBody(int index);
    void addPhantom(hkpPhantom * phantom);
    void removePhantom(int index);
    void addConstraint(hkpConstraintInstance * constraint);
    void removeConstraint(int index);
    void addAction(hkpAction * action);
    void removeAction(int index);
    void removeNullPhantoms();
    void transform(class hkTransform const & transform);
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpPhysicsSystem(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_rigidBodies(flag), m_constraints(flag),
          m_actions(flag), m_phantoms(flag), m_name(flag)
    {
    }

    hkArray<hkpConstraintInstance *> const & getConstraints() const;
    hkArray<hkpPhantom *> const & getPhantoms() const;
    hkArray<hkpAction *> const & getActions() const;
    void copy(hkpPhysicsSystem const & other);
    virtual ~hkpPhysicsSystem();
    virtual hkpPhysicsSystem * clone() const;
    virtual hkBool hasContacts() { return false; }

    hkArray<hkpRigidBody *> m_rigidBodies;
    hkArray<hkpConstraintInstance *> m_constraints;
    hkArray<hkpAction *> m_actions;
    hkArray<hkpPhantom *> m_phantoms;
    hkStringPtr m_name;
    unsigned long m_userData;
    hkBool m_active;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSSYSTEM_H__

