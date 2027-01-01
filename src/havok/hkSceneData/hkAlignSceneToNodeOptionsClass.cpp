#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkAlignSceneToNodeOptionsClass.h"
#include <stddef.h>

hkInternalClassMember const hkAlignSceneToNodeOptions::Members[] =
{
    { "invert", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_invert), 0 },
    { "transformPositionX", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_transformPositionX), 0 },
    { "transformPositionY", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_transformPositionY), 0 },
    { "transformPositionZ", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_transformPositionZ), 0 },
    { "transformRotation", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_transformRotation), 0 },
    { "transformScale", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_transformScale), 0 },
    { "transformSkew", 0, 0, 1, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_transformSkew), 0 },
    { "keyframe", 0, 0, 7, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_keyframe), 0 },
    { "nodeName", 0, 0, 33, 0, 0, 0, offsetof(hkAlignSceneToNodeOptions, m_nodeName), 0 }
};

hkClass const hkAlignSceneToNodeOptionsClass(
    "hkAlignSceneToNodeOptions", &hkReferencedObjectClass, sizeof(hkAlignSceneToNodeOptions), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkAlignSceneToNodeOptions::Members), 9,
    0, 0, 0, 2);

hkClass const & hkAlignSceneToNodeOptions::staticClass()
{
    return hkAlignSceneToNodeOptionsClass;
}

void finishLoadedObjecthkAlignSceneToNodeOptions(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkAlignSceneToNodeOptions(flag);
}

void cleanupLoadedObjecthkAlignSceneToNodeOptions(void * object)
{
    static_cast<hkAlignSceneToNodeOptions *>(object)->~hkAlignSceneToNodeOptions();
}

void const * getVtablehkAlignSceneToNodeOptions()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkAlignSceneToNodeOptions)];
    } storage;
    new (storage.bytes) hkAlignSceneToNodeOptions(flag);
    return storage.vtable;
}

hkTypeInfo const hkAlignSceneToNodeOptionsTypeInfo("hkAlignSceneToNodeOptions", finishLoadedObjecthkAlignSceneToNodeOptions, cleanupLoadedObjecthkAlignSceneToNodeOptions, getVtablehkAlignSceneToNodeOptions());
