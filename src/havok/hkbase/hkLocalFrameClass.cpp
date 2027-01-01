/* ---------- headers */

#include "havok\hkbase\hkLocalFrameClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkLocalFrameClass(
    "hkLocalFrame", &hkReferencedObjectClass, sizeof(hkLocalFrame), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkInternalClassMember const hkLocalFrameGroup::Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkLocalFrameGroup, m_name), 0 },
};

hkClass const hkLocalFrameGroupClass(
    "hkLocalFrameGroup", &hkReferencedObjectClass, sizeof(hkLocalFrameGroup), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkLocalFrameGroup::Members), 1,
    0, 0, 0, 0);

hkClass const & hkLocalFrameGroup::staticClass()
{
    return hkLocalFrameGroupClass;
}

void finishLoadedObjecthkLocalFrameGroup(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkLocalFrameGroup(flag);
}

void cleanupLoadedObjecthkLocalFrameGroup(void * object)
{
    static_cast<hkLocalFrameGroup *>(object)->~hkLocalFrameGroup();
}

void const * getVtablehkLocalFrameGroup()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkLocalFrameGroup)];
    } storage;
    new (storage.bytes) hkLocalFrameGroup(flag);
    return storage.vtable;
}

hkTypeInfo const hkLocalFrameGroupTypeInfo(
    "hkLocalFrameGroup", finishLoadedObjecthkLocalFrameGroup, cleanupLoadedObjecthkLocalFrameGroup, getVtablehkLocalFrameGroup());

static hkInternalClassMember const hkSimpleLocalFrameClass_Members[] =
{
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkSimpleLocalFrame, m_transform), 0 },
    { "children", &hkLocalFrameClass, 0, 22, 20, 0, 0, offsetof(hkSimpleLocalFrame, m_children), 0 },
    { "parentFrame", &hkLocalFrameClass, 0, 20, 25, 0, 512, offsetof(hkSimpleLocalFrame, m_parentFrame), 0 },
    { "group", &hkLocalFrameGroupClass, 0, 20, 25, 0, 0, offsetof(hkSimpleLocalFrame, m_group), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkSimpleLocalFrame, m_name), 0 },
};

hkClass const hkSimpleLocalFrameClass(
    "hkSimpleLocalFrame", &hkLocalFrameClass, sizeof(hkSimpleLocalFrame), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkSimpleLocalFrameClass_Members), 5,
    0, 0, 0, 1);

hkClass const & hkSimpleLocalFrame::staticClass()
{
    return hkSimpleLocalFrameClass;
}

void finishLoadedObjecthkSimpleLocalFrame(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkSimpleLocalFrame(flag);
}

void cleanupLoadedObjecthkSimpleLocalFrame(void * object)
{
    static_cast<hkSimpleLocalFrame *>(object)->~hkSimpleLocalFrame();
}

void const * getVtablehkSimpleLocalFrame()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkSimpleLocalFrame)];
    } storage;
    new (storage.bytes) hkSimpleLocalFrame(flag);
    return storage.vtable;
}

hkTypeInfo const hkSimpleLocalFrameTypeInfo(
    "hkSimpleLocalFrame", finishLoadedObjecthkSimpleLocalFrame, cleanupLoadedObjecthkSimpleLocalFrame, getVtablehkSimpleLocalFrame());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkLocalFrameGroup::Members; // "?Members@hkLocalFrameGroup@@2QBUhkInternalClassMember@@B"
// const hkLocalFrameGroup::`RTTI Complete Object Locator'; // "??_R4hkLocalFrameGroup@@6B@"
// hkLocalFrameGroup::`RTTI Class Hierarchy Descriptor'; // "??_R3hkLocalFrameGroup@@8"
// hkLocalFrameGroup::`RTTI Base Class Array'; // "??_R2hkLocalFrameGroup@@8"
// hkLocalFrameGroup::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkLocalFrameGroup@@8"
// const hkSimpleLocalFrame::`RTTI Complete Object Locator'; // "??_R4hkSimpleLocalFrame@@6B@"
// hkSimpleLocalFrame::`RTTI Class Hierarchy Descriptor'; // "??_R3hkSimpleLocalFrame@@8"
// hkSimpleLocalFrame::`RTTI Base Class Array'; // "??_R2hkSimpleLocalFrame@@8"
// hkSimpleLocalFrame::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkSimpleLocalFrame@@8"
// hkLocalFrame::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkLocalFrame@@8"
// hkLocalFrame::`RTTI Class Hierarchy Descriptor'; // "??_R3hkLocalFrame@@8"
// hkLocalFrame::`RTTI Base Class Array'; // "??_R2hkLocalFrame@@8"
// const hkLocalFrame::`RTTI Complete Object Locator'; // "??_R4hkLocalFrame@@6B@"
// class hkLocalFrameGroup::`RTTI Type Descriptor'; // "??_R0?AVhkLocalFrameGroup@@@8"
// class hkSimpleLocalFrame::`RTTI Type Descriptor'; // "??_R0?AVhkSimpleLocalFrame@@@8"
// class hkLocalFrame::`RTTI Type Descriptor'; // "??_R0?AVhkLocalFrame@@@8"
// class hkClass const hkLocalFrameClass; // "?hkLocalFrameClass@@3VhkClass@@B"
// class hkClass const hkLocalFrameGroupClass; // "?hkLocalFrameGroupClass@@3VhkClass@@B"
// class hkTypeInfo const hkLocalFrameGroupTypeInfo; // "?hkLocalFrameGroupTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkSimpleLocalFrameClass; // "?hkSimpleLocalFrameClass@@3VhkClass@@B"
// class hkTypeInfo const hkSimpleLocalFrameTypeInfo; // "?hkSimpleLocalFrameTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkLocalFrameGroup::staticClass(void);
// public: static class hkClass const & hkSimpleLocalFrame::staticClass(void);
// void finishLoadedObjecthkLocalFrameGroup(void *, int);
// void cleanupLoadedObjecthkLocalFrameGroup(void *);
// void const * getVtablehkLocalFrameGroup(void);
// void finishLoadedObjecthkSimpleLocalFrame(void *, int);
// void cleanupLoadedObjecthkSimpleLocalFrame(void *);
// void const * getVtablehkSimpleLocalFrame(void);
// public: static void * hkLocalFrameGroup::operator new(unsigned int, void *);
// public: hkLocalFrameGroup::hkLocalFrameGroup(class hkFinishLoadedObjectFlag);
// merged_83EB3E10;
// public: static void hkLocalFrameGroup::operator delete(void *);
// public: virtual hkLocalFrameGroup::~hkLocalFrameGroup(void);
// public: static void * hkSimpleLocalFrame::operator new(unsigned int, void *);
// public: hkSimpleLocalFrame::hkSimpleLocalFrame(class hkFinishLoadedObjectFlag);
// public: hkLocalFrame::hkLocalFrame(class hkFinishLoadedObjectFlag);
// merged_83EB3FB0;
// public: static void hkLocalFrame::operator delete(void *);
// public: virtual hkLocalFrame::~hkLocalFrame(void);
// public: virtual char const * hkSimpleLocalFrame::getName(void) const;
// public: virtual class hkLocalFrame const * hkSimpleLocalFrame::getParentFrame(void) const;
// public: virtual void hkSimpleLocalFrame::setParentFrame(class hkLocalFrame const *);
// public: virtual class hkLocalFrameGroup const * hkSimpleLocalFrame::getGroup(void) const;
// merged_83EB40E0;
// public: static void hkSimpleLocalFrame::operator delete(void *);
// public: hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>::hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkLocalFrame *>::hkArrayBase<class hkLocalFrame *>(class hkFinishLoadedObjectFlag);
// public: char const * hkStringPtr::operator char const *(void) const;

//public: static class hkClass const & hkLocalFrameGroup::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkLocalFrameGroup@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkSimpleLocalFrame::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkSimpleLocalFrame@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkLocalFrameGroup(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkLocalFrameGroup@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkLocalFrameGroup(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkLocalFrameGroup@@YAXPAX@Z");
//};

//void const * getVtablehkLocalFrameGroup(void)
//{
//    mangled_ppc("?getVtablehkLocalFrameGroup@@YAPBXXZ");
//};

//void finishLoadedObjecthkSimpleLocalFrame(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkSimpleLocalFrame@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkSimpleLocalFrame(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkSimpleLocalFrame@@YAXPAX@Z");
//};

//void const * getVtablehkSimpleLocalFrame(void)
//{
//    mangled_ppc("?getVtablehkSimpleLocalFrame@@YAPBXXZ");
//};

//public: static void * hkLocalFrameGroup::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkLocalFrameGroup@@SAPAXIPAX@Z");
//};

//public: hkLocalFrameGroup::hkLocalFrameGroup(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkLocalFrameGroup@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83EB3E10
//{
//    mangled_ppc("merged_83EB3E10");
//};

//public: static void hkLocalFrameGroup::operator delete(void *)
//{
//    mangled_ppc("??3hkLocalFrameGroup@@SAXPAX@Z");
//};

//public: virtual hkLocalFrameGroup::~hkLocalFrameGroup(void)
//{
//    mangled_ppc("??1hkLocalFrameGroup@@UAA@XZ");
//};

//public: static void * hkSimpleLocalFrame::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkSimpleLocalFrame@@SAPAXIPAX@Z");
//};

//public: hkSimpleLocalFrame::hkSimpleLocalFrame(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkSimpleLocalFrame@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkLocalFrame::hkLocalFrame(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkLocalFrame@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83EB3FB0
//{
//    mangled_ppc("merged_83EB3FB0");
//};

//public: static void hkLocalFrame::operator delete(void *)
//{
//    mangled_ppc("??3hkLocalFrame@@SAXPAX@Z");
//};

//public: virtual hkLocalFrame::~hkLocalFrame(void)
//{
//    mangled_ppc("??1hkLocalFrame@@UAA@XZ");
//};

//public: virtual char const * hkSimpleLocalFrame::getName(void) const
//{
//    mangled_ppc("?getName@hkSimpleLocalFrame@@UBAPBDXZ");
//};

//public: virtual class hkLocalFrame const * hkSimpleLocalFrame::getParentFrame(void) const
//{
//    mangled_ppc("?getParentFrame@hkSimpleLocalFrame@@UBAPBVhkLocalFrame@@XZ");
//};

//public: virtual void hkSimpleLocalFrame::setParentFrame(class hkLocalFrame const *)
//{
//    mangled_ppc("?setParentFrame@hkSimpleLocalFrame@@UAAXPBVhkLocalFrame@@@Z");
//};

//public: virtual class hkLocalFrameGroup const * hkSimpleLocalFrame::getGroup(void) const
//{
//    mangled_ppc("?getGroup@hkSimpleLocalFrame@@UBAPBVhkLocalFrameGroup@@XZ");
//};

//merged_83EB40E0
//{
//    mangled_ppc("merged_83EB40E0");
//};

//public: static void hkSimpleLocalFrame::operator delete(void *)
//{
//    mangled_ppc("??3hkSimpleLocalFrame@@SAXPAX@Z");
//};

//public: hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>::hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkLocalFrame@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkLocalFrame *>::hkArrayBase<class hkLocalFrame *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkLocalFrame@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: char const * hkStringPtr::operator char const *(void) const
//{
//    mangled_ppc("??BhkStringPtr@@QBAPBDXZ");
//};

