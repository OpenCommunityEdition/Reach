/* ---------- headers */

#include "havok\hkpcollide\hkpNullCollisionFilterClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpNullCollisionFilterClass(
    "hkpNullCollisionFilter", &hkpCollisionFilterClass, sizeof(hkpNullCollisionFilter), 0, 0, 0, 0,
    0, 0,
    0, 0, 0, 0);

hkClass const & hkpNullCollisionFilter::staticClass()
{
    return hkpNullCollisionFilterClass;
}

void finishLoadedObjecthkpNullCollisionFilter(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpNullCollisionFilter(flag);
}

void cleanupLoadedObjecthkpNullCollisionFilter(void * object)
{
    static_cast<hkpNullCollisionFilter *>(object)->~hkpNullCollisionFilter();
}

void const * getVtablehkpNullCollisionFilter()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpNullCollisionFilter)];
    } storage;
    new (storage.bytes) hkpNullCollisionFilter(flag);
    return storage.vtable;
}

hkTypeInfo const hkpNullCollisionFilterTypeInfo("hkpNullCollisionFilter", finishLoadedObjecthkpNullCollisionFilter, cleanupLoadedObjecthkpNullCollisionFilter, getVtablehkpNullCollisionFilter());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpNullCollisionFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpNullCollisionFilter@@6BhkpRayCollidableFilter@@@"
// const hkpNullCollisionFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpNullCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpNullCollisionFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpNullCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpNullCollisionFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpNullCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpNullCollisionFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpNullCollisionFilter@@6BhkReferencedObject@@@"
// const hkpNullCollisionFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpNullCollisionFilter@@6BhkReferencedObject@@@"
// hkpNullCollisionFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpNullCollisionFilter@@8"
// hkpNullCollisionFilter::`RTTI Base Class Array'; // "??_R2hkpNullCollisionFilter@@8"
// hkpNullCollisionFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpNullCollisionFilter@@8"
// const hkpNullCollisionFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpNullCollisionFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpNullCollisionFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpNullCollisionFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpNullCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpNullCollisionFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpNullCollisionFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpNullCollisionFilter@@6BhkpRayCollidableFilter@@@"
// class hkpNullCollisionFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpNullCollisionFilter@@@8"
// class hkClass const hkpNullCollisionFilterClass; // "?hkpNullCollisionFilterClass@@3VhkClass@@B"
// class hkTypeInfo const hkpNullCollisionFilterTypeInfo; // "?hkpNullCollisionFilterTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpNullCollisionFilter::staticClass(void);
// void finishLoadedObjecthkpNullCollisionFilter(void *, int);
// void cleanupLoadedObjecthkpNullCollisionFilter(void *);
// void const * getVtablehkpNullCollisionFilter(void);
// public: hkpNullCollisionFilter::hkpNullCollisionFilter(class hkFinishLoadedObjectFlag);
// public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const;
// public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const;
// public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const;
// public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const;
// merged_83F772A0;
// [thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpNullCollisionFilter::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpNullCollisionFilter@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpNullCollisionFilter(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpNullCollisionFilter@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpNullCollisionFilter(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpNullCollisionFilter@@YAXPAX@Z");
//};

//void const * getVtablehkpNullCollisionFilter(void)
//{
//    mangled_ppc("?getVtablehkpNullCollisionFilter@@YAPBXXZ");
//};

//public: hkpNullCollisionFilter::hkpNullCollisionFilter(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpNullCollisionFilter@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(class hkpCollidable const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpNullCollisionFilter@@UBA?AVhkBool@@ABVhkpCollidable@@0@Z");
//};

//public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpNullCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpShapeContainer const &, class hkpShapeContainer const &, unsigned int, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpNullCollisionFilter@@UBA?AVhkBool@@ABUhkpCollisionInput@@ABVhkpCdBody@@1ABVhkpShapeContainer@@2II@Z");
//};

//public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpShapeRayCastInput const &, class hkpShape const &, class hkpShapeContainer const &, unsigned int) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpNullCollisionFilter@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@ABVhkpShape@@ABVhkpShapeContainer@@I@Z");
//};

//public: virtual class hkBool hkpNullCollisionFilter::isCollisionEnabled(struct hkpWorldRayCastInput const &, class hkpCollidable const &) const
//{
//    mangled_ppc("?isCollisionEnabled@hkpNullCollisionFilter@@UBA?AVhkBool@@ABUhkpWorldRayCastInput@@ABVhkpCollidable@@@Z");
//};

//merged_83F772A0
//{
//    mangled_ppc("merged_83F772A0");
//};

//[thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpNullCollisionFilter@@WBE@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpNullCollisionFilter@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpNullCollisionFilter@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpNullCollisionFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpNullCollisionFilter@@WBA@AAPAXI@Z");
//};

