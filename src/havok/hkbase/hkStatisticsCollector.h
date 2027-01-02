#pragma once
#ifndef __HKSTATISTICSCOLLECTOR_H__
#define __HKSTATISTICSCOLLECTOR_H__

/* ---------- headers */
#include "havok\hkbase\hkReferencedObject.h"


#include "havok/hkbase/hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */
class hkStringBuf;
class hkStringPtr;
class hkVtableClassRegistry;

struct hkpAgentEntry;
struct hkpCollisionInput;
namespace hkAgent3Bridge
{
    void calcStatistics(hkpAgentEntry *, void *, hkpCollisionInput const &, hkStatisticsCollector *);
}

class hkStatisticsCollector : public hkReferencedObject
{
public:
    enum MemoryType
    {
        MEMORY_OBJECT,
        MEMORY_NORMAL,
        MEMORY_ALLOCATED,
        MEMORY_ARRAY,
        MEMORY_OTHER
    };

    enum ObjectFlags
    {
        OBJECT_IS_EMBEDDED = 1
    };

    hkStatisticsCollector(hkVtableClassRegistry * registry);
    virtual ~hkStatisticsCollector();
    virtual void addReferencedObject(char const * name, hkReferencedObject const * object, int flags) = 0;
    virtual void addObject(hkClass const & cls, char const * name, void const * object, int flags) = 0;
    virtual void addChunk(MemoryType type, char const * name, void const * ptr, int size, int allocated) = 0;
    virtual void pushDir(char const * name) = 0;
    virtual void popDir() = 0;

    template<typename T>
    void addArray(char const * name, hkArray<T> const & array)
    {
        if (!(array.m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG))
        {
            int allocated = getAllocatedSize(array.begin(), array.getCapacity() * sizeof(T));
            addChunk(MEMORY_ARRAY, name, array.begin(), array.getSize() * sizeof(T), allocated);
        }
    }

    template<typename T>
    void addSmallArray(char const * name, hkSmallArray<T> const & array)
    {
        if (!(array.m_capacityAndFlags & hkSmallArray<T>::DONT_DEALLOCATE_FLAG))
        {
            addChunk(MEMORY_ARRAY, name, array.begin(), array.getSize() * sizeof(T), array.getCapacity() * sizeof(T));
        }
    }

#ifdef HK_CONTINUOUS_SIMULATION_INTERNAL
    template<typename K, typename V>
    void addPointerMap(char const * name, hkPointerMap<K, V> const & map)
    {
        int used = map.getMemSize();
        int allocated = getAllocatedSize(map.getMemStart(), used);
        addChunk(MEMORY_NORMAL, name, map.getMemStart(), used, allocated);
    }
#endif

    hkClass const * findClassType(hkReferencedObject const * object);
    static int getAllocatedSize(void const * ptr, int size);
    void addNormalChunk(char const * name, void const * ptr, int size, int allocated);
    void addObjectChunk(char const * name, void const * ptr, int size, int allocated);
    void addStringPtr(char const * name, hkStringPtr const & string);
    int getReferencedObjectSize(hkReferencedObject const * object);
    static char const * memoryTypeToCstring(MemoryType type);
    static void memorySizeToText(int size, hkStringBuf & text);

protected:
    void addReferencedObjectMemory(hkReferencedObject const * object, int flags);
    void addObjectMemory(hkClass const & cls, void const * object, int flags);

    friend class hkpBvTreeStreamAgent;

    friend class hkStatisticsCollectorUtil;
    friend class hkpListAgent;
    friend void hkAgent3Bridge::calcStatistics(hkpAgentEntry *, void *, hkpCollisionInput const &, hkStatisticsCollector *);

    friend class hkpConvexListAgent;
    friend class hkpWorld;
    void const * m_currentObject;
    hkVtableClassRegistry * m_registry;
    bool m_useClassSize;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTATISTICSCOLLECTOR_H__

