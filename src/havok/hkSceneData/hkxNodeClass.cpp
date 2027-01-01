#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxNodeClass.h"
#include <stddef.h>

static hkInternalClassMember const hkxNodeAnnotationDataClass_Members[] =
{
    { "time", 0, 0, 11, 0, 0, 0, offsetof(hkxNode::AnnotationData, m_time), 0 },
    { "description", 0, 0, 33, 0, 0, 0, offsetof(hkxNode::AnnotationData, m_description), 0 }
};

hkClass const hkxNodeAnnotationDataClass(
    "hkxNodeAnnotationData", 0, sizeof(hkxNode::AnnotationData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxNodeAnnotationDataClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkxNode::AnnotationData::staticClass()
{
    return hkxNodeAnnotationDataClass;
}

void finishLoadedObjecthkxNodeAnnotationData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxNode::AnnotationData(flag);
}

void cleanupLoadedObjecthkxNodeAnnotationData(void * object)
{
    static_cast<hkxNode::AnnotationData *>(object)->~AnnotationData();
}

hkTypeInfo const hkxNodeAnnotationDataTypeInfo("hkxNodeAnnotationData", finishLoadedObjecthkxNodeAnnotationData, cleanupLoadedObjecthkxNodeAnnotationData, 0);

static hkInternalClassMember const hkxNodeClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxNode, m_name), 0 },
    { "object", &hkReferencedObjectClass, 0, 20, 25, 0, 0, offsetof(hkxNode, m_object), 0 },
    { "keyFrames", 0, 0, 22, 17, 0, 0, offsetof(hkxNode, m_keyFrames), 0 },
    { "children", &hkxNodeClass, 0, 22, 20, 0, 0, offsetof(hkxNode, m_children), 0 },
    { "annotations", &hkxNodeAnnotationDataClass, 0, 22, 25, 0, 0, offsetof(hkxNode, m_annotations), 0 },
    { "userProperties", 0, 0, 33, 0, 0, 0, offsetof(hkxNode, m_userProperties), 0 },
    { "selected", 0, 0, 1, 0, 0, 0, offsetof(hkxNode, m_selected), 0 }
};

hkClass const hkxNodeClass(
    "hkxNode", &hkxAttributeHolderClass, sizeof(hkxNode), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxNodeClass_Members), 7,
    0, 0, 0, 0);

hkClass const & hkxNode::staticClass()
{
    return hkxNodeClass;
}

void finishLoadedObjecthkxNode(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxNode(flag);
}

void cleanupLoadedObjecthkxNode(void * object)
{
    static_cast<hkxNode *>(object)->~hkxNode();
}

void const * getVtablehkxNode()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxNode)];
    } storage;
    new (storage.bytes) hkxNode(flag);
    return storage.vtable;
}

hkTypeInfo const hkxNodeTypeInfo("hkxNode", finishLoadedObjecthkxNode, cleanupLoadedObjecthkxNode, getVtablehkxNode());
