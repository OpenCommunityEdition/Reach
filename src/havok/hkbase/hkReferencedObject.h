#pragma once
#ifndef __HKREFERENCEDOBJECT_H__
#define __HKREFERENCEDOBJECT_H__

/* ---------- headers */

#include "havok\hkbase\hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

class hkClass;
class hkStatisticsCollector;
class hkCriticalSection;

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

    enum LockMode
    {
        LOCK_MODE_NONE,
        LOCK_MODE_AUTO,
        LOCK_MODE_MANUAL
    };

    static void setLockMode(LockMode mode);
    static void lockInit(LockMode mode);
    static LockMode getLockMode();
    static void lockAll();
    static void unlockAll();
    static hkCriticalSection * getLockCriticalSection();
    static void addReferences(hkReferencedObject const * const * objects, int count, int stride);
    template<typename T>
    static void addReferences(T const * const * objects, int count, int stride)
    {
        addReferences(reinterpret_cast<hkReferencedObject const * const *>(objects), count, stride);
        if (count > 0)
        {
            objects[0]->iMustBeDerivedFromReferencedObject();
        }
    }
    static void removeReferences(hkReferencedObject const * const * objects, int count, int stride);
    template<typename T>
    static inline void removeReferences(T const * const * objects, int numObjects, int pointerStriding = sizeof(T *))
    {
        removeReferences(reinterpret_cast<hkReferencedObject const * const *>(objects), numObjects, pointerStriding);
        if (numObjects > 0)
        {
            objects[0]->iMustBeDerivedFromReferencedObject();
        }
    }

    int getReferenceCount() const;
    int getAllocatedSize() const { return m_memSizeAndFlags & 0x7fff; }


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

void hkReferenceCountError(hkReferencedObject const * object, char const * operation);

/* ---------- globals */

/* ---------- public code */
#ifndef __HAVOK_BASE_H__
inline void * hkReferencedObject::operator new(unsigned int, void * storage)
{
    return storage;
}
#endif


#endif // __HKREFERENCEDOBJECT_H__

