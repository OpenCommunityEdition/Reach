#pragma once
#ifndef __HKDEFAULTMEMORYTRACKER_H__
#define __HKDEFAULTMEMORYTRACKER_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryTracker.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkRttiParserAllocator.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkStringBuf.h"

/* ---------- constants */

/* ---------- definitions */

struct hkDefaultMemoryTrackerAllocator
{
    static hkMemoryAllocator * s_allocator;
    hkMemoryAllocator & get(void * ptr);
};

class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    explicit hkDefaultMemoryTracker(hkMemoryAllocator * allocator);
    virtual ~hkDefaultMemoryTracker();
    static void * operator new(unsigned int, void * p) { return p; }
    static void operator delete(void * p);

    virtual void onNewReferencedObject(unsigned int size, void * object);
    virtual void onDeleteReferencedObject(void * object);
    virtual void onNewObject(type_info const & type, unsigned int size, void * object);
    virtual void onDeleteObject(void * object);
    virtual void addClassDefinition(ClassDefinition const & definition);
    virtual ClassDefinition const * getClassDefinition(type_info const & type);
    virtual ClassDefinition const * findClassDefinition(hkSubString const & name);

    static void memorySizeToText(unsigned int size, hkStringBuf & text);

protected:
    struct ClassAlloc
    {
        type_info const * m_type;
        unsigned int m_size;
        void * m_ptr;
        int m_flags;
    };

    struct ClassEntry
    {
        ClassDefinition const * m_definition;
        hkSubString m_name;
    };

    typedef hkMap<void *, ClassAlloc *, hkMapOperations<void *>, hkDefaultMemoryTrackerAllocator> AllocationMap;
    typedef hkMultiMap<unsigned long, ClassEntry const *, hkMapOperations<unsigned long>, hkDefaultMemoryTrackerAllocator> ClassMap;

    ClassAlloc * _addClassAlloc(type_info const * type, unsigned int size, void * ptr, int flags);
    void _removeClassAlloc(void * ptr);

    hkAllocatorFreeListMemoryServer m_server;
    hkFreeList m_classAllocs;
    AllocationMap m_classAllocMap;
    ClassMap m_typeMap;
    ClassMap m_nameMap;
    hkRttiParserAllocator m_parser;
    hkMemoryAllocator * m_allocator;
    hkCriticalSection m_lock;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEFAULTMEMORYTRACKER_H__

