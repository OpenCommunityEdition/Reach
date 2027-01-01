/* ---------- headers */

#include "havok\hkbase\hkDebugMemorySnapshot.h"

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkAlgorithm.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkDebugMemorySnapshot::reset()
{
    if (m_pointers)
    {
        hkMemDebugBlockFree(m_pointers, m_numPointers);
        hkMemDebugBlockFree(m_infos, m_numPointers);
    }
    m_pointers = HK_NULL;
    m_infos = HK_NULL;
    m_numPointers = 0;
}

void hkDebugMemorySnapshot::ascendingOrder()
{
    if (m_numPointers <= 1)
    {
        return;
    }
    void *** indices = hkMemDebugBlockAlloc<void **>(m_numPointers);
    for (int i = 0; i < m_numPointers; ++i)
    {
        indices[i] = m_pointers + i;
    }
    hkAlgorithm::quickSort(indices, m_numPointers, _comparePointers);

    void ** sortedPointers = hkMemDebugBlockAlloc<void *>(m_numPointers);
    PointerInfo * infos = hkMemDebugBlockAlloc<PointerInfo>(m_numPointers);
    for (int i = 0; i < m_numPointers; ++i)
    {
        sortedPointers[i] = *indices[i];
        int index = indices[i] - m_pointers;
        infos[i] = m_infos[index];
    }

    hkMemDebugBlockFree(indices, m_numPointers);
    hkMemDebugBlockFree(m_pointers, m_numPointers);
    hkMemDebugBlockFree(m_infos, m_numPointers);
    m_pointers = sortedPointers;
    m_infos = infos;
}

void hkDebugMemorySnapshot::subtract(hkDebugMemorySnapshot & other)
{
    ascendingOrder();
    other.ascendingOrder();
    void ** cur = m_pointers;
    void ** end = cur + m_numPointers;
    void ** otherPointer = other.m_pointers;
    void ** endOther = otherPointer + other.m_numPointers;
    while (cur < end && otherPointer < endOther)
    {
        void * a = *cur;
        void * b = *otherPointer;
        if (a == b)
        {
            *cur = HK_NULL;
            ++cur;
            ++otherPointer;
            continue;
        }
        if (a < b)
        {
            ++cur;
        }
        else
        {
            ++otherPointer;
        }
    }
}

hkBool hkDebugMemorySnapshot::_comparePointers(void ** a, void ** b)
{
    return *a < *b;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkDebugMemorySnapshot::reset(void);
// public: void hkDebugMemorySnapshot::ascendingOrder(void);
// public: void hkDebugMemorySnapshot::subtract(class hkDebugMemorySnapshot &);
// protected: static class hkBool hkDebugMemorySnapshot::_comparePointers(void **, void **);
// void hkMemDebugBlockFree<void *>(void **, int);
// void hkMemDebugBlockFree<struct hkDebugMemorySnapshot::PointerInfo>(struct hkDebugMemorySnapshot::PointerInfo *, int);
// void *** hkMemDebugBlockAlloc<void **>(int);
// void hkAlgorithm::quickSort<void **, class hkBool (*)(void **, void **)>(void ***, int, class hkBool (*)(void **, void **));
// void hkMemDebugBlockFree<void **>(void ***, int);
// void hkAlgorithm::quickSortRecursive<void **, class hkBool (*)(void **, void **)>(void ***, int, int, class hkBool (*)(void **, void **));

//public: void hkDebugMemorySnapshot::reset(void)
//{
//    mangled_ppc("?reset@hkDebugMemorySnapshot@@QAAXXZ");
//};

//public: void hkDebugMemorySnapshot::ascendingOrder(void)
//{
//    mangled_ppc("?ascendingOrder@hkDebugMemorySnapshot@@QAAXXZ");
//};

//public: void hkDebugMemorySnapshot::subtract(class hkDebugMemorySnapshot &)
//{
//    mangled_ppc("?subtract@hkDebugMemorySnapshot@@QAAXAAV1@@Z");
//};

//protected: static class hkBool hkDebugMemorySnapshot::_comparePointers(void **, void **)
//{
//    mangled_ppc("?_comparePointers@hkDebugMemorySnapshot@@KA?AVhkBool@@PAPAX0@Z");
//};

//void hkMemDebugBlockFree<void *>(void **, int)
//{
//    mangled_ppc("??$hkMemDebugBlockFree@PAX@@YAXPAPAXH@Z");
//};

//void hkMemDebugBlockFree<struct hkDebugMemorySnapshot::PointerInfo>(struct hkDebugMemorySnapshot::PointerInfo *, int)
//{
//    mangled_ppc("??$hkMemDebugBlockFree@UPointerInfo@hkDebugMemorySnapshot@@@@YAXPAUPointerInfo@hkDebugMemorySnapshot@@H@Z");
//};

//void *** hkMemDebugBlockAlloc<void **>(int)
//{
//    mangled_ppc("??$hkMemDebugBlockAlloc@PAPAX@@YAPAPAPAXH@Z");
//};

//void hkAlgorithm::quickSort<void **, class hkBool (*)(void **, void **)>(void ***, int, class hkBool (*)(void **, void **))
//{
//    mangled_ppc("??$quickSort@PAPAXP6A?AVhkBool@@PAPAX0@Z@hkAlgorithm@@YAXPAPAPAXHP6A?AVhkBool@@PAPAX1@Z@Z");
//};

//void hkMemDebugBlockFree<void **>(void ***, int)
//{
//    mangled_ppc("??$hkMemDebugBlockFree@PAPAX@@YAXPAPAPAXH@Z");
//};

//void hkAlgorithm::quickSortRecursive<void **, class hkBool (*)(void **, void **)>(void ***, int, int, class hkBool (*)(void **, void **))
//{
//    mangled_ppc("??$quickSortRecursive@PAPAXP6A?AVhkBool@@PAPAX0@Z@hkAlgorithm@@YAXPAPAPAXHHP6A?AVhkBool@@PAPAX1@Z@Z");
//};

