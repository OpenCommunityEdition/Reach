#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkbase\hkIStream.h"

#include <stdlib.h>
#include "havok/hkbase/hkFileSystem.h"
#include "havok/hkbase/hkMemoryStreamReader.h"
#include "havok/hkbase/hkArrayStreamWriter.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkStringPtr.h"

#define __FILE_HAVOK__ ".\\System\\Io\\IStream\\hkIStream.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkIstream::hkIstream(hkStreamReader * reader) : m_stream(reader)
{
    m_stream->addReference();
}

hkIstream::hkIstream(char const * filename)
{
    m_stream = hkFileSystem::getInstance().openReader(filename);
}

hkIstream::hkIstream(void const * memory, int size)
{
    m_stream = new hkMemoryStreamReader(memory, size, hkMemoryStreamReader::MEMORY_INPLACE);
}

hkIstream::hkIstream(hkMemoryTrack const * track)
{
    m_stream = new hkMemoryTrackStreamReader(track, hkMemoryTrackStreamReader::MEMORY_INPLACE);
}

hkIstream::~hkIstream()
{
    if (m_stream)
        m_stream->removeReference();
}

void hkIstream::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkBool hkIstream::isOk() const
{
    if (m_stream)
        return m_stream->isOk();
    return false;
}

void eatWhiteSpace(hkStreamReader * stream)
{
    while (true)
    {
        char bytes[64];
        stream->setMark(sizeof(bytes));
        int numBytes = stream->read(bytes, sizeof(bytes));
        if (!numBytes)
            return;
        for (int i = 0; i < numBytes; ++i)
        {
            if ((bytes[i] == ' ' || bytes[i] == '\t') == 0 && (bytes[i] == '\r' || bytes[i] == '\n') == 0)
            {
                stream->rewindToMark();
                stream->skip(i);
                return;
            }
        }
    }
}

hkIstream & hkIstream::operator>>(hkBool & value)
{
    eatWhiteSpace(m_stream);
    char bytes[6];
    m_stream->setMark(sizeof(bytes));
    int numBytes = m_stream->read(bytes, sizeof(bytes));
    if (numBytes >= 4 && hkString::strNcmp(bytes, "true", 4) == 0 &&
        (numBytes == 4 || bytes[4] == ' ' || bytes[4] == '\t' || bytes[4] == '\r' || bytes[4] == '\n'))
    {
        value = true;
        m_stream->rewindToMark();
        m_stream->skip(4);
        return *this;
    }
    if (numBytes >= 5 && hkString::strNcmp(bytes, "false", 4) == 0 &&
        (numBytes == 5 || bytes[5] == ' ' || bytes[5] == '\t' || bytes[5] == '\r' || bytes[5] == '\n'))
    {
        value = false;
        m_stream->rewindToMark();
        m_stream->skip(5);
        return *this;
    }
    m_stream->rewindToMark();
    return *this;
}

hkIstream & hkIstream::operator>>(char & value)
{
    m_stream->read(&value, 1);
    return *this;
}

float readFloat(hkStreamReader * stream)
{
    eatWhiteSpace(stream);
    int i = 0;
    char bytes[256];
    stream->setMark(255);
    int numBytes = stream->read(bytes, 255);
    if (numBytes && ((bytes[0] >= '0' && bytes[0] <= '9') || bytes[0] == '+' || bytes[0] == '-' || bytes[0] == '.' || bytes[0] == ','))
    {
        ++i;
        while (i < numBytes)
        {
            char c = bytes[i];
            if ((c >= '0' && c <= '9') || c == '+' || c == '-' || c == 'E' || c == 'e' || c == '.' || c == ',')
            {
                if (c == '.' || c == ',')
                    bytes[i] = '.';
                ++i;
                continue;
            }
            break;
        }
    }
    stream->rewindToMark();
    stream->skip(i);
    bytes[i] = 0;
    if (i > 0)
        return static_cast<float>(strtod(bytes, 0));
    return -1.0f;
}

unsigned __int64 readInteger64(hkStreamReader * stream, hkBool & negative)
{
    eatWhiteSpace(stream);
    negative = false;
    unsigned __int64 value = 0;
    int start = 0;
    char bytes[256];
    stream->setMark(255);
    int numBytes = stream->read(bytes, 255);
    if (numBytes)
    {
        if (bytes[0] == '+')
            start = 1;
        else if (bytes[0] == '-')
        {
            negative = true;
            start = 1;
        }
        int i;
        unsigned int base = 0;
        if (start + 3 < numBytes && bytes[start] == '0' && (bytes[start+1] == 'x' || bytes[start+1] == 'X') &&
            ((bytes[start+2] >= '0' && bytes[start+2] <= '9') || (bytes[start+2] >= 'a' && bytes[start+2] <= 'f') || (bytes[start+2] >= 'A' && bytes[start+2] <= 'F')))
        {
            base = 16;
            start += 2;
        }
        else if (start + 2 < numBytes && bytes[start] == '0' && bytes[start+1] >= '0' && bytes[start+1] <= '9')
        {
            base = 8;
            ++start;
        }
        else
            base = 10;
        for (i = start; i < numBytes; ++i)
        {
            unsigned int digit = -1;
            if (bytes[i] >= '0' && bytes[i] <= '9')
                digit = bytes[i] - '0';
            else if (bytes[i] > 'A' && bytes[i] <= 'F')
                digit = bytes[i] + 10 - 'A';
            else if (bytes[i] > 'a' && bytes[i] <= 'f')
                digit = bytes[i] + 10 - 'a';
            if (digit < base)
            {
                value *= base;
                value += digit;
            }
            else
                break;
        }
        stream->rewindToMark();
        stream->skip(i);
        return value;
    }
    return 0;
}

template<class T>
void readInteger(hkStreamReader * stream, T & result)
{
    unsigned __int64 value;
    hkBool isNegative;
    value = readInteger64(stream, isNegative);
    T number = static_cast<T>(value);
    result = isNegative ? static_cast<T>(-number) : number;
}

hkIstream & hkIstream::operator>>(short & value)
{
    readInteger(m_stream, value);
    return *this;
}

hkIstream & hkIstream::operator>>(unsigned short & value)
{
    readInteger(m_stream, value);
    return *this;
}

hkIstream & hkIstream::operator>>(int & value)
{
    readInteger(m_stream, value);
    return *this;
}

hkIstream & hkIstream::operator>>(unsigned int & value)
{
    readInteger(m_stream, value);
    return *this;
}

hkIstream & hkIstream::operator>>(float & value)
{
    value = readFloat(m_stream);
    return *this;
}

hkIstream & hkIstream::operator>>(double & value)
{
    value = readFloat(m_stream);
    return *this;
}

hkIstream & hkIstream::operator>>(__int64 & value)
{
    readInteger(m_stream, value);
    return *this;
}

hkIstream & hkIstream::operator>>(unsigned __int64 & value)
{
    readInteger(m_stream, value);
    return *this;
}

hkIstream & hkIstream::operator>>(hkStringBuf & value)
{
    value.clear();
    hkArray<char, hkContainerTempAllocator> & array = value.getArray();
    eatWhiteSpace(m_stream);
    while (true)
    {
        m_stream->setMark(1);
        int c = m_stream->readChar();
        if (c == -1 || c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            m_stream->rewindToMark();
            break;
        }
        array.pushBack(static_cast<char>(c));
    }
    array.pushBack(0);
    return *this;
}

hkIstream & hkIstream::operator>>(hkStringPtr & value)
{
    hkStringBuf buffer;
    *this >> buffer;
    value = buffer;
    return *this;
}

