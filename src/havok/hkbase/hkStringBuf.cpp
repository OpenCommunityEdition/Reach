/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkStringBuf.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkSingletonInline.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringPtr.h"
#include <stdarg.h>

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Container\\String\\hkStringBuf.cpp"
#define HK_INT32_MAX 0x7fffffff

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkStringBuf::hkStringBuf(char const * s)
{
    if (s)
    {
        int length = hkString::strLen(s);
        setLength(length);
        hkString::memCpy(m_string.begin(), s, length);
    }
    else
    {
        setLength(0);
    }
}

hkStringBuf::hkStringBuf(hkStringPtr const & s)
{
    *this = s.cString();
}

hkStringBuf::hkStringBuf(char const * a, char const * b, char const * c, char const * d, char const * e, char const * f)
{
    m_string.pushBackUnchecked(0);
    appendJoin(a, b, c, d, e, f);
}

hkStringBuf::hkStringBuf(char const * s, int length)
{
    setLength(length);
    hkString::memCpy(m_string.begin(), s, length);
}

hkStringBuf::hkStringBuf(hkStringBuf const & other)
{
    m_string = other.m_string;
}

hkStringBuf & hkStringBuf::operator=(hkStringBuf const & other)
{
    m_string = other.m_string;
    return *this;
}

hkStringBuf & hkStringBuf::operator=(char const * s)
{
    if (s)
    {
        int length = hkString::strLen(s);
        setLength(length);
        hkString::memCpy(m_string.begin(), s, length);
    }
    else
    {
        setLength(0);
    }
    return *this;
}

