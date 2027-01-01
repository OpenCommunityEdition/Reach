/* ---------- headers */

#include "havok\hkserialize\hkRootLevelContainerClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkRootLevelContainer::NamedVariant::Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkRootLevelContainer::NamedVariant, m_name), 0 },
    { "className", 0, 0, 33, 0, 0, 0, offsetof(hkRootLevelContainer::NamedVariant, m_className), 0 },
    { "variant", &hkReferencedObjectClass, 0, 20, 25, 0, 0, offsetof(hkRootLevelContainer::NamedVariant, m_variant), 0 },
};

hkClass const hkRootLevelContainerNamedVariantClass(
    "hkRootLevelContainerNamedVariant", 0, sizeof(hkRootLevelContainer::NamedVariant), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkRootLevelContainer::NamedVariant::Members), 3,
    0, 0, 0, 0);

hkClass const & hkRootLevelContainer::NamedVariant::staticClass()
{
    return hkRootLevelContainerNamedVariantClass;
}

void finishLoadedObjecthkRootLevelContainerNamedVariant(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkRootLevelContainer::NamedVariant(flag);
}

void cleanupLoadedObjecthkRootLevelContainerNamedVariant(void * object)
{
    static_cast<hkRootLevelContainer::NamedVariant *>(object)->~NamedVariant();
}

hkTypeInfo const hkRootLevelContainerNamedVariantTypeInfo(
    "hkRootLevelContainerNamedVariant", finishLoadedObjecthkRootLevelContainerNamedVariant, cleanupLoadedObjecthkRootLevelContainerNamedVariant, 0);

static hkInternalClassMember const hkRootLevelContainerClass_Members[] =
{
    { "namedVariants", &hkRootLevelContainerNamedVariantClass, 0, 22, 25, 0, 0, offsetof(hkRootLevelContainer, m_namedVariants), 0 },
};

hkClass const hkRootLevelContainerClass(
    "hkRootLevelContainer", 0, sizeof(hkRootLevelContainer), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkRootLevelContainerClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkRootLevelContainer::staticClass()
{
    return hkRootLevelContainerClass;
}

void finishLoadedObjecthkRootLevelContainer(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkRootLevelContainer(flag);
}

void cleanupLoadedObjecthkRootLevelContainer(void * object)
{
    static_cast<hkRootLevelContainer *>(object)->~hkRootLevelContainer();
}

hkTypeInfo const hkRootLevelContainerTypeInfo(
    "hkRootLevelContainer", finishLoadedObjecthkRootLevelContainer, cleanupLoadedObjecthkRootLevelContainer, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkRootLevelContainer::NamedVariant::Members; // "?Members@NamedVariant@hkRootLevelContainer@@2QBUhkInternalClassMember@@B"
// class hkClass const hkRootLevelContainerNamedVariantClass; // "?hkRootLevelContainerNamedVariantClass@@3VhkClass@@B"
// class hkTypeInfo const hkRootLevelContainerNamedVariantTypeInfo; // "?hkRootLevelContainerNamedVariantTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkRootLevelContainerClass; // "?hkRootLevelContainerClass@@3VhkClass@@B"
// class hkTypeInfo const hkRootLevelContainerTypeInfo; // "?hkRootLevelContainerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkRootLevelContainer::NamedVariant::staticClass(void);
// public: static class hkClass const & hkRootLevelContainer::staticClass(void);
// void finishLoadedObjecthkRootLevelContainerNamedVariant(void *, int);
// void cleanupLoadedObjecthkRootLevelContainerNamedVariant(void *);
// void finishLoadedObjecthkRootLevelContainer(void *, int);
// void cleanupLoadedObjecthkRootLevelContainer(void *);
// public: static void * hkRootLevelContainer::NamedVariant::operator new(unsigned int, void *);
// public: static void * hkRootLevelContainer::operator new(unsigned int, void *);
// public: void * hkRootLevelContainer::`scalar deleting destructor'(unsigned int);
// public: static void hkRootLevelContainer::operator delete(void *);

//public: static class hkClass const & hkRootLevelContainer::NamedVariant::staticClass(void)
//{
//    mangled_ppc("?staticClass@NamedVariant@hkRootLevelContainer@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkRootLevelContainer::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkRootLevelContainer@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkRootLevelContainerNamedVariant(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkRootLevelContainerNamedVariant@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkRootLevelContainerNamedVariant(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkRootLevelContainerNamedVariant@@YAXPAX@Z");
//};

//void finishLoadedObjecthkRootLevelContainer(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkRootLevelContainer@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkRootLevelContainer(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkRootLevelContainer@@YAXPAX@Z");
//};

//public: static void * hkRootLevelContainer::NamedVariant::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2NamedVariant@hkRootLevelContainer@@SAPAXIPAX@Z");
//};

//public: static void * hkRootLevelContainer::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkRootLevelContainer@@SAPAXIPAX@Z");
//};

//public: void * hkRootLevelContainer::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkRootLevelContainer@@QAAPAXI@Z");
//};

//public: static void hkRootLevelContainer::operator delete(void *)
//{
//    mangled_ppc("??3hkRootLevelContainer@@SAXPAX@Z");
//};