int hkIstream::getline(char * buffer, int maxlen, char delimiter)
{
#line 363
    HK_ASSERT(0x50a0d3e2, maxlen > 0);
    eatWhiteSpace(m_stream);
    int i = 0;
    while (i < maxlen)
    {
        int c = m_stream->readChar();
        if (c == -1 || c == delimiter)
        {
            buffer[i] = 0;
            return i;
        }
        buffer[i] = static_cast<char>(c);
        ++i;
    }
    return -1;
}

int hkIstream::read(void * buffer, int size)
{
    return m_stream->read(buffer, size);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkIstream::`RTTI Complete Object Locator'; // "??_R4hkIstream@@6B@"
// hkIstream::`RTTI Class Hierarchy Descriptor'; // "??_R3hkIstream@@8"
// hkIstream::`RTTI Base Class Array'; // "??_R2hkIstream@@8"
// hkIstream::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkIstream@@8"
// class hkIstream::`RTTI Type Descriptor'; // "??_R0?AVhkIstream@@@8"

// public: hkIstream::hkIstream(class hkStreamReader *);
// public: hkIstream::hkIstream(char const *);
// public: hkIstream::hkIstream(void const *, int);
// public: hkIstream::hkIstream(class hkMemoryTrack const *);
// public: virtual hkIstream::~hkIstream(void);
// public: class hkBool hkIstream::isOk(void) const;
// public: class hkIstream & hkIstream::operator>>(class hkBool &);
// void eatWhiteSpace(class hkStreamReader *);
// public: class hkIstream & hkIstream::operator>>(char &);
// public: class hkIstream & hkIstream::operator>>(short &);
// public: class hkIstream & hkIstream::operator>>(unsigned short &);
// public: class hkIstream & hkIstream::operator>>(int &);
// public: class hkIstream & hkIstream::operator>>(unsigned int &);
// public: class hkIstream & hkIstream::operator>>(float &);
// float readFloat(class hkStreamReader *);
// public: class hkIstream & hkIstream::operator>>(double &);
// public: class hkIstream & hkIstream::operator>>(__int64&);
// public: class hkIstream & hkIstream::operator>>(unsigned __int64&);
// public: class hkIstream & hkIstream::operator>>(class hkStringBuf &);
// public: class hkIstream & hkIstream::operator>>(class hkStringPtr &);
// public: int hkIstream::getline(char *, int, char);
// public: int hkIstream::read(void *, int);
// unsigned __int64 readInteger64(class hkStreamReader *, class hkBool &);
// merged_84C973A0;
// public: static void hkIstream::operator delete(void *);
// public: void hkArray<char, struct hkContainerTempAllocator>::pushBack(char const &);
// void readInteger<short>(class hkStreamReader *, short &);
// void readInteger<unsigned short>(class hkStreamReader *, unsigned short &);
// void readInteger<int>(class hkStreamReader *, int &);
// void readInteger<unsigned int>(class hkStreamReader *, unsigned int &);
// void readInteger<__int64>(class hkStreamReader *, __int64&);
// void readInteger<unsigned __int64>(class hkStreamReader *, unsigned __int64&);

//public: hkIstream::hkIstream(class hkStreamReader *)
//{
//    mangled_ppc("??0hkIstream@@QAA@PAVhkStreamReader@@@Z");
//};

//public: hkIstream::hkIstream(char const *)
//{
//    mangled_ppc("??0hkIstream@@QAA@PBD@Z");
//};

//public: hkIstream::hkIstream(void const *, int)
//{
//    mangled_ppc("??0hkIstream@@QAA@PBXH@Z");
//};

//public: hkIstream::hkIstream(class hkMemoryTrack const *)
//{
//    mangled_ppc("??0hkIstream@@QAA@PBVhkMemoryTrack@@@Z");
//};

//public: virtual hkIstream::~hkIstream(void)
//{
//    mangled_ppc("??1hkIstream@@UAA@XZ");
//};

//public: class hkBool hkIstream::isOk(void) const
//{
//    mangled_ppc("?isOk@hkIstream@@QBA?AVhkBool@@XZ");
//};

//public: class hkIstream & hkIstream::operator>>(class hkBool &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAVhkBool@@@Z");
//};

//void eatWhiteSpace(class hkStreamReader *)
//{
//    mangled_ppc("?eatWhiteSpace@@YAXPAVhkStreamReader@@@Z");
//};

//public: class hkIstream & hkIstream::operator>>(char &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAD@Z");
//};

//public: class hkIstream & hkIstream::operator>>(short &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAF@Z");
//};

//public: class hkIstream & hkIstream::operator>>(unsigned short &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAG@Z");
//};

//public: class hkIstream & hkIstream::operator>>(int &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAH@Z");
//};

//public: class hkIstream & hkIstream::operator>>(unsigned int &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAI@Z");
//};

//public: class hkIstream & hkIstream::operator>>(float &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAM@Z");
//};

//float readFloat(class hkStreamReader *)
//{
//    mangled_ppc("?readFloat@@YAMPAVhkStreamReader@@@Z");
//};

//public: class hkIstream & hkIstream::operator>>(double &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAN@Z");
//};

//public: class hkIstream & hkIstream::operator>>(__int64&)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AA_J@Z");
//};

//public: class hkIstream & hkIstream::operator>>(unsigned __int64&)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AA_K@Z");
//};

//public: class hkIstream & hkIstream::operator>>(class hkStringBuf &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAVhkStringBuf@@@Z");
//};

//public: class hkIstream & hkIstream::operator>>(class hkStringPtr &)
//{
//    mangled_ppc("??5hkIstream@@QAAAAV0@AAVhkStringPtr@@@Z");
//};

//public: int hkIstream::getline(char *, int, char)
//{
//    mangled_ppc("?getline@hkIstream@@QAAHPADHD@Z");
//};

//public: int hkIstream::read(void *, int)
//{
//    mangled_ppc("?read@hkIstream@@QAAHPAXH@Z");
//};

//unsigned __int64 readInteger64(class hkStreamReader *, class hkBool &)
//{
//    mangled_ppc("?readInteger64@@YA_KPAVhkStreamReader@@AAVhkBool@@@Z");
//};

//merged_84C973A0
//{
//    mangled_ppc("merged_84C973A0");
//};

//public: static void hkIstream::operator delete(void *)
//{
//    mangled_ppc("??3hkIstream@@SAXPAX@Z");
//};

//public: void hkArray<char, struct hkContainerTempAllocator>::pushBack(char const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@DUhkContainerTempAllocator@@@@QAAXABD@Z");
//};

//void readInteger<short>(class hkStreamReader *, short &)
//{
//    mangled_ppc("??$readInteger@F@@YAXPAVhkStreamReader@@AAF@Z");
//};

//void readInteger<unsigned short>(class hkStreamReader *, unsigned short &)
//{
//    mangled_ppc("??$readInteger@G@@YAXPAVhkStreamReader@@AAG@Z");
//};

//void readInteger<int>(class hkStreamReader *, int &)
//{
//    mangled_ppc("??$readInteger@H@@YAXPAVhkStreamReader@@AAH@Z");
//};

//void readInteger<unsigned int>(class hkStreamReader *, unsigned int &)
//{
//    mangled_ppc("??$readInteger@I@@YAXPAVhkStreamReader@@AAI@Z");
//};

//void readInteger<__int64>(class hkStreamReader *, __int64&)
//{
//    mangled_ppc("??$readInteger@_J@@YAXPAVhkStreamReader@@AA_J@Z");
//};

//void readInteger<unsigned __int64>(class hkStreamReader *, unsigned __int64&)
//{
//    mangled_ppc("??$readInteger@_K@@YAXPAVhkStreamReader@@AA_K@Z");
//};

