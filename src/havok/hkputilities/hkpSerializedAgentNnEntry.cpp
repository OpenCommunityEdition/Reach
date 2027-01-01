/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkputilities\hkpSerializedAgentNnEntry.h"

#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

hkpSerializedAgentNnEntry::~hkpSerializedAgentNnEntry()
{
    if (m_bodyA)
    {
        m_bodyA->removeReference();
    }
    if (m_bodyB)
    {
        m_bodyB->removeReference();
    }
}

hkpSerializedTrack1nInfo::~hkpSerializedTrack1nInfo()
{
    if ((m_sectors.getCapacityAndFlags() & hkArray<hkpAgent1nSector *>::DONT_DEALLOCATE_FLAG) == 0)
    {
        for (int i = 0; i < m_sectors.getSize(); ++i)
        {
            delete m_sectors[i];
        }
    }
    if ((m_subTracks.getCapacityAndFlags() & hkArray<hkpSerializedSubTrack1nInfo *>::DONT_DEALLOCATE_FLAG) == 0)
    {
        for (int i = 0; i < m_subTracks.getSize(); ++i)
        {
            hkpSerializedSubTrack1nInfo * subTrack = m_subTracks[i];
            delete subTrack;
        }
    }
}

/* ---------- reverse engineering */

// public: virtual hkpSerializedAgentNnEntry::~hkpSerializedAgentNnEntry(void);
// public: hkpSerializedTrack1nInfo::~hkpSerializedTrack1nInfo(void);
// public: static void hkpAgent1nSector::operator delete(void *);
// public: struct hkpAgent1nSector *& hkArrayBase<struct hkpAgent1nSector *>::operator[](int);
// public: int hkArrayBase<struct hkpAgent1nSector *>::getSize(void) const;
// public: int hkArrayBase<struct hkpAgent1nSector *>::getCapacityAndFlags(void) const;
// public: hkArray<struct hkpAgent1nSector *, struct hkContainerHeapAllocator>::~hkArray<struct hkpAgent1nSector *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpAgent1nSector *>::~hkArrayBase<struct hkpAgent1nSector *>(void);
// public: struct hkpSerializedSubTrack1nInfo *& hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::operator[](int);
// public: int hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::getSize(void) const;
// public: int hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::getCapacityAndFlags(void) const;
// public: hkArray<struct hkpSerializedSubTrack1nInfo *, struct hkContainerHeapAllocator>::~hkArray<struct hkpSerializedSubTrack1nInfo *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::~hkArrayBase<struct hkpSerializedSubTrack1nInfo *>(void);
// public: hkArray<class hkContactPoint, struct hkContainerHeapAllocator>::~hkArray<class hkContactPoint, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkContactPoint>::~hkArrayBase<class hkContactPoint>(void);
// public: void hkArray<struct hkpAgent1nSector *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkpSerializedSubTrack1nInfo *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkContactPoint, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpAgent1nSector *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkContactPoint>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpAgent1nSector *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpAgent1nSector *>::clear(void);
// public: int hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::clear(void);
// public: int hkArrayBase<class hkContactPoint>::getCapacity(void) const;
// public: void hkArrayBase<class hkContactPoint>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpAgent1nSector *>(struct hkpAgent1nSector **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<struct hkpSerializedSubTrack1nInfo *>(struct hkpSerializedSubTrack1nInfo **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<class hkContactPoint>(class hkContactPoint *, int, struct hkTraitBool<0>);

//public: virtual hkpSerializedAgentNnEntry::~hkpSerializedAgentNnEntry(void)
//{
//    mangled_ppc("??1hkpSerializedAgentNnEntry@@UAA@XZ");
//};

//public: hkpSerializedTrack1nInfo::~hkpSerializedTrack1nInfo(void)
//{
//    mangled_ppc("??1hkpSerializedTrack1nInfo@@QAA@XZ");
//};

//public: static void hkpAgent1nSector::operator delete(void *)
//{
//    mangled_ppc("??3hkpAgent1nSector@@SAXPAX@Z");
//};

//public: struct hkpAgent1nSector *& hkArrayBase<struct hkpAgent1nSector *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUhkpAgent1nSector@@@@QAAAAPAUhkpAgent1nSector@@H@Z");
//};

//public: int hkArrayBase<struct hkpAgent1nSector *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUhkpAgent1nSector@@@@QBAHXZ");
//};

//public: int hkArrayBase<struct hkpAgent1nSector *>::getCapacityAndFlags(void) const
//{
//    mangled_ppc("?getCapacityAndFlags@?$hkArrayBase@PAUhkpAgent1nSector@@@@QBAHXZ");
//};

//public: hkArray<struct hkpAgent1nSector *, struct hkContainerHeapAllocator>::~hkArray<struct hkpAgent1nSector *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUhkpAgent1nSector@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpAgent1nSector *>::~hkArrayBase<struct hkpAgent1nSector *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUhkpAgent1nSector@@@@QAA@XZ");
//};

//public: struct hkpSerializedSubTrack1nInfo *& hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QAAAAPAUhkpSerializedSubTrack1nInfo@@H@Z");
//};

//public: int hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QBAHXZ");
//};

//public: int hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::getCapacityAndFlags(void) const
//{
//    mangled_ppc("?getCapacityAndFlags@?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QBAHXZ");
//};

//public: hkArray<struct hkpSerializedSubTrack1nInfo *, struct hkContainerHeapAllocator>::~hkArray<struct hkpSerializedSubTrack1nInfo *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUhkpSerializedSubTrack1nInfo@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::~hkArrayBase<struct hkpSerializedSubTrack1nInfo *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QAA@XZ");
//};

//public: hkArray<class hkContactPoint, struct hkContainerHeapAllocator>::~hkArray<class hkContactPoint, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkContactPoint@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkContactPoint>::~hkArrayBase<class hkContactPoint>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkContactPoint@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpAgent1nSector *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUhkpAgent1nSector@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkpSerializedSubTrack1nInfo *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUhkpSerializedSubTrack1nInfo@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkContactPoint, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkContactPoint@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpAgent1nSector *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUhkpAgent1nSector@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkContactPoint>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkContactPoint@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpAgent1nSector *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUhkpAgent1nSector@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpAgent1nSector *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUhkpAgent1nSector@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpSerializedSubTrack1nInfo *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUhkpSerializedSubTrack1nInfo@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkContactPoint>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkContactPoint@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkContactPoint>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkContactPoint@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpAgent1nSector *>(struct hkpAgent1nSector **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUhkpAgent1nSector@@@hkArrayUtil@@SAXPAPAUhkpAgent1nSector@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpSerializedSubTrack1nInfo *>(struct hkpSerializedSubTrack1nInfo **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUhkpSerializedSubTrack1nInfo@@@hkArrayUtil@@SAXPAPAUhkpSerializedSubTrack1nInfo@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkContactPoint>(class hkContactPoint *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@VhkContactPoint@@@hkArrayUtil@@SAXPAVhkContactPoint@@HU?$hkTraitBool@$0A@@@@Z");
//};

