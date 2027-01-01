/* ---------- headers */

#include "havok\hkbase\hkStringPtr.h"

#include "havok\hkbase\hkString.h"
#include "havok\hkbase\hkArrayInline.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include <stdarg.h>

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Container\\String\\hkStringPtr.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * s_nullString = HK_NULL;

/* ---------- public code */

char * strDup(char const * src)
{
#line 19
    HK_ASSERT(0x13e1d159, src != HK_NULL);
    char * dest = hkAllocate<char>(hkString::strLen(src) + 1, 23);
    hkString::strCpy(dest, src);
    return dest;
}

char * strNdup(char const * src, int maxLength)
{
#line 27
    HK_ASSERT(0x2e27506f, src != HK_NULL);
    int length = hkString::strLen(src);
    if (length > maxLength)
    {
        length = maxLength;
    }
    char * dest = hkAllocate<char>(length + 1, 23);
    hkString::strNcpy(dest, src, length);
    dest[length] = 0;
    return dest;
}

void assign(char const ** dest, char const * src, int length)
{
    // The low bit identifies strings owned by this wrapper.
    if (reinterpret_cast<char const *>(hkUlong(*dest) & ~1UL) == src)
    {
        return;
    }
    if ((hkUlong(*dest) & 1) == 1)
    {
        hkDeallocate(const_cast<char *>(*dest) - 1);
    }
    if (src)
    {
        char * p = length == -1 ? strDup(src) : strNdup(src, length);
#line 55
        HK_ASSERT(0x3d02cfc8, (hkUlong(p) & 1) == 0);
        *dest = p + 1;
    }
    else
    {
        *dest = s_nullString;
    }
}

hkStringPtr::hkStringPtr()
    : m_stringAndFlag(s_nullString)
{
}

hkStringPtr::hkStringPtr(char const * s)
    : m_stringAndFlag(s_nullString)
{
    assign(&m_stringAndFlag, s, -1);
}

hkStringPtr::hkStringPtr(char const * s, int length)
    : m_stringAndFlag(s_nullString)
{
    assign(&m_stringAndFlag, s, length);
}

hkStringPtr::hkStringPtr(hkStringPtr const & other)
    : m_stringAndFlag(s_nullString)
{
    assign(&m_stringAndFlag, other, -1);
}

hkStringPtr::hkStringPtr(hkFinishLoadedObjectFlag flag)
{
}

hkStringPtr::~hkStringPtr()
{
    assign(&m_stringAndFlag, HK_NULL, -1);
}

hkStringPtr & hkStringPtr::operator=(char const * str)
{
    assign(&m_stringAndFlag, str, -1);
    return *this;
}

hkStringPtr & hkStringPtr::operator=(hkStringPtr const & other)
{
    assign(&m_stringAndFlag, other, -1);
    return *this;
}

int hkStringPtr::getLength() const
{
    char const * s = cString();
    return s ? hkString::strLen(s) : 0;
}

void hkStringPtr::printf(char const * format, ...)
{
    hkInplaceArray<char, 255> buffer;
    va_list args;
    va_start(args, format);
    while (true)
    {
        int capacity = buffer.getCapacity();
        int numChars = hkString::vsnprintf(buffer.begin(), capacity, format, args);
        if (numChars >= 0 && numChars < capacity)
        {
            *this = buffer.begin();
            break;
        }
        else if (numChars < 0)
        {
            buffer.reserve(buffer.getCapacity() * 2);
        }
        else
        {
            buffer.reserve(numChars);
        }
    }
    va_end(args);
    *this = buffer.begin();
}

void hkStringPtr::set(char const * s, int length)
{
#line 148
    HK_ASSERT2(0x51d73058, cString() != s, "Don't use set to resize string ptr");
    assign(&m_stringAndFlag, s, length);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkStringPtr::hkStringPtr(void);
// public: hkStringPtr::hkStringPtr(char const *);
// void assign(char const **, char const *, int);
// char * strDup(char const *);
// char * strNdup(char const *, int);
// public: hkStringPtr::hkStringPtr(char const *, int);
// public: hkStringPtr::hkStringPtr(class hkStringPtr const &);
// public: hkStringPtr::hkStringPtr(class hkFinishLoadedObjectFlag);
// public: hkStringPtr::~hkStringPtr(void);
// public: class hkStringPtr & hkStringPtr::operator=(char const *);
// public: class hkStringPtr & hkStringPtr::operator=(class hkStringPtr const &);
// public: int hkStringPtr::getLength(void) const;
// public: void hkStringPtr::printf(char const *, ...);
// public: void hkStringPtr::set(char const *, int);
// public: hkInplaceArray<char, 255, struct hkContainerHeapAllocator>::~hkInplaceArray<char, 255, struct hkContainerHeapAllocator>(void);
// char * hkAllocate<char>(int, int);
// void hkDeallocate<char>(char *);
// public: hkInplaceArray<char, 255, struct hkContainerHeapAllocator>::hkInplaceArray<char, 255, struct hkContainerHeapAllocator>(int);

//public: hkStringPtr::hkStringPtr(void)
//{
//    mangled_ppc("??0hkStringPtr@@QAA@XZ");
//};

//public: hkStringPtr::hkStringPtr(char const *)
//{
//    mangled_ppc("??0hkStringPtr@@QAA@PBD@Z");
//};

//void assign(char const **, char const *, int)
//{
//    mangled_ppc("?assign@@YAXPAPBDPBDH@Z");
//};

//char * strDup(char const *)
//{
//    mangled_ppc("?strDup@@YAPADPBD@Z");
//};

//char * strNdup(char const *, int)
//{
//    mangled_ppc("?strNdup@@YAPADPBDH@Z");
//};

//public: hkStringPtr::hkStringPtr(char const *, int)
//{
//    mangled_ppc("??0hkStringPtr@@QAA@PBDH@Z");
//};

//public: hkStringPtr::hkStringPtr(class hkStringPtr const &)
//{
//    mangled_ppc("??0hkStringPtr@@QAA@ABV0@@Z");
//};

//public: hkStringPtr::hkStringPtr(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkStringPtr@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkStringPtr::~hkStringPtr(void)
//{
//    mangled_ppc("??1hkStringPtr@@QAA@XZ");
//};

//public: class hkStringPtr & hkStringPtr::operator=(char const *)
//{
//    mangled_ppc("??4hkStringPtr@@QAAAAV0@PBD@Z");
//};

//public: class hkStringPtr & hkStringPtr::operator=(class hkStringPtr const &)
//{
//    mangled_ppc("??4hkStringPtr@@QAAAAV0@ABV0@@Z");
//};

//public: int hkStringPtr::getLength(void) const
//{
//    mangled_ppc("?getLength@hkStringPtr@@QBAHXZ");
//};

//public: void hkStringPtr::printf(char const *, ...)
//{
//    mangled_ppc("?printf@hkStringPtr@@QAAXPBDZZ");
//};

//public: void hkStringPtr::set(char const *, int)
//{
//    mangled_ppc("?set@hkStringPtr@@QAAXPBDH@Z");
//};

//public: hkInplaceArray<char, 255, struct hkContainerHeapAllocator>::~hkInplaceArray<char, 255, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@D$0PP@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//char * hkAllocate<char>(int, int)
//{
//    mangled_ppc("??$hkAllocate@D@@YAPADHH@Z");
//};

//void hkDeallocate<char>(char *)
//{
//    mangled_ppc("??$hkDeallocate@D@@YAXPAD@Z");
//};

//public: hkInplaceArray<char, 255, struct hkContainerHeapAllocator>::hkInplaceArray<char, 255, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@D$0PP@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

