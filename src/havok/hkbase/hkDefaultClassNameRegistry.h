#pragma once
#ifndef __HKDEFAULTCLASSNAMEREGISTRY_H__
#define __HKDEFAULTCLASSNAMEREGISTRY_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"
#include "havok\hkbase\hkSingleton.h"
#include "havok\hkbase\hkStringMap.h"

/* ---------- constants */

/* ---------- definitions */

struct hkContainerHeapAllocator;
template<typename T, typename Allocator> class hkArray;

class hkClassNameRegistry : public hkReferencedObject
{
public:
    hkClassNameRegistry();
    virtual ~hkClassNameRegistry();
    virtual char const * getName() const = 0;
    virtual hkClass const * getClassByName(char const * name) const = 0;
    virtual void getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const = 0;
};

class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    hkDynamicClassNameRegistry(char const * name = HK_NULL);
    virtual ~hkDynamicClassNameRegistry();
    virtual char const * getName() const;
    virtual void setName(char const * name);
    virtual hkClass const * getClassByName(char const * name) const;
    virtual void getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const;
    virtual void registerClass(hkClass const * cls, char const * name = HK_NULL);
    virtual void registerList(hkClass const * const * classes);
    virtual void merge(hkStringMap<hkClass const *> const & other);
    virtual void merge(hkClassNameRegistry const & other);

protected:
    char const * m_name;
    hkStringMap<hkClass const *> m_classes;
};

class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry, public hkSingleton<hkDefaultClassNameRegistry>
{
public:
    hkDefaultClassNameRegistry();
    virtual ~hkDefaultClassNameRegistry();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEFAULTCLASSNAMEREGISTRY_H__

