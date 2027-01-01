#pragma once
#ifndef __HKXATTRIBUTEHOLDER_H__
#define __HKXATTRIBUTEHOLDER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxAttributeGroup.h"

class hkxAttributeHolder : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxAttributeHolder * object = static_cast<hkxAttributeHolder *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxAttributeHolder(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_attributeGroups(flag)
    {
    }

    hkxAttributeHolder(hkxAttributeHolder const & other);
    hkxAttributeGroup const * findAttributeGroupByName(char const * name) const;
    hkRefVariant findAttributeVariantByName(char const * name) const;
    hkReferencedObject * findAttributeObjectByName(char const * name, hkClass const * klass) const;
    virtual ~hkxAttributeHolder();

    hkArray<hkxAttributeGroup> m_attributeGroups;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXATTRIBUTEHOLDER_H__

