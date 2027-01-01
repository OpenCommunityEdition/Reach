#pragma once
#ifndef __HKXNODESELECTIONSETCLASS_H__
#define __HKXNODESELECTIONSETCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxAttributeHolder.h"
#include "havok/hkbase/hkRefPtr.h"

class hkxNode;

class hkxNodeSelectionSet : public hkxAttributeHolder
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxNodeSelectionSet * object = static_cast<hkxNodeSelectionSet *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxNodeSelectionSet(hkFinishLoadedObjectFlag flag)
        : hkxAttributeHolder(flag), m_selectedNodes(flag), m_name(flag)
    {
    }

    hkArray<hkRefPtr<hkxNode> > m_selectedNodes;
    hkStringPtr m_name;
};

extern hkClass const hkxAttributeHolderClass;
extern hkClass const hkxNodeClass;
extern hkClass const hkxNodeSelectionSetClass;
extern hkTypeInfo const hkxNodeSelectionSetTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXNODESELECTIONSETCLASS_H__

