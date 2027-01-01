/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT

#include "havok\hkbase\hkString.h"
#include <stdarg.h>


#include "havok\hkbase\hkTraceStream.h"

/* ---------- constants */
#define __FILE_HAVOK__ ".\\DebugUtil\\TraceStream\\hkTraceStream.cpp"


/* ---------- definitions */

/* ---------- prototypes */
hkReferencedObject * hkTraceStreamcreate();


/* ---------- globals */
template<> hkTraceStream * hkSingleton<hkTraceStream>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkTraceStream(
    "hkTraceStream", hkTraceStreamcreate, reinterpret_cast<void **>(&hkSingleton<hkTraceStream>::s_instance));


/* ---------- public code */
template<>
hkSingleton<hkTraceStream> & hkSingleton<hkTraceStream>::operator=(hkSingleton const &)
{
#line 20
    HK_ASSERT2(0x5b55094d, false, "Do not use. This operator does not copy a hkTraceStream. It is implemented because HavokAssembly requires the method to have an implementation.");
    return *this;
}

void hkTraceStream::printf(char const * title, char const * format, ...)
{
    for (int i = 0; i < m_titles.getSize(); ++i)
    {
        if (hkString::strCmp(m_titles[i].m_value, title) == 0)
        {
            return;
        }
    }
    ++m_counter;
    if (m_counter == 2051)
    {
        // Preserve the original trace-line breakpoint.
        m_counter = m_counter;
    }
    if (m_stream)
    {
        char buffer[1024];
        va_list args;
        va_start(args, format);
        if (*format == '#')
        {
            hkString::sprintf(buffer, "%4i\t\t", m_counter);
            m_stream->write(buffer, hkString::strLen(buffer));
            hkString::vsnprintf(buffer, sizeof(buffer), format + 1, args);
        }
        else
        {
            hkString::vsnprintf(buffer, sizeof(buffer), format, args);
        }
        va_end(args);
        m_stream->write(buffer, hkString::strLen(buffer));
    }
}

void hkTraceStream::dontPrintf(char const *, char const *, ...)
{
    // Disabled tracing accepts the same arguments and deliberately emits nothing.
}

hkReferencedObject * hkTraceStreamcreate()
{
    return new hkTraceStream();
}

hkTraceStream::hkTraceStream()
{
    m_stream = HK_NULL;
    m_counter = 0;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static class hkTraceStream *hkSingleton<class hkTraceStream>::s_instance; // "?s_instance@?$hkSingleton@VhkTraceStream@@@@2PAVhkTraceStream@@A"

// protected: class hkSingleton<class hkTraceStream> & hkSingleton<class hkTraceStream>::operator=(class hkSingleton<class hkTraceStream> const &);
// public: void hkTraceStream::printf(char const *, char const *, ...);
// public: void hkTraceStream::dontPrintf(char const *, char const *, ...);
// class hkReferencedObject * hkTraceStreamcreate(void);
// public: struct hkTraceStream::Title & hkArrayBase<struct hkTraceStream::Title>::operator[](int);
// public: int hkArrayBase<struct hkTraceStream::Title>::getSize(void) const;
// public: hkTraceStream::hkTraceStream(void);
// public: hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkTraceStream::Title>::hkArrayBase<struct hkTraceStream::Title>(void);

//protected: class hkSingleton<class hkTraceStream> & hkSingleton<class hkTraceStream>::operator=(class hkSingleton<class hkTraceStream> const &)
//{
//    mangled_ppc("??4?$hkSingleton@VhkTraceStream@@@@IAAAAV0@ABV0@@Z");
//};

//public: void hkTraceStream::printf(char const *, char const *, ...)
//{
//    mangled_ppc("?printf@hkTraceStream@@QAAXPBD0ZZ");
//};

//public: void hkTraceStream::dontPrintf(char const *, char const *, ...)
//{
//    mangled_ppc("?dontPrintf@hkTraceStream@@QAAXPBD0ZZ");
//};

//class hkReferencedObject * hkTraceStreamcreate(void)
//{
//    mangled_ppc("?hkTraceStreamcreate@@YAPAVhkReferencedObject@@XZ");
//};

//public: struct hkTraceStream::Title & hkArrayBase<struct hkTraceStream::Title>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UTitle@hkTraceStream@@@@QAAAAUTitle@hkTraceStream@@H@Z");
//};

//public: int hkArrayBase<struct hkTraceStream::Title>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UTitle@hkTraceStream@@@@QBAHXZ");
//};

//public: hkTraceStream::hkTraceStream(void)
//{
//    mangled_ppc("??0hkTraceStream@@QAA@XZ");
//};

//public: hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>::hkArray<struct hkTraceStream::Title, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UTitle@hkTraceStream@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkTraceStream::Title>::hkArrayBase<struct hkTraceStream::Title>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UTitle@hkTraceStream@@@@QAA@XZ");
//};

