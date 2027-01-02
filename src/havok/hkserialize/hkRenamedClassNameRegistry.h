#pragma once
#ifndef __HKRENAMEDCLASSNAMEREGISTRY_H__
#define __HKRENAMEDCLASSNAMEREGISTRY_H__

/* ---------- headers */

#include "havok/hkbase/hkDefaultClassNameRegistry.h"
#include "havok/hkserialize/hkVersionRegistry.h"

/* ---------- constants */

/* ---------- definitions */

class hkRenamedClassNameRegistry : public hkClassNameRegistry
{
public:
    hkRenamedClassNameRegistry(hkVersionRegistry::ClassRename const * renames = HK_NULL, hkClassNameRegistry const * originalRegistry = HK_NULL);
    virtual ~hkRenamedClassNameRegistry();
    virtual char const * getName() const;
    virtual void getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const;
    virtual hkClass const * getClassByName(char const * oldName) const;
    void setOriginalRegistry(hkClassNameRegistry const * originalRegistry);
    char const * getRename(char const * oldName) const;
    void registerRenames(hkVersionRegistry::ClassRename const * renames);

    hkStringMap<char const *> m_renames;
    hkClassNameRegistry const * m_originalRegistry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRENAMEDCLASSNAMEREGISTRY_H__
