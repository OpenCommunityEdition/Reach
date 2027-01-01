/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include <float.h>
#include "havok\hkvisualize\hkVisualDebugger.h"

#include "havok/hkvisualize/hkServerProcessHandler.h"
#include "havok/hkvisualize/hkProcessRegisterUtil.h"
#include "havok/hkvisualize/hkDebugDisplayProcess.h"
#include "havok/hkvisualize/hkVersionReporter.h"
#include "havok/hkvisualize/hkDisplaySerializeOStream.h"
#include "havok/hkbase/hkFileSystem.h"
#include "havok/hkbase/hkSocket.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkputilities/hkpPhysicsContext.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\hkVisualDebugger.cpp"
#define HK_REPORT(msg) \
    do { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << msg; \
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_REPORT, -1, buf, __FILE_HAVOK__, __LINE__); \
    } while (0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkVisualDebugger::hkVisualDebugger(hkArray<hkProcessContext *> const & contexts, hkVtableClassRegistry const * registry)
    : m_server(HK_NULL), m_suppressPoll(false), m_classReg(registry), m_useTimer(false), m_frameTimer("Frame Timer")
{
    m_contexts = contexts;
    for (int i = 0; i < m_contexts.getSize(); ++i)
        m_contexts[i]->setOwner(this);

    hkSingleton<hkError>::getInstance().sectionBegin(0x1293adef, "Visual Debugger");
#line 40
    HK_REPORT("VDB Server instance has been created");
    hkProcessRegisterUtil::registerAllCommonProcesses();
    addDefaultProcess(hkDebugDisplayProcess::getName());
    addDefaultProcess("Shapes");
    addDefaultProcess("MousePicking");
    if (m_classReg)
        m_classReg->addReference();
    hkSingleton<hkError>::getInstance().sectionEnd();
}

hkVisualDebugger::~hkVisualDebugger()
{
    shutdown();
    for (int i = 0; i < m_contexts.getSize(); ++i)
        m_contexts[i]->setOwner(HK_NULL);
    m_defaultProcesses.clear();
    if (m_classReg)
        m_classReg->removeReference();
}

void hkVisualDebugger::shutdown()
{
    hkSingleton<hkError>::getInstance().sectionBegin(0x1293adef, "Shuting down Visual Debugger..");
    for (int i = m_clients.getSize() - 1; i >= 0; --i)
    {
        writeStep(i, 0.0f);
        deleteClient(i);
#line 81
        HK_REPORT("Client deleted.");
    }
    if (m_server)
    {
        delete m_server;
        m_server = HK_NULL;
#line 88
        HK_REPORT("Server deleted.");
    }
    hkSingleton<hkError>::getInstance().sectionEnd();
}

void hkVisualDebugger::serve(int port)
{
    hkSingleton<hkError>::getInstance().sectionBegin(0x1293ade8, "Serving");
    if (!m_server)
    {
        m_server = hkSocket::create();
        if (m_server)
        {
            m_server->listen(port);
#line 103
            HK_REPORT("Server created and will poll for new client(s) on port " << port << " every frame");
        }
        else
        {
#line 107
            HK_REPORT("Server could not be created, please check that you platform supports sockets with the hkBase library");
        }
    }
    else
    {
#line 112
        HK_REPORT("Server has already been created, only one server allowed per visual debugger instance");
    }
    hkSingleton<hkError>::getInstance().sectionEnd();
}

void hkVisualDebugger::capture(char const * fileName)
{
    hkSingleton<hkError>::getInstance().sectionBegin(0x1293ade7, "Capturing");
    hkStreamWriter * writer = hkFileSystem::getInstance().openWriter(fileName);
    if (writer && writer->isOk())
    {
#line 125
        HK_REPORT("Capturing simulation state to '" << fileName << "'");
        createClient(HK_NULL, HK_NULL, writer);
        writer->removeReference();
        hkVisualDebuggerClient & client = m_clients.back();
        hkStringBuf message;
        message = "Turning on the following viewers: [";
        for (int i = 0; i < m_defaultProcesses.getSize(); ++i)
        {
            int id = client.m_processHandler->getProcessId(m_defaultProcesses[i]);
            if (id >= 0)
            {
                message.appendJoin(" ", m_defaultProcesses[i], HK_NULL, HK_NULL, HK_NULL, HK_NULL);
                client.m_processHandler->createProcess(id);
            }
        }
        message += "]";
#line 147
        HK_REPORT(message.cString());
    }
    else
    {
#line 151
        HK_REPORT("Capture file '" << fileName << "' could not be opened for writing");
    }
    hkSingleton<hkError>::getInstance().sectionEnd();
}

void hkVisualDebugger::endCapture()
{
    int count = m_clients.getSize();
    for (int i = count - 1; i >= 0; --i)
    {
        hkVisualDebuggerClient & client = m_clients[i];
        if (!client.m_socket)
            deleteClient(i);
    }
}

void hkVisualDebugger::deleteClient(int index)
{
    hkVisualDebuggerClient & client = m_clients[index];
    if (client.m_processHandler)
        client.m_processHandler->removeReference();
    if (client.m_socket)
        client.m_socket->removeReference();
    m_clients.removeAt(index);
}

void hkVisualDebugger::createClient(hkSocket * socket, hkStreamReader * reader, hkStreamWriter * writer)
{
    if (writer)
        hkVersionReporter::sendVersionInformation(writer);
    hkVisualDebuggerClient * client = m_clients.expandBy(1);
    client->m_socket = socket;
    client->m_processHandler = new hkServerProcessHandler(m_contexts, reader, writer);
    client->m_processHandler->registerAllAvailableProcesss();
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i)
    {
        int id = client->m_processHandler->getProcessId(m_defaultProcesses[i].cString());
        if (id >= 0)
            client->m_processHandler->selectProcess(id);
    }
    writeStep(m_clients.getSize() - 1, 0.0f);
}

void hkVisualDebugger::SupressPollForNewClient(bool suppress)
{
    m_suppressPoll = suppress;
}

void hkVisualDebugger::pollForNewClients()
{
    if (m_suppressPoll)
        return;
    if (m_useTimer && m_frameTimer.isRunning())
        m_frameTimer.stop();
    if (m_server)
    {
        hkSocket * socket = m_server->pollForNewClient();
        if (socket)
        {
#line 232
            HK_REPORT("A new network client has been received (host name not available at present)");
            hkStreamWriter & writer = socket->getWriter();
            hkStreamReader & reader = socket->getReader();
            createClient(socket, &reader, &writer);
        }
    }
    if (m_useTimer)
        m_frameTimer.start();
}

void hkVisualDebugger::writeStep(int index, float frameTime)
{
    hkVisualDebuggerClient & client = m_clients[index];
    if (client.m_processHandler->isOk())
    {
        hkDisplaySerializeOStream * stream = client.m_processHandler->m_outStream;
        stream->write32u(5);
        stream->write8u(0);
        stream->writeFloat32(frameTime);
        stream->getStreamWriter()->flush();
    }
}

void hkVisualDebugger::step(float frameTime)
{
    float time = 16.0f;
    if (m_useTimer)
    {
        time = m_frameTimer.getElapsedSeconds() * 1000.0f;
        m_frameTimer.stop();
    }
    m_useTimer = true;
    if (hkMath::fabs(frameTime) > FLT_EPSILON)
        time = frameTime;
    pollForNewClients();
    int count = m_clients.getSize();
    for (int i = count - 1; i >= 0; --i)
    {
        hkVisualDebuggerClient & client = m_clients[i];
        if (client.m_processHandler->isOk())
        {
            client.m_processHandler->step(time);
            writeStep(i, time);
        }
        if (!client.m_processHandler->isOk())
        {
            hkSingleton<hkError>::getInstance().sectionBegin(0x76e3a642, "Client Dies");
#line 288
            HK_REPORT("Client has died, cleaning up (host name not available at present)");
            hkSingleton<hkError>::getInstance().sectionEnd();
            deleteClient(i);
        }
    }
    if (m_useTimer)
    {
        m_frameTimer.reset();
        m_frameTimer.start();
    }
}

void hkVisualDebugger::addDefaultProcess(char const * name)
{
    m_defaultProcesses.expandOne() = name;
}

void hkVisualDebugger::removeDefaultProcess(char const * name)
{
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i)
    {
        if (hkString::strCmp(m_defaultProcesses[i].cString(), name) == 0)
        {
            m_defaultProcesses.removeAt(i);
            return;
        }
    }
    hkSingleton<hkError>::getInstance().sectionBegin(0x76565454, "removeDefaultProcess");
#line 318
    HK_REPORT("The default Process'" << name << "', cannot not be removed from the default process list as it cannot be found!");
    hkSingleton<hkError>::getInstance().sectionEnd();
}

void hkVisualDebugger::addTrackedObject(void * object, hkClass const & klass, char const * group)
{
    hkVisualDebuggerTrackedObject & tracked = m_trackedObjects.expandOne();
    tracked.m_object = object;
    tracked.m_class = &klass;
    for (int i = 0; i < m_callbacks.getSize(); ++i)
        m_callbacks[i](object, &klass, true, m_callbackHandles[i]);
}

void hkVisualDebugger::removeTrackedObject(void * object)
{
    for (int i = 0; i < m_trackedObjects.getSize(); ++i)
    {
        if (m_trackedObjects[i].m_object == object)
        {
            m_trackedObjects.removeAt(i);
            for (int j = 0; j < m_callbacks.getSize(); ++j)
                m_callbacks[j](object, HK_NULL, false, m_callbackHandles[j]);
            break;
        }
    }
}

void hkVisualDebugger::addTrackedObjectCallback(TrackedObjectCallback callback, void * userHandle)
{
    m_callbacks.pushBack(callback);
    m_callbackHandles.pushBack(userHandle);
}

void hkVisualDebugger::removeTrackedObjectCallback(TrackedObjectCallback callback)
{
    int index = m_callbacks.indexOf(callback);
    if (index >= 0)
    {
        m_callbacks.removeAt(index);
        m_callbackHandles.removeAt(index);
    }
}

void hkVisualDebugger::getCurrentProcesses(hkArray<hkProcess *> & processes)
{
    int count = m_clients.getSize();
    for (int i = 0; i < count; ++i)
    {
        hkVisualDebuggerClient & client = m_clients[i];
        if (client.m_processHandler)
        {
            hkArray<hkProcess *> const & list = client.m_processHandler->getProcessList();
            processes.insertAt(processes.getSize(), list.begin(), list.getSize());
        }
    }
}

char const * hkDebugDisplayProcess::getName()
{
    return "Debug Display";
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkVisualDebugger::`RTTI Complete Object Locator'; // "??_R4hkVisualDebugger@@6B@"
// hkVisualDebugger::`RTTI Class Hierarchy Descriptor'; // "??_R3hkVisualDebugger@@8"
// hkVisualDebugger::`RTTI Base Class Array'; // "??_R2hkVisualDebugger@@8"
// hkVisualDebugger::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkVisualDebugger@@8"
// class hkVisualDebugger::`RTTI Type Descriptor'; // "??_R0?AVhkVisualDebugger@@@8"

// public: hkVisualDebugger::hkVisualDebugger(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &, class hkVtableClassRegistry const *);
// public: virtual hkVisualDebugger::~hkVisualDebugger(void);
// public: void hkVisualDebugger::shutdown(void);
// public: void hkVisualDebugger::serve(int);
// public: void hkVisualDebugger::capture(char const *);
// public: void hkVisualDebugger::endCapture(void);
// protected: void hkVisualDebugger::deleteClient(int);
// protected: void hkVisualDebugger::createClient(class hkSocket *, class hkStreamReader *, class hkStreamWriter *);
// public: void hkVisualDebugger::SupressPollForNewClient(bool);
// public: virtual void hkVisualDebugger::pollForNewClients(void);
// protected: void hkVisualDebugger::writeStep(int, float);
// public: virtual void hkVisualDebugger::step(float);
// public: void hkVisualDebugger::addDefaultProcess(char const *);
// public: void hkVisualDebugger::removeDefaultProcess(char const *);
// public: void hkVisualDebugger::addTrackedObject(void *, class hkClass const &, char const *);
// public: void hkVisualDebugger::removeTrackedObject(void *);
// public: void hkVisualDebugger::addTrackedObjectCallback(void (*)(void *, class hkClass const *, class hkBool, void *), void *);
// public: void hkVisualDebugger::removeTrackedObjectCallback(void (*)(void *, class hkClass const *, class hkBool, void *));
// public: void hkVisualDebugger::getCurrentProcesses(class hkArray<class hkProcess *, struct hkContainerHeapAllocator> &);
// public: hkStopwatch::hkStopwatch(char const *);
// public: void hkStopwatch::reset(void);
// public: static char const * hkDebugDisplayProcess::getName(void);
// merged_84813568;
// public: static void hkVisualDebugger::operator delete(void *);
// public: static void * hkServerProcessHandler::operator new(unsigned int);
// public: class hkStreamReader & hkSocket::getReader(void);
// public: class hkStreamWriter & hkSocket::getWriter(void);
// public: void hkStopwatch::start(void);
// public: void hkStopwatch::stop(void);
// public: class hkBool hkStopwatch::isRunning(void) const;
// public: float hkStopwatch::getElapsedSeconds(void) const;
// public: unsigned __int64 hkStopwatch::getElapsedTicks(void) const;
// public: class hkArray<class hkProcess *, struct hkContainerHeapAllocator> const & hkServerProcessHandler::getProcessList(void) const;
// public: hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>(void);
// public: struct hkVisualDebuggerClient * hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkArray<class hkProcessContext *, struct hkContainerHeapAllocator>::hkArray<class hkProcessContext *, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>(void);
// public: struct hkVisualDebuggerTrackedObject & hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::expandOne(void);
// public: hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>::hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>(void);
// ?pushBack@?$hkArray@P6AXPAXPBVhkClass@@VhkBool@@0@ZUhkContainerHeapAllocator@@@@QAAXABQ6AXPAXPBVhkClass@@VhkBool@@0@Z@Z;
// public: hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::hkArray<class hkStringPtr, struct hkContainerHeapAllocator>(void);
// public: class hkStringPtr & hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::expandOne(void);
// public: void hkArray<class hkProcess *, struct hkContainerHeapAllocator>::insertAt(int, class hkProcess *const *, int);
// public: hkArrayBase<struct hkVisualDebuggerClient>::hkArrayBase<struct hkVisualDebuggerClient>(void);
// public: struct hkVisualDebuggerClient & hkArrayBase<struct hkVisualDebuggerClient>::operator[](int);
// public: struct hkVisualDebuggerClient & hkArrayBase<struct hkVisualDebuggerClient>::back(void);
// public: int hkArrayBase<struct hkVisualDebuggerClient>::getSize(void) const;
// public: void hkArrayBase<struct hkVisualDebuggerClient>::removeAt(int);
// public: struct hkVisualDebuggerClient * hkArrayBase<struct hkVisualDebuggerClient>::_expandBy(class hkMemoryAllocator &, int);
// public: hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::~hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkVisualDebuggerClient>::~hkArrayBase<struct hkVisualDebuggerClient>(void);
// public: hkArrayBase<class hkProcessContext *>::hkArrayBase<class hkProcessContext *>(void);
// public: class hkProcessContext *& hkArrayBase<class hkProcessContext *>::operator[](int);
// public: class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> & hkArray<class hkProcessContext *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: hkArrayBase<struct hkVisualDebuggerTrackedObject>::hkArrayBase<struct hkVisualDebuggerTrackedObject>(void);
// public: struct hkVisualDebuggerTrackedObject & hkArrayBase<struct hkVisualDebuggerTrackedObject>::operator[](int);
// public: int hkArrayBase<struct hkVisualDebuggerTrackedObject>::getSize(void) const;
// public: void hkArrayBase<struct hkVisualDebuggerTrackedObject>::removeAt(int);
// public: struct hkVisualDebuggerTrackedObject & hkArrayBase<struct hkVisualDebuggerTrackedObject>::_expandOne(class hkMemoryAllocator &);
// public: hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::~hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkVisualDebuggerTrackedObject>::~hkArrayBase<struct hkVisualDebuggerTrackedObject>(void);
// public: hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>(void);
// public: void (*& hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::operator[](int))(void *, class hkClass const *, class hkBool, void *);
// public: int hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::getSize(void) const;
// public: void hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::removeAt(int);
// ?indexOf@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QBAHABQ6AXPAXPBVhkClass@@VhkBool@@0@ZHH@Z;
// ?_pushBack@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAXAAVhkMemoryAllocator@@ABQ6AXPAXPBVhkClass@@VhkBool@@1@Z@Z;
// public: hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>::~hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::~hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>(void);
// public: hkArrayBase<class hkStringPtr>::hkArrayBase<class hkStringPtr>(void);
// public: class hkStringPtr & hkArrayBase<class hkStringPtr>::operator[](int);
// public: int hkArrayBase<class hkStringPtr>::getSize(void) const;
// public: void hkArrayBase<class hkStringPtr>::removeAt(int);
// public: class hkStringPtr & hkArrayBase<class hkStringPtr>::_expandOne(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkProcess *>::getSize(void) const;
// public: void hkArrayBase<class hkProcess *>::_insertAt(class hkMemoryAllocator &, int, class hkProcess *const *, int);
// public: class hkProcess *const * hkArrayBase<class hkProcess *>::begin(void) const;
// public: void hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkVisualDebuggerClient>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkVisualDebuggerClient>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkVisualDebuggerClient>(struct hkVisualDebuggerClient *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkVisualDebuggerClient>(struct hkVisualDebuggerClient *, int, struct hkTraitBool<0>);
// protected: class hkArrayBase<class hkProcessContext *> & hkArrayBase<class hkProcessContext *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkProcessContext *> const &, struct hkTraitBool<1>);
// public: int hkArrayBase<struct hkVisualDebuggerTrackedObject>::getCapacity(void) const;
// public: void hkArrayBase<struct hkVisualDebuggerTrackedObject>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkVisualDebuggerTrackedObject>(struct hkVisualDebuggerTrackedObject *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkVisualDebuggerTrackedObject>(struct hkVisualDebuggerTrackedObject *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::getCapacity(void) const;
// public: void hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<void (*)(void *, class hkClass const *, class hkBool, void *)>(void (**)(void *, class hkClass const *, class hkBool, void *), int, struct hkTraitBool<1>);
// ??$constructWithCopy@P6AXPAXPBVhkClass@@VhkBool@@0@Z@hkArrayUtil@@SAXPAP6AXPAXPBVhkClass@@VhkBool@@0@ZHABQ6AX0120@ZU?$hkTraitBool@$00@@@Z;
// public: static void hkArrayUtil::construct<class hkStringPtr>(class hkStringPtr *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<class hkProcess *>::_spliceInto(class hkMemoryAllocator &, int, int, class hkProcess *const *, int);
// public: int hkArrayBase<struct hkVisualDebuggerClient>::getCapacity(void) const;
// public: void hkArrayBase<struct hkVisualDebuggerClient>::clear(void);
// public: static void hkArrayBase<class hkProcessContext *>::copy(class hkProcessContext **, class hkProcessContext *const *, int);
// public: void hkArrayBase<struct hkVisualDebuggerTrackedObject>::clear(void);
// public: void hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::clear(void);
// public: int hkArrayBase<class hkProcess *>::getCapacity(void) const;
// public: void hkArrayBase<class hkProcess *>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<class hkProcess *>(class hkProcess **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithArray<class hkProcess *>(class hkProcess **, int, class hkProcess *const *, struct hkTraitBool<1>);

//public: hkVisualDebugger::hkVisualDebugger(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &, class hkVtableClassRegistry const *)
//{
//    mangled_ppc("??0hkVisualDebugger@@QAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@PBVhkVtableClassRegistry@@@Z");
//};

//public: virtual hkVisualDebugger::~hkVisualDebugger(void)
//{
//    mangled_ppc("??1hkVisualDebugger@@UAA@XZ");
//};

//public: void hkVisualDebugger::shutdown(void)
//{
//    mangled_ppc("?shutdown@hkVisualDebugger@@QAAXXZ");
//};

//public: void hkVisualDebugger::serve(int)
//{
//    mangled_ppc("?serve@hkVisualDebugger@@QAAXH@Z");
//};

//public: void hkVisualDebugger::capture(char const *)
//{
//    mangled_ppc("?capture@hkVisualDebugger@@QAAXPBD@Z");
//};

//public: void hkVisualDebugger::endCapture(void)
//{
//    mangled_ppc("?endCapture@hkVisualDebugger@@QAAXXZ");
//};

//protected: void hkVisualDebugger::deleteClient(int)
//{
//    mangled_ppc("?deleteClient@hkVisualDebugger@@IAAXH@Z");
//};

//protected: void hkVisualDebugger::createClient(class hkSocket *, class hkStreamReader *, class hkStreamWriter *)
//{
//    mangled_ppc("?createClient@hkVisualDebugger@@IAAXPAVhkSocket@@PAVhkStreamReader@@PAVhkStreamWriter@@@Z");
//};

//public: void hkVisualDebugger::SupressPollForNewClient(bool)
//{
//    mangled_ppc("?SupressPollForNewClient@hkVisualDebugger@@QAAX_N@Z");
//};

//public: virtual void hkVisualDebugger::pollForNewClients(void)
//{
//    mangled_ppc("?pollForNewClients@hkVisualDebugger@@UAAXXZ");
//};

//protected: void hkVisualDebugger::writeStep(int, float)
//{
//    mangled_ppc("?writeStep@hkVisualDebugger@@IAAXHM@Z");
//};

//public: virtual void hkVisualDebugger::step(float)
//{
//    mangled_ppc("?step@hkVisualDebugger@@UAAXM@Z");
//};

//public: void hkVisualDebugger::addDefaultProcess(char const *)
//{
//    mangled_ppc("?addDefaultProcess@hkVisualDebugger@@QAAXPBD@Z");
//};

//public: void hkVisualDebugger::removeDefaultProcess(char const *)
//{
//    mangled_ppc("?removeDefaultProcess@hkVisualDebugger@@QAAXPBD@Z");
//};

//public: void hkVisualDebugger::addTrackedObject(void *, class hkClass const &, char const *)
//{
//    mangled_ppc("?addTrackedObject@hkVisualDebugger@@QAAXPAXABVhkClass@@PBD@Z");
//};

//public: void hkVisualDebugger::removeTrackedObject(void *)
//{
//    mangled_ppc("?removeTrackedObject@hkVisualDebugger@@QAAXPAX@Z");
//};

//public: void hkVisualDebugger::addTrackedObjectCallback(void (*)(void *, class hkClass const *, class hkBool, void *), void *)
//{
//    mangled_ppc("?addTrackedObjectCallback@hkVisualDebugger@@QAAXP6AXPAXPBVhkClass@@VhkBool@@0@Z0@Z");
//};

//public: void hkVisualDebugger::removeTrackedObjectCallback(void (*)(void *, class hkClass const *, class hkBool, void *))
//{
//    mangled_ppc("?removeTrackedObjectCallback@hkVisualDebugger@@QAAXP6AXPAXPBVhkClass@@VhkBool@@0@Z@Z");
//};

//public: void hkVisualDebugger::getCurrentProcesses(class hkArray<class hkProcess *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getCurrentProcesses@hkVisualDebugger@@QAAXAAV?$hkArray@PAVhkProcess@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: hkStopwatch::hkStopwatch(char const *)
//{
//    mangled_ppc("??0hkStopwatch@@QAA@PBD@Z");
//};

//public: void hkStopwatch::reset(void)
//{
//    mangled_ppc("?reset@hkStopwatch@@QAAXXZ");
//};

//public: static char const * hkDebugDisplayProcess::getName(void)
//{
//    mangled_ppc("?getName@hkDebugDisplayProcess@@SAPBDXZ");
//};

//merged_84813568
//{
//    mangled_ppc("merged_84813568");
//};

//public: static void hkVisualDebugger::operator delete(void *)
//{
//    mangled_ppc("??3hkVisualDebugger@@SAXPAX@Z");
//};

//public: static void * hkServerProcessHandler::operator new(unsigned int)
//{
//    mangled_ppc("??2hkServerProcessHandler@@SAPAXI@Z");
//};

//public: class hkStreamReader & hkSocket::getReader(void)
//{
//    mangled_ppc("?getReader@hkSocket@@QAAAAVhkStreamReader@@XZ");
//};

//public: class hkStreamWriter & hkSocket::getWriter(void)
//{
//    mangled_ppc("?getWriter@hkSocket@@QAAAAVhkStreamWriter@@XZ");
//};

//public: void hkStopwatch::start(void)
//{
//    mangled_ppc("?start@hkStopwatch@@QAAXXZ");
//};

//public: void hkStopwatch::stop(void)
//{
//    mangled_ppc("?stop@hkStopwatch@@QAAXXZ");
//};

//public: class hkBool hkStopwatch::isRunning(void) const
//{
//    mangled_ppc("?isRunning@hkStopwatch@@QBA?AVhkBool@@XZ");
//};

//public: float hkStopwatch::getElapsedSeconds(void) const
//{
//    mangled_ppc("?getElapsedSeconds@hkStopwatch@@QBAMXZ");
//};

//public: unsigned __int64 hkStopwatch::getElapsedTicks(void) const
//{
//    mangled_ppc("?getElapsedTicks@hkStopwatch@@QBA_KXZ");
//};

//public: class hkArray<class hkProcess *, struct hkContainerHeapAllocator> const & hkServerProcessHandler::getProcessList(void) const
//{
//    mangled_ppc("?getProcessList@hkServerProcessHandler@@QBAABV?$hkArray@PAVhkProcess@@UhkContainerHeapAllocator@@@@XZ");
//};

//public: hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UhkVisualDebuggerClient@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkVisualDebuggerClient * hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@UhkVisualDebuggerClient@@UhkContainerHeapAllocator@@@@QAAPAUhkVisualDebuggerClient@@H@Z");
//};

//public: hkArray<class hkProcessContext *, struct hkContainerHeapAllocator>::hkArray<class hkProcessContext *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UhkVisualDebuggerTrackedObject@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkVisualDebuggerTrackedObject & hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UhkVisualDebuggerTrackedObject@@UhkContainerHeapAllocator@@@@QAAAAUhkVisualDebuggerTrackedObject@@XZ");
//};

//public: hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>::hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@P6AXPAXPBVhkClass@@VhkBool@@0@ZUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//?pushBack@?$hkArray@P6AXPAXPBVhkClass@@VhkBool@@0@ZUhkContainerHeapAllocator@@@@QAAXABQ6AXPAXPBVhkClass@@VhkBool@@0@Z@Z
//{
//    mangled_ppc("?pushBack@?$hkArray@P6AXPAXPBVhkClass@@VhkBool@@0@ZUhkContainerHeapAllocator@@@@QAAXABQ6AXPAXPBVhkClass@@VhkBool@@0@Z@Z");
//};

//public: hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::hkArray<class hkStringPtr, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@VhkStringPtr@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: class hkStringPtr & hkArray<class hkStringPtr, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@VhkStringPtr@@UhkContainerHeapAllocator@@@@QAAAAVhkStringPtr@@XZ");
//};

//public: void hkArray<class hkProcess *, struct hkContainerHeapAllocator>::insertAt(int, class hkProcess *const *, int)
//{
//    mangled_ppc("?insertAt@?$hkArray@PAVhkProcess@@UhkContainerHeapAllocator@@@@QAAXHPBQAVhkProcess@@H@Z");
//};

//public: hkArrayBase<struct hkVisualDebuggerClient>::hkArrayBase<struct hkVisualDebuggerClient>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkVisualDebuggerClient@@@@QAA@XZ");
//};

//public: struct hkVisualDebuggerClient & hkArrayBase<struct hkVisualDebuggerClient>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAAAUhkVisualDebuggerClient@@H@Z");
//};

//public: struct hkVisualDebuggerClient & hkArrayBase<struct hkVisualDebuggerClient>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAAAUhkVisualDebuggerClient@@XZ");
//};

//public: int hkArrayBase<struct hkVisualDebuggerClient>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UhkVisualDebuggerClient@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkVisualDebuggerClient>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAXH@Z");
//};

//public: struct hkVisualDebuggerClient * hkArrayBase<struct hkVisualDebuggerClient>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAPAUhkVisualDebuggerClient@@AAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::~hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkVisualDebuggerClient@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkVisualDebuggerClient>::~hkArrayBase<struct hkVisualDebuggerClient>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkVisualDebuggerClient@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkProcessContext *>::hkArrayBase<class hkProcessContext *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkProcessContext@@@@QAA@XZ");
//};

//public: class hkProcessContext *& hkArrayBase<class hkProcessContext *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkProcessContext@@@@QAAAAPAVhkProcessContext@@H@Z");
//};

//public: class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> & hkArray<class hkProcessContext *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: hkArrayBase<struct hkVisualDebuggerTrackedObject>::hkArrayBase<struct hkVisualDebuggerTrackedObject>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAA@XZ");
//};

//public: struct hkVisualDebuggerTrackedObject & hkArrayBase<struct hkVisualDebuggerTrackedObject>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAAAAUhkVisualDebuggerTrackedObject@@H@Z");
//};

//public: int hkArrayBase<struct hkVisualDebuggerTrackedObject>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkVisualDebuggerTrackedObject>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAAXH@Z");
//};

//public: struct hkVisualDebuggerTrackedObject & hkArrayBase<struct hkVisualDebuggerTrackedObject>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAAAAUhkVisualDebuggerTrackedObject@@AAVhkMemoryAllocator@@@Z");
//};

//public: hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::~hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkVisualDebuggerTrackedObject@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkVisualDebuggerTrackedObject>::~hkArrayBase<struct hkVisualDebuggerTrackedObject>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAA@XZ");
//};

//public: hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAA@XZ");
//};

//public: void (*& hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::operator[](int))(void *, class hkClass const *, class hkBool, void *)
//{
//    mangled_ppc("??A?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAAAP6AXPAXPBVhkClass@@VhkBool@@0@ZH@Z");
//};

//public: int hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QBAHXZ");
//};

//public: void hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAXH@Z");
//};

//?indexOf@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QBAHABQ6AXPAXPBVhkClass@@VhkBool@@0@ZHH@Z
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QBAHABQ6AXPAXPBVhkClass@@VhkBool@@0@ZHH@Z");
//};

//?_pushBack@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAXAAVhkMemoryAllocator@@ABQ6AXPAXPBVhkClass@@VhkBool@@1@Z@Z
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAXAAVhkMemoryAllocator@@ABQ6AXPAXPBVhkClass@@VhkBool@@1@Z@Z");
//};

//public: hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>::~hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@P6AXPAXPBVhkClass@@VhkBool@@0@ZUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::~hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAA@XZ");
//};

//public: hkArrayBase<class hkStringPtr>::hkArrayBase<class hkStringPtr>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkStringPtr@@@@QAA@XZ");
//};

//public: class hkStringPtr & hkArrayBase<class hkStringPtr>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@VhkStringPtr@@@@QAAAAVhkStringPtr@@H@Z");
//};

//public: int hkArrayBase<class hkStringPtr>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkStringPtr@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkStringPtr>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@VhkStringPtr@@@@QAAXH@Z");
//};

//public: class hkStringPtr & hkArrayBase<class hkStringPtr>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@VhkStringPtr@@@@QAAAAVhkStringPtr@@AAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkProcess *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkProcess@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkProcess *>::_insertAt(class hkMemoryAllocator &, int, class hkProcess *const *, int)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@PAVhkProcess@@@@QAAXAAVhkMemoryAllocator@@HPBQAVhkProcess@@H@Z");
//};

//public: class hkProcess *const * hkArrayBase<class hkProcess *>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAVhkProcess@@@@QBAPBQAVhkProcess@@XZ");
//};

//public: void hkArray<struct hkVisualDebuggerClient, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkVisualDebuggerClient@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkVisualDebuggerTrackedObject@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<void (*)(void *, class hkClass const *, class hkBool, void *), struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@P6AXPAXPBVhkClass@@VhkBool@@0@ZUhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkVisualDebuggerClient>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkVisualDebuggerClient>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkVisualDebuggerClient>(struct hkVisualDebuggerClient *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkVisualDebuggerClient@@@hkArrayUtil@@SAXPAUhkVisualDebuggerClient@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkVisualDebuggerClient>(struct hkVisualDebuggerClient *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UhkVisualDebuggerClient@@@hkArrayUtil@@SAXPAUhkVisualDebuggerClient@@HU?$hkTraitBool@$0A@@@@Z");
//};

//protected: class hkArrayBase<class hkProcessContext *> & hkArrayBase<class hkProcessContext *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkProcessContext *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PAVhkProcessContext@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<struct hkVisualDebuggerTrackedObject>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkVisualDebuggerTrackedObject>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkVisualDebuggerTrackedObject>(struct hkVisualDebuggerTrackedObject *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkVisualDebuggerTrackedObject@@@hkArrayUtil@@SAXPAUhkVisualDebuggerTrackedObject@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkVisualDebuggerTrackedObject>(struct hkVisualDebuggerTrackedObject *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UhkVisualDebuggerTrackedObject@@@hkArrayUtil@@SAXPAUhkVisualDebuggerTrackedObject@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QBAHXZ");
//};

//public: void hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<void (*)(void *, class hkClass const *, class hkBool, void *)>(void (**)(void *, class hkClass const *, class hkBool, void *), int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@P6AXPAXPBVhkClass@@VhkBool@@0@Z@hkArrayUtil@@SAXPAP6AXPAXPBVhkClass@@VhkBool@@0@ZHU?$hkTraitBool@$00@@@Z");
//};

//??$constructWithCopy@P6AXPAXPBVhkClass@@VhkBool@@0@Z@hkArrayUtil@@SAXPAP6AXPAXPBVhkClass@@VhkBool@@0@ZHABQ6AX0120@ZU?$hkTraitBool@$00@@@Z
//{
//    mangled_ppc("??$constructWithCopy@P6AXPAXPBVhkClass@@VhkBool@@0@Z@hkArrayUtil@@SAXPAP6AXPAXPBVhkClass@@VhkBool@@0@ZHABQ6AX0120@ZU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkStringPtr>(class hkStringPtr *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@VhkStringPtr@@@hkArrayUtil@@SAXPAVhkStringPtr@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<class hkProcess *>::_spliceInto(class hkMemoryAllocator &, int, int, class hkProcess *const *, int)
//{
//    mangled_ppc("?_spliceInto@?$hkArrayBase@PAVhkProcess@@@@QAAXAAVhkMemoryAllocator@@HHPBQAVhkProcess@@H@Z");
//};

//public: int hkArrayBase<struct hkVisualDebuggerClient>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkVisualDebuggerClient@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkVisualDebuggerClient>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkVisualDebuggerClient@@@@QAAXXZ");
//};

//public: static void hkArrayBase<class hkProcessContext *>::copy(class hkProcessContext **, class hkProcessContext *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PAVhkProcessContext@@@@SAXPAPAVhkProcessContext@@PBQAV2@H@Z");
//};

//public: void hkArrayBase<struct hkVisualDebuggerTrackedObject>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QAAXXZ");
//};

//public: void hkArrayBase<void (*)(void *, class hkClass const *, class hkBool, void *)>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@P6AXPAXPBVhkClass@@VhkBool@@0@Z@@QAAXXZ");
//};

//public: int hkArrayBase<class hkProcess *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkProcess@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkProcess *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAVhkProcess@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<class hkProcess *>(class hkProcess **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkProcess@@@hkArrayUtil@@SAXPAPAVhkProcess@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithArray<class hkProcess *>(class hkProcess **, int, class hkProcess *const *, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithArray@PAVhkProcess@@@hkArrayUtil@@SAXPAPAVhkProcess@@HPBQAV1@U?$hkTraitBool@$00@@@Z");
//};

