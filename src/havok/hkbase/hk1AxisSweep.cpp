/* ---------- headers */

#include "havok\hkbase\hk1AxisSweep.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkRadixSort.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Algorithm\\Collide\\1AxisSweep\\hk1AxisSweep.cpp"

hkUint32 hkRealToOrderedUint(float const & value)
{
    int bits = *reinterpret_cast<int const *>(&value);
    return ((bits >> 31) | 0x80000000) ^ bits;
}

void hk1AxisSweep::AabbInt::set(hkAabb const & aabb, int key)
{
    m_min[0] = hkRealToOrderedUint(aabb.m_min(0)) >> 1;
    m_min[1] = hkRealToOrderedUint(aabb.m_min(1)) >> 1;
    m_min[2] = hkRealToOrderedUint(aabb.m_min(2)) >> 1;
    getKey() = key;
    m_max[0] = (hkRealToOrderedUint(aabb.m_max(0)) >> 1) + 1;
    m_max[1] = (hkRealToOrderedUint(aabb.m_max(1)) >> 1) + 1;
    m_max[2] = (hkRealToOrderedUint(aabb.m_max(2)) >> 1) + 1;
}

hkUint32 const & hk1AxisSweep::AabbInt::getKey() const
{
    hkUint32 const * values = m_min;
    return values[3];
}

hkUint32 hk1AxisSweep::AabbInt::yzDisjoint(AabbInt const & a, AabbInt const & b)
{
    hkUint32 dz0;
    {
        hkUint32 y1 = a.m_max[1] - b.m_min[1];
        hkUint32 dy0 = b.m_max[1] - a.m_min[1];
        hkUint32 dz1 = a.m_max[2] - b.m_min[2];
        dz0 = b.m_max[2] - a.m_min[2];
        hkUint32 combined = (y1 | dy0) | (dz1 | dz0);
        return combined & 0x80000000;
    }
}

template<bool flip>
hkKeyPair * hk1AxisSweep_appendPair(hk1AxisSweep::AabbInt const & a, hk1AxisSweep::AabbInt const & b,
    hkKeyPair * __restrict out, hkKeyPair const * __restrict end, hkPadSpu<int> & skipped)
{
    if (out < end)
    {
        if (!flip)
        {
            out->m_keyA = a.getKey();
            out->m_keyB = b.getKey();
        }
        else
        {
            out->m_keyA = b.getKey();
            out->m_keyB = a.getKey();
        }
        ++out;
    }
    else
    {
        skipped = skipped + 1;
    }
    return out;
}

template<bool flip>
hkKeyPair * hk1AxisSweep_scanList(hk1AxisSweep::AabbInt const & a, hk1AxisSweep::AabbInt const * __restrict b,
    hkKeyPair * __restrict out, hkKeyPair const * __restrict end, hkPadSpu<int> & skipped)
{
    hkUint32 maxX = a.m_max[0];
    while (b->m_min[0] < maxX)
    {
        int d0 = hk1AxisSweep::AabbInt::yzDisjoint(a, b[0]);
        int test1 = hk1AxisSweep::AabbInt::yzDisjoint(a, b[1]);
        int d2 = hk1AxisSweep::AabbInt::yzDisjoint(a, b[2]);
        int d3 = hk1AxisSweep::AabbInt::yzDisjoint(a, b[3]);
        if (!((d0 & test1) & (d2 & d3)))
        {
            if (!d0)
                out = hk1AxisSweep_appendPair<flip>(a, b[0], out, end, skipped);
            if (!test1 && b[1].m_min[0] <= maxX)
                out = hk1AxisSweep_appendPair<flip>(a, b[1], out, end, skipped);
            if (!d2 && b[2].m_min[0] <= maxX)
                out = hk1AxisSweep_appendPair<flip>(a, b[2], out, end, skipped);
            if (!d3 && b[3].m_min[0] <= maxX)
                out = hk1AxisSweep_appendPair<flip>(a, b[3], out, end, skipped);
        }
        b += 4;
    }
    return out;
}

