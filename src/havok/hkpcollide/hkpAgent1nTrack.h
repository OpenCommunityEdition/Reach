#pragma once

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkError.h"

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"

struct hkpAgent1nSector
{
    static hkClass const & staticClass();

    enum { NET_SECTOR_SIZE = 496 };
    static void * operator new(unsigned int size);
    hkpAgent1nSector();
    void * getEndOfCapacity();
    int getCapacity();
    void * getBegin();
    void * getEnd();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpAgent1nSector))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpAgent1nSector)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent3/Machine/1n/hkpAgent1nTrack.h", 19))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    static void operator delete(void * object)
    {
        if (object)
        {
            hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkpAgent1nSector));
        }
    }

    explicit hkpAgent1nSector(hkFinishLoadedObjectFlag flag)
    {
    }

    unsigned int m_bytesAllocated;
    unsigned int m_pad0;
    unsigned int m_pad1;
    unsigned int m_pad2;
    unsigned char m_data[496];
};

struct hkpAgent1nTrack
{
    static void * operator new(unsigned int size, void * storage);
    hkpAgent1nTrack();
    ~hkpAgent1nTrack();

    hkArray<hkpAgent1nSector *> m_sectors;
};
