#pragma once
#ifndef __HKREFVARIANT_H__
#define __HKREFVARIANT_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRefPtr.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkClass;
class hkReferencedObject;
struct hkVariant;

class hkRefVariant
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRefVariant));
        }
    }

    hkRefVariant(void * object, hkClass const * klass);
    hkRefVariant(hkVariant const & variant);
    hkClass const * getClass() const;
    hkRefVariant(hkReferencedObject const * object);
    void operator=(hkReferencedObject const * object);
    hkRefVariant();
    hkRefVariant(hkRefVariant const & other);
    void operator=(hkRefVariant const & other);

    explicit hkRefVariant(hkFinishLoadedObjectFlag flag);
    ~hkRefVariant();
    void set(void * object, hkClass const * klass);

private:
    friend class hkRootLevelContainer;
    friend class hkMemoryResourceHandle;
    friend class hkxNode;
    friend class hkxAttributeHolder;
    friend struct hkxAttributeGroup;
    hkRefPtr<hkReferencedObject> m_object;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkRefVariant::hkRefVariant()
{
}

inline hkRefVariant::~hkRefVariant()
{
}


#endif // __HKREFVARIANT_H__

