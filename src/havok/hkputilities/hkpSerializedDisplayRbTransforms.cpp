#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkputilities\hkpSerializedDisplayRbTransforms.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpRigidBody.h"

hkpSerializedDisplayRbTransforms::~hkpSerializedDisplayRbTransforms()
{
    int const count = m_transforms.getSize();
    for (int i = 0; i < count; ++i)
    {
        m_transforms[i].m_rb->removeReference();
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual hkpSerializedDisplayRbTransforms::~hkpSerializedDisplayRbTransforms(void);
// public: struct hkpSerializedDisplayRbTransforms::DisplayTransformPair & hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::operator[](int);
// public: int hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::getSize(void) const;
// public: hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>::~hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::~hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>(void);
// public: void hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>(struct hkpSerializedDisplayRbTransforms::DisplayTransformPair *, int, struct hkTraitBool<0>);

//public: virtual hkpSerializedDisplayRbTransforms::~hkpSerializedDisplayRbTransforms(void)
//{
//    mangled_ppc("??1hkpSerializedDisplayRbTransforms@@UAA@XZ");
//};

//public: struct hkpSerializedDisplayRbTransforms::DisplayTransformPair & hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QAAAAUDisplayTransformPair@hkpSerializedDisplayRbTransforms@@H@Z");
//};

//public: int hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QBAHXZ");
//};

//public: hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>::~hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::~hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>(struct hkpSerializedDisplayRbTransforms::DisplayTransformPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@hkArrayUtil@@SAXPAUDisplayTransformPair@hkpSerializedDisplayRbTransforms@@HU?$hkTraitBool@$0A@@@@Z");
//};

