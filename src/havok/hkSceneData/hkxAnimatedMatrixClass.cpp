#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxAnimatedMatrixClass.h"
#include <stddef.h>

static hkInternalClassMember hkxAnimatedMatrixClass_Members[] =
{
    { "matrices", 0, 0, 22, 17, 0, 0, offsetof(hkxAnimatedMatrix, m_matrices), 0 },
    { "hint", 0, hkxAttributeHintEnum, 24, 4, 0, 0, offsetof(hkxAnimatedMatrix, m_hint), 0 }
};

hkClass const hkxAnimatedMatrixClass(
    "hkxAnimatedMatrix", &hkReferencedObjectClass, sizeof(hkxAnimatedMatrix), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxAnimatedMatrixClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxAnimatedMatrix::staticClass()
{
    return hkxAnimatedMatrixClass;
}

void finishLoadedObjecthkxAnimatedMatrix(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxAnimatedMatrix(flag);
}

void cleanupLoadedObjecthkxAnimatedMatrix(void * object)
{
    static_cast<hkxAnimatedMatrix *>(object)->~hkxAnimatedMatrix();
}

void const * getVtablehkxAnimatedMatrix()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxAnimatedMatrix)];
    } storage;
    new (storage.bytes) hkxAnimatedMatrix(flag);
    return storage.vtable;
}

hkTypeInfo const hkxAnimatedMatrixTypeInfo("hkxAnimatedMatrix", finishLoadedObjecthkxAnimatedMatrix, cleanupLoadedObjecthkxAnimatedMatrix, getVtablehkxAnimatedMatrix());
