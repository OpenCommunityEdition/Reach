#pragma once
#ifndef __HKOBJECTRESOURCE_H__
#define __HKOBJECTRESOURCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkResource.h"

class hkObjectResource : public hkResource
{
public:
    explicit hkObjectResource(hkVariant const & v);
    virtual ~hkObjectResource();
    void setClassNameRegistry(hkClassNameRegistry const * registry);
    void setTypeInfoRegistry(hkTypeInfoRegistry const * registry);
    virtual char const * getName() const;
    virtual void getImportsExports(hkArray<Import> & imports, hkArray<Export> & exports) const;
    virtual void * getContentsPointer(char const * typeName, hkTypeInfoRegistry const * registry) const;
    virtual char const * getContentsTypeName() const;

private:
    hkVariant m_contents;
    hkRefPtr<hkClassNameRegistry const> m_classRegistry;
    hkRefPtr<hkTypeInfoRegistry const> m_typeRegistry;
};

extern hkClass const hkReferencedObjectClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOBJECTRESOURCE_H__

