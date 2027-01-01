#pragma once
#ifndef __HKSTREAMSTATISTICSCOLLECTOR_H__
#define __HKSTREAMSTATISTICSCOLLECTOR_H__

/* ---------- headers */

#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkMonitorStreamAnalyzer.h"

/* ---------- constants */

/* ---------- definitions */

class hkOstream;
class hkStringPtr;

class hkStreamStatisticsCollector : public hkStatisticsCollector
{
public:
    struct Command
    {
        unsigned char m_command;
        unsigned char m_nameLength;
        unsigned short m_used;
        unsigned short m_allocated;
    };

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

    void setDataByCopying(char const * data, int size, hkBool byteSwap);
    void makeTree(hkArray<hkMonitorStreamAnalyzer::Node *> & nodes, hkArray<hkStringPtr> * strings);
    void writeStatistics(hkOstream & out, int flags);

    hkBool hasSpace()
    {
        return m_stream.getCapacity() > m_stream.getSize() + 70;
    }

    char const * getDataStream()
    {
        return m_stream.getSize() > 0 ? m_stream.begin() : 0;
    }

    int getDataStreamSize()
    {
        return m_stream.getSize();
    }

protected:
    void _startObject(char const * name, void const * obj, int size);
    void _endObject();

    hkBool _isKnown(void const * obj) const
    {
        return m_knownObjects.getWithDefault(obj, 0) != 0;
    }

    void _addKnown(void const * obj)
    {
        m_knownObjects.insert(obj, 1);
    }

    hkArray<char> m_stream;
    hkPointerMap<void const *, int, hkContainerHeapAllocator> m_knownObjects;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTREAMSTATISTICSCOLLECTOR_H__


