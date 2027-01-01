#pragma once
#ifndef __HKTYPEINFOREGISTRY_H__
#define __HKTYPEINFOREGISTRY_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"
#include "havok\hkbase\hkSingleton.h"
#include "havok\hkbase\hkStringMap.h"

/* ---------- constants */

/* ---------- definitions */

class hkTypeInfo;

class hkTypeInfoRegistry : public hkReferencedObject, public hkSingleton<hkTypeInfoRegistry>
{
public:
    hkTypeInfoRegistry();
    virtual void registerTypeInfo(hkTypeInfo const * type);
    virtual hkTypeInfo const * finishLoadedObject(void * object, char const * name) const;
    virtual hkTypeInfo const * cleanupLoadedObject(void * object, char const * name) const;
    virtual void merge(hkTypeInfoRegistry const & other);
    virtual hkTypeInfo const * getTypeInfo(char const * name) const;
    void registerList(hkTypeInfo const * const * types);

protected:
    hkStringMap<hkTypeInfo const *> m_typeInfos;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkSingletonInline.h"

template<>
inline hkTypeInfoRegistry & hkSingleton<hkTypeInfoRegistry>::getInstance()
{
    return *s_instance;
}

template<>
inline void hkSingleton<hkTypeInfoRegistry>::replaceInstance(hkTypeInfoRegistry * instance)
{
    if (s_instance)
    {
        s_instance->removeReferenceLockUnchecked();
    }
    s_instance = instance;
}

inline hkTypeInfoRegistry::hkTypeInfoRegistry()
{
}

inline void hkTypeInfoRegistry::registerTypeInfo(hkTypeInfo const * type)
{
    m_typeInfos.insert(type->getTypeName(), type);
}

inline hkTypeInfo const * hkTypeInfoRegistry::finishLoadedObject(void * object, char const * name) const
{
    hkTypeInfo const * info = m_typeInfos.getWithDefault(name, HK_NULL);
    if (info)
    {
        hkTypeInfo::FinishFunction fn = info->getFinishFunction();
        if (fn)
        {
            fn(object, 1);
        }
        return info;
    }
    return HK_NULL;
}

inline hkTypeInfo const * hkTypeInfoRegistry::cleanupLoadedObject(void * object, char const * name) const
{
    hkTypeInfo const * info = m_typeInfos.getWithDefault(name, HK_NULL);
    if (info)
    {
        hkTypeInfo::CleanupFunction fn = info->getCleanupFunction();
        if (fn)
        {
            fn(object);
        }
    }
    else
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/Registry/hkTypeInfoRegistry.h"
#line 66
        HK_WARN(0x4e34ea5f, "Class " << name << " not found in hkCleanupLoadedObjectRegistry. Has it been registered?");
#pragma pop_macro("__FILE_HAVOK__")
    }
    return info;
}

inline void hkTypeInfoRegistry::merge(hkTypeInfoRegistry const & other)
{
    hkStringMap<hkTypeInfo const *>::Iterator it = other.m_typeInfos.getIterator();
    while (other.m_typeInfos.isValid(it))
    {
        m_typeInfos.insert(other.m_typeInfos.getKey(it), other.m_typeInfos.getValue(it));
        it = other.m_typeInfos.getNext(it);
    }
}

inline hkTypeInfo const * hkTypeInfoRegistry::getTypeInfo(char const * name) const
{
    return m_typeInfos.getWithDefault(name, HK_NULL);
}

inline void hkTypeInfoRegistry::registerList(hkTypeInfo const * const * types)
{
    hkTypeInfo const * const * p = types;
    while (*p)
    {
        registerTypeInfo(*p);
        ++p;
    }
}

#endif // __HKTYPEINFOREGISTRY_H__

