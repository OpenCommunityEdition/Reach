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
    virtual char const * getName() const = 0;
    virtual hkClass const * getClassByName(char const * name) const = 0;
    virtual void getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const = 0;
};

class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    hkDynamicClassNameRegistry(char const * name = HK_NULL);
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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkSingletonInline.h"

inline hkClassNameRegistry::hkClassNameRegistry()
{
}

inline hkDynamicClassNameRegistry::hkDynamicClassNameRegistry(char const * name)
    : m_name(name)
{
}

inline char const * hkDynamicClassNameRegistry::getName() const
{
    return m_name;
}

inline void hkDynamicClassNameRegistry::setName(char const * name)
{
    m_name = name;
}

inline hkClass const * hkDynamicClassNameRegistry::getClassByName(char const * name) const
{
    return m_classes.getWithDefault(name, HK_NULL);
}

inline void hkDynamicClassNameRegistry::getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const
{
    hkStringMap<hkClass const *>::Iterator it = m_classes.getIterator();
    while (m_classes.isValid(it))
    {
        classes.expandOne() = m_classes.getValue(it);
        it = m_classes.getNext(it);
    }
}

inline void hkDynamicClassNameRegistry::registerClass(hkClass const * cls, char const * name)
{
    m_classes.insert(name ? name : cls->getName(), cls);
}

inline void hkDynamicClassNameRegistry::registerList(hkClass const * const * classes)
{
    hkClass const * const * p = classes;
    while (*p)
    {
        registerClass(*p, HK_NULL);
        ++p;
    }
}

inline void hkDynamicClassNameRegistry::merge(hkStringMap<hkClass const *> const & other)
{
    hkStringMap<hkClass const *>::Iterator it = other.getIterator();
    while (other.isValid(it))
    {
        registerClass(other.getValue(it), HK_NULL);
        it = other.getNext(it);
    }
}

inline void hkDynamicClassNameRegistry::merge(hkClassNameRegistry const & other)
{
    hkArray<hkClass const *, hkContainerHeapAllocator> classes;
    other.getClasses(classes);
    for (int i = 0; i < classes.getSize(); ++i)
    {
        registerClass(classes[i], HK_NULL);
    }
}

template<>
inline hkDefaultClassNameRegistry & hkSingleton<hkDefaultClassNameRegistry>::getInstance()
{
    return *s_instance;
}

template<>
inline void hkSingleton<hkDefaultClassNameRegistry>::replaceInstance(hkDefaultClassNameRegistry * instance)
{
    if (s_instance)
    {
        s_instance->removeReferenceLockUnchecked();
    }
    s_instance = instance;
}

inline hkDefaultClassNameRegistry::hkDefaultClassNameRegistry()
    : hkDynamicClassNameRegistry("Havok-7.0.0-r1")
{
}

#endif // __HKDEFAULTCLASSNAMEREGISTRY_H__

