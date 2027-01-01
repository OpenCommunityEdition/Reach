#pragma once
#ifndef __HKPWORLDMEMORYVIEWER_H__
#define __HKPWORLDMEMORYVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpWorldViewerBase.h"
#include "havok/hkbase/hkStreamStatisticsCollector.h"

/* ---------- constants */

/* ---------- definitions */

class hkpWorldMemoryViewer : public hkpWorldViewerBase
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void init();
    virtual void step(float frameTimeInMs);

    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    hkpWorldMemoryViewer(hkVtableClassRegistry * registry, hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpWorldMemoryViewer();

    static int m_tag;
    hkStreamStatisticsCollector m_collector;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDMEMORYVIEWER_H__

