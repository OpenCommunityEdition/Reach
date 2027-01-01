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

    hkRefPtr(hkRefPtr const & other)
    {
        if (other.m_pntr)
        {
            reinterpret_cast<hkReferencedObject const *>(other.m_pntr)->addReference();
        }
        m_pntr = other.m_pntr;
    }

    hkRefPtr(T * ptr)
    {
        if (ptr)
        {
            ptr->addReference();
        }
        m_pntr = ptr;
    }

    void operator=(hkRefPtr const & other)
    {
        if (other.m_pntr)
            reinterpret_cast<hkReferencedObject const *>(other.m_pntr)->addReference();
        if (m_pntr)
            reinterpret_cast<hkReferencedObject const *>(m_pntr)->removeReference();
        m_pntr = other.m_pntr;
    }

    void operator=(T * ptr)
    {
        if (ptr)
        {
            ptr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = ptr;
    }

    T * val() const { return m_pntr; }

    void setAndDontIncrementRefCount(T * ptr)
    {
        if (m_pntr && m_pntr != ptr)
        {
            m_pntr->removeReference();
        }
        m_pntr = ptr;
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

template<typename T>
inline T * hkRefPtr<T>::operator->() const
{
    return m_pntr;
}

template<typename T>
inline hkRefPtr<T>::operator T *() const
{
    return val();
}
