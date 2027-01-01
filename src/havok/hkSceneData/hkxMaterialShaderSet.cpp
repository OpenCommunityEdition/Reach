/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkSceneData\hkxMaterialShaderSet.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkxMaterialShaderSet::hkxMaterialShaderSet()
{
}

hkxMaterialShaderSet::hkxMaterialShaderSet(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_shaders(flag)
{
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxMaterialShaderSet::`RTTI Complete Object Locator'; // "??_R4hkxMaterialShaderSet@@6B@"
// hkxMaterialShaderSet::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxMaterialShaderSet@@8"
// hkxMaterialShaderSet::`RTTI Base Class Array'; // "??_R2hkxMaterialShaderSet@@8"
// hkxMaterialShaderSet::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxMaterialShaderSet@@8"
// class hkxMaterialShaderSet::`RTTI Type Descriptor'; // "??_R0?AVhkxMaterialShaderSet@@@8"

// public: hkxMaterialShaderSet::hkxMaterialShaderSet(void);
// public: hkxMaterialShaderSet::hkxMaterialShaderSet(class hkFinishLoadedObjectFlag);
// merged_848558C8;
// public: static void hkxMaterialShaderSet::operator delete(void *);
// public: virtual hkxMaterialShaderSet::~hkxMaterialShaderSet(void);
// public: hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::hkArrayBase<class hkRefPtr<class hkxMaterialShader> >(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::hkArrayBase<class hkRefPtr<class hkxMaterialShader> >(void);
// public: hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::~hkArrayBase<class hkRefPtr<class hkxMaterialShader> >(void);
// public: void hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::clear(void);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMaterialShader> >(class hkRefPtr<class hkxMaterialShader> *, int, struct hkTraitBool<0>);
// public: void * hkRefPtr<class hkxMaterialShader>::`scalar deleting destructor'(unsigned int);
// public: static void hkRefPtr<class hkxMaterialShader>::operator delete(void *);
// public: hkRefPtr<class hkxMaterialShader>::~hkRefPtr<class hkxMaterialShader>(void);

//public: hkxMaterialShaderSet::hkxMaterialShaderSet(void)
//{
//    mangled_ppc("??0hkxMaterialShaderSet@@QAA@XZ");
//};

//public: hkxMaterialShaderSet::hkxMaterialShaderSet(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxMaterialShaderSet@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848558C8
//{
//    mangled_ppc("merged_848558C8");
//};

//public: static void hkxMaterialShaderSet::operator delete(void *)
//{
//    mangled_ppc("??3hkxMaterialShaderSet@@SAXPAX@Z");
//};

//public: virtual hkxMaterialShaderSet::~hkxMaterialShaderSet(void)
//{
//    mangled_ppc("??1hkxMaterialShaderSet@@UAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxMaterialShader@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxMaterialShader@@@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::hkArrayBase<class hkRefPtr<class hkxMaterialShader> >(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxMaterialShader@@@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::hkArrayBase<class hkRefPtr<class hkxMaterialShader> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxMaterialShader@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxMaterialShader@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::~hkArrayBase<class hkRefPtr<class hkxMaterialShader> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxMaterialShader@@@@@@QAA@XZ");
//};

//public: void hkArray<class hkRefPtr<class hkxMaterialShader>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxMaterialShader@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxMaterialShader@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxMaterialShader@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMaterialShader> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxMaterialShader@@@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMaterialShader> >(class hkRefPtr<class hkxMaterialShader> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxMaterialShader@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxMaterialShader@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkRefPtr<class hkxMaterialShader>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxMaterialShader@@@@QAAPAXI@Z");
//};

//public: static void hkRefPtr<class hkxMaterialShader>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxMaterialShader@@@@SAXPAX@Z");
//};

//public: hkRefPtr<class hkxMaterialShader>::~hkRefPtr<class hkxMaterialShader>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxMaterialShader@@@@QAA@XZ");
//};

