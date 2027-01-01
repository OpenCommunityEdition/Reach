#pragma once
#ifndef __HKVTABLECLASSREGISTRY_H__
#define __HKVTABLECLASSREGISTRY_H__

/* ---------- headers */
#include "havok\hkbase\hkReferencedObject.h"


#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkSingleton.h"

/* ---------- constants */

/* ---------- definitions */
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    hkVtableClassRegistry();
    void registerList(hkTypeInfo const * const * types, hkClass const * const * classes);
    void merge(hkVtableClassRegistry const & other);

    virtual void registerVtable(void const * vtable, hkClass const * cls);
    virtual hkClass const * getClassFromVirtualInstance(void const * object) const;
    virtual void getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const;
private:
    typedef hkPointerMap<void const *, hkClass const *> ClassMap;
    ClassMap m_map;

};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkSingletonInline.h"

template<>
inline hkVtableClassRegistry & hkSingleton<hkVtableClassRegistry>::getInstance()
{
    return *s_instance;
}

template<>
inline void hkSingleton<hkVtableClassRegistry>::replaceInstance(hkVtableClassRegistry * instance)
{
    if (s_instance)
    {
        s_instance->removeReferenceLockUnchecked();
    }
    s_instance = instance;
}

inline hkVtableClassRegistry::hkVtableClassRegistry()
{
}

inline void hkVtableClassRegistry::registerVtable(void const * vtable, hkClass const * cls)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/Registry/hkVtableClassRegistry.h"
#line 24
    HK_ASSERT2(0x2e231c83, vtable!=HK_NULL, "Nonvirtual classes should not be registered");
#pragma pop_macro("__FILE_HAVOK__")
    m_map.insert(vtable, cls);
}

inline hkClass const * hkVtableClassRegistry::getClassFromVirtualInstance(void const * object) const
{
    return m_map.getWithDefault(*reinterpret_cast<void const * const *>(object), HK_NULL);
}

inline void hkVtableClassRegistry::getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const
{
    ClassMap::Iterator it = m_map.getIterator();
    while (m_map.isValid(it))
    {
        classes.pushBack(m_map.getValue(it));
        it = m_map.getNext(it);
    }
}

#endif // __HKVTABLECLASSREGISTRY_H__

