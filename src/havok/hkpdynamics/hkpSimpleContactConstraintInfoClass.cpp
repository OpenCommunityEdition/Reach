/* ---------- headers */

#include "havok\hkpdynamics\hkpSimpleContactConstraintInfoClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpSimpleContactConstraintDataInfoClass_Members[] =
{
    { "flags", 0, 0, 6, 0, 0, 256, offsetof(hkpSimpleContactConstraintDataInfo, m_flags), 0 },
    { "index", 0, 0, 6, 0, 0, 0, offsetof(hkpSimpleContactConstraintDataInfo, m_index), 0 },
    { "data", 0, 0, 8, 0, 7, 0, offsetof(hkpSimpleContactConstraintDataInfo, m_data), 0 }
};

hkClass const hkpSimpleContactConstraintDataInfoClass(
    "hkpSimpleContactConstraintDataInfo", 0, sizeof(hkpSimpleContactConstraintDataInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSimpleContactConstraintDataInfoClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpSimpleContactConstraintDataInfo::staticClass()
{
    return hkpSimpleContactConstraintDataInfoClass;
}

void finishLoadedObjecthkpSimpleContactConstraintDataInfo(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSimpleContactConstraintDataInfo(flag);
}

void cleanupLoadedObjecthkpSimpleContactConstraintDataInfo(void * object)
{
    static_cast<hkpSimpleContactConstraintDataInfo *>(object)->~hkpSimpleContactConstraintDataInfo();
}

hkTypeInfo const hkpSimpleContactConstraintDataInfoTypeInfo("hkpSimpleContactConstraintDataInfo", finishLoadedObjecthkpSimpleContactConstraintDataInfo, cleanupLoadedObjecthkpSimpleContactConstraintDataInfo, 0);


/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpSimpleContactConstraintDataInfoClass; // "?hkpSimpleContactConstraintDataInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSimpleContactConstraintDataInfoTypeInfo; // "?hkpSimpleContactConstraintDataInfoTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSimpleContactConstraintDataInfo::staticClass(void);
// void finishLoadedObjecthkpSimpleContactConstraintDataInfo(void *, int);
// void cleanupLoadedObjecthkpSimpleContactConstraintDataInfo(void *);
// public: static void * hkpSimpleContactConstraintDataInfo::operator new(unsigned int, void *);
// public: hkpSimpleContactConstraintDataInfo::hkpSimpleContactConstraintDataInfo(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpSimpleContactConstraintDataInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSimpleContactConstraintDataInfo@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSimpleContactConstraintDataInfo(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSimpleContactConstraintDataInfo@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSimpleContactConstraintDataInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSimpleContactConstraintDataInfo@@YAXPAX@Z");
//};

//public: static void * hkpSimpleContactConstraintDataInfo::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpSimpleContactConstraintDataInfo@@SAPAXIPAX@Z");
//};

//public: hkpSimpleContactConstraintDataInfo::hkpSimpleContactConstraintDataInfo(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSimpleContactConstraintDataInfo@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

