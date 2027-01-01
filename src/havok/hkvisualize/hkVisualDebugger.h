#pragma once
#ifndef __HKVISUALDEBUGGER_H__
#define __HKVISUALDEBUGGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStopwatch.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkVtableClassRegistry.h"

class hkProcess;
class hkStreamReader;
class hkStreamWriter;
class hkSocket;
class hkServerProcessHandler;
class hkProcessContext;

struct hkVisualDebuggerTrackedObject
{
    void * m_object;
    hkClass const * m_class;
};

struct hkVisualDebuggerClient
{
    hkSocket * m_socket;
    hkServerProcessHandler * m_processHandler;
};

class hkVisualDebugger : public hkReferencedObject
{
public:
    typedef void (*TrackedObjectCallback)(void *, hkClass const *, hkBool, void *);

    hkVisualDebugger(hkArray<hkProcessContext *> const & contexts, hkVtableClassRegistry const * registry);
    virtual ~hkVisualDebugger();
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    void shutdown();
    void serve(int port);
    void capture(char const * fileName);
    void endCapture();
    void SupressPollForNewClient(bool suppress);
    virtual void step(float frameTime);
    virtual void pollForNewClients();
    void addDefaultProcess(char const * name);
    void removeDefaultProcess(char const * name);
    void addTrackedObject(void * object, hkClass const & klass, char const * group);
    void removeTrackedObject(void * object);
    void getCurrentProcesses(hkArray<hkProcess *> & processes);
    void addTrackedObjectCallback(TrackedObjectCallback callback, void * userHandle);
    void removeTrackedObjectCallback(TrackedObjectCallback callback);
    hkArray<hkVisualDebuggerTrackedObject> const & getTrackedObjects() const { return m_trackedObjects; }
    hkVtableClassRegistry const * getClassReg() const { return m_classReg; }

protected:
    void createClient(hkSocket * socket, hkStreamReader * reader, hkStreamWriter * writer);
    void deleteClient(int index);
    void writeStep(int index, float frameTime);

    hkSocket * m_server;
    bool m_suppressPoll;
    hkArray<hkVisualDebuggerClient> m_clients;
    hkArray<hkProcessContext *> m_contexts;
    hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
    hkArray<TrackedObjectCallback> m_callbacks;
    hkArray<void *> m_callbackHandles;
    hkVtableClassRegistry const * m_classReg;
    hkArray<hkStringPtr> m_defaultProcesses;
    hkBool m_useTimer;
    hkStopwatch m_frameTimer;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVISUALDEBUGGER_H__

