#pragma once
#ifndef __HKVERSIONREGISTRY_H__
#define __HKVERSIONREGISTRY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkSingleton.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkStringMap.h"

class hkDynamicClassNameRegistry;

class hkVersionRegistry : public hkReferencedObject, public hkSingleton<hkVersionRegistry>
{
public:
    struct ClassRename
    {
        char const * oldName;
        char const * newName;
    };
    struct Updater;

private:
    hkArray<Updater const *> m_updaters;
    mutable hkStringMap<hkDynamicClassNameRegistry *> m_registries;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVERSIONREGISTRY_H__

