/* ---------- headers */

#include "havok\hkpcollide\hkpLinkedCollidableClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpLinkedCollidable::Members[] =
{
    { "collisionEntries", 0, 0, 22, 0, 0, 1024, offsetof(hkpLinkedCollidable, m_collisionEntries), 0 }
};

hkClass const hkpLinkedCollidableClass(
    "hkpLinkedCollidable", &hkpCollidableClass, sizeof(hkpLinkedCollidable), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinkedCollidable::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpLinkedCollidable::staticClass()
{
    return hkpLinkedCollidableClass;
}

void finishLoadedObjecthkpLinkedCollidable(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinkedCollidable(flag);
}

void cleanupLoadedObjecthkpLinkedCollidable(void * object)
{
    static_cast<hkpLinkedCollidable *>(object)->~hkpLinkedCollidable();
}

hkTypeInfo const hkpLinkedCollidableTypeInfo("hkpLinkedCollidable", finishLoadedObjecthkpLinkedCollidable, cleanupLoadedObjecthkpLinkedCollidable, 0);

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpLinkedCollidable::Members; // "?Members@hkpLinkedCollidable@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpLinkedCollidableClass; // "?hkpLinkedCollidableClass@@3VhkClass@@B"
// class hkTypeInfo const hkpLinkedCollidableTypeInfo; // "?hkpLinkedCollidableTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpLinkedCollidable::staticClass(void);
// void finishLoadedObjecthkpLinkedCollidable(void *, int);
// void cleanupLoadedObjecthkpLinkedCollidable(void *);
// public: static void * hkpLinkedCollidable::operator new(unsigned int, void *);
// public: hkpLinkedCollidable::hkpLinkedCollidable(class hkFinishLoadedObjectFlag);
// public: void * hkpLinkedCollidable::`scalar deleting destructor'(unsigned int);
// public: static void hkpLinkedCollidable::operator delete(void *);
// public: hkpLinkedCollidable::~hkpLinkedCollidable(void);
// public: hkpCollidable::hkpCollidable(class hkFinishLoadedObjectFlag);
// public: hkpCdBody::hkpCdBody(void);
// public: hkpCollidable::BoundingVolumeData::BoundingVolumeData(class hkFinishLoadedObjectFlag);
// public: void hkpCollidable::BoundingVolumeData::invalidate(void);

//public: static class hkClass const & hkpLinkedCollidable::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpLinkedCollidable@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpLinkedCollidable(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpLinkedCollidable@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpLinkedCollidable(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpLinkedCollidable@@YAXPAX@Z");
//};

//public: static void * hkpLinkedCollidable::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpLinkedCollidable@@SAPAXIPAX@Z");
//};

//public: hkpLinkedCollidable::hkpLinkedCollidable(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpLinkedCollidable@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkpLinkedCollidable::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkpLinkedCollidable@@QAAPAXI@Z");
//};

//public: static void hkpLinkedCollidable::operator delete(void *)
//{
//    mangled_ppc("??3hkpLinkedCollidable@@SAXPAX@Z");
//};

//public: hkpLinkedCollidable::~hkpLinkedCollidable(void)
//{
//    mangled_ppc("??1hkpLinkedCollidable@@QAA@XZ");
//};

//public: hkpCollidable::hkpCollidable(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpCollidable@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpCdBody::hkpCdBody(void)
//{
//    mangled_ppc("??0hkpCdBody@@QAA@XZ");
//};

//public: hkpCollidable::BoundingVolumeData::BoundingVolumeData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0BoundingVolumeData@hkpCollidable@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkpCollidable::BoundingVolumeData::invalidate(void)
//{
//    mangled_ppc("?invalidate@BoundingVolumeData@hkpCollidable@@QAAXXZ");
//};

