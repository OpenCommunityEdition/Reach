#pragma once
#ifndef __HKDATAOBJECTUTIL_H__
#define __HKDATAOBJECTUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClassMember.h"
#include "havok/hkserialize/hkDataObject.h"

class hkObjectResource;
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;

namespace hkDataObjectUtil
{
    hkObjectResource * toObject(hkDataObject const & obj);
    hkObjectResource * toObjectWithRegistry(hkDataObject const & obj, hkClassNameRegistry const * classReg, hkTypeInfoRegistry const * typeReg);
    hkResource * toResource(hkDataObject const & obj);
    hkResource * toResourceWithRegistry(hkDataObject const & obj, hkClassNameRegistry const * classReg);
    hkDataObject::Type getTypeFromMemberType(hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const * klass, int isTuple);
}

/* ---------- prototypes */

#ifdef HK_DATA_OBJECT_UTIL_INTERNAL
class Copier
{
public:
    struct HandleOps
    {
        static unsigned int hash(hkDataObject::Handle const & key, unsigned int mod)
        {
            return ((reinterpret_cast<unsigned int>(key.p0) >> 4) * 0x9e3779b1u) & mod;
        }
        static void invalidate(hkDataObject::Handle & key)
        {
            key.p0 = reinterpret_cast<void const *>(-1);
        }
        static int isValid(hkDataObject::Handle & key)
        {
            return key.p0 != reinterpret_cast<void const *>(-1);
        }
        static int equal(hkDataObject::Handle const & a, hkDataObject::Handle const & b)
        {
            return a.p0 == b.p0 && a.p1 == b.p1;
        }
    };

    struct TrackedData : public hkPackfileData
    {
        void stopTrackingAllocations();
    };

    Copier(hkClassNameRegistry const * classReg, int allocatedOnHeap);
    ~Copier();

    hkClass const * findClassOf(hkDataObject const & srcObj);
    hkClass const * getMemberClassAndCheck(hkClassMember const & member, hkDataObject const & srcObj);
    int isReferencedObject(hkClass const & klass);
    void setRefCountObject(void * ptr, hkClass const & klass);
    hkResult finishObject(void * ptr, hkClass const & klass, hkTypeInfoRegistry const * typeReg);
    char * strDup(char const * s);

    template<typename ValueType>
    hkResult fillNativeSimpleMember(void * dst, hkClassMember::Type type, ValueType const & srcValue, hkClass const * klass, int allowTemp);

    hkResult copyIntoNativeArray(void * dst, hkClassMember const & member, hkDataArray const & srcArray);
    hkResult fillNativeEnumMember(void * dst, hkClassMember const & member, hkDataObject::Value const & srcValue, hkClass const & klass);
    hkResult fillNativeMembers(void * dstObj, hkDataObject const & srcObj);
    hkVariant findOrCopy(hkDataObject const & srcObj, int isTemp);

    hkObjectResource * toObject(hkDataObject const & srcObj, hkTypeInfoRegistry const * typeReg);
    hkPackfileData * toResource(hkDataObject const & srcObj);

private:
    hkRefPtr<hkClassNameRegistry const> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    int m_allocatedOnHeap;
    hkPointerMap<void *, int> m_refCounts;
    hkMap<hkDataObject::Handle, void *, HandleOps> m_visited;
};
#endif

/* ---------- globals */

/* ---------- public code */

#endif // __HKDATAOBJECTUTIL_H__

