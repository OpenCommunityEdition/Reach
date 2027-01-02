#pragma once
#ifndef __HKPBROADPHASE_H__
#define __HKPBROADPHASE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMultiThreadCheck.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

class hkAabb;
struct hkAabbUint32;
class hkVector4;
class hkpBroadPhaseCastCollector;
class hkpBroadPhaseHandle;
class hkpBroadPhaseHandlePair;
class hkpCollidable;

class hkpBroadPhase : public hkReferencedObject
{
public:
    enum BroadPhaseType;
    struct hkpCastRayInput;
    struct hkpCastAabbInput;

    static hkpBroadPhase * (*m_defaultCreationFunction)(hkVector4 const &, hkVector4 const &, int);
    hkpBroadPhase();
    virtual ~hkpBroadPhase();
    static void operator delete(void * object);

    virtual BroadPhaseType getType() const = 0;
    virtual void addObject(hkpBroadPhaseHandle *, hkAabbUint32 const &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void addObject(hkpBroadPhaseHandle *, hkAabb const &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void addObjectBatch(hkArray<hkpBroadPhaseHandle *> &, hkArray<hkAabb> &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void removeObject(hkpBroadPhaseHandle *, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void removeObjectBatch(hkArray<hkpBroadPhaseHandle *> &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual int getNumObjects() const = 0;
    virtual void updateAabbs(hkpBroadPhaseHandle **, hkAabb const *, int, hkArray<hkpBroadPhaseHandlePair> &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void updateAabbsUint32(hkpBroadPhaseHandle **, hkAabbUint32 const *, int, hkArray<hkpBroadPhaseHandlePair> &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void defragment() = 0;
    virtual void checkDeterminism();
    virtual void getAllAabbs(hkArray<hkAabb> &) const = 0;
    virtual void getAabb(hkpBroadPhaseHandle const *, hkAabb &) const = 0;
    virtual void getExtents(hkVector4 &, hkVector4 &) const = 0;
    virtual void querySingleAabb(hkAabb const &, hkArray<hkpBroadPhaseHandlePair> &) const = 0;
    virtual void reQuerySingleObject(hkpBroadPhaseHandle const *, hkArray<hkpBroadPhaseHandlePair> &) const = 0;
    virtual bool areAabbsOverlapping(hkpBroadPhaseHandle const *, hkpBroadPhaseHandle const *) const = 0;
    virtual void shiftAllObjects(hkVector4 const &, hkVector4 &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void shiftBroadPhase(hkVector4 const &, hkVector4 &, hkArray<hkpBroadPhaseHandlePair> &) = 0;
    virtual void getOffsetLowHigh32bit(hkVector4 &, hkVector4 &) const = 0;
    virtual void castRay(hkpCastRayInput const &, hkpBroadPhaseCastCollector *, int) const = 0;
    virtual int getAabbCacheSize() const = 0;
    virtual void calcAabbCache(hkAabb const &, char *) const = 0;
    virtual void calcAabbCache(hkArray<hkpCollidable *> const &, char *) const = 0;
    virtual void castAabb(hkpCastAabbInput const &, hkpBroadPhaseCastCollector &) const = 0;
    virtual void set32BitOffsetAndScale(hkVector4 const &, hkVector4 const &, hkVector4 const &) = 0;

    void lock();
    void unlock();
    void enableMultiThreading(int spinCount);
    hkMultiThreadCheck & getMultiThreadCheck() { return m_multiThreadCheck; }
    void markForRead() const { const_cast<hkMultiThreadCheck &>(m_multiThreadCheck).markForRead(hkMultiThreadCheck::RECURSIVE); }
    void unmarkForRead() const { const_cast<hkMultiThreadCheck &>(m_multiThreadCheck).unmarkForRead(); }
    void markForWrite() { m_multiThreadCheck.markForWrite(); }
    void unmarkForWrite() { m_multiThreadCheck.unmarkForWrite(); }

protected:
    void lockImplementation();
    void unlockImplementation();

    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection * m_criticalSection;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBROADPHASE_H__

