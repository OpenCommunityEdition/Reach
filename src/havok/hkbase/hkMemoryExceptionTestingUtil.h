#pragma once
#ifndef __HKMEMORYEXCEPTIONTESTINGUTIL_H__
#define __HKMEMORYEXCEPTIONTESTINGUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryAllocator.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkNew.h"

/* ---------- constants */

/* ---------- definitions */

extern hkMemoryAllocator::MemoryState hkOutOfMemoryState;

void hkSetOutOfMemoryState(hkMemoryAllocator::MemoryState state);

inline hkMemoryAllocator::MemoryState hkGetOutOfMemoryState()
{
    return hkOutOfMemoryState;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/DebugUtil/MemoryExceptionTestingUtil/hkMemoryExceptionTestingUtil.h"

class hkMemoryExceptionTestingUtil
{
public:
#line 62
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMemoryExceptionTestingUtil);
#line 35

    hkMemoryExceptionTestingUtil();
    ~hkMemoryExceptionTestingUtil();

    static void create();
    static void destroy();
    static hkMemoryExceptionTestingUtil & getInstance();

    static void startNewDemo()
    {
        if (s_instance)
            s_instance->startNewDemoImpl();
    }

    static void startFrame()
    {
        if (s_instance)
            s_instance->startFrameImpl();
    }

    static void endFrame()
    {
        if (s_instance)
            s_instance->endFrameImpl();
    }

    static void allowMemoryExceptions(bool allowMemExceptions)
    {
        if (s_instance)
            s_instance->allowMemoryExceptionsImpl(allowMemExceptions);
    }

    static bool isMemoryAvailable(int id)
    {
        if (s_instance)
            return s_instance->isMemoryAvailableImpl(id);
        return true;
    }

    void startNewDemoImpl();
    void startFrameImpl();
    void endFrameImpl();
    void allowMemoryExceptionsImpl(bool allowMemExceptions);
    bool isMemoryAvailableImpl(int id);

    static hkMemoryExceptionTestingUtil * s_instance;

    bool m_outOfMemory;
    int m_frameCounter;
    bool m_allowMemoryExceptions;

    enum
    {
        MAX_CHECK_ID = 50
    };
    bool m_wasCheckIdThrown[MAX_CHECK_ID];
};

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYEXCEPTIONTESTINGUTIL_H__


