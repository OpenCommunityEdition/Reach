#pragma once

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"

template<typename T>
class hkRefPtr
{
public:

    hkRefPtr() : m_pntr(HK_NULL)
    {
    }

    operator T *() const;
    T * operator->() const;
    explicit hkRefPtr(hkFinishLoadedObjectFlag)
    {
    }

    ~hkRefPtr()
    {
        if (m_pntr)
        {
            // Referenced objects store the base at offset zero, even when T is forward declared.
            reinterpret_cast<hkReferencedObject const *>(m_pntr)->removeReference();
        }
        m_pntr = HK_NULL;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRefPtr));
        }
    }

private:
    T * m_pntr;
};
