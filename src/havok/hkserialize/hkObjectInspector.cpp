/* ---------- headers */

#include "havok/hkserialize/hkObjectInspector.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static int calcCArraySize(hkClassMember const & member);
static void scanArrayOfPointers(void const * data, int numPointers, hkClass const * klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers);
static void scanArrayOfVariants(void const * data, int numVariants, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers);
static hkResult scanArrayOfStructs(void const * data, int numStructs, hkClass const * klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers);
static hkResult scanBody(void const * object, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers);

/* ---------- globals */

/* ---------- public code */

hkResult hkObjectInspector::getPointers(void const * object, hkClass const & klass, hkArray<Pointer, hkContainerTempAllocator> & outContainedPointers)
{
    return scanBody(object, klass, outContainedPointers);
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Util\\hkObjectInspector.cpp"

hkResult hkObjectInspector::walkPointers(void const * object, hkClass const & klass, ObjectListener * listener)
{
    hkArray<Pointer, hkContainerTempAllocator> listOfPointers;
    if (getPointers(object, klass, listOfPointers) == HK_SUCCESS &&
        listener->objectCallback(object, klass, listOfPointers) == HK_SUCCESS)
    {
        for (int i = 0; i < listOfPointers.getSize(); ++i)
        {
#line 285
            HK_ASSERT2(0x15a09058, *(listOfPointers[i].location) == HK_NULL || ( *(listOfPointers[i].location) != HK_NULL && listOfPointers[i].klass != HK_NULL ), "Cannot walk through an object of unknown type.");
            if (*(listOfPointers[i].location) != HK_NULL)
            {
                if (walkPointers(*(listOfPointers[i].location), *listOfPointers[i].klass, listener) == HK_FAILURE)
                {
                    return HK_FAILURE;
                }
            }
        }
        return HK_SUCCESS;
    }

    return HK_FAILURE;
}

/* ---------- private code */

static int calcCArraySize(hkClassMember const & member)
{
    return member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
}

static void scanArrayOfPointers(void const * data, int numPointers, hkClass const * klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers)
{
    int pointerSize = sizeof(void *);
    hkObjectInspector::Pointer * outPointers = outContainedPointers.expandBy(numPointers);
    for (int i = 0; i < numPointers; ++i)
    {
        void ** location;
        void const * addr = static_cast<char const *>(data) + i * pointerSize;
        location = reinterpret_cast<void **>(const_cast<void *>(addr));
        outPointers[i].location = location;
        outPointers[i].klass = klass;
    }
}

static void scanArrayOfVariants(void const * data, int numVariants, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers)
{
    hkObjectInspector::Pointer * out = outContainedPointers.expandBy(numVariants);
    hkVariant const * variants = static_cast<hkVariant const *>(data);
    for (int i = 0; i < numVariants; ++i)
    {
        void ** loc = const_cast<void **>(&variants[i].m_object);
        out[i].location = loc;
        out[i].klass = variants[i].m_class;
    }
}

static hkResult scanArrayOfStructs(void const * data, int numStructs, hkClass const * klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers)
{
    int structSize = klass->getObjectSize();
    for (int i = 0; i < numStructs; ++i)
    {
        void const * obj = static_cast<char const *>(data) + i * structSize;
        if (hkObjectInspector::getPointers(obj, *klass, outContainedPointers) == HK_FAILURE)
        {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}

static hkResult scanBody(void const * object, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & outContainedPointers)
{
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        hkClassMember const & member = klass.getMember(i);
        void const * memberData = static_cast<char const *>(object) + member.getOffset();

        switch (member.getType())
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
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ZERO:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_FLAGS:
        case hkClassMember::TYPE_HALF:
        case hkClassMember::TYPE_STRINGPTR:
            break;

        case hkClassMember::TYPE_POINTER:
            if (member.getSubType() == hkClassMember::TYPE_STRUCT)
            {
                void const * ptr = memberData;
                ptr = *static_cast<void const * const *>(ptr);
                scanArrayOfPointers(memberData, calcCArraySize(member), &member.getStructClass(), outContainedPointers);
            }
            break;

        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            {
                hkArrayBase<void *> const * arr = static_cast<hkArrayBase<void *> const *>(memberData);
                hkClassMember::Type type = member.getArrayType();
                if (arr->m_data != HK_NULL)
                {
                    if (type == hkClassMember::TYPE_POINTER)
                    {
                        scanArrayOfPointers(arr->m_data, arr->m_size, &member.getStructClass(), outContainedPointers);
                    }
                    else if (type == hkClassMember::TYPE_STRUCT)
                    {
                        if (scanArrayOfStructs(arr->m_data, arr->m_size, &member.getStructClass(), outContainedPointers) == HK_FAILURE)
                        {
                            return HK_FAILURE;
                        }
                    }
                    else if (type == hkClassMember::TYPE_VARIANT)
                    {
                        hkArrayBase<hkVariant> const * variantArr = static_cast<hkArrayBase<hkVariant> const *>(memberData);
                        scanArrayOfVariants(variantArr->m_data, variantArr->m_size, outContainedPointers);
                    }
                }
            }
            break;

        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                hkClassMemberAccessor::HomogeneousArray const * arr = static_cast<hkClassMemberAccessor::HomogeneousArray const *>(memberData);
                if (arr->m_data != HK_NULL)
                {
                    hkClass const * arrClass = arr->m_class;
                    if (arrClass != HK_NULL)
                    {
                        if (scanArrayOfStructs(arr->m_data, arr->m_size, arrClass, outContainedPointers) == HK_FAILURE)
                        {
                            return HK_FAILURE;
                        }
                    }
                }
            }
            break;

        case hkClassMember::TYPE_STRUCT:
            {
                hkClass const * structClass = &member.getStructClass();
                if (scanArrayOfStructs(memberData, calcCArraySize(member), structClass, outContainedPointers) == HK_FAILURE)
                {
                    return HK_FAILURE;
                }
            }
            break;

        case hkClassMember::TYPE_VARIANT:
            scanArrayOfVariants(memberData, calcCArraySize(member), outContainedPointers);
            break;

        default:
#line 256
            HK_ERROR(0x641e3e03, "Unknown class member found during write of data.");
            return HK_FAILURE;
        }
    }

    return HK_SUCCESS;
}

#pragma pop_macro("__FILE_HAVOK__")
