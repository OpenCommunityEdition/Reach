/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintChainInstanceAction.h"

#include "havok/hkpdynamics/hkpConstraintChainInstance.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Constraint\\Chain\\hkpConstraintChainInstanceAction.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpConstraintChainInstanceAction::applyAction(hkStepInfo const & step)
{
#line 18
    HK_ASSERT2(0xad5677dd, getConstraintInstance()->getOwner() != HK_NULL, "Constraint was not added to the world.");
}

hkpAction * hkpConstraintChainInstanceAction::clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const
{
#line 23
    HK_ASSERT2(0xad7765dd, false, "Cloning of hkpConstraintChainInstanceAction not supported.");
    return HK_NULL;
}

void hkpConstraintChainInstanceAction::entityRemovedCallback(hkpEntity * entity)
{
#line 29
    HK_ASSERT(0xad000227, getWorld());
    getConstraintInstance()->entityRemovedCallback(entity);
}

void hkpConstraintChainInstanceAction::getEntities(hkArray<hkpEntity *> & entities)
{
    entities = getConstraintInstance()->m_chainedEntities;
}

hkpConstraintChainInstance * hkpConstraintChainInstanceAction::getConstraintInstance()
{
    return m_constraintInstance;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpConstraintChainInstanceAction::applyAction(class hkStepInfo const &);
// public: virtual class hkpAction * hkpConstraintChainInstanceAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const;
// public: virtual void hkpConstraintChainInstanceAction::entityRemovedCallback(class hkpEntity *);
// public: virtual void hkpConstraintChainInstanceAction::getEntities(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> &);
// public: class hkpConstraintChainInstance * hkpConstraintChainInstanceAction::getConstraintInstance(void);
// public: class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> & hkArray<class hkpEntity *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &);
// protected: class hkArrayBase<class hkpEntity *> & hkArrayBase<class hkpEntity *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpEntity *> const &, struct hkTraitBool<1>);
// public: static void hkArrayBase<class hkpEntity *>::copy(class hkpEntity **, class hkpEntity *const *, int);

//public: virtual void hkpConstraintChainInstanceAction::applyAction(class hkStepInfo const &)
//{
//    mangled_ppc("?applyAction@hkpConstraintChainInstanceAction@@UAAXABVhkStepInfo@@@Z");
//};

//public: virtual class hkpAction * hkpConstraintChainInstanceAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const
//{
//    mangled_ppc("?clone@hkpConstraintChainInstanceAction@@UBAPAVhkpAction@@ABV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@ABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpConstraintChainInstanceAction::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpConstraintChainInstanceAction@@UAAXPAVhkpEntity@@@Z");
//};

//public: virtual void hkpConstraintChainInstanceAction::getEntities(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getEntities@hkpConstraintChainInstanceAction@@UAAXAAV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: class hkpConstraintChainInstance * hkpConstraintChainInstanceAction::getConstraintInstance(void)
//{
//    mangled_ppc("?getConstraintInstance@hkpConstraintChainInstanceAction@@QAAPAVhkpConstraintChainInstance@@XZ");
//};

//public: class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> & hkArray<class hkpEntity *, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//protected: class hkArrayBase<class hkpEntity *> & hkArrayBase<class hkpEntity *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkpEntity *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PAVhkpEntity@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayBase<class hkpEntity *>::copy(class hkpEntity **, class hkpEntity *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PAVhkpEntity@@@@SAXPAPAVhkpEntity@@PBQAV2@H@Z");
//};