int hk1AxisSweep::collide(AabbInt const * pa, int numA, AabbInt const * pb, int numB,
    hkKeyPair * __restrict pairs, int maxPairs, hkPadSpu<int> & skipped)
{
#line 107
    HK_ASSERT2(0xad8750aa, numA == 0 || pa[numA-1].m_min[0] != hkUint32(-1), "numA should not include the padding elements at the end.");
    HK_ASSERT2(0xad8756aa, numB == 0 || pb[numB-1].m_min[0] != hkUint32(-1), "numA should not include the padding elements at the end.");

    HK_ASSERT2(0xad8757aa, pa[numA+0].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad8758aa, pb[numB+0].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad8759aa, pa[numA+1].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad875aaa, pb[numB+1].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad875baa, pa[numA+2].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad87c5aa, pb[numB+2].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad875daa, pa[numA+3].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad875eaa, pb[numB+3].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");

    for (int i = 0; i < numA - 1; ++i)
    {
#line 121
        HK_ASSERT(0xf0341232, pa[i].m_min[0] <= pa[i+1].m_min[0]);
    }
    for (int i = 0; i < numB - 1; ++i)
    {
#line 122
        HK_ASSERT(0xf0341233, pb[i].m_min[0] <= pb[i+1].m_min[0]);
    }
    hkKeyPair const * end = pairs + maxPairs;
    hkKeyPair * out = pairs;
    skipped = 0;
    for (;;)
    {
        if (pa->m_min[0] > pb->m_min[0])
        {
            bool const flip = true;
            out = hk1AxisSweep_scanList<flip>(*pb, pa, out, end, skipped);
            ++pb;
            if (--numB <= 0)
                break;
        }
        else
        {
            bool const flip = false;
            out = hk1AxisSweep_scanList<flip>(*pa, pb, out, end, skipped);
            ++pa;
            if (--numA <= 0)
                break;
        }
    }
    return out - pairs;
}

int hk1AxisSweep::collide(AabbInt const * pa, int numA, hkKeyPair * __restrict pairs, int maxPairs, hkPadSpu<int> & skipped)
{
#line 151
    HK_ASSERT2(0xad8751aa, numA == 0 || pa[numA-1].m_min[0] != hkUint32(-1), "numA should not include the padding elements at the end.");

    HK_ASSERT2(0xad8757ab, pa[numA+0].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad8759ab, pa[numA+1].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad875bab, pa[numA+2].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");
    HK_ASSERT2(0xad875dab, pa[numA+3].m_min[0] == hkUint32(-1), "Four max-value padding elements are required at the end.");

    for (int i = 0; i < numA - 1; ++i)
    {
#line 160
        HK_ASSERT(0xf0341234, pa[i].m_min[0] <= pa[i+1].m_min[0]);
    }
    hkKeyPair const * end = pairs + maxPairs;
    hkKeyPair * out = pairs;
    skipped = 0;
    while (--numA > 0)
    {
        bool const flip = false;
        out = hk1AxisSweep_scanList<flip>(*pa, pa + 1, out, end, skipped);
        ++pa;
    }
    return out - pairs;
}

void hk1AxisSweep::sortAabbs(AabbInt * aabbs, int count)
{
    int numKeys = (count + 3) & ~3;
    hkArray<hkRadixSort::SortData32, hkContainerTempAllocator> keys(numKeys);
    for (int i = 0; i < numKeys; ++i)
    {
        hkRadixSort::SortData32 & entry = keys[i];
        entry.m_key = aabbs[i].m_min[0];
        entry.m_userData = i;
    }
    {
        hkArray<hkRadixSort::SortData32, hkContainerTempAllocator> scratch(numKeys);
        hkRadixSort::sort32(keys.begin(), numKeys, scratch.begin());
    }
    hkArray<AabbInt, hkContainerTempAllocator> sortedAabbs(count);
    for (int i = 0; i < count; ++i)
    {
        sortedAabbs[i] = aabbs[keys[i].m_userData];
    }
    hkString::memCpy16(aabbs, sortedAabbs.begin(), count * sizeof(AabbInt) / 16);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static int hk1AxisSweep::collide(struct hk1AxisSweep::AabbInt const *, int, struct hk1AxisSweep::AabbInt const *, int, unsigned int *, struct hkKeyPair &, int, class hkPadSpu<int> &);
// public: static int hk1AxisSweep::collide(struct hk1AxisSweep::AabbInt const *, int, unsigned int *, struct hkKeyPair &, int, class hkPadSpu<int> &);
// public: static void hk1AxisSweep::sortAabbs(struct hk1AxisSweep::AabbInt *, int);
// public: void hk1AxisSweep::AabbInt::set(class hkAabb const &, int);
// unsigned int hkRealToOrderedUint(float const &);
// struct hkKeyPair * hk1AxisSweep_scanList<1>(struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hk1AxisSweep::AabbInt &volatile, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &);
// public: static unsigned int hk1AxisSweep::AabbInt::yzDisjoint(struct hk1AxisSweep::AabbInt const &, struct hk1AxisSweep::AabbInt const &);
// struct hkKeyPair * hk1AxisSweep_scanList<0>(struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hk1AxisSweep::AabbInt &volatile, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &);
// public: struct hkRadixSort::SortData32& hkArrayBase<struct hkRadixSort::SortData32>::operator[](int);
// public: struct hkRadixSort::SortData32* hkArrayBase<struct hkRadixSort::SortData32>::begin(void);
// public: hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>::hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>(int);
// public: hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>::~hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>(void);
// public: hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>::hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>(int);
// public: hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>::~hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>(void);
// public: void hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// struct hkKeyPair * hk1AxisSweep_appendPair<1>(struct hk1AxisSweep::AabbInt const &, struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &);
// public: unsigned int const & hk1AxisSweep::AabbInt::getKey(void) const;
// struct hkKeyPair * hk1AxisSweep_appendPair<0>(struct hk1AxisSweep::AabbInt const &, struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &);
// public: hkArrayBase<struct hkRadixSort::SortData32>::hkArrayBase<struct hkRadixSort::SortData32>(void);
// public: hkArrayBase<struct hkRadixSort::SortData32>::~hkArrayBase<struct hkRadixSort::SortData32>(void);
// public: void hkArrayBase<struct hkRadixSort::SortData32>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkRadixSort::SortData32>::setOwnedData(struct hkRadixSort::SortData32*, int, int);
// public: static void hkArrayUtil::construct<struct hkRadixSort::SortData32>(struct hkRadixSort::SortData32*, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkRadixSort::SortData32>::getCapacity(void) const;
// public: void hkArrayBase<struct hkRadixSort::SortData32>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkRadixSort::SortData32>(struct hkRadixSort::SortData32*, int, struct hkTraitBool<0>);

//public: static int hk1AxisSweep::collide(struct hk1AxisSweep::AabbInt const *, int, struct hk1AxisSweep::AabbInt const *, int, unsigned int *, struct hkKeyPair &, int, class hkPadSpu<int> &)
//{
//    mangled_ppc("?collide@hk1AxisSweep@@SAHPBUAabbInt@1@H0HPIAUhkKeyPair@@HAAV?$hkPadSpu@H@@@Z");
//};

//public: static int hk1AxisSweep::collide(struct hk1AxisSweep::AabbInt const *, int, unsigned int *, struct hkKeyPair &, int, class hkPadSpu<int> &)
//{
//    mangled_ppc("?collide@hk1AxisSweep@@SAHPBUAabbInt@1@HPIAUhkKeyPair@@HAAV?$hkPadSpu@H@@@Z");
//};

//public: static void hk1AxisSweep::sortAabbs(struct hk1AxisSweep::AabbInt *, int)
//{
//    mangled_ppc("?sortAabbs@hk1AxisSweep@@SAXPAUAabbInt@1@H@Z");
//};

//public: void hk1AxisSweep::AabbInt::set(class hkAabb const &, int)
//{
//    mangled_ppc("?set@AabbInt@hk1AxisSweep@@QAAXABVhkAabb@@H@Z");
//};

//unsigned int hkRealToOrderedUint(float const &)
//{
//    mangled_ppc("?hkRealToOrderedUint@@YAIABM@Z");
//};

//struct hkKeyPair * hk1AxisSweep_scanList<1>(struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hk1AxisSweep::AabbInt &volatile, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &)
//{
//    mangled_ppc("??$hk1AxisSweep_scanList@$00@@YAPAUhkKeyPair@@ABUAabbInt@hk1AxisSweep@@PIBU12@PIAU0@PIBU0@AAV?$hkPadSpu@H@@@Z");
//};

//public: static unsigned int hk1AxisSweep::AabbInt::yzDisjoint(struct hk1AxisSweep::AabbInt const &, struct hk1AxisSweep::AabbInt const &)
//{
//    mangled_ppc("?yzDisjoint@AabbInt@hk1AxisSweep@@SAIABU12@0@Z");
//};

//struct hkKeyPair * hk1AxisSweep_scanList<0>(struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hk1AxisSweep::AabbInt &volatile, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &)
//{
//    mangled_ppc("??$hk1AxisSweep_scanList@$0A@@@YAPAUhkKeyPair@@ABUAabbInt@hk1AxisSweep@@PIBU12@PIAU0@PIBU0@AAV?$hkPadSpu@H@@@Z");
//};

//public: struct hkRadixSort::SortData32& hkArrayBase<struct hkRadixSort::SortData32>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@USortData32@hkRadixSort@@@@QAAAAUSortData32@hkRadixSort@@H@Z");
//};

//public: struct hkRadixSort::SortData32* hkArrayBase<struct hkRadixSort::SortData32>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@USortData32@hkRadixSort@@@@QAAPAUSortData32@hkRadixSort@@XZ");
//};

//public: hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>::hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@USortData32@hkRadixSort@@UhkContainerTempAllocator@@@@QAA@H@Z");
//};

//public: hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>::~hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@USortData32@hkRadixSort@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>::hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@UAabbInt@hk1AxisSweep@@UhkContainerTempAllocator@@@@QAA@H@Z");
//};

//public: hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>::~hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UAabbInt@hk1AxisSweep@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkRadixSort::SortData32, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@USortData32@hkRadixSort@@UhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hk1AxisSweep::AabbInt, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UAabbInt@hk1AxisSweep@@UhkContainerTempAllocator@@@@QAAXXZ");
//};

//struct hkKeyPair * hk1AxisSweep_appendPair<1>(struct hk1AxisSweep::AabbInt const &, struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &)
//{
//    mangled_ppc("??$hk1AxisSweep_appendPair@$00@@YAPAUhkKeyPair@@ABUAabbInt@hk1AxisSweep@@0PIAU0@PIBU0@AAV?$hkPadSpu@H@@@Z");
//};

//public: unsigned int const & hk1AxisSweep::AabbInt::getKey(void) const
//{
//    mangled_ppc("?getKey@AabbInt@hk1AxisSweep@@QBAABIXZ");
//};

//struct hkKeyPair * hk1AxisSweep_appendPair<0>(struct hk1AxisSweep::AabbInt const &, struct hk1AxisSweep::AabbInt const &, unsigned int *, struct hkKeyPair &, unsigned int *, struct hkKeyPair &volatile, class hkPadSpu<int> &)
//{
//    mangled_ppc("??$hk1AxisSweep_appendPair@$0A@@@YAPAUhkKeyPair@@ABUAabbInt@hk1AxisSweep@@0PIAU0@PIBU0@AAV?$hkPadSpu@H@@@Z");
//};

//public: hkArrayBase<struct hkRadixSort::SortData32>::hkArrayBase<struct hkRadixSort::SortData32>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@USortData32@hkRadixSort@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkRadixSort::SortData32>::~hkArrayBase<struct hkRadixSort::SortData32>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@USortData32@hkRadixSort@@@@QAA@XZ");
//};

//public: void hkArrayBase<struct hkRadixSort::SortData32>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@USortData32@hkRadixSort@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkRadixSort::SortData32>::setOwnedData(struct hkRadixSort::SortData32*, int, int)
//{
//    mangled_ppc("?setOwnedData@?$hkArrayBase@USortData32@hkRadixSort@@@@QAAXPAUSortData32@hkRadixSort@@HH@Z");
//};

//public: static void hkArrayUtil::construct<struct hkRadixSort::SortData32>(struct hkRadixSort::SortData32*, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@USortData32@hkRadixSort@@@hkArrayUtil@@SAXPAUSortData32@hkRadixSort@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkRadixSort::SortData32>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@USortData32@hkRadixSort@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkRadixSort::SortData32>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@USortData32@hkRadixSort@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkRadixSort::SortData32>(struct hkRadixSort::SortData32*, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@USortData32@hkRadixSort@@@hkArrayUtil@@SAXPAUSortData32@hkRadixSort@@HU?$hkTraitBool@$0A@@@@Z");
//};

