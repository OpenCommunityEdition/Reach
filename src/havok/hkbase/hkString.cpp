/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkMemoryRouter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "havok\hkbase\hkString.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Container\\String\\hkString.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

char hkString::toUpper(char c)
{
    return c >= 'a' && c <= 'z' ? static_cast<char>(c - 32) : c;
}

char hkString::toLower(char c)
{
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
}

int hkString::vsnprintf(char * buffer, int capacity, char const * format, void * args)
{
    va_list list = static_cast<va_list>(args);
    int result = _vsnprintf(buffer, capacity, format, list);
    return result;
}

int hkString::snprintf(char * buffer, int capacity, char const * format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsnprintf(buffer, capacity, format, args);
    va_end(args);
    return result;
}

int hkString::sprintf(char * buffer, char const * format, ...)
{
    va_list args;
    va_start(args, format);
    int result = ::vsprintf(buffer, format, args);
    va_end(args);
    return result;
}

int hkString::strCmp(char const * a, char const * b)
{
#line 93
    HK_ASSERT(0x2540a587, a != HK_NULL);
    HK_ASSERT(0x571b5b6a, b != HK_NULL);
    return strcmp(a, b);
}

int hkString::strNcmp(char const * a, char const * b, int n)
{
#line 100
    HK_ASSERT(0x37ef1ca6, a != HK_NULL);
    HK_ASSERT(0x68ef40e3, b != HK_NULL);
    return strncmp(a, b, n);
}

int hkString::strCasecmp(char const * a, char const * b)
{
#line 107
    HK_ASSERT(0x5cf1cfe9, a != HK_NULL);
    HK_ASSERT(0x49243d55, b != HK_NULL);
    int i = 0;
    while (a[i] || b[i])
    {
        if (toLower(a[i]) < toLower(b[i]))
        {
            return -1;
        }
        else if (toLower(a[i]) > toLower(b[i]))
        {
            return 1;
        }
        ++i;
    }
    return 0;
}

int hkString::strNcasecmp(char const * a, char const * b, int n)
{
#line 128
    HK_ASSERT(0x7a31572d, a != HK_NULL);
    HK_ASSERT(0x54725cb9, b != HK_NULL);
    HK_ASSERT(0x7403b0c0, n >= 0);
    int i = 0;
    while ((a[i] || b[i]) && i < n)
    {
        if (toLower(a[i]) < toLower(b[i]))
        {
            return -1;
        }
        else if (toLower(a[i]) > toLower(b[i]))
        {
            return 1;
        }
        ++i;
    }
    return 0;
}

void hkString::strCpy(char * dst, char const * src)
{
#line 151
    HK_ASSERT(0x49fa77f1, src != HK_NULL);
    HK_ASSERT(0x7d3f002c, dst != HK_NULL);
    strcpy(dst, src);
}

void hkString::strNcpy(char * dst, char const * src, int n)
{
#line 158
    HK_ASSERT(0x6e527462, src != HK_NULL || n == 0);
    HK_ASSERT(0x67d37b1f, dst != HK_NULL || n == 0);
    if (n)
    {
        strncpy(dst, src, n);
    }
}

int hkString::strLen(char const * src)
{
#line 168
    HK_ASSERT(0x18be8938, src != HK_NULL);
    return strlen(src);
}

int hkString::atoi(char const * s, int base)
{
    return strtoul(s, HK_NULL, base);
}

float hkString::atof(char const * s)
{
    return static_cast<float>(strtod(s, HK_NULL));
}

char const * hkString::strStr(char const * s, char const * needle)
{
    return strstr(s, needle);
}

char const * hkString::strChr(char const * s, int c)
{
    return strchr(s, c);
}

char const * hkString::strRchr(char const * s, int c)
{
    return strrchr(s, c);
}

char * hkString::strDup(char const * src, hkMemoryAllocator & allocator)
{
#line 200
    HK_ASSERT(0x13e1d159, src != HK_NULL);
    char * dst = static_cast<char *>(hkMemoryRouter::easyAlloc(allocator, strLen(src) + 1));
    strCpy(dst, src);
    return dst;
}

void hkString::strFree(char * str, hkMemoryAllocator & allocator)
{
    hkMemoryRouter::easyFree(allocator, str);
}

void hkString::strFree(char * str)
{
    strFree(str, hkMemoryRouter::getInstance().heap());
}

char * hkString::strNdup(char const * src, int maxLength, hkMemoryAllocator & allocator)
{
#line 217
    HK_ASSERT(0x2e27506f, src != HK_NULL);
    int length = strLen(src);
    if (length > maxLength)
    {
        length = maxLength;
    }
    char * dest = static_cast<char *>(hkMemoryRouter::easyAlloc(allocator, length + 1));
    strNcpy(dest, src, length);
    dest[length] = 0;
    return dest;
}

char * hkString::strDup(char const * src)
{
    return strDup(src, hkMemoryRouter().getInstance().heap());
}

char * hkString::strNdup(char const * src, int maxLength)
{
    return strNdup(src, maxLength, hkMemoryRouter().getInstance().heap());
}

char * hkString::strLwr(char * s)
{
#line 243
    HK_ASSERT(0x3779fe34, s != HK_NULL);
    int i = 0;
    while (s[i])
    {
        s[i] = toLower(s[i]);
        ++i;
    }
    return s;
}

char * hkString::strUpr(char * s)
{
#line 255
    HK_ASSERT(0x128f807f, s != HK_NULL);
    int i = 0;
    while (s[i])
    {
        s[i] = toUpper(s[i]);
        ++i;
    }
    return s;
}

void hkString::memCpy(void * dst, void const * src, int size)
{
    memcpy(dst, src, size);
}

void hkString::memMove(void * dst, void const * src, int size)
{
    memmove(dst, src, size);
}

void hkString::memSet(void * dst, int c, int size)
{
    memset(dst, c, size);
}

int hkString::memCmp(void const * a, void const * b, int size)
{
    return memcmp(a, b, size);
}

void hkString::printf(char const * format, ...)
{
    if (getCapacity() < 63)
    {
        setCapacity(255);
    }
    va_list args;
    va_start(args, format);
    for (;;)
    {
        int capacity = m_string.getCapacity();
        int result = vsnprintf(m_string.begin(), capacity, format, args);
        if (result >= 0 && result < capacity)
        {
            m_string.setSizeUnchecked(result + 1);
            break;
        }
        else if (result < 0)
        {
            setLength(capacity * 2 > 255 ? capacity * 2 : 255);
        }
        else
        {
            setLength(result);
        }
    }
    va_end(args);
    m_string.optimizeCapacity(0, 1);
}

int hkString::indexOf(char c, int start, int end) const
{
    for (int i = start; i < getLength() && i < end; ++i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}

int hkString::lastIndexOf(char c, int start, int end) const
{
    if (end > getLength())
    {
        end = getLength();
    }
    for (int i = end - 1; i >= start; --i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}

hkString hkString::operator+(hkString const & other) const
{
    int length = getLength();
    int otherLength = other.getLength();
    int len = length + otherLength;
    char * dst = hkAllocateChunk<char>(len + 1, 23);
    memCpy(dst, m_string.begin(), length);
    memCpy(dst + length, other.m_string.begin(), otherLength + 1);
    return hkString(dst, len + 1, len + 1);
}

hkString hkString::operator+(char const * other) const
{
    int length = getLength();
    int otherLength = strLen(other);
    int len = length + otherLength;
    char * dst = hkAllocateChunk<char>(len + 1, 23);
    memCpy(dst, m_string.begin(), length);
    memCpy(dst + length, other, otherLength + 1);
    return hkString(dst, len + 1, len + 1);
}

hkString & hkString::operator+=(hkString const & other)
{
    int lenA = getLength();
    int lenB = other.getLength();
    setLength(lenA + lenB);
    memCpy(m_string.begin() + lenA, other.cString(), lenB + 1);
    return *this;
}

hkString & hkString::operator+=(char const * other)
{
    int lenA = getLength();
    int lenB = strLen(other);
    setLength(lenA + lenB);
    memCpy(m_string.begin() + lenA, other, lenB + 1);
    return *this;
}

hkString hkString::asUpperCase() const
{
    char * dst = hkAllocateChunk<char>(m_string.getSize(), 23);
    for (int i = 0; i < getLength(); ++i)
    {
        dst[i] = toUpper(m_string[i]);
    }
    dst[getLength()] = 0;
    return hkString(dst, m_string.getSize(), m_string.getSize());
}

void hkString::makeUpperCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = toUpper(m_string[i]);
    }
}

hkString hkString::asLowerCase() const
{
    char * dst = hkAllocateChunk<char>(m_string.getSize(), 23);
    for (int i = 0; i < getLength(); ++i)
    {
        dst[i] = toLower(m_string[i]);
    }
    dst[getLength()] = 0;
    return hkString(dst, m_string.getSize(), m_string.getSize());
}

void hkString::makeLowerCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = toLower(m_string[i]);
    }
}

hkBool hkString::beginsWith(char const * prefix) const
{
    for (int i = 0; prefix[i]; ++i)
    {
        if (i >= getLength() || m_string[i] != prefix[i])
        {
            return false;
        }
    }
    return true;
}

hkBool hkString::endsWith(hkString const & suffix) const
{
    if (getLength() < suffix.getLength())
    {
        return false;
    }
    int start = getLength() - suffix.getLength();
    for (int i = 0; i < suffix.getLength(); ++i)
    {
        if (m_string[i + start] != suffix[i])
        {
            return false;
        }
    }
    return true;
}

hkBool hkString::endsWith(char const * suffix) const
{
    int start = getLength() - strLen(suffix);
    if (start < 0)
    {
        return false;
    }
    for (int i = 0; suffix[i]; ++i)
    {
        if (m_string[i + start] != suffix[i])
        {
            return false;
        }
    }
    return true;
}

hkString hkString::replace(char from, char to, ReplaceType type) const
{
    char * dst = hkAllocateChunk<char>(m_string.getSize(), 23);
    memCpy(dst, m_string.begin(), m_string.getSize());
    for (int i = 0; i < getLength(); ++i)
    {
        if (dst[i] == from)
        {
            dst[i] = to;
            if (type == REPLACE_FIRST)
            {
                break;
            }
        }
    }
    dst[getLength()] = 0;
    return hkString(dst, m_string.getSize(), m_string.getSize());
}

hkBool hkString::replaceInplace(char from, char to, ReplaceType type)
{
    hkBool replaced = false;
    for (int i = 0; i < getLength(); ++i)
    {
        if (m_string[i] == from)
        {
            m_string[i] = to;
            replaced = true;
            if (type == REPLACE_FIRST)
            {
                break;
            }
        }
    }
    return replaced;
}

void hkString::copyAndReplace(char * destination, char const * src, int length, hkString const & from, hkString const & to, hkArray<int> const & indices)
{
    int readIndex = 0;
    int dst = 0;
    int fromLen = from.getLength();
    int toLen = to.getLength();
    for (int i = 0; i < indices.getSize(); ++i)
    {
        int count = i == 0 ? indices[i] : indices[i] - indices[i - 1] - fromLen;
        memCpy(destination + dst, src + readIndex, count);
        dst += count;
        readIndex += count + fromLen;
        memCpy(destination + dst, to.cString(), toLen);
        dst += toLen;
    }
    memCpy(destination + dst, src + readIndex, length - indices[indices.getSize() - 1] - fromLen);
}

hkBool hkString::findAllOccurrences(char const * s, char const * from, hkArray<int> & indices, ReplaceType type)
{
    int fromLen = strlen(from);
    char const * match = strStr(s, from);
    hkBool found = false;
    while (match)
    {
        found = true;
        indices.pushBack(match - s);
        match = type == REPLACE_FIRST ? HK_NULL : strStr(match + fromLen, from);
    }
    return found;
}

hkString hkString::replace(hkString const & from, hkString const & to, ReplaceType type) const
{
    hkArray<int> offsets;
    findAllOccurrences(cString(), from.cString(), offsets, type);
    int length = m_string.getSize() + (to.getLength() - from.getLength()) * offsets.getSize();
    char * s = hkAllocateChunk<char>(length, 23);
    if (!offsets.isEmpty())
    {
        copyAndReplace(s, cString(), getLength(), from, to, offsets);
    }
    else
    {
        memCpy(s, cString(), getLength());
    }
    s[length - 1] = 0;
    return hkString(s, length, length);
}

hkBool hkString::replaceInplace(hkString const & from, hkString const & to, ReplaceType type)
{
    hkInplaceArray<int, 12> indices;
    if (findAllOccurrences(cString(), from.cString(), indices, type))
    {
        int size = m_string.getSize() + (to.getLength() - from.getLength()) * indices.getSize();
        char * data;
        if (size > m_string.getSize())
        {
            data = hkAllocateChunk<char>(size, 23);
        }
        else
        {
            data = m_string.begin();
        }
        copyAndReplace(data, m_string.begin(), getLength(), from, to, indices);
        data[size - 1] = 0;
        if (data != m_string.begin())
        {
            m_string.clearAndDeallocate();
            m_string.setOwnedData(data, size, size);
        }
        else
        {
            m_string.setSize(size);
        }
        return true;
    }
    else
    {
        return false;
    }
}

