#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxSceneClass.h"
#include <stddef.h>

static hkxSceneDefaults const hkxScene_Defaults =
{
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, offsetof(hkxSceneDefaults, appliedTransform) },
    {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f }
    }
};

static hkInternalClassMember const hkxSceneClass_Members[] =
{
    { "modeller", 0, 0, 33, 0, 0, 0, offsetof(hkxScene, m_modeller), 0 },
    { "asset", 0, 0, 33, 0, 0, 0, offsetof(hkxScene, m_asset), 0 },
    { "sceneLength", 0, 0, 11, 0, 0, 0, offsetof(hkxScene, m_sceneLength), 0 },
    { "rootNode", &hkxNodeClass, 0, 20, 25, 0, 0, offsetof(hkxScene, m_rootNode), 0 },
    { "selectionSets", &hkxNodeSelectionSetClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_selectionSets), 0 },
    { "cameras", &hkxCameraClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_cameras), 0 },
    { "lights", &hkxLightClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_lights), 0 },
    { "meshes", &hkxMeshClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_meshes), 0 },
    { "materials", &hkxMaterialClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_materials), 0 },
    { "inplaceTextures", &hkxTextureInplaceClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_inplaceTextures), 0 },
    { "externalTextures", &hkxTextureFileClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_externalTextures), 0 },
    { "skinBindings", &hkxSkinBindingClass, 0, 22, 20, 0, 0, offsetof(hkxScene, m_skinBindings), 0 },
    { "appliedTransform", 0, 0, 14, 0, 0, 0, offsetof(hkxScene, m_appliedTransform), 0 }
};

hkClass const hkxSceneClass(
    "hkxScene", &hkReferencedObjectClass, sizeof(hkxScene), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxSceneClass_Members), 13,
    &hkxScene_Defaults, 0, 0, 1);

hkClass const & hkxScene::staticClass()
{
    return hkxSceneClass;
}

void finishLoadedObjecthkxScene(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxScene(flag);
}

void cleanupLoadedObjecthkxScene(void * object)
{
    static_cast<hkxScene *>(object)->~hkxScene();
}

void const * getVtablehkxScene()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxScene)];
    } storage;
    new (storage.bytes) hkxScene(flag);
    return storage.vtable;
}

hkTypeInfo const hkxSceneTypeInfo("hkxScene", finishLoadedObjecthkxScene, cleanupLoadedObjecthkxScene, getVtablehkxScene());
