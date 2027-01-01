#pragma once
#ifndef __HKREFVARIANT_H__
#define __HKREFVARIANT_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkClass;
class hkReferencedObject;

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

    hkRefVariant();
    hkRefVariant(hkRefVariant const & other);
    void operator=(hkRefVariant const & other);

    explicit hkRefVariant(hkFinishLoadedObjectFlag flag);
    ~hkRefVariant();
    void set(void * object, hkClass const * klass);

private:
    hkReferencedObject * m_object;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKREFVARIANT_H__

