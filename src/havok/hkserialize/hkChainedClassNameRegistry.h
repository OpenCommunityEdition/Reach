#pragma once
#ifndef __HKCHAINEDCLASSNAMEREGISTRY_H__
#define __HKCHAINEDCLASSNAMEREGISTRY_H__

/* ---------- headers */

#include "havok\hkbase\hkDefaultClassNameRegistry.h"

/* ---------- constants */

/* ---------- definitions */

class hkChainedClassNameRegistry : public hkDynamicClassNameRegistry
{
public:
    explicit hkChainedClassNameRegistry(hkClassNameRegistry const * nextRegistry);
    virtual ~hkChainedClassNameRegistry();
    void setNextRegistry(hkClassNameRegistry const * nextRegistry);
    virtual hkClass const * getClassByName(char const * name) const;

private:
    friend class hkBindingClassNameRegistry;
    hkClassNameRegistry const * m_nextRegistry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCHAINEDCLASSNAMEREGISTRY_H__

