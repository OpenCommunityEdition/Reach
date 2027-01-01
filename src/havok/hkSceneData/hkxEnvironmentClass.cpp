#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxEnvironmentClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxEnvironmentVariableClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxEnvironment::Variable, m_name), 0 },
    { "value", 0, 0, 33, 0, 0, 0, offsetof(hkxEnvironment::Variable, m_value), 0 }
};

hkClass const hkxEnvironmentVariableClass(
    "hkxEnvironmentVariable", 0, sizeof(hkxEnvironment::Variable), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxEnvironmentVariableClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxEnvironment::Variable::staticClass()
{
    return hkxEnvironmentVariableClass;
}

void finishLoadedObjecthkxEnvironmentVariable(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxEnvironment::Variable(flag);
}

void cleanupLoadedObjecthkxEnvironmentVariable(void * object)
{
    static_cast<hkxEnvironment::Variable *>(object)->~Variable();
}

hkTypeInfo const hkxEnvironmentVariableTypeInfo("hkxEnvironmentVariable", finishLoadedObjecthkxEnvironmentVariable, cleanupLoadedObjecthkxEnvironmentVariable, 0);

hkInternalClassMember const hkxEnvironment::Members[] =
{
    { "variables", &hkxEnvironmentVariableClass, 0, 22, 25, 0, 0, offsetof(hkxEnvironment, m_variables), 0 }
};

hkClass const hkxEnvironmentClass(
    "hkxEnvironment", &hkReferencedObjectClass, sizeof(hkxEnvironment), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxEnvironment::Members), 1,
    0, 0, 0, 1);

hkClass const & hkxEnvironment::staticClass()
{
    return hkxEnvironmentClass;
}

void finishLoadedObjecthkxEnvironment(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxEnvironment(flag);
}

void cleanupLoadedObjecthkxEnvironment(void * object)
{
    static_cast<hkxEnvironment *>(object)->~hkxEnvironment();
}

void const * getVtablehkxEnvironment()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxEnvironment)];
    } storage;
    new (storage.bytes) hkxEnvironment(flag);
    return storage.vtable;
}

hkTypeInfo const hkxEnvironmentTypeInfo("hkxEnvironment", finishLoadedObjecthkxEnvironment, cleanupLoadedObjecthkxEnvironment, getVtablehkxEnvironment());
