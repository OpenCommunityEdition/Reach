#pragma once
#ifndef __HKPPHYSICSSYSTEMWITHCONTACTSCLASS_H__
#define __HKPPHYSICSSYSTEMWITHCONTACTSCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkpdynamics/hkpPhysicsSystem.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpSerializedAgentNnEntry;

class hkpPhysicsSystemWithContacts : public hkpPhysicsSystem
{
public:
    hkpPhysicsSystemWithContacts() {}
    static void * operator new(unsigned int size);

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpPhysicsSystemWithContacts(hkFinishLoadedObjectFlag flag)
        : hkpPhysicsSystem(flag), m_contacts(flag)
    {
    }

    void copy(hkpPhysicsSystemWithContacts const & other);
    void addContact(hkpSerializedAgentNnEntry * contact);
    void removeContact(int index);
    hkArray<hkpSerializedAgentNnEntry *> & getContactsRw();

    virtual ~hkpPhysicsSystemWithContacts();
    virtual hkpPhysicsSystem * clone() const;
    virtual hkBool hasContacts() { return true; }

    hkArray<hkpSerializedAgentNnEntry *> m_contacts;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpPhysicsSystemClass;
extern hkClass const hkpSerializedAgentNnEntryClass;
extern hkClass const hkpPhysicsSystemWithContactsClass;
extern hkTypeInfo const hkpPhysicsSystemWithContactsTypeInfo;

/* ---------- public code */

#endif // __HKPPHYSICSSYSTEMWITHCONTACTSCLASS_H__

