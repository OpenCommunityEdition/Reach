/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintAtomUtil.h"

#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkString.h"

#define __FILE_HAVOK__ ".\\Constraint\\Atom\\hkpConstraintAtomUtil.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

int atomSizeRoundUp(int size)
{
    if (size <= 16) return 16;
    else if (size <= 32) return 32;
    else if (size <= 48) return 48;
    else if (size <= 64) return 64;
    else if (size <= 96) return 96;
    else if (size <= 128) return 128;
    else if (size <= 160) return 160;
    else if (size <= 192) return 192;
    else if (size <= 256) return 256;
    else if (size <= 320) return 320;
    else if (size <= 512) return 512;
    else if (size <= 544) return 544;
    else if (size <= 1024) return 1024;
    else if (size <= 2048) return 2048;
    else if (size <= 4096) return 4096;
    else if (size <= 8192) return 8192;
    else return size;
}

hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::allocateAtom(int capacity, int numUserDatasForBodyA, int numUserDatasForBodyB, int maxNumContactPoints)
{
    int stride = 20 + (numUserDatasForBodyA + numUserDatasForBodyB) * sizeof(hkUlong);
    int size = sizeof(hkContactPoint) + stride;
    int allocationSize = sizeof(hkpSimpleContactConstraintAtom) + capacity * size;
    allocationSize = (allocationSize + 15) & ~15;
    int blockSize = atomSizeRoundUp(allocationSize);
    hkpSimpleContactConstraintAtom * atom = static_cast<hkpSimpleContactConstraintAtom *>(hkAllocateChunk<void>(blockSize, 4));
    hkpSimpleContactConstraintAtom * localAtom = atom;
    localAtom->m_sizeOfAllAtoms = static_cast<unsigned short>(allocationSize);
    localAtom->m_numReservedContactPoints = static_cast<unsigned short>(capacity);
    localAtom->m_numUserDatasForBodyA = static_cast<unsigned char>(numUserDatasForBodyA);
    localAtom->m_numUserDatasForBodyB = static_cast<unsigned char>(numUserDatasForBodyB);
    localAtom->m_maxNumContactPoints = static_cast<unsigned short>(maxNumContactPoints);
    localAtom->m_contactPointPropertiesStriding = static_cast<unsigned char>(stride);
    localAtom->m_info.init();
    localAtom->m_type = hkpConstraintAtom::TYPE_CONTACT;
    localAtom->m_numContactPoints = 0;
    return atom;
}

void hkpSimpleContactConstraintAtomUtil::copyContents(hkpSimpleContactConstraintAtom * dst, hkpSimpleContactConstraintAtom const * src)
{
#line 125
    HK_ASSERT2(0xad76d88a, dst->m_numReservedContactPoints >= src->m_numContactPoints, "Destination atom does not have enough space.");
    HK_ASSERT2(0xad875a5a, dst->m_numUserDatasForBodyA + dst->m_numUserDatasForBodyB == src->m_numUserDatasForBodyA + src->m_numUserDatasForBodyB, "Num of extended user datas doesn't match.");
    {
        dst->m_info = src->m_info;
        dst->m_numContactPoints = src->m_numContactPoints;
        hkContactPoint * dstPoints = dst->getContactPoints();
        hkpContactPointPropertiesStream * dstProps = dst->getContactPointPropertiesStream();
        hkContactPoint * srcContacts = src->getContactPoints();
        hkpContactPointPropertiesStream * sourceProps = src->getContactPointPropertiesStream();
        int stride = src->getContactPointPropertiesStriding();
        for (int i = 0; i < src->m_numContactPoints; ++i)
        {
            *dstPoints++ = *srcContacts++;
            hkString::memCpy4(dstProps, sourceProps, stride >> 2);
            dstProps = hkAddByteOffset(dstProps, stride);
            sourceProps = hkAddByteOffset(sourceProps, stride);
        }
    }
}

hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::expandOne(hkpSimpleContactConstraintAtom * atom, hkPadSpu<hkBool> & atomReallocated)
{
#line 151
    HK_ASSERT2(0xad806032, !atomReallocated.val(), "atomReallocated must be initialized to false");
    hkpSimpleContactConstraintAtom * result = atom;
    hkpSimpleContactConstraintAtom * localAtom = result;
    int numContactPoints = localAtom->m_numContactPoints;
    if (numContactPoints >= localAtom->m_numReservedContactPoints)
    {
        int numNewContactPoints = hkMath::max2(numContactPoints, 2);
        numNewContactPoints += numNewContactPoints;
        numNewContactPoints = hkMath::min2(numNewContactPoints, static_cast<int>(localAtom->m_maxNumContactPoints));
#line 162
        HK_ASSERT2(0xf04f0234, localAtom->m_numContactPoints < numNewContactPoints, "hkpSimpleContactConstraintAtom cannot have more than m_maxNumContactPoints contacts");
        result = allocateAtom(numNewContactPoints, localAtom->m_numUserDatasForBodyA, localAtom->m_numUserDatasForBodyB, localAtom->m_maxNumContactPoints);
        copyContents(result, atom);
        deallocateAtom(atom);
        localAtom = result;
        atomReallocated = true;
    }
    localAtom->m_numContactPoints = static_cast<unsigned short>(numContactPoints + 1);
    int stride = localAtom->getContactPointPropertiesStriding();
    hkpContactPointPropertiesStream * contactProperties = hkAddByteOffset(localAtom->getContactPointPropertiesStream(), static_cast<short>(numContactPoints) * static_cast<short>(stride));
    hkString::memSet4(contactProperties, 0, stride >> 2);
    return result;
}

hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::optimizeCapacity(hkpSimpleContactConstraintAtom * atom, int freeSlots, hkPadSpu<hkBool> & atomReallocated)
{
#line 198
    HK_ASSERT2(0xad806031, !atomReallocated.val(), "atomReallocated must be initialized to false");
    hkpSimpleContactConstraintAtom * result = atom;
    int numContactPoints = result->m_numContactPoints + freeSlots;
    if (numContactPoints * 2 <= result->m_numReservedContactPoints)
    {
        int capacity = result->m_numReservedContactPoints >> 1;
        result = allocateAtom(capacity, result->m_numUserDatasForBodyA, result->m_numUserDatasForBodyB, result->m_maxNumContactPoints);
        copyContents(result, atom);
        deallocateAtom(atom);
        atomReallocated = true;
    }
    return result;
}

/* ---------- private code */

/* ---------- reverse engineering */

// int atomSizeRoundUp(int);
// public: static struct hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::allocateAtom(int, int, int, int);
// public: static void hkpSimpleContactConstraintAtomUtil::copyContents(struct hkpSimpleContactConstraintAtom *, struct hkpSimpleContactConstraintAtom const *);
// public: static struct hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::expandOne(struct hkpSimpleContactConstraintAtom *, class hkPadSpu<class hkBool> &);
// public: static struct hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::optimizeCapacity(struct hkpSimpleContactConstraintAtom *, int, class hkPadSpu<class hkBool> &);
// public: void hkEnum<enum hkpConstraintAtom::AtomType, unsigned short>::operator=(enum hkpConstraintAtom::AtomType);
// public: static void hkString::memCpy4(void *, void const *, int);

//int atomSizeRoundUp(int)
//{
//    mangled_ppc("?atomSizeRoundUp@@YAHH@Z");
//};

//public: static struct hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::allocateAtom(int, int, int, int)
//{
//    mangled_ppc("?allocateAtom@hkpSimpleContactConstraintAtomUtil@@SAPAUhkpSimpleContactConstraintAtom@@HHHH@Z");
//};

//public: static void hkpSimpleContactConstraintAtomUtil::copyContents(struct hkpSimpleContactConstraintAtom *, struct hkpSimpleContactConstraintAtom const *)
//{
//    mangled_ppc("?copyContents@hkpSimpleContactConstraintAtomUtil@@SAXPAUhkpSimpleContactConstraintAtom@@PBU2@@Z");
//};

//public: static struct hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::expandOne(struct hkpSimpleContactConstraintAtom *, class hkPadSpu<class hkBool> &)
//{
//    mangled_ppc("?expandOne@hkpSimpleContactConstraintAtomUtil@@SAPAUhkpSimpleContactConstraintAtom@@PAU2@AAV?$hkPadSpu@VhkBool@@@@@Z");
//};

//public: static struct hkpSimpleContactConstraintAtom * hkpSimpleContactConstraintAtomUtil::optimizeCapacity(struct hkpSimpleContactConstraintAtom *, int, class hkPadSpu<class hkBool> &)
//{
//    mangled_ppc("?optimizeCapacity@hkpSimpleContactConstraintAtomUtil@@SAPAUhkpSimpleContactConstraintAtom@@PAU2@HAAV?$hkPadSpu@VhkBool@@@@@Z");
//};

//public: void hkEnum<enum hkpConstraintAtom::AtomType, unsigned short>::operator=(enum hkpConstraintAtom::AtomType)
//{
//    mangled_ppc("??4?$hkEnum@W4AtomType@hkpConstraintAtom@@G@@QAAXW4AtomType@hkpConstraintAtom@@@Z");
//};

//public: static void hkString::memCpy4(void *, void const *, int)
//{
//    mangled_ppc("?memCpy4@hkString@@SAXPAXPBXH@Z");
//};

