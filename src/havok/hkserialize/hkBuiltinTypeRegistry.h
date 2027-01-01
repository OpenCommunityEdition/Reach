#pragma once
#ifndef __HKBUILTINTYPEREGISTRY_H__
#define __HKBUILTINTYPEREGISTRY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkDefaultClassNameRegistry.h"
#include "havok/hkbase/hkTypeInfoRegistry.h"

class hkVtableClassRegistry;

class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry>
{
public:
    virtual hkTypeInfoRegistry * getLoadedObjectRegistry() = 0;
    virtual hkClassNameRegistry * getClassNameRegistry() = 0;
    virtual hkVtableClassRegistry * getVtableClassRegistry() = 0;
    virtual void addType(hkTypeInfo const * type, hkClass const * cls);
    virtual void reinitialize() = 0;

    static hkClass const * const StaticLinkedClasses[];
    static hkTypeInfo const * const StaticLinkedTypeInfos[];
};

template<>
inline hkBuiltinTypeRegistry & hkSingleton<hkBuiltinTypeRegistry>::getInstance()
{
    return *s_instance;
}

class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry
{
public:
    hkDefaultBuiltinTypeRegistry();
    void init();
    virtual hkTypeInfoRegistry * getLoadedObjectRegistry();
    virtual hkClassNameRegistry * getClassNameRegistry();
    virtual hkVtableClassRegistry * getVtableClassRegistry();
    virtual void reinitialize();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBUILTINTYPEREGISTRY_H__

