#pragma once
#ifndef __HKOSTREAM_H__
#define __HKOSTREAM_H__

/* ---------- headers */
#include "havok\hkbase\hkFinishLoadedObjectFlag.h"


#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

template<typename T, typename Allocator> class hkArray;
struct hkContainerHeapAllocator;
class hkMemoryTrack;
class hkStringBuf;
class hkStreamWriter;
class hkStringPtr;
struct hkInternalClassMember;


class hkOstream : public hkReferencedObject
{
public:
    explicit hkOstream(char const * filename);
    hkOstream(void * buffer, int size, hkBool string);
    explicit hkOstream(hkArray<char, hkContainerHeapAllocator> & array);
    explicit hkOstream(hkMemoryTrack * track);
    hkBool isOk() const;
    void flush();
    void setStreamWriter(hkStreamWriter * stream);
    hkStreamWriter * getStreamWriter() { return m_writer; }
    hkOstream & operator<<(hkBool value);
    hkOstream & operator<<(short value);
    hkOstream & operator<<(unsigned short value);
    hkOstream & operator<<(unsigned int value);
    hkOstream & operator<<(float value);
    hkOstream & operator<<(__int64 value);
    hkOstream & operator<<(unsigned __int64 value);
    hkOstream & operator<<(hkStringBuf const & s);
    hkOstream(hkStreamWriter * sw);
    explicit hkOstream(hkFinishLoadedObjectFlag) {}
    static void * operator new(unsigned int, void * storage) { return storage; }

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    virtual ~hkOstream();
    static void operator delete(void * p);
    int write(char const * buffer, int length);

    virtual hkClass const * getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    void printf(char const * format, ...);
    hkOstream & operator<<(char const * s);
    hkOstream & operator<<(char c);
    hkOstream & operator<<(hkStringPtr const & string);
    hkOstream & operator<<(int value);
    hkOstream & operator<<(void const * p);


protected:
    hkStreamWriter * m_writer;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOSTREAM_H__

