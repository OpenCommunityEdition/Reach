#pragma once
#ifndef __HKSERVERPROCESSHANDLER_H__
#define __HKSERVERPROCESSHANDLER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkProcessHandler.h"
#include "havok/hkvisualize/hkCommandRouter.h"
#include "havok/hkvisualize/hkProcess.h"
#include "havok/hkvisualize/hkProcessFactory.h"

class hkStreamReader;
class hkStreamWriter;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    enum ProcessCommand
    {
        CREATE_PROCESS = 0xc2,
        DELETE_PROCESS = 0xc3
    };

    hkArray<hkProcess *> const & getProcessList() const { return m_processes; }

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


    hkServerProcessHandler(hkArray<hkProcessContext *> & contexts, hkStreamReader * reader, hkStreamWriter * writer);
    virtual ~hkServerProcessHandler();
    virtual void getConsumableCommands(unsigned char *& commands, int & count);
    virtual void consumeCommand(unsigned char command);
    virtual hkResult createProcess(int id);
    virtual hkResult deleteProcess(int id);
    virtual hkResult registerProcess(char const * name, int id);
    hkResult registerAllAvailableProcesss();
    virtual hkResult selectProcess(int id);
    virtual void step(float frameTime);
    virtual int getProcessId(char const * name);
    virtual char const * getProcessName(int id);
    virtual int getProcessTag();

protected:
    int findProcessByTag(int id);
    static int m_tag;
    hkCommandRouter m_router;
    hkArray<hkProcess *> m_processes;
    hkArray<hkProcessContext *> m_contexts;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSERVERPROCESSHANDLER_H__

