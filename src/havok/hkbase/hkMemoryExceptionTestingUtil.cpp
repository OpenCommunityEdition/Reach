/* ---------- headers */

#include "havok\hkbase\hkMemoryExceptionTestingUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

hkMemoryExceptionTestingUtil * hkMemoryExceptionTestingUtil::s_instance = 0;
hkMemoryAllocator::MemoryState hkOutOfMemoryState = static_cast<hkMemoryAllocator::MemoryState>(0);

/* ---------- public code */

void hkSetOutOfMemoryState(hkMemoryAllocator::MemoryState state)
{
    int debugState = 0;
    if (state != hkOutOfMemoryState)
    {
        debugState = 2;
    }
    hkOutOfMemoryState = state;
}

hkMemoryExceptionTestingUtil::hkMemoryExceptionTestingUtil()
    : m_frameCounter(0)
{
    m_frameCounter = 0;
    m_outOfMemory = false;
    m_allowMemoryExceptions = false;
}

hkMemoryExceptionTestingUtil::~hkMemoryExceptionTestingUtil()
{
}

void hkMemoryExceptionTestingUtil::create()
{
    delete s_instance;
    s_instance = new hkMemoryExceptionTestingUtil();
}

void hkMemoryExceptionTestingUtil::destroy()
{
    delete s_instance;
    s_instance = 0;
}

hkMemoryExceptionTestingUtil & hkMemoryExceptionTestingUtil::getInstance()
{
    return *s_instance;
}

void hkMemoryExceptionTestingUtil::startNewDemoImpl()
{
    m_frameCounter = 0;
    for (int i = 0; i < MAX_CHECK_ID; i++)
    {
        m_wasCheckIdThrown[i] = false;
    }
}

void hkMemoryExceptionTestingUtil::startFrameImpl()
{
    m_outOfMemory = false;
    m_frameCounter++;
}

void hkMemoryExceptionTestingUtil::endFrameImpl()
{
}

void hkMemoryExceptionTestingUtil::allowMemoryExceptionsImpl(bool allowMemExceptions)
{
    m_allowMemoryExceptions = allowMemExceptions;
}

bool hkMemoryExceptionTestingUtil::isMemoryAvailableImpl(int id)
{
    if (m_outOfMemory && m_allowMemoryExceptions)
    {
        return false;
    }
    if (m_frameCounter > MAX_CHECK_ID && (m_frameCounter % 3) == 0 && m_allowMemoryExceptions && !m_wasCheckIdThrown[id])
    {
        m_wasCheckIdThrown[id] = true;
        m_outOfMemory = true;
        return false;
    }
    return true;
}

/* ---------- private code */
