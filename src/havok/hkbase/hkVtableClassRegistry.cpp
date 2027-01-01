/* ---------- headers */

#include "havok\hkbase\hkVtableClassRegistry.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkVtableClassRegistry::registerList(hkTypeInfo const * const * types, hkClass const * const * classes)
{
    hkTypeInfo const * const * typeInfo = types;
    hkClass const * const * cls = classes;
    while (*typeInfo && *cls)
    {
        void const * vtable = (*typeInfo)->getVtable();
        if (vtable)
        {
            registerVtable(vtable, *cls);
        }
        ++typeInfo;
        ++cls;
    }
}

void hkVtableClassRegistry::merge(hkVtableClassRegistry const & other)
{
    ClassMap::Iterator it = other.m_map.getIterator();
    while (other.m_map.isValid(it))
    {
        m_map.insert(other.m_map.getKey(it), other.m_map.getValue(it));
        it = other.m_map.getNext(it);
    }
}

hkReferencedObject * hkVtableClassRegistrycreate()
{
    return new hkVtableClassRegistry();
}

template<> hkVtableClassRegistry * hkSingleton<hkVtableClassRegistry>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkVtableClassRegistry(
    "hkVtableClassRegistry", hkVtableClassRegistrycreate, reinterpret_cast<void **>(&hkSingleton<hkVtableClassRegistry>::s_instance));

/* ---------- private code */

/* ---------- reverse engineering */

// public: static class hkVtableClassRegistry *hkSingleton<class hkVtableClassRegistry>::s_instance; // "?s_instance@?$hkSingleton@VhkVtableClassRegistry@@@@2PAVhkVtableClassRegistry@@A"

// public: void hkVtableClassRegistry::registerList(class hkTypeInfo const *const *, class hkClass const *const *);
// public: void hkVtableClassRegistry::merge(class hkVtableClassRegistry const &);
// class hkReferencedObject * hkVtableClassRegistrycreate(void);
// public: void const * hkPointerMap<void const *, class hkClass const *, struct hkContainerHeapAllocator>::getKey(class Dummy *) const;

//public: void hkVtableClassRegistry::registerList(class hkTypeInfo const *const *, class hkClass const *const *)
//{
//    mangled_ppc("?registerList@hkVtableClassRegistry@@QAAXPBQBVhkTypeInfo@@PBQBVhkClass@@@Z");
//};

//public: void hkVtableClassRegistry::merge(class hkVtableClassRegistry const &)
//{
//    mangled_ppc("?merge@hkVtableClassRegistry@@QAAXABV1@@Z");
//};

//class hkReferencedObject * hkVtableClassRegistrycreate(void)
//{
//    mangled_ppc("?hkVtableClassRegistrycreate@@YAPAVhkReferencedObject@@XZ");
//};

//public: void const * hkPointerMap<void const *, class hkClass const *, struct hkContainerHeapAllocator>::getKey(class Dummy *) const
//{
//    mangled_ppc("?getKey@?$hkPointerMap@PBXPBVhkClass@@UhkContainerHeapAllocator@@@@QBAPBXPAVDummy@@@Z");
//};

