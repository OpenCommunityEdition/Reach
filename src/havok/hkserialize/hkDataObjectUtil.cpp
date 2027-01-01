/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMemorySystem.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkQsTransform.h"
#include "havok/hkbase/hkMatrix4.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkDefaultClassNameRegistry.h"
#include "havok/hkbase/hkTypeInfoRegistry.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkDataObject.h"
#include "havok/hkserialize/hkObjectResource.h"
#include "havok/hkserialize/hkPackfileData.h"
#define HK_DATA_OBJECT_UTIL_INTERNAL
#include "havok/hkserialize/hkDataObjectUtil.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Data\\Util\\hkDataObjectUtil.cpp"
#ifndef HK_COUNT_OF
#define HK_COUNT_OF(x) (sizeof(x) / sizeof((x)[0]))
#endif
#undef HK_ASSERT
#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond)) { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- definitions */

static int getNumElementsInMember(hkClassMember const & member);
static char * getMemberTypeName(hkClassMember const & member, char * buf, int bufSize);

/* ---------- public code */

void Copier::TrackedData::stopTrackingAllocations()
{
#line 82
    HK_ASSERT(0x3b49bb01, m_exports.getSize() == 0);
#line 83
    HK_ASSERT(0x1dda3dc0, m_imports.getSize() == 0);
    disableDestructors();
    m_memory.clear();
    m_chunks.clear();
}

Copier::Copier(hkClassNameRegistry const * classReg, int allocatedOnHeap)
    : m_classReg(classReg)
    , m_allocatedOnHeap(allocatedOnHeap)
    , m_visited(0)
{
}

Copier::~Copier()
{
#line 104
    HK_ASSERT(0x67d5f2a4, m_trackedData == HK_NULL);
}

hkClass const * Copier::getMemberClassAndCheck(hkClassMember const & member, hkDataObject const & srcObj)
{
    if (srcObj.isNull())
    {
        return HK_NULL;
    }
    hkClass const * memKlass = member.getClass();
    char const * objClassName = srcObj.getClass().getName();
    hkClass const * objKlass = objClassName ? m_classReg->getClassByName(objClassName) : HK_NULL;
    if (!memKlass)
    {
        return objKlass;
    }
    else if (!objKlass)
    {
        return HK_NULL;
    }
    if (hkString::strCmp(memKlass->getName(), objClassName) != 0)
    {
        if (memKlass->isSuperClass(*objKlass))
        {
            return objKlass;
        }
#line 146
        HK_ASSERT2(0x431c29ce, false, "The Data object " << objClassName << " differs from hkClass " << memKlass->getName());
    }
    return memKlass;
}

hkClass const * Copier::findClassOf(hkDataObject const & srcObj)
{
    char const * className = srcObj.getClass().getName();
#line 154
    HK_ASSERT(0x36702c2f, className);
    hkClass const * klass = m_classReg->getClassByName(className);
#line 156
    HK_ASSERT(0x384740d5, klass != HK_NULL);
    return klass;
}

int Copier::isReferencedObject(hkClass const & klass)
{
    return klass.hasVtable() && hkReferencedObjectClass.isSuperClass(klass);
}

void Copier::setRefCountObject(void * ptr, hkClass const & klass)
{
    hkInt16 count = static_cast<hkInt16>(m_refCounts.getWithDefault(ptr, 0));
    if (count > 0)
    {
#line 225
        HK_ASSERT(0x687dbaae, hkReferencedObjectClass.isSuperClass(klass));
        static_cast<hkReferencedObject *>(ptr)->m_memSizeAndFlags = static_cast<hkUint16>(klass.getObjectSize());
        static_cast<hkReferencedObject *>(ptr)->m_referenceCount = count;
    }
    if (count > 0)
    {
#line 232
        HK_ASSERT(0x65604722, static_cast<hkReferencedObject*>(ptr)->m_memSizeAndFlags == static_cast<hkInt16>(klass.getObjectSize()));
#line 233
        HK_ASSERT(0x39e47f7f, static_cast<hkReferencedObject*>(ptr)->m_referenceCount == count);
    }
}

hkResult Copier::finishObject(void * ptr, hkClass const & klass, hkTypeInfoRegistry const * typeReg)
{
    hkTypeInfo const * info = typeReg->finishLoadedObject(ptr, klass.getName());
    if (klass.hasVtable() && info == HK_NULL)
    {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

char * Copier::strDup(char const * s)
{
    char * copy = hkString::strDup(s);
    m_trackedData->addAllocation(copy);
    return copy;
}

hkVariant Copier::findOrCopy(hkDataObject const & srcObj, int isTemp)
{
    hkVariant v;
    v.m_object = HK_NULL;
    v.m_class = HK_NULL;
    if (srcObj.isNull())
    {
        return v;
    }
    if (srcObj.getClass().isNull() || srcObj.getClass().getName() == HK_NULL)
    {
#line 175
        HK_WARN(0x7b2ae34d, "Found variant referencing object of removed class. Ignore it.");
        return v;
    }
    v.m_class = m_classReg->getClassByName(srcObj.getClass().getName());
#line 180
    HK_ASSERT2(0x282fb828, v.m_class, "Class is not registered.");

    v.m_object = m_visited.getWithDefault(srcObj.getHandle(), HK_NULL);
    if (!v.m_object)
    {
        if (v.m_class->getDescribedVersion() != srcObj.getClass().getVersion())
        {
#line 186
            HK_WARN(0x41dc1617, "Missing patches. Trying to copy " << v.m_class->getName() << ':' << srcObj.getClass().getVersion() << " into " << v.m_class->getDescribedVersion());
        }
        int objectSize = v.m_class->getObjectSize();
        v.m_object = hkMemHeapBlockAlloc<char>(objectSize);
        if (hkMemorySystem::getInstancePtr())
        {
            hkMemorySystem::getInstance().debugTagAddress(v.m_object, v.m_class);
        }
        m_trackedData->addChunk(v.m_object, objectSize, static_cast<HK_MEMORY_CLASS>(6));
        hkString::memSet(v.m_object, 0, v.m_class->getObjectSize());
        m_visited.insert(srcObj.getHandle(), v.m_object);
        if (fillNativeMembers(v.m_object, srcObj) == HK_FAILURE)
        {
            v.m_object = HK_NULL;
            v.m_class = HK_NULL;
            return v;
        }
    }
    if (v.m_object && !isTemp && isReferencedObject(*v.m_class))
    {
        hkPointerMap<void *, int>::Iterator it = m_refCounts.findOrInsertKey(v.m_object, 0);
        m_refCounts.setValue(it, m_refCounts.getValue(it) + 1);
    }
    return v;
}

hkObjectResource * Copier::toObject(hkDataObject const & srcObj, hkTypeInfoRegistry const * typeReg)
{
    hkObjectResource * res;
    m_trackedData.setAndDontIncrementRefCount(new hkPackfileData());
    hkVariant root = findOrCopy(srcObj, 0);
    hkDataWorld const * world = srcObj.getClass().getWorld();
    if (!root.m_object)
    {
        m_trackedData->disableDestructors();
        m_trackedData = HK_NULL;
        return HK_NULL;
    }
    for (hkMap<hkDataObject::Handle, void *, HandleOps>::Iterator it = m_visited.getIterator(); m_visited.isValid(it); it = m_visited.getNext(it))
    {
        hkClass const * klass;
        hkDataObject::Handle handle = m_visited.getKey(it);
        hkDataObject ref = world->findObject(handle);
        klass = findClassOf(ref);
        setRefCountObject(m_visited.getValue(it), *klass);
    }
    for (hkMap<hkDataObject::Handle, void *, HandleOps>::Iterator it = m_visited.getIterator(); m_visited.isValid(it); it = m_visited.getNext(it))
    {
        hkClass const * klass;
        hkDataObject::Handle handle = m_visited.getKey(it);
        hkDataObject ref = world->findObject(handle);
        klass = findClassOf(ref);
        if (finishObject(m_visited.getValue(it), *klass, typeReg) == HK_FAILURE)
        {
#line 280
            HK_WARN(0x7c303834, "Cannot finish virtual object of class " << klass->getName() << ". Please make sure the class is registered.");
        }
    }
    res = new hkObjectResource(root);
    res->setClassNameRegistry(m_classReg);
    res->setTypeInfoRegistry(typeReg);
    static_cast<TrackedData *>(m_trackedData.val())->stopTrackingAllocations();
    m_trackedData = HK_NULL;
    return res;
}

hkPackfileData * Copier::toResource(hkDataObject const & srcObj)
{
    if (srcObj.isNull())
    {
#line 295
        HK_WARN(0x741f408e, "Can not convert null object to hkPackfileData. Return HK_NULL.");
        return HK_NULL;
    }
    m_trackedData.setAndDontIncrementRefCount(new hkPackfileData());
    hkVariant root = findOrCopy(srcObj, 0);
    if (root.m_object && root.m_class)
    {
        hkDataWorld const * world = srcObj.getClass().getWorld();
        for (hkMap<hkDataObject::Handle, void *, HandleOps>::Iterator it = m_visited.getIterator(); m_visited.isValid(it); it = m_visited.getNext(it))
        {
            hkDataObject::Handle key = m_visited.getKey(it);
            hkDataObject entry = world->findObject(key);
            hkClass const * type = findClassOf(entry);
            m_trackedData->trackObject(m_visited.getValue(it), type->getName());
        }
        m_trackedData->setContentsWithName(root.m_object, root.m_class->getName());
        hkPackfileData * ret = m_trackedData;
        ret->addReference();
        m_trackedData = HK_NULL;
        return ret;
    }
    m_trackedData = HK_NULL;
    return HK_NULL;
}

template<typename ValueType>
hkResult Copier::fillNativeSimpleMember(void * dst, hkClassMember::Type type, ValueType const & srcValue, hkClass const * klass, int allowTemp)
{
    switch (type)
    {
    case hkClassMember::TYPE_BOOL:
        *static_cast<hkBool *>(dst) = (srcValue.asInt() != 0);
        break;
    case hkClassMember::TYPE_CHAR:
        *static_cast<char *>(dst) = static_cast<char>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_INT8:
        *static_cast<signed char *>(dst) = static_cast<signed char>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_UINT8:
        *static_cast<unsigned char *>(dst) = static_cast<unsigned char>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_INT16:
        *static_cast<short *>(dst) = static_cast<short>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_UINT16:
        *static_cast<unsigned short *>(dst) = static_cast<unsigned short>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_INT32:
        *static_cast<int *>(dst) = srcValue.asInt();
        break;
    case hkClassMember::TYPE_UINT32:
        *static_cast<unsigned int *>(dst) = static_cast<unsigned int>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_INT64:
        *static_cast<__int64 *>(dst) = static_cast<__int64>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_UINT64:
        *static_cast<unsigned __int64 *>(dst) = static_cast<unsigned __int64>(static_cast<__int64>(srcValue.asInt()));
        break;
    case hkClassMember::TYPE_ULONG:
        *static_cast<unsigned long *>(dst) = static_cast<unsigned long>(srcValue.asInt());
        break;
    case hkClassMember::TYPE_REAL:
        *static_cast<float *>(dst) = srcValue.asReal();
        break;
    case hkClassMember::TYPE_HALF:
        *static_cast<hkHalf *>(dst) = srcValue.asReal();
        break;
    case hkClassMember::TYPE_POINTER:
        if (klass)
        {
            hkDataObject obj = srcValue.asObject();
            if (!obj.isNull())
            {
                hkVariant v = findOrCopy(obj, allowTemp);
                if (!v.m_object)
                {
                    return HK_FAILURE;
                }
                *static_cast<void **>(dst) = v.m_object;
            }
        }
        break;
    case hkClassMember::TYPE_STRUCT:
        if (klass)
        {
            if (fillNativeMembers(dst, srcValue.asObject()) == HK_FAILURE)
            {
                return HK_FAILURE;
            }
        }
        break;
    case hkClassMember::TYPE_VECTOR4:
        *static_cast<hkVector4 *>(dst) = srcValue.asVector4();
        break;
    case hkClassMember::TYPE_QUATERNION:
        *static_cast<hkQuaternion *>(dst) = srcValue.asQuaternion();
        break;
    case hkClassMember::TYPE_MATRIX3:
        *static_cast<hkMatrix3 *>(dst) = srcValue.asMatrix3();
        break;
    case hkClassMember::TYPE_ROTATION:
        *static_cast<hkRotation *>(dst) = srcValue.asRotation();
        break;
    case hkClassMember::TYPE_QSTRANSFORM:
        *static_cast<hkQsTransform *>(dst) = srcValue.asQsTransform();
        break;
    case hkClassMember::TYPE_MATRIX4:
        *static_cast<hkMatrix4 *>(dst) = srcValue.asMatrix4();
        break;
    case hkClassMember::TYPE_TRANSFORM:
        *static_cast<hkTransform *>(dst) = srcValue.asTransform();
        break;
    case hkClassMember::TYPE_CSTRING:
        if (m_allocatedOnHeap)
        {
            return HK_FAILURE;
        }
        *static_cast<char **>(dst) = srcValue.asString() ? strDup(srcValue.asString()) : HK_NULL;
        break;
    case hkClassMember::TYPE_STRINGPTR:
        *static_cast<char **>(dst) = srcValue.asString() ? strDup(srcValue.asString()) : HK_NULL;
        if (m_allocatedOnHeap)
        {
            *static_cast<unsigned long *>(dst) |= 1;
        }
        break;
    case hkClassMember::TYPE_VARIANT:
        if (m_allocatedOnHeap)
        {
            return HK_FAILURE;
        }
        {
            hkDataObject obj = srcValue.asObject();
            if (!obj.isNull())
            {
                hkVariant v = findOrCopy(obj, allowTemp);
                if (!v.m_object)
                {
                    return HK_FAILURE;
                }
                *static_cast<hkVariant *>(dst) = v;
            }
        }
        break;
    default:
#line 718
        HK_ASSERT2(0x178f953c, false, "Unexpected type " << type << " found.");
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

hkResult Copier::copyIntoNativeArray(void * dst, hkClassMember const & member, hkDataArray const & srcArray)
{
#line 328
    HK_ASSERT(0x302c7fc9, !m_allocatedOnHeap || member.getType() != hkClassMember::TYPE_SIMPLEARRAY);
    struct NativeArray
    {
        void * m_data;
        int m_size;
        int m_capacityAndFlags;
    };
    NativeArray * arr = static_cast<NativeArray *>(dst);
    if (srcArray.getSize() == 0)
    {
        if (member.getType() == hkClassMember::TYPE_ARRAY)
        {
            arr->m_capacityAndFlags = 0x80000000;
        }
        return HK_SUCCESS;
    }

    hkResult result = HK_SUCCESS;
    int stride = 0;
    int notOwned = member.getFlags().get(hkClassMember::NOT_OWNED);
    switch (member.getSubType())
    {
    case hkClassMember::TYPE_BOOL:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkBool>(arr->m_size);
        stride = sizeof(hkBool);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            int val = srcArray[i].asInt();
            static_cast<hkBool *>(arr->m_data)[i] = (val != 0);
        }
        break;
    case hkClassMember::TYPE_CHAR:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<char>(arr->m_size);
        stride = sizeof(char);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<char *>(arr->m_data)[i] = static_cast<char>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_INT8:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<signed char>(arr->m_size);
        stride = sizeof(signed char);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<signed char *>(arr->m_data)[i] = static_cast<signed char>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_UINT8:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<unsigned char>(arr->m_size);
        stride = sizeof(unsigned char);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<unsigned char *>(arr->m_data)[i] = static_cast<unsigned char>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_INT16:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<short>(arr->m_size);
        stride = sizeof(short);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<short *>(arr->m_data)[i] = static_cast<short>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_UINT16:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<unsigned short>(arr->m_size);
        stride = sizeof(unsigned short);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<unsigned short *>(arr->m_data)[i] = static_cast<unsigned short>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_INT32:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<int>(arr->m_size);
        stride = sizeof(int);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<int *>(arr->m_data)[i] = srcArray[i].asInt();
        }
        break;
    case hkClassMember::TYPE_UINT32:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<unsigned int>(arr->m_size);
        stride = sizeof(unsigned int);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<unsigned int *>(arr->m_data)[i] = static_cast<unsigned int>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_INT64:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<__int64>(arr->m_size);
        stride = sizeof(__int64);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<__int64 *>(arr->m_data)[i] = static_cast<__int64>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_UINT64:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<unsigned __int64>(arr->m_size);
        stride = sizeof(unsigned __int64);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<unsigned __int64 *>(arr->m_data)[i] = static_cast<unsigned __int64>(static_cast<__int64>(srcArray[i].asInt()));
        }
        break;
    case hkClassMember::TYPE_ULONG:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<unsigned long>(arr->m_size);
        stride = sizeof(unsigned long);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<unsigned long *>(arr->m_data)[i] = static_cast<unsigned long>(srcArray[i].asInt());
        }
        break;
    case hkClassMember::TYPE_REAL:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<float>(arr->m_size);
        stride = sizeof(float);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<float *>(arr->m_data)[i] = srcArray[i].asReal();
        }
        break;
    case hkClassMember::TYPE_HALF:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkHalf>(arr->m_size);
        stride = sizeof(hkHalf);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkHalf *>(arr->m_data)[i] = srcArray[i].asReal();
        }
        break;
    case hkClassMember::TYPE_VECTOR4:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkVector4>(arr->m_size);
        stride = sizeof(hkVector4);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkVector4 *>(arr->m_data)[i] = srcArray[i].asVector4();
        }
        break;
    case hkClassMember::TYPE_QUATERNION:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkQuaternion>(arr->m_size);
        stride = sizeof(hkQuaternion);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkQuaternion *>(arr->m_data)[i] = srcArray[i].asQuaternion();
        }
        break;
    case hkClassMember::TYPE_MATRIX3:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkMatrix3>(arr->m_size);
        stride = sizeof(hkMatrix3);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkMatrix3 *>(arr->m_data)[i] = srcArray[i].asMatrix3();
        }
        break;
    case hkClassMember::TYPE_ROTATION:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkRotation>(arr->m_size);
        stride = sizeof(hkRotation);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkRotation *>(arr->m_data)[i] = srcArray[i].asRotation();
        }
        break;
    case hkClassMember::TYPE_QSTRANSFORM:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkQsTransform>(arr->m_size);
        stride = sizeof(hkQsTransform);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkQsTransform *>(arr->m_data)[i] = srcArray[i].asQsTransform();
        }
        break;
    case hkClassMember::TYPE_MATRIX4:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkMatrix4>(arr->m_size);
        stride = sizeof(hkMatrix4);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkMatrix4 *>(arr->m_data)[i] = srcArray[i].asMatrix4();
        }
        break;
    case hkClassMember::TYPE_TRANSFORM:
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkTransform>(arr->m_size);
        stride = sizeof(hkTransform);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkTransform *>(arr->m_data)[i] = srcArray[i].asTransform();
        }
        break;
    case hkClassMember::TYPE_STRUCT:
    {
        hkClass const * klass = getMemberClassAndCheck(member, srcArray[0].asObject());
        if (klass)
        {
            arr->m_size = srcArray.getSize();
            int allocBytes = arr->m_size * klass->getObjectSize();
            arr->m_data = hkMemHeapBufAlloc<char>(allocBytes);
            stride = klass->getObjectSize();
            hkString::memSet(arr->m_data, 0, srcArray.getSize() * klass->getObjectSize());
            for (int i = 0; i < srcArray.getSize() && result == HK_SUCCESS; ++i)
            {
#line 443
                HK_ASSERT(0x1cae34b5, hkString::strCmp(member.getClass()->getName(), srcArray[i].asObject().getClass().getName()) == 0);
                void * elemPtr = hkAddByteOffset(arr->m_data, i * klass->getObjectSize());
                result = fillNativeMembers(elemPtr, srcArray[i].asObject());
            }
        }
        break;
    }
    case hkClassMember::TYPE_POINTER:
    {
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<void *>(arr->m_size);
        stride = sizeof(void *);
        hkString::memSet(arr->m_data, 0, arr->m_size * stride);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            hkDataObject obj = srcArray[i].asObject();
            if (!obj.isNull())
            {
                hkVariant v = findOrCopy(obj, notOwned);
                if (!v.m_object)
                {
                    result = HK_FAILURE;
                }
                else
                {
                    hkClass const * klass = getMemberClassAndCheck(member, srcArray[i].asObject());
#line 472
                    HK_ASSERT(0x24d2347f, hkString::strCmp(v.m_class->getName(), klass->getName()) == 0);
                    static_cast<void **>(arr->m_data)[i] = v.m_object;
                }
            }
        }
        break;
    }
    case hkClassMember::TYPE_VARIANT:
    {
#line 482
        HK_ASSERT(0x58b5a9b9, !m_allocatedOnHeap);
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkVariant>(arr->m_size);
        stride = sizeof(hkVariant);
        hkString::memSet(arr->m_data, 0, arr->m_size * stride);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            hkDataObject obj = srcArray[i].asObject();
            if (!obj.isNull())
            {
                hkVariant v = findOrCopy(obj, notOwned);
                if (!v.m_object)
                {
                    result = HK_FAILURE;
                }
                else
                {
                    static_cast<hkVariant *>(arr->m_data)[i] = v;
                }
            }
        }
        break;
    }
    case hkClassMember::TYPE_CSTRING:
    {
#line 508
        HK_ASSERT(0x36696467, !m_allocatedOnHeap);
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<char *>(arr->m_size);
        stride = sizeof(char *);
        for (int i = 0; i < srcArray.getSize() && result == HK_SUCCESS; ++i)
        {
            result = fillNativeSimpleMember(hkAddByteOffset(arr->m_data, stride * i), member.getSubType(), srcArray[i], HK_NULL, notOwned);
        }
    }
    case hkClassMember::TYPE_STRINGPTR:
    {
        arr->m_size = srcArray.getSize();
        arr->m_data = hkMemHeapBufAlloc<hkStringPtr>(arr->m_size);
        stride = sizeof(hkStringPtr);
        for (int i = 0; i < srcArray.getSize() && result == HK_SUCCESS; ++i)
        {
            result = fillNativeSimpleMember(hkAddByteOffset(arr->m_data, stride * i), member.getSubType(), srcArray[i], HK_NULL, notOwned);
        }
        break;
    }
    case hkClassMember::TYPE_VOID:
        break;
    default:
#line 536
        HK_ASSERT2(0x72c24629, false, "Unexpected type " << member.getSubType() << " found.");
        return HK_FAILURE;
    }

    if (stride > 0)
    {
        m_trackedData->addChunk(arr->m_data, stride * arr->m_size, static_cast<HK_MEMORY_CLASS>(24));
    }
    if (member.getType() == hkClassMember::TYPE_ARRAY)
    {
        arr->m_capacityAndFlags = arr->m_size;
        if (!m_allocatedOnHeap)
        {
            arr->m_capacityAndFlags |= 0x80000000;
        }
    }
    return result;
}

hkResult Copier::fillNativeEnumMember(void * dst, hkClassMember const & member, hkDataObject::Value const & srcValue, hkClass const & klass)
{
    switch (member.getType())
    {
    case hkClassMember::TYPE_ENUM:
        if (member.hasEnumClass())
        {
            int val = srcValue.asInt();
            member.setEnumValue(dst, val);
        }
        break;
    case hkClassMember::TYPE_FLAGS:
        if (member.hasEnumClass())
        {
            int val = srcValue.asInt();
            member.setEnumValue(dst, val);
        }
        break;
    default:
#line 581
        HK_ASSERT2(0x69e21810, false, "Unexpected type " << member.getType() << " found.");
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

hkResult Copier::fillNativeMembers(void * dstObj, hkDataObject const & srcObj)
{
#line 727
    HK_ASSERT(0x44b6ca12, !srcObj.isNull());
    hkResult result = HK_SUCCESS;
    hkClass const * klass = findClassOf(srcObj);
    while (klass)
    {
        for (int i = 0; i < klass->getNumDeclaredMembers(); ++i)
        {
            hkClassMember const & member = klass->getDeclaredMember(i);
            void * mem = hkAddByteOffset(dstObj, member.getOffset());
            if (!srcObj.hasMember(member.getName()))
            {
                if (member.getType() == hkClassMember::TYPE_ARRAY)
                {
                    static_cast<hkArray<char> *>(mem)->m_capacityAndFlags = 0x80000000;
                }
                continue;
            }
            hkDataObject::Value const srcValue = const_cast<hkDataObject &>(srcObj)[member.getName()];
            int numelem = getNumElementsInMember(member);
            int elementSize = member.getSizeInBytes() / numelem;
            hkClassMember::Type clsType = member.getType();
            int noOwn = member.getFlags().get(hkClassMember::NOT_OWNED);
            switch (clsType)
            {
            case hkClassMember::TYPE_BOOL:
            case hkClassMember::TYPE_CHAR:
            case hkClassMember::TYPE_INT8:
            case hkClassMember::TYPE_UINT8:
            case hkClassMember::TYPE_INT16:
            case hkClassMember::TYPE_UINT16:
            case hkClassMember::TYPE_INT32:
            case hkClassMember::TYPE_UINT32:
            case hkClassMember::TYPE_INT64:
            case hkClassMember::TYPE_UINT64:
            case hkClassMember::TYPE_ULONG:
            case hkClassMember::TYPE_REAL:
            case hkClassMember::TYPE_HALF:
            case hkClassMember::TYPE_VECTOR4:
            case hkClassMember::TYPE_QUATERNION:
            case hkClassMember::TYPE_MATRIX3:
            case hkClassMember::TYPE_ROTATION:
            case hkClassMember::TYPE_QSTRANSFORM:
            case hkClassMember::TYPE_MATRIX4:
            case hkClassMember::TYPE_TRANSFORM:
            case hkClassMember::TYPE_STRUCT:
            case hkClassMember::TYPE_CSTRING:
            case hkClassMember::TYPE_STRINGPTR:
            case hkClassMember::TYPE_VARIANT:
                if (numelem == 1)
                {
                    result = fillNativeSimpleMember(mem, clsType, srcValue, member.getClass(), noOwn);
                }
                else
                {
                    hkDataArray a = srcValue.asArray();
#line 789
                    HK_ASSERT(0x7016d093, a.getSize() <= numelem);
                    for (int j = 0; j < a.getSize() && result == HK_SUCCESS; ++j)
                    {
                        result = fillNativeSimpleMember(hkAddByteOffset(mem, j * elementSize), clsType, a[j], member.getClass(), noOwn);
                    }
                }
                break;
            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
                if (m_allocatedOnHeap && (member.getType() == hkClassMember::TYPE_SIMPLEARRAY
                    || member.getSubType() == hkClassMember::TYPE_VARIANT || member.getSubType() == hkClassMember::TYPE_CSTRING))
                {
                    result = HK_FAILURE;
                }
                else
                {
                    result = copyIntoNativeArray(mem, member, srcValue.asArray());
                }
                break;
            case hkClassMember::TYPE_POINTER:
                if (member.getSubType() == hkClassMember::TYPE_CHAR)
                {
                    if (numelem == 1)
                    {
                        result = fillNativeSimpleMember(mem, hkClassMember::TYPE_CSTRING, srcValue, HK_NULL, noOwn);
                    }
                    else
                    {
                        hkDataArray a = srcValue.asArray();
#line 824
                        HK_ASSERT(0x726b7ceb, a.getSize() <= numelem);
                        for (int j = 0; j < a.getSize() && result == HK_SUCCESS; ++j)
                        {
                            result = fillNativeSimpleMember(hkAddByteOffset(mem, j * elementSize), hkClassMember::TYPE_CSTRING, a[j], HK_NULL, noOwn);
                        }
                    }
                }
                else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
                {
                    if (numelem == 1)
                    {
                        result = fillNativeSimpleMember(mem, clsType, srcValue, getMemberClassAndCheck(member, srcValue.asObject()), noOwn);
                    }
                    else
                    {
                        hkDataArray a = srcValue.asArray();
#line 840
                        HK_ASSERT(0x50eb8bb5, a.getSize() <= numelem);
                        for (int j = 0; j < a.getSize() && result == HK_SUCCESS; ++j)
                        {
                            result = fillNativeSimpleMember(hkAddByteOffset(mem, j * elementSize), clsType, a[j], getMemberClassAndCheck(member, a[j].asObject()), noOwn);
                        }
                    }
                }
                break;
            case hkClassMember::TYPE_ENUM:
            case hkClassMember::TYPE_FLAGS:
                result = fillNativeEnumMember(mem, member, srcValue, *klass);
                break;
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                if (m_allocatedOnHeap)
                {
                    result = HK_FAILURE;
                }
                else
                {
#line 863
                    HK_ASSERT2(0x7edfac51, numelem == 1, "Multidimentional arrays are not supported.");
                    struct HomogeneousArray
                    {
                        hkClass const * m_type;
                        void * m_data;
                        int m_size;
                    };
                    HomogeneousArray * homog = static_cast<HomogeneousArray *>(mem);
                    hkDataArray a = srcValue.asArray();
                    homog->m_type = getMemberClassAndCheck(member, a[0].asObject());
                    homog->m_size = a.getSize();
                    int clsSize = homog->m_type->getObjectSize();
                    int totalSize = clsSize * homog->m_size;
                    homog->m_data = hkMemHeapBufAlloc<char>(totalSize);
                    hkString::memSet(homog->m_data, 0, totalSize);
                    m_trackedData->addChunk(homog->m_data, clsSize * homog->m_size, static_cast<HK_MEMORY_CLASS>(6));
                    for (int j = 0; j < homog->m_size && result == HK_SUCCESS; ++j)
                    {
                        result = fillNativeMembers(hkAddByteOffset(homog->m_data, clsSize * j), a[j].asObject());
                    }
                }
                break;
            }
            default:
#line 891
                HK_ASSERT(0x28cf84ad, 0);
                result = HK_FAILURE;
                break;
            }
            if (result == HK_FAILURE)
            {
                char typeName[256];
#line 899
                HK_WARN(0x43ae1f6b, "Cannot generate 'alive' object of class containing member " << klass->getName() << "::" << member.getName() << " of type " << getMemberTypeName(member, typeName, sizeof(typeName)) << ".");
                return HK_FAILURE;
            }
        }
        klass = klass->getParent();
    }
    return result;
}

static int getNumElementsInMember(hkClassMember const & member)
{
    int count = member.getCstyleArraySize();
    return count ? count : 1;
}

static char * getMemberTypeName(hkClassMember const & member, char * buf, int bufSize)
{
    member.getTypeName(buf, bufSize);
    hkStringBuf sb(buf);
    sb.replace("&lt;", "<", hkStringBuf::REPLACE_ALL);
    sb.replace("&gt;", ">", hkStringBuf::REPLACE_ALL);
    hkString::strCpy(buf, sb.cString());
    return buf;
}

hkObjectResource * hkDataObjectUtil::toObject(hkDataObject const & obj)
{
    return toObjectWithRegistry(obj, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry(), hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
}

hkObjectResource * hkDataObjectUtil::toObjectWithRegistry(hkDataObject const & obj, hkClassNameRegistry const * classReg, hkTypeInfoRegistry const * typeReg)
{
#line 915
    HK_ASSERT(0x693c0602, classReg);
    return Copier(classReg, 1).toObject(obj, typeReg);
}

hkResource * hkDataObjectUtil::toResource(hkDataObject const & obj)
{
    return toResourceWithRegistry(obj, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry());
}

hkResource * hkDataObjectUtil::toResourceWithRegistry(hkDataObject const & obj, hkClassNameRegistry const * classReg)
{
#line 926
    HK_ASSERT(0x693c0602, classReg);
    return Copier(classReg, 0).toResource(obj);
}

hkDataObject::Type hkDataObjectUtil::getTypeFromMemberType(hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const * klass, int isTuple)
{
    if (mtype == hkClassMember::TYPE_ENUM || mtype == hkClassMember::TYPE_FLAGS)
    {
        mtype = stype;
        stype = hkClassMember::TYPE_VOID;
    }
#line 937
    HK_ASSERT(0x58838a21, stype != hkClassMember::TYPE_ENUM && stype != hkClassMember::TYPE_FLAGS);
    static hkDataObject::Type const lut[] = {
        hkDataObject::TYPE_VOID,
        hkDataObject::TYPE_BYTE,
        hkDataObject::TYPE_BYTE,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_BYTE,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_REAL,
        hkDataObject::TYPE_VEC_4,
        hkDataObject::TYPE_VEC_4,
        hkDataObject::TYPE_VEC_12,
        hkDataObject::TYPE_VEC_12,
        hkDataObject::TYPE_VEC_12,
        hkDataObject::TYPE_VEC_16,
        hkDataObject::TYPE_VEC_16,
        hkDataObject::TYPE_VOID,
        hkDataObject::TYPE_OBJECT,
        hkDataObject::TYPE_VOID,
        hkDataObject::TYPE_ARRAY,
        hkDataObject::TYPE_ARRAY,
        hkDataObject::TYPE_VOID,
        hkDataObject::TYPE_STRUCT,
        hkDataObject::TYPE_ARRAY,
        static_cast<hkDataObject::Type>(hkDataObject::TYPE_ARRAY | hkDataObject::TYPE_STRUCT),
        hkDataObject::TYPE_OBJECT,
        hkDataObject::TYPE_CSTRING,
        hkDataObject::TYPE_INT,
        hkDataObject::TYPE_VOID,
        hkDataObject::TYPE_REAL,
        hkDataObject::TYPE_CSTRING,
        hkDataObject::TYPE_VOID
    };
#line 980
    HK_ASSERT(0x56c8eb98, unsigned(mtype) < HK_COUNT_OF(lut));
    hkDataObject::Type ret = lut[mtype];
    if (ret == hkDataObject::TYPE_ARRAY)
    {
        switch (stype)
        {
        case hkClassMember::TYPE_VOID:
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ZERO:
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_SIMPLEARRAY:
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        case hkClassMember::TYPE_VARIANT:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_FLAGS:
        case hkClassMember::TYPE_HALF:
        case hkClassMember::TYPE_STRINGPTR:
            ret = static_cast<hkDataObject::Type>(ret | lut[stype]);
            break;
        case hkClassMember::TYPE_UINT8:
            ret = static_cast<hkDataObject::Type>(hkDataObject::TYPE_BYTE | hkDataObject::TYPE_ARRAY);
            break;
        case hkClassMember::TYPE_STRUCT:
        {
#line 1031
            HK_ASSERT(0x165ae383, klass);
            int isSimple = 1;
            for (int i = 0; i < klass->getNumMembers(); ++i)
            {
                switch (klass->getMember(i).getType())
                {
                case hkClassMember::TYPE_ARRAY:
                case hkClassMember::TYPE_SIMPLEARRAY:
                case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                    isSimple = 0;
                    goto done;
                default:
                    break;
                }
            }
        done:
            ret = static_cast<hkDataObject::Type>((isSimple ? 1 : 0) + hkDataObject::TYPE_ARRAY + hkDataObject::TYPE_OBJECT);
            break;
        }
        default:
#line 1052
            HK_ASSERT(0x2a7ac19f, 0);
            break;
        }
    }
    if (isTuple)
    {
        ret = static_cast<hkDataObject::Type>(ret | hkDataObject::TYPE_TUPLE);
    }
    return ret;
}

template class hkMapBase<hkDataObject::Handle, int, Copier::HandleOps>;
template class hkMap<hkDataObject::Handle, int, Copier::HandleOps>;
