/* ---------- headers */

#include "havok\hkpcollide\hkpConvexVerticesConnectivity.h"

#include "havok/hkbase/hkPointerMap.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Convex\\ConvexVertices\\hkpConvexVerticesConnectivity.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpConvexVerticesConnectivity::clear()
{
    m_vertexIndices.clear();
    m_numVerticesPerFace.clear();
}

void hkpConvexVerticesConnectivity::addFace(int * indices, int numIndices)
{
#line 24
    HK_ASSERT(0x32424234, numIndices<256 && numIndices>=3);
    m_numVerticesPerFace.pushBack(static_cast<unsigned char>(numIndices));
    for (int i = 0; i < numIndices; ++i)
    {
        m_vertexIndices.pushBack(static_cast<unsigned short>(indices[i]));
    }
}

hkBool hkpConvexVerticesConnectivity::isClosed() const
{
    typedef hkPointerMap<unsigned int, unsigned int> EdgeMap;
    EdgeMap edgeMap;
    int numFaces = getNumFaces();
    int faceStart = 0;
    for (int face = 0; face < numFaces; ++face)
    {
        unsigned short const * indices;
        {
            int numFaceIndices = m_numVerticesPerFace[face];
            indices = &m_vertexIndices[faceStart];
#line 53
            HK_ASSERT(0x34234, faceStart + numFaceIndices <= m_vertexIndices.getSize());

            int previous = indices[numFaceIndices - 1];
            for (int i = 0; i < numFaceIndices; ++i)
            {
                int v1 = indices[i];
                // Reserve zero and track the two possible directions of each edge.
                unsigned int edge = (previous < v1 ? (static_cast<unsigned int>(previous) << 16) | v1 : (static_cast<unsigned int>(v1) << 16) | previous) + 1;
                unsigned int edgeFlags = previous < v1 ? 2 : 1;
                EdgeMap::Iterator it = edgeMap.findKey(edge);
                if (edgeMap.isValid(it))
                {
                    unsigned int value = edgeMap.getValue(it);
                    if (value & edgeFlags)
                    {
                        return false;
                    }
                    value |= edgeFlags;
                    edgeMap.setValue(it, value);
                }
                else
                {
                    edgeMap.insert(edge, edgeFlags);
                }
                previous = v1;
            }
            faceStart += numFaceIndices;
        }
    }

    EdgeMap::Iterator iter = edgeMap.getIterator();
    while (edgeMap.isValid(iter))
    {
        unsigned int value = edgeMap.getValue(iter);
        if (value != 3)
        {
            return false;
        }
        iter = edgeMap.getNext(iter);
    }
    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpConvexVerticesConnectivity::clear(void);
// public: void hkpConvexVerticesConnectivity::addFace(int *, int);
// public: class hkBool hkpConvexVerticesConnectivity::isClosed(void) const;
// public: hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::~hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>(void);
// public: hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>(void);
// public: int hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::insert(unsigned int, unsigned int);
// public: class Dummy * hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::findKey(unsigned int) const;
// public: class Dummy * hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::getIterator(void) const;
// public: unsigned int hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::getValue(class Dummy *) const;
// public: void hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::setValue(class Dummy *, unsigned int);
// public: class Dummy * hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::getNext(class Dummy *) const;
// public: class hkBool hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::isValid(class Dummy *) const;

//public: virtual void hkpConvexVerticesConnectivity::clear(void)
//{
//    mangled_ppc("?clear@hkpConvexVerticesConnectivity@@UAAXXZ");
//};

//public: void hkpConvexVerticesConnectivity::addFace(int *, int)
//{
//    mangled_ppc("?addFace@hkpConvexVerticesConnectivity@@QAAXPAHH@Z");
//};

//public: class hkBool hkpConvexVerticesConnectivity::isClosed(void) const
//{
//    mangled_ppc("?isClosed@hkpConvexVerticesConnectivity@@QBA?AVhkBool@@XZ");
//};

//public: hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::~hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: int hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::insert(unsigned int, unsigned int)
//{
//    mangled_ppc("?insert@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QAAHII@Z");
//};

//public: class Dummy * hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::findKey(unsigned int) const
//{
//    mangled_ppc("?findKey@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QBAPAVDummy@@I@Z");
//};

//public: class Dummy * hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::getIterator(void) const
//{
//    mangled_ppc("?getIterator@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QBAPAVDummy@@XZ");
//};

//public: unsigned int hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::getValue(class Dummy *) const
//{
//    mangled_ppc("?getValue@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QBAIPAVDummy@@@Z");
//};

//public: void hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::setValue(class Dummy *, unsigned int)
//{
//    mangled_ppc("?setValue@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QAAXPAVDummy@@I@Z");
//};

//public: class Dummy * hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::getNext(class Dummy *) const
//{
//    mangled_ppc("?getNext@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QBAPAVDummy@@PAV2@@Z");
//};

//public: class hkBool hkPointerMap<unsigned int, unsigned int, struct hkContainerHeapAllocator>::isValid(class Dummy *) const
//{
//    mangled_ppc("?isValid@?$hkPointerMap@IIUhkContainerHeapAllocator@@@@QBA?AVhkBool@@PAVDummy@@@Z");
//};

