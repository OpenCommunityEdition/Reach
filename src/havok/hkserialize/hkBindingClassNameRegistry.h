#pragma once
#ifndef __HKBINDINGCLASSNAMEREGISTRY_H__
#define __HKBINDINGCLASSNAMEREGISTRY_H__

/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkserialize/hkSerializeMultiMap.h"
#undef HK_SOURCE_ROOT
#include "havok/hkserialize/hkVersionRegistry.h"
#include "havok/hkserialize/hkChainedClassNameRegistry.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkClassMemberAccessor.h"


/* ---------- constants */

/* ---------- definitions */

template<>
struct hkIsPodType<hkSerializeMultiMap<void *, hkClass const **>::Value> : hkTraitBool<true>
{
};

class hkBindingClassNameRegistry : public hkChainedClassNameRegistry
{
public:
    hkBindingClassNameRegistry(hkVersionRegistry::ClassRename const * renames, hkClassNameRegistry const * nextRegistry);
    virtual ~hkBindingClassNameRegistry();
    virtual hkClass const * getClassByNameNoRecurse(char const * name) const;
    virtual hkClass const * getClassByName(char const * name) const;
    virtual void registerRenames(hkVersionRegistry::ClassRename const * renames);
    virtual void registerRenames(hkStringMap<char const *> const & renames);

protected:
    char const * getNewName(char const * name) const;

private:
    class ClassAllocationsTracker
    {
    public:
        typedef hkPointerMap<hkInternalClassEnum *, int> EnumMap;
        typedef hkPointerMap<hkClass const *, hkClass const *> ClassMap;

        struct ClassData
        {
            hkClass * allocatedClass;
            EnumMap enums;
        };

        struct UnresolvedClassPointerTracker
        {
            UnresolvedClassPointerTracker();
            ~UnresolvedClassPointerTracker();
            void classPointedBy(hkClass const * klass, hkClass const ** address);
            void replaceClassAndRemove(hkClass const * oldClass, hkClass const * newClass);
            void resolveClasses(ClassMap & classes);
            int getSize() const;
            hkSerializeMultiMap<void *, hkClass const **> m_pointers;
        };

        ClassAllocationsTracker();
        ~ClassAllocationsTracker();
        hkClass * restoreClassHierarchy(hkClass const & klass, hkBindingClassNameRegistry const * registry,
            hkStringMap<char const *> const & names, hkStringMap<hkClass *> & restored);

    private:
        hkInternalClassEnum * allocateEnums(hkInternalClassEnum const * enums, int count);
        hkInternalClassMember * allocateMembers(hkInternalClassMember const * members, int count,
            hkInternalClassEnum const * enums, hkInternalClassEnum const * newEnums, int numEnums,
            EnumMap & enumMap, UnresolvedClassPointerTracker & unresolved);
        void * allocateDefaults(hkClass const & klass, void * defaults);
        hkClass * allocateClass(hkClass const & klass, char const * name, UnresolvedClassPointerTracker & unresolved);
        void deallocateEnums(hkInternalClassEnum * enums, int count);
        void deallocateMembers(hkInternalClassMember * members, int count, EnumMap & enumMap);
        void deallocateClass(hkClass * klass, EnumMap & enumMap);
        hkArray<ClassData> m_classes;
    };

    mutable ClassAllocationsTracker m_tracker;
    hkStringMap<char const *> m_newNames;
    hkStringMap<char const *> m_oldNames;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBINDINGCLASSNAMEREGISTRY_H__

