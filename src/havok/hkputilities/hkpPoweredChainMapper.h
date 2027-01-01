#pragma once
#ifndef __HKPPOWEREDCHAINMAPPER_H__
#define __HKPPOWEREDCHAINMAPPER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpConstraintChainInstance;
class hkpConstraintInstance;
class hkpPoweredChainData;

class hkpPoweredChainMapper : public hkReferencedObject
{
public:
    struct Target
    {
        static hkClass const & staticClass();

        hkpPoweredChainData * m_chain;
        int m_infoIndex;
    };

    struct LinkInfo
    {
        static hkClass const & staticClass();

        int m_firstTargetIdx;
        int m_numTargets;
        hkpConstraintInstance * m_limitConstraint;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

    explicit hkpPoweredChainMapper(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_links(flag), m_targets(flag), m_chains(flag)
    {
    }

    virtual ~hkpPoweredChainMapper();

    hkArray<LinkInfo> m_links;
    hkArray<Target> m_targets;
    hkArray<hkpConstraintChainInstance *> m_chains;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOWEREDCHAINMAPPER_H__

