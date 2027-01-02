/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkStackTracer.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkSingletonInline.h"
#include "havok/hkbase/hkString.h"

#include <xtl.h>
#include <xbdm.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char s_instanceBuffer[sizeof(hkStackTracer)];
static hkUlong s_moduleBase;

template<> hkStackTracer * hkSingleton<hkStackTracer>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkStackTracer(
    "hkStackTracer", HK_NULL, reinterpret_cast<void **>(&hkSingleton<hkStackTracer>::s_instance));

/* ---------- public code */

hkStackTracer::CallTree::Node::Node()
    : m_address(0), m_parent(-1), m_firstChild(-1), m_nextSibling(-1)
{
}

int hkStackTracer::CallTree::insertCallStack(hkUlong const * trace, int depth)
{
    if (m_nodes.getSize() == 0)
    {
        m_nodes._setSize(*m_allocator, 1);
    }

    int cur = 0;
    for (int i = depth - 1; i >= 0; --i)
    {
        hkUlong addr = trace[i];
        int child = -1;
        for (int j = m_nodes[cur].m_firstChild; j > 0; j = m_nodes[j].m_nextSibling)
        {
            if (m_nodes[j].m_address == addr)
            {
                child = j;
                break;
            }
        }
        if (child == -1)
        {
            child = m_nodes.getSize();
            Node & node = m_nodes._expandOne(*m_allocator);
            node.m_address = addr;
            node.m_parent = cur;
            node.m_nextSibling = m_nodes[cur].m_firstChild;
            m_nodes[cur].m_firstChild = child;
        }
        cur = child;
    }
    return cur;
}

int hkStackTracer::CallTree::getCallStack(int traceId, hkUlong * trace, int capacity) const
{
    int count = 0;
    int cur = traceId;
    while (count < capacity && cur > 0)
    {
        trace[count] = m_nodes[cur].m_address;
        ++count;
        cur = m_nodes[cur].m_parent;
    }
    return count;
}

int hkStackTracer::CallTree::insertCallStack(hkStackTracer & tracer)
{
    hkUlong trace[64];
    int depth = tracer.getStackTrace(trace, 64);
    if (depth > 0)
    {
        return insertCallStack(trace + 1, depth - 1);
    }
    return 0;
}

hkStackTracer::hkStackTracer()
{
    PDM_WALK_MODULES walk = NULL;
    DMN_MODLOAD modLoad;
    HRESULT hr;
    while ((hr = DmWalkLoadedModules(&walk, &modLoad)) == XBDM_NOERR)
    {
        s_moduleBase = reinterpret_cast<hkUlong>(modLoad.BaseAddress);
    }
    if (hr != XBDM_ENDOFLIST)
    {
        __debugbreak();
    }
    DmCloseLoadedModules(walk);
}

hkStackTracer::~hkStackTracer()
{
}

void hkStackTracer::dumpStackTrace(unsigned long const * trace, int count, void (*output)(char const *, void *), void * context) const
{
    char buf[16];
    while (count--)
    {
        hkUlong addr = *trace;
        hkString::snprintf(buf, sizeof(buf), "0x%08X\n", addr);
        ++trace;
        output(buf, context);
    }
}

int hkStackTracer::getStackTrace(unsigned long * trace, int maxTrace)
{
    if (!trace)
    {
        __debugbreak();
        return 0;
    }

    const hkUlong baseOffset = 0x00400000;
    HRESULT hr = DmCaptureStackBackTrace(maxTrace, reinterpret_cast<PVOID *>(trace));
    if (hr != XBDM_NOERR)
    {
        __debugbreak();
        return 0;
    }

    int i;
    for (i = 0; trace[i] != 0 && i < maxTrace; ++i)
    {
        trace[i] += baseOffset;
        trace[i] -= s_moduleBase;
    }
    return i;
}

void hkStackTracer::refreshSymbols()
{
}

hkStackTracer * hkStackTracer::create()
{
    return new (s_instanceBuffer) hkStackTracer();
}

void * hkStackTracer::operator new(unsigned int size, void * storage)
{
    return storage;
}

void hkStackTracer::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}
