#pragma once
#ifndef __HKPWORLDVIEWERBASE_H__
#define __HKPWORLDVIEWERBASE_H__

/* ---------- headers */

#include "havok/hkbase/hkSingleton.h"

#include "havok/hkvisualize/hkProcessFactory.h"
#include "havok/hkputilities/hkpPhysicsContext.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
    explicit hkProcess(hkBool selectable) : m_selectable(selectable) {}
    virtual ~hkProcess() {}
    virtual int getProcessTag() = 0;
    virtual void getConsumableCommands(unsigned char * & commands, int & count)
    {
        commands = 0;
        count = 0;
    }

    // Processes opt into command consumption and per-frame work independently.
    virtual void consumeCommand(unsigned char) {}
    virtual bool isOk();
    virtual void init();
    virtual void step(float) {}

protected:
    hkBool m_selectable;
    hkDisplaySerializeIStream * m_inStream;
    hkDisplaySerializeOStream * m_outStream;
    hkDebugDisplayHandler * m_displayHandler;
    hkProcessHandler * m_processHandler;
};

class hkpWorldViewerBase : public hkReferencedObject, public hkProcess, public hkpPhysicsContextWorldListener
{
public:
    explicit hkpWorldViewerBase(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpWorldViewerBase();
    static void * operator new(unsigned int size);
    static void operator delete(void * p);
    virtual void getConsumableCommands(unsigned char * & commands, int & count);
    virtual void consumeCommand(unsigned char command);
    virtual void step(float frameTimeInMs);
    virtual void worldAddedCallback(hkpWorld * world);
    virtual void worldRemovedCallback(hkpWorld * world);

protected:
    hkpPhysicsContext * m_context;
};

// These callbacks are optional for viewers that only capture a single frame.
inline void hkpWorldViewerBase::worldRemovedCallback(hkpWorld *) {}
inline void hkpWorldViewerBase::worldAddedCallback(hkpWorld *) {}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void * hkpWorldViewerBase::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}

inline void hkpWorldViewerBase::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

#endif // __HKPWORLDVIEWERBASE_H__

