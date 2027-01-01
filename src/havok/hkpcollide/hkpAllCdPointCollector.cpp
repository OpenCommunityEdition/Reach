/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkAlgorithm.h"
#include "havok\hkpcollide\hkpAllCdPointCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpAllCdPointCollector::addCdPoint(hkpCdPoint const & point)
{
    hkpRootCdPoint & hit = m_hits.expandOne();
    hit.m_contact = point.m_contact;
    hit.m_rootCollidableA = point.m_cdBodyA.getRootCollidable();
    hit.m_shapeKeyA = point.m_cdBodyA.getShapeKey();
    hit.m_rootCollidableB = point.m_cdBodyB.getRootCollidable();
    hit.m_shapeKeyB = point.m_cdBodyB.getShapeKey();
}

void hkpAllCdPointCollector::sortHits()
{
    hkAlgorithm::quickSort(m_hits.begin(), m_hits.getSize());
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpAllCdPointCollector::addCdPoint(struct hkpCdPoint const &);
// public: void hkpAllCdPointCollector::sortHits(void);
// public: struct hkpRootCdPoint & hkArray<struct hkpRootCdPoint, struct hkContainerHeapAllocator>::expandOne(void);
// public: struct hkpRootCdPoint & hkArrayBase<struct hkpRootCdPoint>::_expandOne(class hkMemoryAllocator &);
// public: struct hkpRootCdPoint * hkArrayBase<struct hkpRootCdPoint>::begin(void);
// void hkAlgorithm::quickSort<struct hkpRootCdPoint>(struct hkpRootCdPoint *, int);
// public: static void hkArrayUtil::construct<struct hkpRootCdPoint>(struct hkpRootCdPoint *, int, struct hkTraitBool<0>);
// void hkAlgorithm::quickSort<struct hkpRootCdPoint, class hkAlgorithm::less<struct hkpRootCdPoint> >(struct hkpRootCdPoint *, int, class hkAlgorithm::less<struct hkpRootCdPoint>);
// void hkAlgorithm::quickSortRecursive<struct hkpRootCdPoint, class hkAlgorithm::less<struct hkpRootCdPoint> >(struct hkpRootCdPoint *, int, int, class hkAlgorithm::less<struct hkpRootCdPoint>);
// public: struct hkpRootCdPoint & hkpRootCdPoint::operator=(struct hkpRootCdPoint const &);
// public: int hkAlgorithm::less<struct hkpRootCdPoint>::operator()(struct hkpRootCdPoint const &, struct hkpRootCdPoint const &);
// public: class hkBool hkpRootCdPoint::operator<(struct hkpRootCdPoint const &) const;

//public: virtual void hkpAllCdPointCollector::addCdPoint(struct hkpCdPoint const &)
//{
//    mangled_ppc("?addCdPoint@hkpAllCdPointCollector@@UAAXABUhkpCdPoint@@@Z");
//};

//public: void hkpAllCdPointCollector::sortHits(void)
//{
//    mangled_ppc("?sortHits@hkpAllCdPointCollector@@QAAXXZ");
//};

//public: struct hkpRootCdPoint & hkArray<struct hkpRootCdPoint, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UhkpRootCdPoint@@UhkContainerHeapAllocator@@@@QAAAAUhkpRootCdPoint@@XZ");
//};

//public: struct hkpRootCdPoint & hkArrayBase<struct hkpRootCdPoint>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UhkpRootCdPoint@@@@QAAAAUhkpRootCdPoint@@AAVhkMemoryAllocator@@@Z");
//};

//public: struct hkpRootCdPoint * hkArrayBase<struct hkpRootCdPoint>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@UhkpRootCdPoint@@@@QAAPAUhkpRootCdPoint@@XZ");
//};

//void hkAlgorithm::quickSort<struct hkpRootCdPoint>(struct hkpRootCdPoint *, int)
//{
//    mangled_ppc("??$quickSort@UhkpRootCdPoint@@@hkAlgorithm@@YAXPAUhkpRootCdPoint@@H@Z");
//};

//public: static void hkArrayUtil::construct<struct hkpRootCdPoint>(struct hkpRootCdPoint *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UhkpRootCdPoint@@@hkArrayUtil@@SAXPAUhkpRootCdPoint@@HU?$hkTraitBool@$0A@@@@Z");
//};

//void hkAlgorithm::quickSort<struct hkpRootCdPoint, class hkAlgorithm::less<struct hkpRootCdPoint> >(struct hkpRootCdPoint *, int, class hkAlgorithm::less<struct hkpRootCdPoint>)
//{
//    mangled_ppc("??$quickSort@UhkpRootCdPoint@@V?$less@UhkpRootCdPoint@@@hkAlgorithm@@@hkAlgorithm@@YAXPAUhkpRootCdPoint@@HV?$less@UhkpRootCdPoint@@@0@@Z");
//};

//void hkAlgorithm::quickSortRecursive<struct hkpRootCdPoint, class hkAlgorithm::less<struct hkpRootCdPoint> >(struct hkpRootCdPoint *, int, int, class hkAlgorithm::less<struct hkpRootCdPoint>)
//{
//    mangled_ppc("??$quickSortRecursive@UhkpRootCdPoint@@V?$less@UhkpRootCdPoint@@@hkAlgorithm@@@hkAlgorithm@@YAXPAUhkpRootCdPoint@@HHV?$less@UhkpRootCdPoint@@@0@@Z");
//};

//public: struct hkpRootCdPoint & hkpRootCdPoint::operator=(struct hkpRootCdPoint const &)
//{
//    mangled_ppc("??4hkpRootCdPoint@@QAAAAU0@ABU0@@Z");
//};

//public: int hkAlgorithm::less<struct hkpRootCdPoint>::operator()(struct hkpRootCdPoint const &, struct hkpRootCdPoint const &)
//{
//    mangled_ppc("??R?$less@UhkpRootCdPoint@@@hkAlgorithm@@QAAHABUhkpRootCdPoint@@0@Z");
//};

//public: class hkBool hkpRootCdPoint::operator<(struct hkpRootCdPoint const &) const
//{
//    mangled_ppc("??MhkpRootCdPoint@@QBA?AVhkBool@@ABU0@@Z");
//};

