/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkserialize\hkBuiltinTypeRegistry.h"
#include "havok\hkbase\hkVtableClassRegistry.h"
#include "havok\hkserialize\hkStaticClassNameRegistry.h"
#undef HK_SOURCE_ROOT

/* ---------- constants */

namespace hkHavokCurrentClasses
{
    extern char const VersionString[] = "Havok-7.0.0-r1";
    extern hkStaticClassNameRegistry const hkHavokDefaultClassRegistry(
        hkBuiltinTypeRegistry::StaticLinkedClasses, -1, hkHavokCurrentClasses::VersionString);
}

/* ---------- definitions */

inline hkDefaultBuiltinTypeRegistry::hkDefaultBuiltinTypeRegistry()
{
    init();
}

inline void hkDefaultBuiltinTypeRegistry::init()
{
    hkSingleton<hkDefaultClassNameRegistry>::getInstance().merge(hkHavokCurrentClasses::hkHavokDefaultClassRegistry);
    hkSingleton<hkTypeInfoRegistry>::getInstance().registerList(hkBuiltinTypeRegistry::StaticLinkedTypeInfos);
    hkSingleton<hkVtableClassRegistry>::getInstance().registerList(
        hkBuiltinTypeRegistry::StaticLinkedTypeInfos, hkBuiltinTypeRegistry::StaticLinkedClasses);
}

inline hkTypeInfoRegistry * hkDefaultBuiltinTypeRegistry::getLoadedObjectRegistry()
{
    return &hkSingleton<hkTypeInfoRegistry>::getInstance();
}

inline hkClassNameRegistry * hkDefaultBuiltinTypeRegistry::getClassNameRegistry()
{
    return &hkSingleton<hkDefaultClassNameRegistry>::getInstance();
}

inline hkVtableClassRegistry * hkDefaultBuiltinTypeRegistry::getVtableClassRegistry()
{
    return &hkSingleton<hkVtableClassRegistry>::getInstance();
}

inline void hkDefaultBuiltinTypeRegistry::reinitialize()
{
    hkSingleton<hkDefaultClassNameRegistry>::replaceInstance(new hkDefaultClassNameRegistry());
    hkSingleton<hkTypeInfoRegistry>::replaceInstance(new hkTypeInfoRegistry());
    hkSingleton<hkVtableClassRegistry>::replaceInstance(new hkVtableClassRegistry());
    init();
}

/* ---------- prototypes */

hkReferencedObject * hkCreateBuiltInTypeRegistry();

/* ---------- globals */

template<> hkBuiltinTypeRegistry * hkSingleton<hkBuiltinTypeRegistry>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkBuiltinTypeRegistry(
    "hkBuiltinTypeRegistry", hkCreateBuiltInTypeRegistry, reinterpret_cast<void **>(&hkSingleton<hkBuiltinTypeRegistry>::s_instance));

/* ---------- public code */

void hkBuiltinTypeRegistry::addType(hkTypeInfo const * info, hkClass const * klass)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Util\\hkBuiltinTypeRegistry.cpp"
#line 33
    HK_ASSERT(0x3bcd08a0, info && klass && hkString::strCmp(info->getTypeName(), klass->getName()) == 0);
#pragma pop_macro("__FILE_HAVOK__")

    hkSingleton<hkDefaultClassNameRegistry>::getInstance().registerClass(klass, klass->getName());
    hkSingleton<hkTypeInfoRegistry>::getInstance().registerTypeInfo(info);
    if (klass->getNumInterfaces() > 0)
    {
        hkSingleton<hkVtableClassRegistry>::getInstance().registerVtable(info->getVtable(), klass);
    }
}

hkReferencedObject * hkCreateBuiltInTypeRegistry()
{
    if (!&hkSingleton<hkVtableClassRegistry>::getInstance()
        || !&hkSingleton<hkDefaultClassNameRegistry>::getInstance()
        || !&hkSingleton<hkTypeInfoRegistry>::getInstance())
    {
        return HK_NULL;
    }
    return new hkDefaultBuiltinTypeRegistry();
}
