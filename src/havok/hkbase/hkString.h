#pragma once
#ifndef __HKSTRING_H__
#define __HKSTRING_H__

/* ---------- headers */
#ifndef __HAVOK_BASE_H__

#include "havok/hkbase/hkArrayUtil.h"
#endif

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator;

class hkString
{
public:
    static void memCpy16NonEmpty(void * dst, void const * src, int numQuads);
    template<int size> static void memCpy16(void * dst, void const * src);
    static void memCpy16(void * destination, void const * source, int numQuads);
    enum ReplaceType
    {
        REPLACE_FIRST,
        REPLACE_ALL
    };

    static char toUpper(char c);
    static char toLower(char c);
    static int snprintf(char * dst, int capacity, char const * format, ...);
    static int strNcmp(char const * a, char const * b, int n);
    static int strNcasecmp(char const * a, char const * b, int n);
    static int atoi(char const * s, int base);
    static float atof(char const * s);
    static char const * strStr(char const * s, char const * needle);
    static char const * strChr(char const * s, int c);
    static char const * strRchr(char const * s, int c);
    static char * strDup(char const * src);
    static int sprintf(char * buffer, char const * format, ...);

    static char * strNdup(char const * src, int maxLength, hkMemoryAllocator & allocator);
    static char * strNdup(char const * src, int maxLength);
    static void strFree(char * str);
    static char * strLwr(char * s);
    static char * strUpr(char * s);
    static int memCmp(void const * a, void const * b, int size);
    static int strCmp(char const * left, char const * right);
    static void memSet(void * destination, int value, int size);
    static void memCpy(void * destination, void const * source, int size);
    static void memMove(void * destination, void const * source, int size);
    static char * strDup(char const * src, hkMemoryAllocator & allocator);
    static void strFree(char * str, hkMemoryAllocator & allocator);
    static void strCpy(char * dest, char const * src);
    static void strNcpy(char * dest, char const * src, int count);
    static int vsnprintf(char * buffer, int capacity, char const * format, void * args);
    static int strCasecmp(char const * a, char const * b);
    static int strLen(char const * str);
    static void memCpy4(void * destination, void const * source, int count)
    {
        unsigned int const * src = static_cast<unsigned int const *>(source);
        unsigned int * dst = static_cast<unsigned int *>(destination);
        for (int i = 0; i < count; ++i)
        {
            *dst++ = *src++;
        }
    }
    static void memSet4(void * dst, int value, int numWords);
    static void memSet16(void * dst, void const * value, int numQuads);
    static void memClear16(void * dst, int numQuads);
#ifndef __HAVOK_BASE_H__

    hkString();
    hkString(char const * s, int len);
    ~hkString();
    hkString & operator=(hkString const & other);
    char operator[](int i) const;
    char const * cString() const;
    int getLength() const;
    int getCapacity() const;
    void setCapacity(int capacity);
    hkString substr(int start, int length = 0x7fffffff) const;
    void printf(char const * format, ...);
    int indexOf(char c, int start, int end = 0x7fffffff) const;
    int lastIndexOf(char c, int start, int end) const;
    hkString operator+(hkString const & other) const;
    hkString operator+(char const * other) const;
    hkString & operator+=(hkString const & other);
    hkString & operator+=(char const * other);
    hkString asUpperCase() const;
    void makeUpperCase();
    hkString asLowerCase() const;
    void makeLowerCase();
    hkBool beginsWith(char const * prefix) const;
    hkBool endsWith(hkString const & suffix) const;
    hkBool endsWith(char const * suffix) const;
    hkString replace(char from, char to, ReplaceType type) const;
    hkBool replaceInplace(char from, char to, ReplaceType type);
    hkString replace(hkString const & from, hkString const & to, ReplaceType type) const;
    hkBool replaceInplace(hkString const & from, hkString const & to, ReplaceType type);
    static hkBool findAllOccurrences(char const * s, char const * from, hkArray<int> & indices, ReplaceType type);
    void split(int delimiter, hkArray<hkString> & parts) const;
    static hkBool beginsWith(char const * s, char const * prefix);
    static hkBool endsWith(char const * s, char const * suffix);
    static int lastIndexOf(char const * s, char c);

private:
    hkString(char * data, int size, int capacity);
    static void copyAndReplace(char * dst, char const * src, int length, hkString const & from, hkString const & to, hkArray<int> const & indices);
    void setLength(int length);
    hkArray<char> m_string;
#endif
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#ifndef __HAVOK_BASE_H__
inline int hkString::getLength() const
{
    return m_string.getSize() - 1;
}

inline char const * hkString::cString() const
{
    return m_string.begin();
}

inline void hkString::setLength(int length)
{
    m_string.setSize(length + 1);
}

inline hkString::hkString()
    : m_string(1, 0)
{
}

inline hkString::hkString(char * data, int size, int capacity)
{
    m_string.setOwnedData(data, size, capacity);
}

inline hkString & hkString::operator=(hkString const & other)
{
    setLength(other.getLength());
    memCpy(m_string.begin(), other.cString(), m_string.getSize());
    return *this;
}

inline hkString::~hkString()
{
}

inline char hkString::operator[](int i) const
{
    return m_string[i];
}

inline void hkString::setCapacity(int capacity)
{
    m_string.reserve(capacity + 1);
}

inline int hkString::getCapacity() const
{
    return m_string.getCapacity();
}

inline hkString hkString::substr(int start, int length) const
{
    if (length > getLength() - start)
    {
        length = getLength() - start;
    }
    return hkString(m_string.begin() + start, length);
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/String/hkString.inl"

inline hkString::hkString(char const * s, int len)
{
#line 74
    HK_ASSERT(0x1b0d49f3, len >= 0);
    setLength(len);
    memCpy(m_string.begin(), s, len);
    m_string[len] = 0;
}

inline void hkString::memSet16(void * dst, void const * value, int numQuads)
{
#line 417
    HK_ASSERT2(0xf021d445, (hkUlong(dst) & 0xf) == 0, "Unaligned address");
#line 418
    HK_ASSERT2(0xf021d446, (hkUlong(value) & 0xf) == 0, "Unaligned address");
    unsigned int const * src = static_cast<unsigned int const *>(value);
    unsigned int * ptr = static_cast<unsigned int *>(dst);
    for (int i = 0; i < numQuads; ++i)
    {
        ptr[0] = src[0];
        ptr[1] = src[1];
        ptr[2] = src[2];
        ptr[3] = src[3];
        ptr += 4;
    }
}

#pragma pop_macro("__FILE_HAVOK__")

inline void hkString::memSet4(void * dst, int value, int numWords)
{
    int * ptr = static_cast<int *>(dst);
    for (int i = numWords - 1; i >= 0; --i)
    {
        *ptr++ = value;
    }
}


#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/String/hkString.inl"

inline void hkString::memCpy16NonEmpty(void * dst, void const * src, int numQuads)
{
#line 250
    HK_ASSERT2(0xf022d444, numQuads > 0, "Size 0 not allowed");
#line 251
    HK_ASSERT2(0xf022d445, (hkUlong(dst) & 0xf) == 0, "Unaligned address");
#line 252
    HK_ASSERT2(0xf022d446, (hkUlong(src) & 0xf) == 0, "Unaligned address");
    unsigned int const * src32 = static_cast<unsigned int const *>(src);
    unsigned int * dst32 = static_cast<unsigned int *>(dst);
    do
    {
        dst32[0] = src32[0];
        dst32[1] = src32[1];
        dst32[2] = src32[2];
        dst32[3] = src32[3];
        dst32 += 4;
        src32 += 4;
    } while (--numQuads > 0);
}

template<int size>
inline void hkString::memCpy16(void * dst, void const * src)
{
#line 273
    if (!(((size & 0xf) == 0) && (size <= 128) && (size > 0)))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0dedf34, "((size & 0xf) == 0) && (size <= 128) && (size > 0)", __FILE_HAVOK__, 273))
        {
            __debugbreak();
        }
    }
    hkString::memCpy16NonEmpty(dst, src, size / 16);
}

#pragma pop_macro("__FILE_HAVOK__")

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Base/Container/String/hkString.inl"

inline void hkString::memClear16(void * dst, int numQuads)
{
#line 352
    HK_ASSERT2(0xf021d445, (hkUlong(dst) & 0xf) == 0, "Unaligned address");
    unsigned int * ptr = static_cast<unsigned int *>(dst);
    for (int i = 0; i < numQuads; ++i)
    {
        ptr[0] = 0;
        ptr[1] = 0;
        ptr[2] = 0;
        ptr[3] = 0;
        ptr += 4;
    }
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
#endif
#endif // __HKSTRING_H__

