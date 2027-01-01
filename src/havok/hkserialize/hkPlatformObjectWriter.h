#pragma once
#ifndef __HKPLATFORMOBJECTWRITER_H__
#define __HKPLATFORMOBJECTWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkserialize/hkObjectCopier.h"
#include "havok/hkserialize/hkXmlObjectWriter.h"

class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    explicit hkPlatformObjectWriter(hkStructureLayout const & layout);
    virtual ~hkPlatformObjectWriter();
    virtual hkResult writeObject(hkStreamWriter * writer, void const * object, hkClass const & klass, hkRelocationInfo & relocations);
    virtual hkResult writeRaw(hkStreamWriter * writer, void const * data, int size);
    hkStructureLayout const & getLayout() const;

private:
    class Cache
    {
    public:
        static void * operator new(unsigned int nbytes);
        static void operator delete(void * ptr);
        ~Cache();
        hkClass * get(hkClass const * klass, hkStructureLayout const & layout);

    private:
        hkPointerMap<void const *, void *> m_copies;
        hkPointerMap<hkClass const *, int> m_done;
        hkArray<void *> m_allocations;
    };

    hkObjectCopier * m_copier;
    Cache * m_cache;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLATFORMOBJECTWRITER_H__

