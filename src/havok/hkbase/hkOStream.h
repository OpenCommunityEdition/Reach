#pragma once
#ifndef __HKOSTREAM_H__
#define __HKOSTREAM_H__

/* ---------- headers */
#include "havok\hkbase\hkFinishLoadedObjectFlag.h"


#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamWriter;
class hkStringPtr;
struct hkInternalClassMember;


class hkOstream : public hkReferencedObject
{
public:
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