void hkString::split(int delimiter, hkArray<hkString> & parts) const
{
    char c = static_cast<char>(delimiter);
    int begin = 0;
    int limit = indexOf(c, begin);
    while (limit != -1)
    {
        parts.expandOne() = substr(begin, limit - begin);
        begin = limit + 1;
        limit = indexOf(c, begin);
    }
    if (m_string[begin])
    {
        parts.expandOne() = substr(begin);
    }
}

hkBool hkString::beginsWith(char const * s, char const * prefix)
{
    for (int i = 0; prefix[i]; ++i)
    {
        if (s[i] != prefix[i])
        {
            return false;
        }
    }
    return true;
}

hkBool hkString::endsWith(char const * s, char const * suffix)
{
    int length = strLen(s);
    int len = strLen(suffix);
    if (length < len)
    {
        return false;
    }
    int startIndex = length - len;
    for (int i = 0; i < len; ++i)
    {
        if (s[i + startIndex] != suffix[i])
        {
            return false;
        }
    }
    return true;
}

int hkString::lastIndexOf(char const * s, char c)
{
    char const * found = strRchr(s, c);
    if (found)
    {
        return found - s;
    }
    return -1;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static char hkString::toUpper(char);
// public: static char hkString::toLower(char);
// public: static int hkString::vsnprintf(char *, int, char const *, void *);
// public: static int hkString::snprintf(char *, int, char const *, ...);
// public: static int hkString::sprintf(char *, char const *, ...);
// public: static int hkString::strCmp(char const *, char const *);
// public: static int hkString::strNcmp(char const *, char const *, int);
// public: static int hkString::strCasecmp(char const *, char const *);
// public: static int hkString::strNcasecmp(char const *, char const *, int);
// public: static void hkString::strCpy(char *, char const *);
// public: static void hkString::strNcpy(char *, char const *, int);
// public: static int hkString::strLen(char const *);
// public: static int hkString::atoi(char const *, int);
// public: static float hkString::atof(char const *);
// public: static char const * hkString::strStr(char const *, char const *);
// public: static char const * hkString::strChr(char const *, int);
// public: static char const * hkString::strRchr(char const *, int);
// public: static char * hkString::strDup(char const *, class hkMemoryAllocator &);
// public: static void hkString::strFree(char *, class hkMemoryAllocator &);
// public: static void hkString::strFree(char *);
// public: static char * hkString::strNdup(char const *, int, class hkMemoryAllocator &);
// public: static char * hkString::strDup(char const *);
// public: static char * hkString::strNdup(char const *, int);
// public: static char * hkString::strLwr(char *);
// public: static char * hkString::strUpr(char *);
// public: static void hkString::memCpy(void *, void const *, int);
// public: static void hkString::memMove(void *, void const *, int);
// public: static void hkString::memSet(void *, int, int);
// public: static int hkString::memCmp(void const *, void const *, int);
// public: void hkString::printf(char const *, ...);
// public: int hkString::indexOf(char, int, int) const;
// public: int hkString::lastIndexOf(char, int, int) const;
// public: class hkString hkString::operator+(class hkString const &) const;
// public: class hkString hkString::operator+(char const *) const;
// public: class hkString & hkString::operator+=(class hkString const &);
// public: class hkString & hkString::operator+=(char const *);
// public: class hkString hkString::asUpperCase(void) const;
// public: void hkString::makeUpperCase(void);
// public: class hkString hkString::asLowerCase(void) const;
// public: void hkString::makeLowerCase(void);
// public: class hkBool hkString::beginsWith(char const *) const;
// public: class hkBool hkString::endsWith(class hkString const &) const;
// public: class hkBool hkString::endsWith(char const *) const;
// public: class hkString hkString::replace(char, char, enum hkString::ReplaceType) const;
// public: class hkBool hkString::replaceInplace(char, char, enum hkString::ReplaceType);
// private: static void hkString::copyAndReplace(char *, char const *, int, class hkString const &, class hkString const &, class hkArray<int, struct hkContainerHeapAllocator> const &);
// public: static class hkBool hkString::findAllOccurrences(char const *, char const *, class hkArray<int, struct hkContainerHeapAllocator> &, enum hkString::ReplaceType);
// public: class hkString hkString::replace(class hkString const &, class hkString const &, enum hkString::ReplaceType) const;
// public: class hkBool hkString::replaceInplace(class hkString const &, class hkString const &, enum hkString::ReplaceType);
// public: void hkString::split(int, class hkArray<class hkString, struct hkContainerHeapAllocator> &) const;
// public: static class hkBool hkString::beginsWith(char const *, char const *);
// public: static class hkBool hkString::endsWith(char const *, char const *);
// public: static int hkString::lastIndexOf(char const *, char);
// public: void hkArray<char, struct hkContainerHeapAllocator>::optimizeCapacity(int, int);
// public: hkArray<int, struct hkContainerHeapAllocator>::hkArray<int, struct hkContainerHeapAllocator>(void);
// public: void hkArray<int, struct hkContainerHeapAllocator>::pushBack(int const &);
// public: hkInplaceArray<int, 12, struct hkContainerHeapAllocator>::~hkInplaceArray<int, 12, struct hkContainerHeapAllocator>(void);
// public: class hkString & hkArray<class hkString, struct hkContainerHeapAllocator>::expandOne(void);
// public: void hkArrayBase<char>::_optimizeCapacity(class hkMemoryAllocator &, int, int);
// unsigned int hkNextPowerOf2(unsigned int);
// char * hkAllocateChunk<char>(int, int);
// public: hkArrayBase<int>::hkArrayBase<int>(void);
// public: int const & hkArrayBase<int>::operator[](int) const;
// public: int hkArrayBase<int>::getSize(void) const;
// public: class hkBool hkArrayBase<int>::isEmpty(void) const;
// public: void hkArrayBase<int>::_pushBack(class hkMemoryAllocator &, int const &);
// public: hkArray<int, struct hkContainerHeapAllocator>::~hkArray<int, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<int>::~hkArrayBase<int>(void);
// public: hkInplaceArray<int, 12, struct hkContainerHeapAllocator>::hkInplaceArray<int, 12, struct hkContainerHeapAllocator>(int);
// public: class hkString & hkArrayBase<class hkString>::_expandOne(class hkMemoryAllocator &);
// public: hkArray<int, struct hkContainerHeapAllocator>::hkArray<int, struct hkContainerHeapAllocator>(int *, int, int);
// public: void hkArray<int, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArrayBase<int>::hkArrayBase<int>(int *, int, int);
// public: int hkArrayBase<int>::getCapacity(void) const;
// public: void hkArrayBase<int>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::constructWithCopy<int>(int *, int, int const &, struct hkTraitBool<1>);
// public: int hkArrayBase<class hkString>::getCapacity(void) const;
// public: static void hkArrayUtil::construct<class hkString>(class hkString *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<int>::clear(void);
// public: static void hkArrayUtil::destruct<int>(int *, int, struct hkTraitBool<1>);
// public: int hkString::getLength(void) const;
// public: char const * hkString::cString(void) const;
// private: void hkString::setLength(int);
// public: hkString::hkString(void);
// private: hkString::hkString(char *, int, int);
// public: class hkString & hkString::operator=(class hkString const &);
// public: hkString::~hkString(void);
// public: char hkString::operator[](int) const;
// public: void hkString::setCapacity(int);
// public: int hkString::getCapacity(void) const;
// public: class hkString hkString::substr(int, int) const;
// public: hkString::hkString(char const *, int);
// public: hkArray<char, struct hkContainerHeapAllocator>::hkArray<char, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<char>::hkArrayBase<char>(void);
// public: void hkArrayBase<char>::setOwnedData(char *, int, int);
// public: hkArray<char, struct hkContainerHeapAllocator>::hkArray<char, struct hkContainerHeapAllocator>(int, char const &);

//public: static char hkString::toUpper(char)
//{
//    mangled_ppc("?toUpper@hkString@@SADD@Z");
//};

//public: static char hkString::toLower(char)
//{
//    mangled_ppc("?toLower@hkString@@SADD@Z");
//};

//public: static int hkString::vsnprintf(char *, int, char const *, void *)
//{
//    mangled_ppc("?vsnprintf@hkString@@SAHPADHPBDPAX@Z");
//};

//public: static int hkString::snprintf(char *, int, char const *, ...)
//{
//    mangled_ppc("?snprintf@hkString@@SAHPADHPBDZZ");
//};

//public: static int hkString::sprintf(char *, char const *, ...)
//{
//    mangled_ppc("?sprintf@hkString@@SAHPADPBDZZ");
//};

//public: static int hkString::strCmp(char const *, char const *)
//{
//    mangled_ppc("?strCmp@hkString@@SAHPBD0@Z");
//};

//public: static int hkString::strNcmp(char const *, char const *, int)
//{
//    mangled_ppc("?strNcmp@hkString@@SAHPBD0H@Z");
//};

//public: static int hkString::strCasecmp(char const *, char const *)
//{
//    mangled_ppc("?strCasecmp@hkString@@SAHPBD0@Z");
//};

//public: static int hkString::strNcasecmp(char const *, char const *, int)
//{
//    mangled_ppc("?strNcasecmp@hkString@@SAHPBD0H@Z");
//};

//public: static void hkString::strCpy(char *, char const *)
//{
//    mangled_ppc("?strCpy@hkString@@SAXPADPBD@Z");
//};

//public: static void hkString::strNcpy(char *, char const *, int)
//{
//    mangled_ppc("?strNcpy@hkString@@SAXPADPBDH@Z");
//};

//public: static int hkString::strLen(char const *)
//{
//    mangled_ppc("?strLen@hkString@@SAHPBD@Z");
//};

//public: static int hkString::atoi(char const *, int)
//{
//    mangled_ppc("?atoi@hkString@@SAHPBDH@Z");
//};

//public: static float hkString::atof(char const *)
//{
//    mangled_ppc("?atof@hkString@@SAMPBD@Z");
//};

//public: static char const * hkString::strStr(char const *, char const *)
//{
//    mangled_ppc("?strStr@hkString@@SAPBDPBD0@Z");
//};

//public: static char const * hkString::strChr(char const *, int)
//{
//    mangled_ppc("?strChr@hkString@@SAPBDPBDH@Z");
//};

//public: static char const * hkString::strRchr(char const *, int)
//{
//    mangled_ppc("?strRchr@hkString@@SAPBDPBDH@Z");
//};

//public: static char * hkString::strDup(char const *, class hkMemoryAllocator &)
//{
//    mangled_ppc("?strDup@hkString@@SAPADPBDAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkString::strFree(char *, class hkMemoryAllocator &)
//{
//    mangled_ppc("?strFree@hkString@@SAXPADAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkString::strFree(char *)
//{
//    mangled_ppc("?strFree@hkString@@SAXPAD@Z");
//};

//public: static char * hkString::strNdup(char const *, int, class hkMemoryAllocator &)
//{
//    mangled_ppc("?strNdup@hkString@@SAPADPBDHAAVhkMemoryAllocator@@@Z");
//};

//public: static char * hkString::strDup(char const *)
//{
//    mangled_ppc("?strDup@hkString@@SAPADPBD@Z");
//};

//public: static char * hkString::strNdup(char const *, int)
//{
//    mangled_ppc("?strNdup@hkString@@SAPADPBDH@Z");
//};

//public: static char * hkString::strLwr(char *)
//{
//    mangled_ppc("?strLwr@hkString@@SAPADPAD@Z");
//};

//public: static char * hkString::strUpr(char *)
//{
//    mangled_ppc("?strUpr@hkString@@SAPADPAD@Z");
//};

//public: static void hkString::memCpy(void *, void const *, int)
//{
//    mangled_ppc("?memCpy@hkString@@SAXPAXPBXH@Z");
//};

//public: static void hkString::memMove(void *, void const *, int)
//{
//    mangled_ppc("?memMove@hkString@@SAXPAXPBXH@Z");
//};

//public: static void hkString::memSet(void *, int, int)
//{
//    mangled_ppc("?memSet@hkString@@SAXPAXHH@Z");
//};

//public: static int hkString::memCmp(void const *, void const *, int)
//{
//    mangled_ppc("?memCmp@hkString@@SAHPBX0H@Z");
//};

//public: void hkString::printf(char const *, ...)
//{
//    mangled_ppc("?printf@hkString@@QAAXPBDZZ");
//};

//public: int hkString::indexOf(char, int, int) const
//{
//    mangled_ppc("?indexOf@hkString@@QBAHDHH@Z");
//};

//public: int hkString::lastIndexOf(char, int, int) const
//{
//    mangled_ppc("?lastIndexOf@hkString@@QBAHDHH@Z");
//};

//public: class hkString hkString::operator+(class hkString const &) const
//{
//    mangled_ppc("??HhkString@@QBA?AV0@ABV0@@Z");
//};

//public: class hkString hkString::operator+(char const *) const
//{
//    mangled_ppc("??HhkString@@QBA?AV0@PBD@Z");
//};

//public: class hkString & hkString::operator+=(class hkString const &)
//{
//    mangled_ppc("??YhkString@@QAAAAV0@ABV0@@Z");
//};

//public: class hkString & hkString::operator+=(char const *)
//{
//    mangled_ppc("??YhkString@@QAAAAV0@PBD@Z");
//};

//public: class hkString hkString::asUpperCase(void) const
//{
//    mangled_ppc("?asUpperCase@hkString@@QBA?AV1@XZ");
//};

//public: void hkString::makeUpperCase(void)
//{
//    mangled_ppc("?makeUpperCase@hkString@@QAAXXZ");
//};

//public: class hkString hkString::asLowerCase(void) const
//{
//    mangled_ppc("?asLowerCase@hkString@@QBA?AV1@XZ");
//};

//public: void hkString::makeLowerCase(void)
//{
//    mangled_ppc("?makeLowerCase@hkString@@QAAXXZ");
//};

//public: class hkBool hkString::beginsWith(char const *) const
//{
//    mangled_ppc("?beginsWith@hkString@@QBA?AVhkBool@@PBD@Z");
//};

//public: class hkBool hkString::endsWith(class hkString const &) const
//{
//    mangled_ppc("?endsWith@hkString@@QBA?AVhkBool@@ABV1@@Z");
//};

//public: class hkBool hkString::endsWith(char const *) const
//{
//    mangled_ppc("?endsWith@hkString@@QBA?AVhkBool@@PBD@Z");
//};

//public: class hkString hkString::replace(char, char, enum hkString::ReplaceType) const
//{
//    mangled_ppc("?replace@hkString@@QBA?AV1@DDW4ReplaceType@1@@Z");
//};

//public: class hkBool hkString::replaceInplace(char, char, enum hkString::ReplaceType)
//{
//    mangled_ppc("?replaceInplace@hkString@@QAA?AVhkBool@@DDW4ReplaceType@1@@Z");
//};

//private: static void hkString::copyAndReplace(char *, char const *, int, class hkString const &, class hkString const &, class hkArray<int, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?copyAndReplace@hkString@@CAXPADPBDHABV1@2ABV?$hkArray@HUhkContainerHeapAllocator@@@@@Z");
//};

//public: static class hkBool hkString::findAllOccurrences(char const *, char const *, class hkArray<int, struct hkContainerHeapAllocator> &, enum hkString::ReplaceType)
//{
//    mangled_ppc("?findAllOccurrences@hkString@@SA?AVhkBool@@PBD0AAV?$hkArray@HUhkContainerHeapAllocator@@@@W4ReplaceType@1@@Z");
//};

//public: class hkString hkString::replace(class hkString const &, class hkString const &, enum hkString::ReplaceType) const
//{
//    mangled_ppc("?replace@hkString@@QBA?AV1@ABV1@0W4ReplaceType@1@@Z");
//};

//public: class hkBool hkString::replaceInplace(class hkString const &, class hkString const &, enum hkString::ReplaceType)
//{
//    mangled_ppc("?replaceInplace@hkString@@QAA?AVhkBool@@ABV1@0W4ReplaceType@1@@Z");
//};

//public: void hkString::split(int, class hkArray<class hkString, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?split@hkString@@QBAXHAAV?$hkArray@VhkString@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static class hkBool hkString::beginsWith(char const *, char const *)
//{
//    mangled_ppc("?beginsWith@hkString@@SA?AVhkBool@@PBD0@Z");
//};

//public: static class hkBool hkString::endsWith(char const *, char const *)
//{
//    mangled_ppc("?endsWith@hkString@@SA?AVhkBool@@PBD0@Z");
//};

//public: static int hkString::lastIndexOf(char const *, char)
//{
//    mangled_ppc("?lastIndexOf@hkString@@SAHPBDD@Z");
//};

//public: void hkArray<char, struct hkContainerHeapAllocator>::optimizeCapacity(int, int)
//{
//    mangled_ppc("?optimizeCapacity@?$hkArray@DUhkContainerHeapAllocator@@@@QAAXHH@Z");
//};

//public: hkArray<int, struct hkContainerHeapAllocator>::hkArray<int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@HUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<int, struct hkContainerHeapAllocator>::pushBack(int const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@HUhkContainerHeapAllocator@@@@QAAXABH@Z");
//};

//public: hkInplaceArray<int, 12, struct hkContainerHeapAllocator>::~hkInplaceArray<int, 12, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@H$0M@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: class hkString & hkArray<class hkString, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@VhkString@@UhkContainerHeapAllocator@@@@QAAAAVhkString@@XZ");
//};

//public: void hkArrayBase<char>::_optimizeCapacity(class hkMemoryAllocator &, int, int)
//{
//    mangled_ppc("?_optimizeCapacity@?$hkArrayBase@D@@QAAXAAVhkMemoryAllocator@@HH@Z");
//};

//unsigned int hkNextPowerOf2(unsigned int)
//{
//    mangled_ppc("?hkNextPowerOf2@@YAII@Z");
//};

//char * hkAllocateChunk<char>(int, int)
//{
//    mangled_ppc("??$hkAllocateChunk@D@@YAPADHH@Z");
//};

//public: hkArrayBase<int>::hkArrayBase<int>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@H@@QAA@XZ");
//};

//public: int const & hkArrayBase<int>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@H@@QBAABHH@Z");
//};

//public: int hkArrayBase<int>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@H@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<int>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@H@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<int>::_pushBack(class hkMemoryAllocator &, int const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@H@@QAAXAAVhkMemoryAllocator@@ABH@Z");
//};

//public: hkArray<int, struct hkContainerHeapAllocator>::~hkArray<int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@HUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<int>::~hkArrayBase<int>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@H@@QAA@XZ");
//};

//public: hkInplaceArray<int, 12, struct hkContainerHeapAllocator>::hkInplaceArray<int, 12, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@H$0M@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: class hkString & hkArrayBase<class hkString>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@VhkString@@@@QAAAAVhkString@@AAVhkMemoryAllocator@@@Z");
//};

//public: hkArray<int, struct hkContainerHeapAllocator>::hkArray<int, struct hkContainerHeapAllocator>(int *, int, int)
//{
//    mangled_ppc("??0?$hkArray@HUhkContainerHeapAllocator@@@@QAA@PAHHH@Z");
//};

//public: void hkArray<int, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@HUhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArrayBase<int>::hkArrayBase<int>(int *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@H@@QAA@PAHHH@Z");
//};

//public: int hkArrayBase<int>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@H@@QBAHXZ");
//};

//public: void hkArrayBase<int>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@H@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<int>(int *, int, int const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@H@hkArrayUtil@@SAXPAHHABHU?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<class hkString>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkString@@@@QBAHXZ");
//};

//public: static void hkArrayUtil::construct<class hkString>(class hkString *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@VhkString@@@hkArrayUtil@@SAXPAVhkString@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<int>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@H@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<int>(int *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@H@hkArrayUtil@@SAXPAHHU?$hkTraitBool@$00@@@Z");
//};

//public: int hkString::getLength(void) const
//{
//    mangled_ppc("?getLength@hkString@@QBAHXZ");
//};

//public: char const * hkString::cString(void) const
//{
//    mangled_ppc("?cString@hkString@@QBAPBDXZ");
//};

//private: void hkString::setLength(int)
//{
//    mangled_ppc("?setLength@hkString@@AAAXH@Z");
//};

//public: hkString::hkString(void)
//{
//    mangled_ppc("??0hkString@@QAA@XZ");
//};

//private: hkString::hkString(char *, int, int)
//{
//    mangled_ppc("??0hkString@@AAA@PADHH@Z");
//};

//public: class hkString & hkString::operator=(class hkString const &)
//{
//    mangled_ppc("??4hkString@@QAAAAV0@ABV0@@Z");
//};

//public: hkString::~hkString(void)
//{
//    mangled_ppc("??1hkString@@QAA@XZ");
//};

//public: char hkString::operator[](int) const
//{
//    mangled_ppc("??AhkString@@QBADH@Z");
//};

//public: void hkString::setCapacity(int)
//{
//    mangled_ppc("?setCapacity@hkString@@QAAXH@Z");
//};

//public: int hkString::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@hkString@@QBAHXZ");
//};

//public: class hkString hkString::substr(int, int) const
//{
//    mangled_ppc("?substr@hkString@@QBA?AV1@HH@Z");
//};

//public: hkString::hkString(char const *, int)
//{
//    mangled_ppc("??0hkString@@QAA@PBDH@Z");
//};

//public: hkArray<char, struct hkContainerHeapAllocator>::hkArray<char, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@DUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<char>::hkArrayBase<char>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@D@@QAA@XZ");
//};

//public: void hkArrayBase<char>::setOwnedData(char *, int, int)
//{
//    mangled_ppc("?setOwnedData@?$hkArrayBase@D@@QAAXPADHH@Z");
//};

//public: hkArray<char, struct hkContainerHeapAllocator>::hkArray<char, struct hkContainerHeapAllocator>(int, char const &)
//{
//    mangled_ppc("??0?$hkArray@DUhkContainerHeapAllocator@@@@QAA@HABD@Z");
//};