int hkStringBuf::indexOf(char c, int startIndex, int endIndex) const
{
    endIndex = hkMath::min2(endIndex, getLength());
    for (int i = startIndex; i < endIndex; ++i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}

int hkStringBuf::indexOf(char const * s, int startIndex, int endIndex) const
{
#line 109
    HK_ASSERT(0x1fbc29bf, endIndex == HK_INT32_MAX);
    char const * found = hkString::strStr(m_string.begin() + startIndex, s);
    if (found)
    {
        return found - m_string.begin();
    }
    return -1;
}

inline char tolower(char c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

int hkStringBuf::indexOfCase(char const * s) const
{
    char const * str = m_string.begin();
    for (int i = 0; str[i]; ++i)
    {
        int j;
        for (j = 0; s[j]; ++j)
        {
            if (tolower(str[i + j]) != tolower(s[j]))
            {
                break;
            }
        }
        if (!s[j])
        {
            return i;
        }
    }
    return -1;
}

int hkStringBuf::lastIndexOf(char c, int startIndex, int endIndex) const
{
    if (endIndex > getLength())
    {
        endIndex = getLength();
    }
    for (int i = endIndex - 1; i >= startIndex; --i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}

int hkStringBuf::lastIndexOf(char const * s, int startIndex, int endIndex) const
{
#line 163
    HK_ASSERT(0x1fbc29bf, endIndex == HK_INT32_MAX);
    int last = -1;
    char const * start = m_string.begin();
    while (char const * found = hkString::strStr(start, s))
    {
        last = found - m_string.begin();
        start = found + 1;
    }
    return last;
}

int hkStringBuf::compareTo(char const * s) const
{
    return hkString::strCmp(cString(), s);
}

int hkStringBuf::compareToIgnoreCase(char const * s) const
{
    return hkString::strCasecmp(cString(), s);
}

hkBool hkStringBuf::operator<(char const * s) const
{
    return hkString::strCmp(cString(), s) < 0;
}

int hkStringBuf::operator==(char const * s) const
{
    return compareTo(s) == 0;
}

int hkStringBuf::startsWith(char const * s) const
{
    int i;
    for (i = 0; m_string[i] && s[i]; ++i)
    {
        if (m_string[i] != s[i])
        {
            return 0;
        }
    }
    return s[i] == 0;
}

int hkStringBuf::startsWithCase(char const * s) const
{
    for (int i = 0; m_string[i] && s[i]; ++i)
    {
        if (tolower(m_string[i]) != tolower(s[i]))
        {
            return 0;
        }
    }
    return 1;
}

int hkStringBuf::endsWith(char const * s) const
{
    int len = hkString::strLen(s);
    if (len > getLength())
    {
        return 0;
    }
    int startIndex = getLength() - len;
    for (int i = 0; i < len; ++i)
    {
        if (m_string[startIndex + i] != s[i])
        {
            return 0;
        }
    }
    return 1;
}

int hkStringBuf::endsWithCase(char const * s) const
{
    int len = hkString::strLen(s);
    if (len > getLength())
    {
        return 0;
    }
    int startIndex = getLength() - len;
    for (int i = 0; i < len; ++i)
    {
        if (tolower(m_string[startIndex + i]) != tolower(s[i]))
        {
            return 0;
        }
    }
    return 1;
}

int hkStringBuf::split(int delimiter, hkArray<char const *, hkContainerTempAllocator> & parts)
{
    int start = 1;
    parts.pushBack(m_string.begin());
    for (;;)
    {
        int index = indexOf(static_cast<char>(delimiter), start);
        if (index >= 0)
        {
            m_string[index] = 0;
            start = index + 1;
            parts.pushBack(m_string.begin() + start);
        }
        else
        {
            break;
        }
    }
    return parts.getSize();
}

void hkStringBuf::clear()
{
    setLength(0);
}

void hkStringBuf::printf(char const * format, ...)
{
    va_list args;
    va_start(args, format);
    for (;;)
    {
        int capacity = m_string.getCapacity();
        int result = hkString::vsnprintf(m_string.begin(), capacity, format, args);
        if (result >= 0 && result < capacity)
        {
            setLength(result);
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
}

void hkStringBuf::appendPrintf(char const * format, ...)
{
    hkStringBuf tmp;
    va_list args;
    va_start(args, format);
    for (;;)
    {
        int capacity = tmp.m_string.getCapacity();
        int result = hkString::vsnprintf(tmp.m_string.begin(), capacity, format, args);
        if (result >= 0 && result < capacity)
        {
            tmp.setLength(result);
            break;
        }
        else if (result < 0)
        {
            tmp.setLength(capacity * 2 > 255 ? capacity * 2 : 255);
        }
        else
        {
            tmp.setLength(result);
        }
    }
    va_end(args);
    append(tmp);
}

hkStringBuf & hkStringBuf::operator+=(char const * s)
{
    int length = hkString::strLen(s);
    m_string.insertAt(m_string.getSize() - 1, s, length);
    return *this;
}

void hkStringBuf::appendJoin(char const * a, char const * b, char const * c, char const * d, char const * e, char const * f)
{
    int lengths[6] = {};
    char const * parts[] = { a, b, c, d, e, f, HK_NULL };
    int start = getLength();
    int lengthCopied = start;
    for (int i = 0; parts[i]; ++i)
    {
        lengths[i] = hkString::strLen(parts[i]);
        lengthCopied += lengths[i];
    }
    setLength(lengthCopied);
    int dst = start;
    for (int i = 0; parts[i]; ++i)
    {
        hkString::memCpy(m_string.begin() + dst, parts[i], lengths[i]);
        dst += lengths[i];
    }
}

void hkStringBuf::setJoin(char const * a, char const * b, char const * c, char const * d, char const * e, char const * f)
{
    clear();
    appendJoin(a, b, c, d, e, f);
}

void hkStringBuf::chompStart(int length)
{
    if (length > 0)
    {
        m_string.removeAtAndCopy(0, length);
    }
}

void hkStringBuf::chompEnd(int length)
{
    if (length > 0)
    {
        setLength(getLength() - length);
    }
}

void hkStringBuf::slice(int startOffset, int length)
{
#line 396
    HK_ASSERT(0x79e7a47c, startOffset+length <= getLength());
    if (startOffset)
    {
        hkMemUtil::memMove(m_string.begin(), m_string.begin() + startOffset, length);
    }
    setLength(length);
}

inline int aliasSafe(char const * s, char const * buffer, int size)
{
    hkUlong begin = hkUlong(s);
    hkUlong address = hkUlong(buffer);
    hkUlong limit = hkUlong(buffer + size);
    return begin < address || begin >= limit;
}

void hkStringBuf::set(char const * s, int length)
{
#line 406
    HK_ASSERT(0x75a34527, aliasSafe(s,m_string.begin(), m_string.getSize()));
    setLength(length);
    hkMemUtil::memCpy(m_string.begin(), s, length);
}

void hkStringBuf::append(char const * s, int length)
{
#line 413
    HK_ASSERT(0x75a34527, aliasSafe(s,m_string.begin(), m_string.getSize()));
    if (length < 0)
    {
        length = hkString::strLen(s);
    }
    int oldLength = getLength();
    setLength(oldLength + length);
    hkMemUtil::memCpy(m_string.begin() + oldLength, s, length);
}

void hkStringBuf::prepend(char const * s, int length)
{
    insert(0, s, length);
}

void hkStringBuf::insert(int index, char const * s, int length)
{
    if (length < 0)
    {
        length = hkString::strLen(s);
    }
    m_string.insertAt(index, s, length);
}

void hkStringBuf::pathBasename()
{
    int slash = hkMath::max2(lastIndexOf('\\'), lastIndexOf('/'));
    if (slash >= 0)
    {
        chompStart(slash + 1);
    }
}

void hkStringBuf::pathDirname()
{
    int slash = hkMath::max2(lastIndexOf('\\'), lastIndexOf('/'));
    if (slash >= 0)
    {
        slice(0, slash);
    }
    else
    {
        clear();
    }
}

int hkStringBuf::replace(char from, char to, ReplaceType type)
{
    int replaced = 0;
    for (int i = 0; i < getLength(); ++i)
    {
        if (m_string[i] == from)
        {
            m_string[i] = to;
            replaced = 1;
            if (type == REPLACE_ONE)
            {
                break;
            }
        }
    }
    return replaced;
}

int hkStringBuf::replace(char const * from, char const * to, ReplaceType type)
{
    int fromLen = hkString::strLen(from);
    int toLen = hkString::strLen(to);
    int replaced = 0;
    if (toLen > fromLen)
    {
        hkStringBuf original(*this);
        clear();
        int start = 0;
        for (;;)
        {
            int index = original.indexOf(from, start);
            if (index >= 0)
            {
                replaced = 1;
                append(original.cString() + start, index - start);
                append(to, toLen);
                start = index + fromLen;
                if (type == REPLACE_ONE)
                {
                    break;
                }
            }
            else
            {
                break;
            }
        }
        append(original.cString() + start, original.getLength() - start);
    }
    else
    {
        char * s = m_string.begin();
        int srcIndex = 0;
        int readIndex = 0;
        int dst = 0;
        int index;
        while ((index = indexOf(from, readIndex)) != -1)
        {
            while (srcIndex < index)
            {
                s[dst++] = s[srcIndex++];
            }
            for (int i = 0; i < toLen; ++i)
            {
                s[dst++] = to[i];
            }
            srcIndex += fromLen;
            readIndex = index + fromLen;
            if (type == REPLACE_ONE)
            {
                break;
            }
        }
        while (srcIndex < getLength())
        {
            s[dst++] = s[srcIndex++];
        }
        s[dst] = 0;
        setLength(dst);
    }
    return replaced;
}

inline char toupper(char c)
{
    return c >= 'a' && c <= 'z' ? c - 32 : c;
}

void hkStringBuf::lowerCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = tolower(m_string[i]);
    }
}

void hkStringBuf::upperCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = toupper(m_string[i]);
    }
}

hkArray<char, hkContainerTempAllocator> & hkStringBuf::getArray()
{
    return m_string;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkStringBuf::hkStringBuf(char const *);
// public: hkStringBuf::hkStringBuf(class hkStringPtr const &);
// public: hkStringBuf::hkStringBuf(char const *, char const *, char const *, char const *, char const *, char const *);
// public: hkStringBuf::hkStringBuf(char const *, int);
// public: hkStringBuf::hkStringBuf(class hkStringBuf const &);
// public: class hkStringBuf & hkStringBuf::operator=(class hkStringBuf const &);
// public: class hkStringBuf & hkStringBuf::operator=(char const *);
// public: int hkStringBuf::indexOf(char, int, int) const;
// public: int hkStringBuf::indexOf(char const *, int, int) const;
// public: int hkStringBuf::indexOfCase(char const *) const;
// char tolower(char);
// public: int hkStringBuf::lastIndexOf(char, int, int) const;
// public: int hkStringBuf::lastIndexOf(char const *, int, int) const;
// public: int hkStringBuf::compareTo(char const *) const;
// public: int hkStringBuf::compareToIgnoreCase(char const *) const;
// public: class hkBool hkStringBuf::operator<(char const *) const;
// public: int hkStringBuf::operator==(char const *) const;
// public: int hkStringBuf::startsWith(char const *) const;
// public: int hkStringBuf::startsWithCase(char const *) const;
// public: int hkStringBuf::endsWith(char const *) const;
// public: int hkStringBuf::endsWithCase(char const *) const;
// public: int hkStringBuf::split(int, class hkArray<char const *, struct hkContainerTempAllocator> &);
// public: void hkStringBuf::clear(void);
// public: void hkStringBuf::printf(char const *, ...);
// public: void hkStringBuf::appendPrintf(char const *, ...);
// public: class hkStringBuf & hkStringBuf::operator+=(char const *);
// public: void hkStringBuf::appendJoin(char const *, char const *, char const *, char const *, char const *, char const *);
// public: void hkStringBuf::setJoin(char const *, char const *, char const *, char const *, char const *, char const *);
// public: void hkStringBuf::chompStart(int);
// public: void hkStringBuf::chompEnd(int);
// public: void hkStringBuf::slice(int, int);
// public: void hkStringBuf::set(char const *, int);
// int aliasSafe(char const *, char const *, int);
// public: void hkStringBuf::append(char const *, int);
// public: void hkStringBuf::prepend(char const *, int);
// public: void hkStringBuf::insert(int, char const *, int);
// public: void hkStringBuf::pathBasename(void);
// public: void hkStringBuf::pathDirname(void);
// public: int hkStringBuf::replace(char, char, enum hkStringBuf::ReplaceType);
// public: int hkStringBuf::replace(char const *, char const *, enum hkStringBuf::ReplaceType);
// public: void hkStringBuf::lowerCase(void);
// public: void hkStringBuf::upperCase(void);
// char toupper(char);
// public: class hkArray<char, struct hkContainerTempAllocator> & hkStringBuf::getArray(void);
// public: void hkArray<char, struct hkContainerTempAllocator>::insertAt(int, char const *, int);
// public: void hkArray<char const *, struct hkContainerTempAllocator>::pushBack(char const *const &);
// public: class hkArray<char, struct hkContainerTempAllocator> & hkInplaceArray<char, 32, struct hkContainerTempAllocator>::operator=(class hkInplaceArray<char, 32, struct hkContainerTempAllocator> const &);
// public: void hkArrayBase<char>::removeAtAndCopy(int, int);
// public: void hkArrayBase<char>::pushBackUnchecked(char const &);
// public: void hkArrayBase<char>::_insertAt(class hkMemoryAllocator &, int, char const *, int);
// public: class hkArray<char, struct hkContainerTempAllocator> & hkArray<char, struct hkContainerTempAllocator>::operator=(class hkArray<char, struct hkContainerTempAllocator> const &);
// public: void hkArrayBase<char>::_spliceInto(class hkMemoryAllocator &, int, int, char const *, int);
// void hkMemUtil::memCpy<1>(void *, void const *, int);
// protected: class hkArrayBase<char> & hkArrayBase<char>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<char> const &, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithArray<char>(char *, int, char const *, struct hkTraitBool<1>);
// public: static void hkArrayBase<char>::copy(char *, char const *, int);

//public: hkStringBuf::hkStringBuf(char const *)
//{
//    mangled_ppc("??0hkStringBuf@@QAA@PBD@Z");
//};

//public: hkStringBuf::hkStringBuf(class hkStringPtr const &)
//{
//    mangled_ppc("??0hkStringBuf@@QAA@ABVhkStringPtr@@@Z");
//};

//public: hkStringBuf::hkStringBuf(char const *, char const *, char const *, char const *, char const *, char const *)
//{
//    mangled_ppc("??0hkStringBuf@@QAA@PBD00000@Z");
//};

//public: hkStringBuf::hkStringBuf(char const *, int)
//{
//    mangled_ppc("??0hkStringBuf@@QAA@PBDH@Z");
//};

//public: hkStringBuf::hkStringBuf(class hkStringBuf const &)
//{
//    mangled_ppc("??0hkStringBuf@@QAA@ABV0@@Z");
//};

//public: class hkStringBuf & hkStringBuf::operator=(class hkStringBuf const &)
//{
//    mangled_ppc("??4hkStringBuf@@QAAAAV0@ABV0@@Z");
//};

//public: class hkStringBuf & hkStringBuf::operator=(char const *)
//{
//    mangled_ppc("??4hkStringBuf@@QAAAAV0@PBD@Z");
//};

//public: int hkStringBuf::indexOf(char, int, int) const
//{
//    mangled_ppc("?indexOf@hkStringBuf@@QBAHDHH@Z");
//};

//public: int hkStringBuf::indexOf(char const *, int, int) const
//{
//    mangled_ppc("?indexOf@hkStringBuf@@QBAHPBDHH@Z");
//};

//public: int hkStringBuf::indexOfCase(char const *) const
//{
//    mangled_ppc("?indexOfCase@hkStringBuf@@QBAHPBD@Z");
//};

//char tolower(char)
//{
//    mangled_ppc("?tolower@@YADD@Z");
//};

//public: int hkStringBuf::lastIndexOf(char, int, int) const
//{
//    mangled_ppc("?lastIndexOf@hkStringBuf@@QBAHDHH@Z");
//};

//public: int hkStringBuf::lastIndexOf(char const *, int, int) const
//{
//    mangled_ppc("?lastIndexOf@hkStringBuf@@QBAHPBDHH@Z");
//};

//public: int hkStringBuf::compareTo(char const *) const
//{
//    mangled_ppc("?compareTo@hkStringBuf@@QBAHPBD@Z");
//};

//public: int hkStringBuf::compareToIgnoreCase(char const *) const
//{
//    mangled_ppc("?compareToIgnoreCase@hkStringBuf@@QBAHPBD@Z");
//};

//public: class hkBool hkStringBuf::operator<(char const *) const
//{
//    mangled_ppc("??MhkStringBuf@@QBA?AVhkBool@@PBD@Z");
//};

//public: int hkStringBuf::operator==(char const *) const
//{
//    mangled_ppc("??8hkStringBuf@@QBAHPBD@Z");
//};

//public: int hkStringBuf::startsWith(char const *) const
//{
//    mangled_ppc("?startsWith@hkStringBuf@@QBAHPBD@Z");
//};

//public: int hkStringBuf::startsWithCase(char const *) const
//{
//    mangled_ppc("?startsWithCase@hkStringBuf@@QBAHPBD@Z");
//};

//public: int hkStringBuf::endsWith(char const *) const
//{
//    mangled_ppc("?endsWith@hkStringBuf@@QBAHPBD@Z");
//};

//public: int hkStringBuf::endsWithCase(char const *) const
//{
//    mangled_ppc("?endsWithCase@hkStringBuf@@QBAHPBD@Z");
//};

//public: int hkStringBuf::split(int, class hkArray<char const *, struct hkContainerTempAllocator> &)
//{
//    mangled_ppc("?split@hkStringBuf@@QAAHHAAV?$hkArray@PBDUhkContainerTempAllocator@@@@@Z");
//};

//public: void hkStringBuf::clear(void)
//{
//    mangled_ppc("?clear@hkStringBuf@@QAAXXZ");
//};

//public: void hkStringBuf::printf(char const *, ...)
//{
//    mangled_ppc("?printf@hkStringBuf@@QAAXPBDZZ");
//};

//public: void hkStringBuf::appendPrintf(char const *, ...)
//{
//    mangled_ppc("?appendPrintf@hkStringBuf@@QAAXPBDZZ");
//};

//public: class hkStringBuf & hkStringBuf::operator+=(char const *)
//{
//    mangled_ppc("??YhkStringBuf@@QAAAAV0@PBD@Z");
//};

//public: void hkStringBuf::appendJoin(char const *, char const *, char const *, char const *, char const *, char const *)
//{
//    mangled_ppc("?appendJoin@hkStringBuf@@QAAXPBD00000@Z");
//};

//public: void hkStringBuf::setJoin(char const *, char const *, char const *, char const *, char const *, char const *)
//{
//    mangled_ppc("?setJoin@hkStringBuf@@QAAXPBD00000@Z");
//};

//public: void hkStringBuf::chompStart(int)
//{
//    mangled_ppc("?chompStart@hkStringBuf@@QAAXH@Z");
//};

//public: void hkStringBuf::chompEnd(int)
//{
//    mangled_ppc("?chompEnd@hkStringBuf@@QAAXH@Z");
//};

//public: void hkStringBuf::slice(int, int)
//{
//    mangled_ppc("?slice@hkStringBuf@@QAAXHH@Z");
//};

//public: void hkStringBuf::set(char const *, int)
//{
//    mangled_ppc("?set@hkStringBuf@@QAAXPBDH@Z");
//};

//int aliasSafe(char const *, char const *, int)
//{
//    mangled_ppc("?aliasSafe@@YAHPBD0H@Z");
//};

//public: void hkStringBuf::append(char const *, int)
//{
//    mangled_ppc("?append@hkStringBuf@@QAAXPBDH@Z");
//};

//public: void hkStringBuf::prepend(char const *, int)
//{
//    mangled_ppc("?prepend@hkStringBuf@@QAAXPBDH@Z");
//};

//public: void hkStringBuf::insert(int, char const *, int)
//{
//    mangled_ppc("?insert@hkStringBuf@@QAAXHPBDH@Z");
//};

//public: void hkStringBuf::pathBasename(void)
//{
//    mangled_ppc("?pathBasename@hkStringBuf@@QAAXXZ");
//};

//public: void hkStringBuf::pathDirname(void)
//{
//    mangled_ppc("?pathDirname@hkStringBuf@@QAAXXZ");
//};

//public: int hkStringBuf::replace(char, char, enum hkStringBuf::ReplaceType)
//{
//    mangled_ppc("?replace@hkStringBuf@@QAAHDDW4ReplaceType@1@@Z");
//};

//public: int hkStringBuf::replace(char const *, char const *, enum hkStringBuf::ReplaceType)
//{
//    mangled_ppc("?replace@hkStringBuf@@QAAHPBD0W4ReplaceType@1@@Z");
//};

//public: void hkStringBuf::lowerCase(void)
//{
//    mangled_ppc("?lowerCase@hkStringBuf@@QAAXXZ");
//};

//public: void hkStringBuf::upperCase(void)
//{
//    mangled_ppc("?upperCase@hkStringBuf@@QAAXXZ");
//};

//char toupper(char)
//{
//    mangled_ppc("?toupper@@YADD@Z");
//};

//public: class hkArray<char, struct hkContainerTempAllocator> & hkStringBuf::getArray(void)
//{
//    mangled_ppc("?getArray@hkStringBuf@@QAAAAV?$hkArray@DUhkContainerTempAllocator@@@@XZ");
//};

//public: void hkArray<char, struct hkContainerTempAllocator>::insertAt(int, char const *, int)
//{
//    mangled_ppc("?insertAt@?$hkArray@DUhkContainerTempAllocator@@@@QAAXHPBDH@Z");
//};

//public: void hkArray<char const *, struct hkContainerTempAllocator>::pushBack(char const *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PBDUhkContainerTempAllocator@@@@QAAXABQBD@Z");
//};

//public: class hkArray<char, struct hkContainerTempAllocator> & hkInplaceArray<char, 32, struct hkContainerTempAllocator>::operator=(class hkInplaceArray<char, 32, struct hkContainerTempAllocator> const &)
//{
//    mangled_ppc("??4?$hkInplaceArray@D$0CA@UhkContainerTempAllocator@@@@QAAAAV?$hkArray@DUhkContainerTempAllocator@@@@ABV0@@Z");
//};

//public: void hkArrayBase<char>::removeAtAndCopy(int, int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@D@@QAAXHH@Z");
//};

//public: void hkArrayBase<char>::pushBackUnchecked(char const &)
//{
//    mangled_ppc("?pushBackUnchecked@?$hkArrayBase@D@@QAAXABD@Z");
//};

//public: void hkArrayBase<char>::_insertAt(class hkMemoryAllocator &, int, char const *, int)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@D@@QAAXAAVhkMemoryAllocator@@HPBDH@Z");
//};

//public: class hkArray<char, struct hkContainerTempAllocator> & hkArray<char, struct hkContainerTempAllocator>::operator=(class hkArray<char, struct hkContainerTempAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@DUhkContainerTempAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: void hkArrayBase<char>::_spliceInto(class hkMemoryAllocator &, int, int, char const *, int)
//{
//    mangled_ppc("?_spliceInto@?$hkArrayBase@D@@QAAXAAVhkMemoryAllocator@@HHPBDH@Z");
//};

//void hkMemUtil::memCpy<1>(void *, void const *, int)
//{
//    mangled_ppc("??$memCpy@$00@hkMemUtil@@YAXPAXPBXH@Z");
//};

//protected: class hkArrayBase<char> & hkArrayBase<char>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<char> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@D@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithArray<char>(char *, int, char const *, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithArray@D@hkArrayUtil@@SAXPADHPBDU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayBase<char>::copy(char *, char const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@D@@SAXPADPBDH@Z");
//};

