#pragma once
#ifndef __HKVTABLECLASSREGISTRY_H__
#define __HKVTABLECLASSREGISTRY_H__

/* ---------- headers */
#include "havok\hkbase\hkReferencedObject.h"


#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkSingleton.h"

/* ---------- constants */

/* ---------- definitions */
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    hkVtableClassRegistry();
    void registerList(hkTypeInfo const * const * types, hkClass const * const * classes);
    void merge(hkVtableClassRegistry const & other);

    virtual ~hkVtableClassRegistry();
    virtual void registerVtable(void const * vtable, hkClass const * cls);
    virtual hkClass const * getClassFromVirtualInstance(void const * object) const;
private:
    typedef hkPointerMap<void const *, hkClass const *> ClassMap;
    ClassMap m_map;

};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVTABLECLASSREGISTRY_H__

