#pragma once
#ifndef __HKPWORLDSNAPSHOTVIEWER_H__
#define __HKPWORLDSNAPSHOTVIEWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpWorldViewerBase.h"

class hkpWorldSnapshotViewer : public hkpWorldViewerBase
{
public:
    static void registerViewer();
    static hkProcess * createNative(hkArray<hkProcessContext *> const & contexts);
    static hkProcess * createPC(hkArray<hkProcessContext *> const & contexts);
    static char const * getNameNative() { return "* Grab World Snapshot Native"; }
    static char const * getNamePC() { return "* Grab World Snapshot PC"; }

    virtual int getProcessTag() { return m_pc ? m_tagPC : m_tagNative; }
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
    hkpWorldSnapshotViewer(hkArray<hkProcessContext *> const & contexts, bool pc);
    virtual ~hkpWorldSnapshotViewer();

    static int m_tagNative;
    static int m_tagPC;
    bool m_pc;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDSNAPSHOTVIEWER_H__

