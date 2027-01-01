#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkbase\hkSocket.h"

#include "havok/hkbase/hkBsdSocket.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */


/* ---------- globals */

hkSocket * (*hkSocket::create)() = hkSocketCreate;
void (*hkSocket::s_platformNetInit)() = hkBsdNetworkInit;
void (*hkSocket::s_platformNetQuit)() = hkBsdNetworkQuit;
hkBool hkSocket::s_platformNetInitialized = false;


/* ---------- public code */

hkSocket * hkSocketCreate()
{
    return new hkBsdSocket;
}

hkSocket::hkSocket()
{
    m_reader.m_socket = this;
    m_writer.m_socket = this;
    if (s_platformNetInitialized == false && s_platformNetInit)
    {
        s_platformNetInit();
        s_platformNetInitialized = true;
    }
}

int hkSocket::ReaderAdapter::read(void * buffer, int bytes)
{
    char * data = static_cast<char *>(buffer);
    int total = 0;
    while (total < bytes)
    {
        int n = m_socket->read(data + total, bytes - total);
        total += n;
        if (n == 0)
        {
            return total;
        }
    }
    return bytes;
}

hkBool hkSocket::ReaderAdapter::isOk() const
{
    return m_socket->isOk();
}

int hkSocket::WriterAdapter::write(void const * buffer, int bytes)
{
    char const * data = static_cast<char const *>(buffer);
    int total = 0;
    while (total < bytes)
    {
        int n = m_socket->write(data + total, bytes - total);
        total += n;
        if (n == 0)
        {
            return total;
        }
    }
    return bytes;
}

hkBool hkSocket::WriterAdapter::isOk() const
{
    return m_socket->isOk();
}

void * hkBsdSocket::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkBsdSocket * socket = static_cast<hkBsdSocket *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    socket->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return socket;
}

hkResult hkSocket::asyncSelect(void *, unsigned int, SOCKET_EVENTS)
{
    return HK_FAILURE;
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkSocket::`RTTI Complete Object Locator'; // "??_R4hkSocket@@6B@"
// hkSocket::`RTTI Class Hierarchy Descriptor'; // "??_R3hkSocket@@8"
// hkSocket::`RTTI Base Class Array'; // "??_R2hkSocket@@8"
// hkSocket::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkSocket@@8"
// const hkSocket::ReaderAdapter::`RTTI Complete Object Locator'; // "??_R4ReaderAdapter@hkSocket@@6B@"
// hkSocket::ReaderAdapter::`RTTI Class Hierarchy Descriptor'; // "??_R3ReaderAdapter@hkSocket@@8"
// hkSocket::ReaderAdapter::`RTTI Base Class Array'; // "??_R2ReaderAdapter@hkSocket@@8"
// hkSocket::ReaderAdapter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@ReaderAdapter@hkSocket@@8"
// const hkSocket::WriterAdapter::`RTTI Complete Object Locator'; // "??_R4WriterAdapter@hkSocket@@6B@"
// hkSocket::WriterAdapter::`RTTI Class Hierarchy Descriptor'; // "??_R3WriterAdapter@hkSocket@@8"
// hkSocket::WriterAdapter::`RTTI Base Class Array'; // "??_R2WriterAdapter@hkSocket@@8"
// hkSocket::WriterAdapter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@WriterAdapter@hkSocket@@8"
// public: static void (__cdecl *hkSocket::s_platformNetInit)(void); // "?s_platformNetInit@hkSocket@@2P6AXXZA"
// public: static void (__cdecl *hkSocket::s_platformNetQuit)(void); // "?s_platformNetQuit@hkSocket@@2P6AXXZA"
// public: static class hkSocket * (__cdecl *hkSocket::create)(void); // "?create@hkSocket@@2P6APAV1@XZA"
// class hkSocket::`RTTI Type Descriptor'; // "??_R0?AVhkSocket@@@8"
// class hkSocket::ReaderAdapter::`RTTI Type Descriptor'; // "??_R0?AVReaderAdapter@hkSocket@@@8"
// class hkSocket::WriterAdapter::`RTTI Type Descriptor'; // "??_R0?AVWriterAdapter@hkSocket@@@8"
// public: static class hkBool hkSocket::s_platformNetInitialized; // "?s_platformNetInitialized@hkSocket@@2VhkBool@@A"

// class hkSocket * hkSocketCreate(void);
// protected: hkSocket::hkSocket(void);
// public: virtual int hkSocket::ReaderAdapter::read(void *, int);
// public: virtual class hkBool hkSocket::ReaderAdapter::isOk(void) const;
// public: virtual int hkSocket::WriterAdapter::write(void const *, int);
// public: virtual class hkBool hkSocket::WriterAdapter::isOk(void) const;
// public: static void * hkBsdSocket::operator new(unsigned int);
// public: virtual enum hkResult hkSocket::asyncSelect(void *, unsigned int, enum hkSocket::SOCKET_EVENTS);
// public: hkSocket::ReaderAdapter::ReaderAdapter(void);
// public: hkSocket::WriterAdapter::WriterAdapter(void);
// merged_83EE14F0;
// merged_83EE1538;
// public: virtual hkSocket::ReaderAdapter::~ReaderAdapter(void);
// public: virtual hkSocket::WriterAdapter::~WriterAdapter(void);
// merged_83EE15D0;
// public: virtual hkSocket::~hkSocket(void);

//class hkSocket * hkSocketCreate(void)
//{
//    mangled_ppc("?hkSocketCreate@@YAPAVhkSocket@@XZ");
//};

//protected: hkSocket::hkSocket(void)
//{
//    mangled_ppc("??0hkSocket@@IAA@XZ");
//};

//public: virtual int hkSocket::ReaderAdapter::read(void *, int)
//{
//    mangled_ppc("?read@ReaderAdapter@hkSocket@@UAAHPAXH@Z");
//};

//public: virtual class hkBool hkSocket::ReaderAdapter::isOk(void) const
//{
//    mangled_ppc("?isOk@ReaderAdapter@hkSocket@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkSocket::WriterAdapter::write(void const *, int)
//{
//    mangled_ppc("?write@WriterAdapter@hkSocket@@UAAHPBXH@Z");
//};

//public: virtual class hkBool hkSocket::WriterAdapter::isOk(void) const
//{
//    mangled_ppc("?isOk@WriterAdapter@hkSocket@@UBA?AVhkBool@@XZ");
//};

//public: static void * hkBsdSocket::operator new(unsigned int)
//{
//    mangled_ppc("??2hkBsdSocket@@SAPAXI@Z");
//};

//public: virtual enum hkResult hkSocket::asyncSelect(void *, unsigned int, enum hkSocket::SOCKET_EVENTS)
//{
//    mangled_ppc("?asyncSelect@hkSocket@@UAA?AW4hkResult@@PAXIW4SOCKET_EVENTS@1@@Z");
//};

//public: hkSocket::ReaderAdapter::ReaderAdapter(void)
//{
//    mangled_ppc("??0ReaderAdapter@hkSocket@@QAA@XZ");
//};

//public: hkSocket::WriterAdapter::WriterAdapter(void)
//{
//    mangled_ppc("??0WriterAdapter@hkSocket@@QAA@XZ");
//};

//merged_83EE14F0
//{
//    mangled_ppc("merged_83EE14F0");
//};

//merged_83EE1538
//{
//    mangled_ppc("merged_83EE1538");
//};

//public: virtual hkSocket::ReaderAdapter::~ReaderAdapter(void)
//{
//    mangled_ppc("??1ReaderAdapter@hkSocket@@UAA@XZ");
//};

//public: virtual hkSocket::WriterAdapter::~WriterAdapter(void)
//{
//    mangled_ppc("??1WriterAdapter@hkSocket@@UAA@XZ");
//};

//merged_83EE15D0
//{
//    mangled_ppc("merged_83EE15D0");
//};

//public: virtual hkSocket::~hkSocket(void)
//{
//    mangled_ppc("??1hkSocket@@UAA@XZ");
//};

