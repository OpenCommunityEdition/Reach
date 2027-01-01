#pragma once
#ifndef __HKREFERENCEDOBJECT_H__
#define __HKREFERENCEDOBJECT_H__

/* ---------- headers */

#include "havok\hkbase\hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

class hkClass;
class hkStatisticsCollector;

class hkBaseObject
{
public:
    hkBaseObject();
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:

    static hkClass const & staticClass();
    inline hkReferencedObject()
    {
        m_referenceCount = 1;
    }

    inline hkReferencedObject(hkReferencedObject const &)
    {
        m_referenceCount = 1;
    }

    virtual ~hkReferencedObject();

    explicit hkReferencedObject(class hkFinishLoadedObjectFlag flag);

    static void * operator new(unsigned int size);
    static void * operator new(unsigned int size, void * storage);
    static void operator delete(void * p);

    int getReferenceCount() const;
    void addReference() const;
    void removeReference() const;
    void addReferenceLockUnchecked() const;
    void removeReferenceLockUnchecked() const;

    virtual hkClass const * getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    hkUint16 m_memSizeAndFlags;
    mutable hkInt16 m_referenceCount;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKREFERENCEDOBJECT_H__

