#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkbase\hkBitFieldClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkInternalClassMember const hkBitField::Members[] =
{
    { "words", 0, 0, 22, 8, 0, 0, offsetof(hkBitField, m_words), 0 },
    { "numBits", 0, 0, 7, 0, 0, 0, offsetof(hkBitField, m_numBits), 0 }
};

hkClass const hkBitFieldClass(
    "hkBitField", 0, sizeof(hkBitField), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkBitField::Members), 2,
    0, 0, 0, 0);

hkClass const & hkBitField::staticClass()
{
    return hkBitFieldClass;
}

void finishLoadedObjecthkBitField(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkBitField(flag);
}

void cleanupLoadedObjecthkBitField(void * object)
{
    static_cast<hkBitField *>(object)->~hkBitField();
}

hkTypeInfo const hkBitFieldTypeInfo("hkBitField", finishLoadedObjecthkBitField, cleanupLoadedObjecthkBitField, 0);


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkBitField::Members; // "?Members@hkBitField@@2QBUhkInternalClassMember@@B"
// class hkClass const hkBitFieldClass; // "?hkBitFieldClass@@3VhkClass@@B"
// class hkTypeInfo const hkBitFieldTypeInfo; // "?hkBitFieldTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkBitField::staticClass(void);
// void finishLoadedObjecthkBitField(void *, int);
// void cleanupLoadedObjecthkBitField(void *);
// public: static void * hkBitField::operator new(unsigned int, void *);
// public: hkBitField::hkBitField(class hkFinishLoadedObjectFlag);
// public: void * hkBitField::`scalar deleting destructor'(unsigned int);
// public: static void hkBitField::operator delete(void *);
// public: hkBitField::~hkBitField(void);
// public: hkArray<unsigned int, struct hkContainerHeapAllocator>::hkArray<unsigned int, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<unsigned int>::hkArrayBase<unsigned int>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkBitField::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkBitField@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkBitField(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkBitField@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkBitField(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkBitField@@YAXPAX@Z");
//};

//public: static void * hkBitField::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkBitField@@SAPAXIPAX@Z");
//};

//public: hkBitField::hkBitField(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkBitField@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkBitField::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkBitField@@QAAPAXI@Z");
//};

//public: static void hkBitField::operator delete(void *)
//{
//    mangled_ppc("??3hkBitField@@SAXPAX@Z");
//};

//public: hkBitField::~hkBitField(void)
//{
//    mangled_ppc("??1hkBitField@@QAA@XZ");
//};

//public: hkArray<unsigned int, struct hkContainerHeapAllocator>::hkArray<unsigned int, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@IUhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<unsigned int>::hkArrayBase<unsigned int>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@I@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

