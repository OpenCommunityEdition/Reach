/* ---------- headers */
#include "havok/hkbase/hkPadSpuInline.h"

#include "havok\hkbase\hkMemoryRouter.h"


#include "havok\hkbase\hkMonitorStream.h"

/* ---------- constants */

/* ---------- definitions */
template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}


/* ---------- prototypes */

/* ---------- globals */
__declspec(thread) hkMonitorStream * hkMonitorStream__m_instance;


/* ---------- public code */
void hkMonitorStream::init()
{
    hkMonitorStream * stream = hkMemDebugBlockAlloc<hkMonitorStream>(1);
    new (stream) hkMonitorStream;
    hkMonitorStream__m_instance = stream;
    stream->m_isHeapAllocated = false;
    stream->m_start = HK_NULL;
    stream->m_capacity = HK_NULL;
    stream->m_end = HK_NULL;
    stream->m_capacityMinusReserve = HK_NULL;
}

void hkMonitorStream::quit()
{
    hkMonitorStream * stream = hkMonitorStream__m_instance;
    if (getStart() && isBufferAllocatedOnTheHeap())
    {
        hkMemDebugBufFree(getStart(), getCapacity() - getStart());
    }
    hkMemDebugBlockFree(stream, 1);
    hkMonitorStream__m_instance = HK_NULL;
}

void hkMonitorStream::resize(int size)
{
    if (size == getCapacity() - getStart())
    {
        return;
    }
    if (size > 0)
    {
        if (getStart() && isBufferAllocatedOnTheHeap())
        {
            hkMemDebugBufFree(getStart(), getCapacity() - getStart());
        }
        m_isHeapAllocated = true;
        m_start = hkMemDebugBufAlloc<char>(size);
        m_end = m_start;
        m_capacity = m_start + size;
        m_capacityMinusReserve = m_capacity - MONITOR_COMMAND_RESERVE;
    }
    else
    {
        quit();
    }
}

void hkMonitorStream::setStaticBuffer(char * buffer, int size)
{
    if (isBufferAllocatedOnTheHeap())
    {
        resize(0);
    }
    m_isHeapAllocated = false;
    m_start = buffer;
    m_end = buffer;
    m_capacity = m_start + size;
    m_capacityMinusReserve = m_capacity - MONITOR_COMMAND_RESERVE;
}

void hkMonitorStream::reset()
{
    m_end = m_start;
}


/* ---------- private code */

/* ---------- reverse engineering */

// class hkMonitorStream *hkMonitorStream__m_instance; // "?hkMonitorStream__m_instance@@3PAVhkMonitorStream@@A"

// public: static void hkMonitorStream::init(void);
// public: void hkMonitorStream::quit(void);
// public: void hkMonitorStream::resize(int);
// public: void hkMonitorStream::setStaticBuffer(char *, int);
// public: void hkMonitorStream::reset(void);
// public: static void * hkMonitorStream::operator new(unsigned int, void *);
// public: char * hkMonitorStream::getStart(void);
// public: char * hkMonitorStream::getCapacity(void);
// public: class hkBool hkMonitorStream::isBufferAllocatedOnTheHeap(void);
// public: void hkPadSpu<char *>::operator=(char *);
// public: char * hkPadSpu<char *>::operator char *(void) const;
// class hkMonitorStream * hkMemDebugBlockAlloc<class hkMonitorStream>(int);
// void hkMemDebugBufFree<char>(char *, int);
// void hkMemDebugBlockFree<class hkMonitorStream>(class hkMonitorStream *, int);
// char * hkMemDebugBufAlloc<char>(int &);

//public: static void hkMonitorStream::init(void)
//{
//    mangled_ppc("?init@hkMonitorStream@@SAXXZ");
//};

//public: void hkMonitorStream::quit(void)
//{
//    mangled_ppc("?quit@hkMonitorStream@@QAAXXZ");
//};

//public: void hkMonitorStream::resize(int)
//{
//    mangled_ppc("?resize@hkMonitorStream@@QAAXH@Z");
//};

//public: void hkMonitorStream::setStaticBuffer(char *, int)
//{
//    mangled_ppc("?setStaticBuffer@hkMonitorStream@@QAAXPADH@Z");
//};

//public: void hkMonitorStream::reset(void)
//{
//    mangled_ppc("?reset@hkMonitorStream@@QAAXXZ");
//};

//public: static void * hkMonitorStream::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkMonitorStream@@SAPAXIPAX@Z");
//};

//public: char * hkMonitorStream::getStart(void)
//{
//    mangled_ppc("?getStart@hkMonitorStream@@QAAPADXZ");
//};

//public: char * hkMonitorStream::getCapacity(void)
//{
//    mangled_ppc("?getCapacity@hkMonitorStream@@QAAPADXZ");
//};

//public: class hkBool hkMonitorStream::isBufferAllocatedOnTheHeap(void)
//{
//    mangled_ppc("?isBufferAllocatedOnTheHeap@hkMonitorStream@@QAA?AVhkBool@@XZ");
//};

//public: void hkPadSpu<char *>::operator=(char *)
//{
//    mangled_ppc("??4?$hkPadSpu@PAD@@QAAXPAD@Z");
//};

//public: char * hkPadSpu<char *>::operator char *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAD@@QBAPADXZ");
//};

//class hkMonitorStream * hkMemDebugBlockAlloc<class hkMonitorStream>(int)
//{
//    mangled_ppc("??$hkMemDebugBlockAlloc@VhkMonitorStream@@@@YAPAVhkMonitorStream@@H@Z");
//};

//void hkMemDebugBufFree<char>(char *, int)
//{
//    mangled_ppc("??$hkMemDebugBufFree@D@@YAXPADH@Z");
//};

//void hkMemDebugBlockFree<class hkMonitorStream>(class hkMonitorStream *, int)
//{
//    mangled_ppc("??$hkMemDebugBlockFree@VhkMonitorStream@@@@YAXPAVhkMonitorStream@@H@Z");
//};

//char * hkMemDebugBufAlloc<char>(int &)
//{
//    mangled_ppc("??$hkMemDebugBufAlloc@D@@YAPADAAH@Z");
//};

