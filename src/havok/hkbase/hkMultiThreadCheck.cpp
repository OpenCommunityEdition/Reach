/* ---------- headers */

#include "havok\hkbase\hkMultiThreadCheck.h"
#include "havok\hkbase\hkWin32CriticalSection.h"
#include "havok\hkbase\hkWin32Thread.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryRouter.h"

#define __FILE_HAVOK__ ".\\DebugUtil\\MultiThreadCheck\\hkMultiThreadCheck.cpp"

#define HK_THREAD_ASSERT(line, id, cond, msg) \
    do { \
        if (!(cond)) \
        { \
            char buf[512]; \
            hkErrStream ostr(buf, sizeof(buf)); \
            ostr << #cond << "\n"; \
            ostr << msg; \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, buf, __FILE_HAVOK__, line)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- globals */

hkCriticalSection * hkMultiThreadCheck::m_criticalSection;

/* ---------- public code */

void hkMultiThreadCheck::staticInit()
{
    m_criticalSection = new hkCriticalSection(1000);
}

void hkMultiThreadCheck::staticQuit()
{
    if (m_criticalSection)
    {
        delete m_criticalSection;
        m_criticalSection = HK_NULL;
    }
}

void hkMultiThreadCheck::markForReadImpl(ReadMode mode)
{
    switch (m_threadId)
    {
    case DISABLED:
        return;
    case MARKED_RO_SELF_ONLY:

        HK_THREAD_ASSERT(40, 0xf032df30, mode != RECURSIVE, "You cannot turn a multithread mark from a read only non recursive mark to a recursive mark");
    case MARKED_RO:
    case UNMARKED:
        m_criticalSection->enter();
        m_threadId = mode == RECURSIVE ? MARKED_RO : MARKED_RO_SELF_ONLY;
        break;
    default:
        {
            m_criticalSection->enter();
            hkUint32 threadId = (hkUint32)(hkThread::getMyThreadId() & 0xffffffff);

            HK_THREAD_ASSERT(55, 0xf02132df, threadId == m_threadId, "Your object is already marked for write by another thread, you have to create a critical section around the havok object to avoid conflicts");
        }
    }
    m_markBitStack <<= 1;
    ++m_markCount;

    {
        const int maxDepth = 16;
        HK_THREAD_ASSERT(64, 0x63280484, m_markCount <= maxDepth, "Mark nesting too deep. Marks can only be nested up to a maximum depth of " << maxDepth);
    }
    m_criticalSection->leave();
}

void hkMultiThreadCheck::markForWriteImpl()
{
    if (m_threadId == DISABLED)
        return;
    hkCriticalSectionLock lock(m_criticalSection);

    HK_THREAD_ASSERT(79, 0xf02de43e, m_threadId != (hkUint32)MARKED_RO && m_threadId != (hkUint32)MARKED_RO_SELF_ONLY, "You cannot turn a markForRead into a markForWrite");
    hkUint32 threadId = (hkUint32)(hkThread::getMyThreadId() & 0xffffffff);
    m_markBitStack = (m_markBitStack << 1) | 1;
    ++m_markCount;

    {
        const int maxDepth = 16;
        HK_THREAD_ASSERT(88, 0x54479d9c, m_markCount <= maxDepth, "Mark nesting too deep. Marks can only be nested up to a maximum depth of " << maxDepth);
    }
    if (m_threadId == UNMARKED)
        m_threadId = threadId;
    else
    {

        HK_THREAD_ASSERT(97, 0xf02132ff, threadId == m_threadId, "Your object is already marked for write by another thread, you have to create a critical section around the havok object to avoid conflicts");
    }
}

bool hkMultiThreadCheck::isMarkedForWriteImpl()
{
    if (m_threadId == DISABLED)
        return true;
    hkCriticalSectionLock lock(m_criticalSection);
    hkUint32 threadId = (hkUint32)(hkThread::getMyThreadId() & 0xffffffff);
    if (m_threadId == threadId)
        return true;
    return false;
}

void hkMultiThreadCheck::unmarkForReadImpl()
{
    if (m_threadId == DISABLED)
        return;
    hkCriticalSectionLock lock(m_criticalSection);

    HK_THREAD_ASSERT(130, 0xf043d534, m_markCount > 0, "Unbalanced mark/unmark: Missing markForRead.  Make sure HK_DEBUG_MULTI_THREADING is defined if mixing Release and Debug libs. See hkMultiThreadCheck.h for more info.");
    HK_THREAD_ASSERT(131, 0x54006467, (m_markBitStack & 1) == 0, "Calling unmark for read on a write mark.");
    --m_markCount;
    m_markBitStack >>= 1;
    if (m_markCount == 0)
    {

        HK_THREAD_ASSERT(138, 0xf02e32df, hkUint32(MARKED_RO) == m_threadId || hkUint32(MARKED_RO_SELF_ONLY) == m_threadId, "Your object was marked by a different thread");
        m_threadId = UNMARKED;
    }
}

void hkMultiThreadCheck::unmarkForWriteImpl()
{
    if (m_threadId == DISABLED)
        return;
    hkCriticalSectionLock lock(m_criticalSection);

    HK_THREAD_ASSERT(154, 0xf043d534, m_markCount > 0, "Unbalanced mark/unmark: Missing markForWrite.  Make sure HK_DEBUG_MULTI_THREADING is defined if mixing Release and Debug libs. See hkMultiThreadCheck.h for more info.");
    HK_THREAD_ASSERT(155, 0x717c3b1d, (m_markBitStack & 1) != 0, "Calling unmark for write on a read mark.");
    --m_markCount;
    m_markBitStack >>= 1;

    HK_THREAD_ASSERT(160, 0xf02e32e0, ( ((hkUint32)( hkThread::getMyThreadId() & 0xffffffff )) == m_threadId ), "Your object was marked by a different thread");
    if (m_markCount == 0)
        m_threadId = UNMARKED;
}

void hkMultiThreadCheck::accessCheck(AccessType type) const
{
    hkMultiThreadCheck const * check = this;
    hkUint32 threadid = check->m_threadId;
    if (type == HK_ACCESS_IGNORE || threadid == DISABLED)
        return;

    HK_THREAD_ASSERT(177, 0xf043d534, threadid != (hkUint32)UNMARKED, "MarkForRead MarkForWrite missing. Make sure HK_DEBUG_MULTI_THREADING is defined if mixing Release and Debug libs. See hkMultiThreadCheck.h for more info.");
    if (threadid == MARKED_RO || threadid == MARKED_RO_SELF_ONLY)
    {

        HK_THREAD_ASSERT(181, 0xf043d534, type == HK_ACCESS_RO, "Requesting a write access to a read only mark. Make sure HK_DEBUG_MULTI_THREADING is defined if mixing Release and Debug libs. See hkMultiThreadCheck.h for more info.");
    }
    else
    {

        HK_THREAD_ASSERT(186, 0xf02e32e1, ((hkUint32)( hkThread::getMyThreadId() & 0xffffffff )) == threadid, "Your object was write marked by a different thread");
    }
}

void hkMultiThreadCheck::accessCheckWithParent(hkMultiThreadCheck const * parent, AccessType parentType, hkMultiThreadCheck const & child, AccessType type)
{
    if (!parent)
        return;
    hkUint32 parentId = parent->m_threadId;
    if (parentId == DISABLED)
        return;
    if (parentId != MARKED_RO_SELF_ONLY)
    {
        parent->accessCheck(parentType);
        if (parentType >= type)
            return;
    }
    while (true)
    {
        if (type == HK_ACCESS_IGNORE)
            break;
        if (parentId == DISABLED)
            break;
        if (parentId == UNMARKED)
            break;
        if (parentId == MARKED_RO_SELF_ONLY)
            break;
        if (parentId == MARKED_RO)
        {
            if (type == HK_ACCESS_RO)
                return;
            break;
        }

        HK_THREAD_ASSERT(238, 0xf02e32e2, ((hkUint32)( hkThread::getMyThreadId() & 0xffffffff )) == parentId, "Your object was write marked by a different thread");
        return;
    }
    child.accessCheck(type);
}

void hkMultiThreadCheck::disableChecks()
{
    m_threadId = DISABLED;
}

void hkMultiThreadCheck::enableChecks()
{
    if (m_threadId != DISABLED)
        return;
    m_threadId = UNMARKED;
    m_markCount = 0;
}

bool hkMultiThreadCheck::isCheckingEnabled() const
{
    return m_threadId != DISABLED;
}

void * hkCriticalSection::operator new(unsigned int nbytes)
{
    if (nbytes != sizeof(hkCriticalSection))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkCriticalSection)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Thread/CriticalSection/hkCriticalSection.h", 53))
            __debugbreak();
    }
    void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    return p;
}

hkCriticalSectionLock::hkCriticalSectionLock(hkCriticalSection * section) :
    m_section(section)
{
    section->enter();
}

hkCriticalSectionLock::~hkCriticalSectionLock()
{
    m_section->leave();
}
