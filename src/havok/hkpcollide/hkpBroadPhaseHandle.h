#pragma once

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkError.h"

class hkpBroadPhaseHandle
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpBroadPhaseHandle))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpBroadPhaseHandle)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/BroadPhase/hkpBroadPhaseHandle.h", 24))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    hkpBroadPhaseHandle() : m_id(0) {}
    explicit hkpBroadPhaseHandle(hkFinishLoadedObjectFlag flag);

    unsigned int m_id;
};
