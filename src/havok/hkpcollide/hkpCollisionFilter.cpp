/* ---------- headers */

#include "havok\hkpcollide\hkpCollisionFilter.h"

#include "havok/hkbase/hkError.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpCollisionFilter::hkpCollisionFilter()
    : m_type(HK_FILTER_UNKNOWN)
{
}

int hkpCollisionFilter::numShapeKeyHitsLimitBreached(hkpCollisionInput const &, hkpCdBody const &, hkpCdBody const &,
    hkpBvTreeShape const *, hkAabb &, unsigned int *, int capacity) const
{
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "Critical peformance warning: hkpBvTreeShape::queryAabb() returned more than 4K hkpShapeKey hits. "
                  "All shapes above 4K are dropped. Consider implementing a custom handler for this case.";
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xad87baca, buffer,
            ".\\Filter\\hkpCollisionFilter.cpp", 25);
    }
    return capacity;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpCollisionFilter::hkpCollisionFilter(void);
// public: virtual int hkpCollisionFilter::numShapeKeyHitsLimitBreached(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpBvTreeShape const *, class hkAabb &, unsigned int *, int) const;
// public: hkEnum<enum hkpCollisionFilter::hkpFilterType, unsigned int>::hkEnum<enum hkpCollisionFilter::hkpFilterType, unsigned int>(enum hkpCollisionFilter::hkpFilterType);

//public: hkpCollisionFilter::hkpCollisionFilter(void)
//{
//    mangled_ppc("??0hkpCollisionFilter@@QAA@XZ");
//};

//public: virtual int hkpCollisionFilter::numShapeKeyHitsLimitBreached(struct hkpCollisionInput const &, class hkpCdBody const &, class hkpCdBody const &, class hkpBvTreeShape const *, class hkAabb &, unsigned int *, int) const
//{
//    mangled_ppc("?numShapeKeyHitsLimitBreached@hkpCollisionFilter@@UBAHABUhkpCollisionInput@@ABVhkpCdBody@@1PBVhkpBvTreeShape@@AAVhkAabb@@PAIH@Z");
//};

//public: hkEnum<enum hkpCollisionFilter::hkpFilterType, unsigned int>::hkEnum<enum hkpCollisionFilter::hkpFilterType, unsigned int>(enum hkpCollisionFilter::hkpFilterType)
//{
//    mangled_ppc("??0?$hkEnum@W4hkpFilterType@hkpCollisionFilter@@I@@QAA@W4hkpFilterType@hkpCollisionFilter@@@Z");
//};

