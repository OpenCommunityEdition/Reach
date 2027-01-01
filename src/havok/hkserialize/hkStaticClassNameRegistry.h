#pragma once
#ifndef __HKSTATICCLASSNAMEREGISTRY_H__
#define __HKSTATICCLASSNAMEREGISTRY_H__

/* ---------- headers */

#include "havok\hkbase\hkDefaultClassNameRegistry.h"
#include "havok\hkbase\hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */

class hkStaticClassNameRegistry : public hkClassNameRegistry
{
public:
    hkStaticClassNameRegistry(hkClass * const * classes, int classVersion, char const * name);
    hkStaticClassNameRegistry(hkClass const * const * classes, int classVersion, char const * name);
    virtual ~hkStaticClassNameRegistry();
    virtual char const * getName() const;
    virtual void getClasses(hkArray<hkClass const *> & classes) const;
    virtual hkClass const * getClassByName(char const * name) const;

private:
    void checkIfReady() const;

    char const * m_name;
    hkClass const * const * m_classes;
    int m_classVersion;
    mutable int m_ready;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTATICCLASSNAMEREGISTRY_H__

