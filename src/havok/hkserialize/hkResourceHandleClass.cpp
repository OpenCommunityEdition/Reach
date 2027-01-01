/* ---------- headers */

#include "havok\hkserialize\hkResourceHandleClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const ResourceTypeItems[] =
{
    { hkResourceBase::TYPE_RESOURCE, "TYPE_RESOURCE" },
    { hkResourceBase::TYPE_CONTAINER, "TYPE_CONTAINER" }
};

static hkInternalClassEnum const hkResourceBaseEnums[] =
{
    { "Type", ResourceTypeItems, 2, 0, 0 }
};

hkClassEnum const * hkResourceBaseTypeEnum = reinterpret_cast<hkClassEnum const *>(hkResourceBaseEnums);

hkClass const hkResourceBaseClass(
    "hkResourceBase", &hkReferencedObjectClass, sizeof(hkResourceBase), 0, 0, reinterpret_cast<hkClassEnum const *>(hkResourceBaseEnums), 1,
    0, 0, 0, 0, 0, 0);

hkClass const hkResourceHandleClass(
    "hkResourceHandle", &hkResourceBaseClass, sizeof(hkResourceHandle), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkClass const hkResourceContainerClass(
    "hkResourceContainer", &hkResourceBaseClass, sizeof(hkResourceContainer), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

static hkInternalClassMember const hkMemoryResourceHandleExternalLinkClass_Members[] =
{
    { "memberName", 0, 0, 33, 0, 0, 0, offsetof(hkMemoryResourceHandle::ExternalLink, m_memberName), 0 },
    { "externalId", 0, 0, 33, 0, 0, 0, offsetof(hkMemoryResourceHandle::ExternalLink, m_externalId), 0 },
};

hkClass const hkMemoryResourceHandleExternalLinkClass(
    "hkMemoryResourceHandleExternalLink", 0, sizeof(hkMemoryResourceHandle::ExternalLink), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMemoryResourceHandleExternalLinkClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkMemoryResourceHandle::ExternalLink::staticClass()
{
    return hkMemoryResourceHandleExternalLinkClass;
}

void finishLoadedObjecthkMemoryResourceHandleExternalLink(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMemoryResourceHandle::ExternalLink(flag);
}

void cleanupLoadedObjecthkMemoryResourceHandleExternalLink(void * object)
{
    static_cast<hkMemoryResourceHandle::ExternalLink *>(object)->~ExternalLink();
}

hkTypeInfo const hkMemoryResourceHandleExternalLinkTypeInfo(
    "hkMemoryResourceHandleExternalLink", finishLoadedObjecthkMemoryResourceHandleExternalLink, cleanupLoadedObjecthkMemoryResourceHandleExternalLink, 0);

hkInternalClassMember const hkMemoryResourceHandle::Members[] =
{
    { "variant", &hkReferencedObjectClass, 0, 20, 25, 0, 0, offsetof(hkMemoryResourceHandle, m_variant), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkMemoryResourceHandle, m_name), 0 },
    { "references", &hkMemoryResourceHandleExternalLinkClass, 0, 22, 25, 0, 0, offsetof(hkMemoryResourceHandle, m_references), 0 },
};

hkClass const hkMemoryResourceHandleClass(
    "hkMemoryResourceHandle", &hkResourceHandleClass, sizeof(hkMemoryResourceHandle), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMemoryResourceHandle::Members), 3,
    0, 0, 0, 2);

hkClass const & hkMemoryResourceHandle::staticClass()
{
    return hkMemoryResourceHandleClass;
}

void finishLoadedObjecthkMemoryResourceHandle(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMemoryResourceHandle(flag);
}

void cleanupLoadedObjecthkMemoryResourceHandle(void * object)
{
    static_cast<hkMemoryResourceHandle *>(object)->~hkMemoryResourceHandle();
}

void const * getVtablehkMemoryResourceHandle()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkMemoryResourceHandle)];
    } storage;
    new (storage.bytes) hkMemoryResourceHandle(flag);
    return storage.vtable;
}

hkTypeInfo const hkMemoryResourceHandleTypeInfo(
    "hkMemoryResourceHandle", finishLoadedObjecthkMemoryResourceHandle, cleanupLoadedObjecthkMemoryResourceHandle, getVtablehkMemoryResourceHandle());

hkInternalClassMember const hkMemoryResourceContainer::Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkMemoryResourceContainer, m_name), 0 },
    { "parent", &hkMemoryResourceContainerClass, 0, 20, 25, 0, 1024, offsetof(hkMemoryResourceContainer, m_parent), 0 },
    { "resourceHandles", &hkMemoryResourceHandleClass, 0, 22, 20, 0, 0, offsetof(hkMemoryResourceContainer, m_resourceHandles), 0 },
    { "children", &hkMemoryResourceContainerClass, 0, 22, 20, 0, 0, offsetof(hkMemoryResourceContainer, m_children), 0 },
};

hkClass const hkMemoryResourceContainerClass(
    "hkMemoryResourceContainer", &hkResourceContainerClass, sizeof(hkMemoryResourceContainer), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMemoryResourceContainer::Members), 4,
    0, 0, 0, 1);

hkClass const & hkMemoryResourceContainer::staticClass()
{
    return hkMemoryResourceContainerClass;
}

void finishLoadedObjecthkMemoryResourceContainer(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMemoryResourceContainer(flag);
}

void cleanupLoadedObjecthkMemoryResourceContainer(void * object)
{
    static_cast<hkMemoryResourceContainer *>(object)->~hkMemoryResourceContainer();
}

void const * getVtablehkMemoryResourceContainer()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkMemoryResourceContainer)];
    } storage;
    new (storage.bytes) hkMemoryResourceContainer(flag);
    return storage.vtable;
}

hkTypeInfo const hkMemoryResourceContainerTypeInfo(
    "hkMemoryResourceContainer", finishLoadedObjecthkMemoryResourceContainer, cleanupLoadedObjecthkMemoryResourceContainer, getVtablehkMemoryResourceContainer());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkMemoryResourceHandle::Members; // "?Members@hkMemoryResourceHandle@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkMemoryResourceContainer::Members; // "?Members@hkMemoryResourceContainer@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkResourceBaseTypeEnum; // "?hkResourceBaseTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkResourceBaseClass; // "?hkResourceBaseClass@@3VhkClass@@B"
// class hkClass const hkResourceHandleClass; // "?hkResourceHandleClass@@3VhkClass@@B"
// class hkClass const hkResourceContainerClass; // "?hkResourceContainerClass@@3VhkClass@@B"
// class hkClass const hkMemoryResourceHandleExternalLinkClass; // "?hkMemoryResourceHandleExternalLinkClass@@3VhkClass@@B"
// class hkTypeInfo const hkMemoryResourceHandleExternalLinkTypeInfo; // "?hkMemoryResourceHandleExternalLinkTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkMemoryResourceHandleClass; // "?hkMemoryResourceHandleClass@@3VhkClass@@B"
// class hkTypeInfo const hkMemoryResourceHandleTypeInfo; // "?hkMemoryResourceHandleTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkMemoryResourceContainerClass; // "?hkMemoryResourceContainerClass@@3VhkClass@@B"
// class hkTypeInfo const hkMemoryResourceContainerTypeInfo; // "?hkMemoryResourceContainerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkMemoryResourceHandle::ExternalLink::staticClass(void);
// public: static class hkClass const & hkMemoryResourceHandle::staticClass(void);
// public: static class hkClass const & hkMemoryResourceContainer::staticClass(void);
// void finishLoadedObjecthkMemoryResourceHandleExternalLink(void *, int);
// void cleanupLoadedObjecthkMemoryResourceHandleExternalLink(void *);
// void finishLoadedObjecthkMemoryResourceHandle(void *, int);
// void cleanupLoadedObjecthkMemoryResourceHandle(void *);
// void const * getVtablehkMemoryResourceHandle(void);
// void finishLoadedObjecthkMemoryResourceContainer(void *, int);
// void cleanupLoadedObjecthkMemoryResourceContainer(void *);
// void const * getVtablehkMemoryResourceContainer(void);
// public: static void * hkMemoryResourceHandle::ExternalLink::operator new(unsigned int, void *);
// public: hkMemoryResourceHandle::ExternalLink::ExternalLink(class hkFinishLoadedObjectFlag);
// public: void * hkMemoryResourceHandle::ExternalLink::`scalar deleting destructor'(unsigned int);
// public: static void hkMemoryResourceHandle::ExternalLink::operator delete(void *);
// public: hkMemoryResourceHandle::ExternalLink::~ExternalLink(void);
// public: static void * hkMemoryResourceHandle::operator new(unsigned int, void *);
// public: static void * hkMemoryResourceContainer::operator new(unsigned int, void *);

//public: static class hkClass const & hkMemoryResourceHandle::ExternalLink::staticClass(void)
//{
//    mangled_ppc("?staticClass@ExternalLink@hkMemoryResourceHandle@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkMemoryResourceHandle::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMemoryResourceHandle@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkMemoryResourceContainer::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMemoryResourceContainer@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkMemoryResourceHandleExternalLink(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMemoryResourceHandleExternalLink@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMemoryResourceHandleExternalLink(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMemoryResourceHandleExternalLink@@YAXPAX@Z");
//};

//void finishLoadedObjecthkMemoryResourceHandle(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMemoryResourceHandle@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMemoryResourceHandle(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMemoryResourceHandle@@YAXPAX@Z");
//};

//void const * getVtablehkMemoryResourceHandle(void)
//{
//    mangled_ppc("?getVtablehkMemoryResourceHandle@@YAPBXXZ");
//};

//void finishLoadedObjecthkMemoryResourceContainer(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMemoryResourceContainer@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMemoryResourceContainer(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMemoryResourceContainer@@YAXPAX@Z");
//};

//void const * getVtablehkMemoryResourceContainer(void)
//{
//    mangled_ppc("?getVtablehkMemoryResourceContainer@@YAPBXXZ");
//};

//public: static void * hkMemoryResourceHandle::ExternalLink::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2ExternalLink@hkMemoryResourceHandle@@SAPAXIPAX@Z");
//};

//public: hkMemoryResourceHandle::ExternalLink::ExternalLink(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0ExternalLink@hkMemoryResourceHandle@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkMemoryResourceHandle::ExternalLink::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GExternalLink@hkMemoryResourceHandle@@QAAPAXI@Z");
//};

//public: static void hkMemoryResourceHandle::ExternalLink::operator delete(void *)
//{
//    mangled_ppc("??3ExternalLink@hkMemoryResourceHandle@@SAXPAX@Z");
//};

//public: hkMemoryResourceHandle::ExternalLink::~ExternalLink(void)
//{
//    mangled_ppc("??1ExternalLink@hkMemoryResourceHandle@@QAA@XZ");
//};

//public: static void * hkMemoryResourceHandle::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkMemoryResourceHandle@@SAPAXIPAX@Z");
//};

//public: static void * hkMemoryResourceContainer::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkMemoryResourceContainer@@SAPAXIPAX@Z");
//};

