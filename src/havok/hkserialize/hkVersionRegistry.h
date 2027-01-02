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
#include "havok/hkbase/hkDefaultClassNameRegistry.h"

class hkClass;
class hkClassNameRegistry;
class hkDynamicClassNameRegistry;
class hkStaticClassNameRegistry;
class hkObjectUpdateTracker;
struct hkVariant;
enum hkResult;

class hkVersionRegistry : public hkReferencedObject, public hkSingleton<hkVersionRegistry>
{
public:
    typedef void (*VersionFunc)(hkVariant & obj, hkVariant & newObj, hkObjectUpdateTracker & tracker);

    enum SignatureFlags
    {
        AUTO_SIGNATURE = 0xffffffff
    };

    enum VersionFlags
    {
        VERSION_MANUAL = 1 << 1,
        VERSION_INPLACE = 1 << 2,
        VERSION_COPY = 1 << 3,
        VERSION_REMOVED = 1 << 4,
        VERSION_VARIANT = 1 << 5,
        VERSION_HOMOGENEOUSARRAY = 1 << 6
    };

    struct ClassRename
    {
        char const * oldName;
        char const * newName;
    };

    struct ClassAction
    {
        hkUint32 oldSignature;
        hkUint32 newSignature;
        int versionFlags;
        char const * oldClassName;
        VersionFunc versionFunc;
    };

    struct UpdateDescription
    {
        UpdateDescription(ClassRename const * renames, ClassAction const * actions, hkClassNameRegistry const * staticNewClassRegistry = HK_NULL)
            : m_renames(renames)
            , m_actions(actions)
            , m_newClassRegistry(staticNewClassRegistry)
            , m_next(HK_NULL)
        {
        }

        ClassRename const * m_renames;
        ClassAction const * m_actions;
        hkClassNameRegistry const * m_newClassRegistry;
        UpdateDescription * m_next;
    };

    typedef hkResult (*UpdateFunction)(hkArray<hkVariant> & loadedObjects, hkObjectUpdateTracker & tracker);

    struct Updater;
    struct Updater
    {
        char const * fromVersion;
        char const * toVersion;
        UpdateDescription * desc;
        UpdateFunction optionalCustomFunction;
    };

    hkVersionRegistry();
    virtual ~hkVersionRegistry();
    void registerUpdater(Updater const * updater);
    hkResult getVersionPath(char const * fromVersion, char const * toVersion, hkArray<Updater const *, hkContainerTempAllocator> & pathOut) const;
    hkClassNameRegistry const * getClassNameRegistry(char const * versionString) const;
    hkResult registerStaticClassRegistry(hkStaticClassNameRegistry const & staticReg);
    hkResult registerUpdateDescription(UpdateDescription & updateDescription, char const * fromVersion, char const * toVersion);
    hkDynamicClassNameRegistry * getDynamicClassNameRegistry(char const * versionString) const;

    static Updater const * StaticLinkedUpdaters[];
    static hkStaticClassNameRegistry const * StaticLinkedClassRegistries[];

private:
    hkArray<Updater const *> m_updaters;
    mutable hkStringMap<hkDynamicClassNameRegistry *> m_registries;
};

class ValidatedClassNameRegistry : public hkDynamicClassNameRegistry
{
public:
    typedef hkResult (*ClassRegistryCallbackFunc)(hkDynamicClassNameRegistry & classRegistry, hkClass const & klass, void * userData);

    static hkResult processClass(hkDynamicClassNameRegistry & classRegistry, hkClass const & classToProcess, void * userData);

    ValidatedClassNameRegistry(hkClassNameRegistry const * classRegistry);
    virtual void registerClass(hkClass const * klass, char const * name);

private:
    hkResult validateClassRegistry(hkClass const & klass, hkStringMap<int> & doneClassesInOut, ClassRegistryCallbackFunc callbackFunc, void * userData);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVERSIONREGISTRY_H__

