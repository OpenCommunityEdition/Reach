#pragma once

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkString.h"

template<typename T>
class hkQueue
{
public:
    static void * operator new(unsigned int nbytes)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/Queue/hkQueue.h"
#line 22
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkQueue));
#pragma pop_macro("__FILE_HAVOK__")
        void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return memory;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkQueue));
        }
    }

    hkQueue() : m_data(HK_NULL), m_capacity(0), m_head(0), m_tail(0), m_elementsInUse(0) {}
    ~hkQueue() { releaseMemory(); }

    hkBool isEmpty() const { return m_elementsInUse == 0; }
    int getSize() const { return m_elementsInUse; }

    void enqueue(T const & value)
    {
        if (m_elementsInUse >= m_capacity)
        {
            increaseCapacity();
        }
        if (m_tail == m_capacity)
        {
            m_tail = 0;
        }
        m_data[m_tail] = value;
        ++m_tail;
        ++m_elementsInUse;
    }

    void enqueueInFront(T const & value)
    {
        if (m_elementsInUse >= m_capacity)
        {
            increaseCapacity();
        }
        if (m_head == 0)
        {
            m_head = m_capacity;
        }
        m_data[--m_head] = value;
        ++m_elementsInUse;
    }

    void dequeue(T & value)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/Queue/hkQueue.inl"
#line 181
        HK_ASSERT(0xf032ed23, m_elementsInUse);
#pragma pop_macro("__FILE_HAVOK__")
        value = m_data[m_head];
        ++m_head;
        if (m_head == m_capacity)
        {
            m_head = 0;
        }
        --m_elementsInUse;
    }

    void setCapacity(int capacity)
    {
        if (m_capacity < capacity)
        {
            if (m_capacity * 2 >= capacity)
            {
                capacity = m_capacity * 2;
            }
            T * data = hkAllocateChunk<T>(capacity, 24);
            if (m_data)
            {
                if (m_elementsInUse)
                {
                    if (m_tail <= m_head)
                    {
                        int numHead = m_capacity - m_head;
                        int numTail = m_tail;
                        hkString::memCpy(data, m_data + m_head, numHead * sizeof(T));
                        hkString::memCpy(data + numHead, m_data, numTail * sizeof(T));
                    }
                    else
                    {
                        hkString::memCpy(data, m_data + m_head, m_elementsInUse * sizeof(T));
                    }
                }
                m_head = 0;
                m_tail = m_elementsInUse;
            }
            releaseMemory();
            m_data = data;
            m_capacity = capacity;
        }
    }

private:
    void increaseCapacity()
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    void releaseMemory()
    {
        if (m_capacity)
        {
            hkDeallocateChunk(m_data, m_capacity, 24);
        }
    }

    T * m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};
