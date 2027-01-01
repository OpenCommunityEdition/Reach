#pragma once
#ifndef __HKSTREAMSTATISTICSCOLLECTOR_H__
#define __HKSTREAMSTATISTICSCOLLECTOR_H__

/* ---------- headers */

#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMap.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamStatisticsCollector : public hkStatisticsCollector
{
public:
    hkStreamStatisticsCollector(hkVtableClassRegistry * registry, int bufferSize);
    virtual ~hkStreamStatisticsCollector();
    virtual void addReferencedObject(char const * name, hkReferencedObject const * object, int flags);
    virtual void addObject(hkClass const & cls, char const * name, void const * object, int flags);
    virtual void addChunk(MemoryType type, char const * name, void const * address, int used, int allocated);
    virtual void pushDir(char const * name);
    virtual void popDir();

    void reset();
    void beginSnapshot(int flags);
    void endSnapshot();

    char const * getDataStream()
    {
        return m_stream.getSize() > 0 ? m_stream.begin() : 0;
    }

    int getDataStreamSize()
    {
        return m_stream.getSize();
    }

protected:
    hkArray<char> m_stream;
    hkPointerMap<void const *, int, hkContainerHeapAllocator> m_knownObjects;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTREAMSTATISTICSCOLLECTOR_H__

