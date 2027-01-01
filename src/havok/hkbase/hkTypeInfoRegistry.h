#pragma once
#ifndef __HKTYPEINFOREGISTRY_H__
#define __HKTYPEINFOREGISTRY_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"
#include "havok\hkbase\hkSingleton.h"
#include "havok\hkbase\hkStringMap.h"

/* ---------- constants */

/* ---------- definitions */

class hkTypeInfo;

class hkTypeInfoRegistry : public hkReferencedObject, public hkSingleton<hkTypeInfoRegistry>
{
public:
    hkTypeInfoRegistry();
    virtual ~hkTypeInfoRegistry();
    virtual void registerTypeInfo(hkTypeInfo const * type);
    virtual hkTypeInfo const * finishLoadedObject(void * object, char const * name) const;
    virtual hkTypeInfo const * cleanupLoadedObject(void * object, char const * name) const;
    virtual void merge(hkTypeInfoRegistry const & other);
    virtual hkTypeInfo const * getTypeInfo(char const * name) const;
    void registerList(hkTypeInfo const * const * types);

protected:
    hkStringMap<hkTypeInfo const *> m_typeInfos;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTYPEINFOREGISTRY_H__

