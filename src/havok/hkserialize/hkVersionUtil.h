#pragma once
#ifndef __HKVERSIONUTIL_H__
#define __HKVERSIONUTIL_H__

/* ---------- headers */

#include "havok/hkserialize/hkVersionRegistry.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

class hkClass;
class hkPackfileReader;

namespace hkVersionUtil
{
    char const * getCurrentVersion();
    void recomputeClassMemberOffsets(hkClass * const * classes, int classVersion);
    hkResult updateToCurrentVersion(hkPackfileReader & reader, hkVersionRegistry const & registry);
    hkResult updateSingleVersion(hkArray<hkVariant> & loadedObjects, hkObjectUpdateTracker & tracker, hkVersionRegistry::UpdateDescription const & updateDescription, hkClassNameRegistry const * classRegistry);
}

/* ---------- globals */

/* ---------- public code */

#ifdef HK_VERSIONUTIL_INTERNAL

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkStringMap.h"
#include "havok/hkserialize/hkObjectCopier.h"
#include "havok/hkserialize/hkVersionRegistry.h"

class hkClassEnum;
class hkClassNameRegistry;
class hkObjectUpdateTracker;
class hkOstream;
class hkPackfileReader;
struct hkVariant;

namespace hkVersionUtil
{
    void renameMember(hkVariant & oldObj, char const * oldName, hkVariant & newObj, char const * newName);
    void copyDefaults(void * obj, hkClass const & oldClass, hkClass const & newClass);
    void * copyObjects(hkArrayBase<hkVariant> const & objectsIn, hkArray<hkVariant, hkContainerHeapAllocator> & objectsOut, hkObjectUpdateTracker & tracker);
    void updateVariantClassPointers(void * obj, hkClass const & klass, hkClassNameRegistry & reg, int numObj = 1);
    hkResult updateSingleVersion(
        hkArray<hkVariant, hkContainerHeapAllocator> & objectsInOut,
        hkObjectUpdateTracker & tracker,
        hkVersionRegistry::UpdateDescription const & updateDescription,
        hkClassNameRegistry const * newClassRegistry);
    hkResult updateBetweenVersions(
        hkArray<hkVariant, hkContainerHeapAllocator> & objectsInOut,
        hkObjectUpdateTracker & tracker,
        hkVersionRegistry const & reg,
        char const * fromVersion,
        char const * toVersion = HK_NULL);
    hkResult updateToCurrentVersion(hkPackfileReader & reader, hkVersionRegistry const & reg);
    hkResult generateCppExternClassList(hkOstream & os, char const * headerMacro, hkClass const * const * classesToGenerate, char const * registryVariableName);
    hkResult generateCppClassList(hkOstream & os, hkClass const * const * classesToGenerate, char const * pchfilename, char const * registryVariableName);
}

class CollectClassDefinitions
{
public:
    CollectClassDefinitions(
        hkArray<hkClass const *, hkContainerHeapAllocator> const & originalClassList,
        hkPointerMap<hkClassEnum const *, char *, hkContainerHeapAllocator> & enumNameFromPointer,
        hkStringMap<int> & enumDoneFlagFromName);

    char const * getClassExternList() const;
    char const * getClassDefinitionList() const;
    void defineClassClass(hkClass const & klass);

private:
    hkClassEnum const * m_classMemberEnumType;
    hkArray<hkClass const *, hkContainerHeapAllocator> const & m_originalClassList;
    hkStringBuf m_classExternList;
    hkStringBuf m_classDefinitionList;
    hkPointerMap<hkClassEnum const *, char *, hkContainerHeapAllocator> & m_enumNameFromPointer;
    hkStringMap<int> & m_enumDoneFlagFromName;
    hkStringMap<int> m_doneClasses;
};

namespace
{
    class PackfileObjectCopier : public hkObjectCopier
    {
    public:
        PackfileObjectCopier(hkStructureLayout const & layoutIn, hkStructureLayout const & layoutOut);

    protected:
        virtual int areMembersCompatible(hkClassMember const & src, hkClassMember const & dst);
    };

    class ActionFromClassName : public hkStringMap<hkVersionRegistry::ClassAction const *>
    {
    public:
        ActionFromClassName(
            hkVersionRegistry::UpdateDescription const & updateDescription,
            hkArray<hkVariant, hkContainerHeapAllocator> & objectsInOut,
            hkArray<int, hkContainerTempAllocator> & matchingIndicesOut);
        hkVersionRegistry::ClassAction const * findActionForClass(
            hkArrayBase<hkVersionRegistry::ClassAction const *> const & actionArrays,
            hkClass const & klass) const;
    };
}

#endif // HK_VERSIONUTIL_INTERNAL

#endif // __HKVERSIONUTIL_H__

