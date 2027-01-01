#pragma once
#ifndef __HKINSPECTPROCESS_H__
#define __HKINSPECTPROCESS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkProcessFactory.h"
#include "havok/hkvisualize/hkProcess.h"
#include "havok/hkvisualize/hkVisualDebugger.h"

class hkInspectProcess : public hkReferencedObject, public hkProcess
{
public:
    struct ObjectPair
    {
        void const * m_object;
        hkClass const * m_class;
    };

    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static void registerProcess();
    static char const * getName() { return "ObjectInspection"; }
    virtual int getProcessTag() { return m_tag; }
    explicit hkInspectProcess(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkInspectProcess();
    virtual void init();
    virtual void step(float frameTime);
    virtual void getConsumableCommands(unsigned char *& commands, int & count);
    virtual void consumeCommand(unsigned char command);
    int addTopLevelObject(void * ptr, hkClass const & klass);
    int removeTopLevelObject(void * ptr);
    int writeObject(void const * ptr, hkClass const & klass, hkBool recurse, hkArray<ObjectPair> & written);

    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    static int m_tag;
    hkArray<ObjectPair> m_autoUpdate;
    hkVisualDebugger * m_owner;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKINSPECTPROCESS_H__

