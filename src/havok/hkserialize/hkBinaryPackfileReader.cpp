#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkPointerMap.h"

#include "havok/hkserialize/hkBinaryPackfileReader.h"
#include "havok/hkserialize/hkPackfileHeaderClass.h"
#include "havok/hkserialize/hkPackfileSectionHeader.h"
#include "havok/hkserialize/hkPackfileData.h"
#include "havok/hkserialize/hkSerializeMultiMap.h"
#include "havok/hkserialize/hkPackfileObjectUpdateTracker.h"
#include "havok/hkserialize/hkChainedClassNameRegistry.h"
#include "havok/hkserialize/hkStaticClassNameRegistry.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkVersionRegistry.h"
#include "havok/hkserialize/hkVersionUtil.h"
#include "havok/hkserialize/hkStructureLayout.h"
#include "havok/hkserialize/hkObjectInspector.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkClassEnumClass.h"
#include "havok/hkbase/hkClassMemberClass.h"
#include "havok/hkbase/hkClassVersion1Class.h"
#include "havok/hkbase/hkClassVersion1PaddedClass.h"
#include "havok/hkbase/hkStreamReader.h"
#include "havok/hkbase/hkTypeInfoRegistry.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\Binary\\hkBinaryPackfileReader.cpp"

#define hkSizeOf(T) static_cast<int>(sizeof(T))
typedef int hkInt32;
#define HK_MEMORY_CLASS_SERIALIZE 5

template<typename T>
inline T const * hkAddByteOffsetConst(T const * ptr, long offset)
{
    return reinterpret_cast<T const *>(reinterpret_cast<char const *>(ptr) + offset);
}

template<typename T>
void hkArrayBase<T>::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkArrayBase<T>));
    }
}

template<>
struct hkIsPodType<hkVariant> : public hkTraitBool<true>
{
};

/* ---------- definitions */

#define HK_BINARY_PACKFILE_READER_INTERNAL
#include "havok/hkserialize/hkBinaryPackfileReaderInternal.h"
#undef HK_BINARY_PACKFILE_READER_INTERNAL

/* ---------- globals */

namespace
{
    static char const * const wrongMetadataVersions[] =
    {
        "Havok-5.0.0-b1",
        "Havok-5.0.0-r1",
        "Havok-5.1.0-r1",
        HK_NULL
    };

    static char const * const correctSignatureVersions[] =
    {
        "Havok-3",
        "Havok-4.0",
        "Havok-4.1",
        "Havok-4.5.0-b1",
        "Havok-4.6.0-r1",
        HK_NULL
    };
}

/* ---------- private code */

namespace
{
    void updateSectionHeaders(hkPackfileSectionHeader * sectionHeaders, int numSections)
    {
        for (int i = 0; i < numSections; ++i)
        {
            hkPackfileSectionHeader * header = &sectionHeaders[i];
            header->m_endOffset = header->m_importsOffset;
            header->m_importsOffset = header->m_endOffset;
            header->m_exportsOffset = header->m_endOffset;
        }
    }

    void setVariantClassPointers(hkVariant * variants, int numVariants, hkPointerMap<void const *, hkClass const *> const & map)
    {
        for (int i = 0; i < numVariants; ++i)
        {
            if (variants[i].m_object && !variants[i].m_class)
            {
                variants[i].m_class = map.getWithDefault(variants[i].m_object, HK_NULL);
                if (!variants[i].m_class)
                {
#line 93
                    HK_WARN(0x067fde46, "Can not find class pointer for an object at 0x" << variants[i].m_object << ".\n" << "You will have to set manually corresponding class pointer in the variant. Otherwise you have to store metadata in the packfile.");
                }
            }
        }
    }

    void resurrectVariantClassPointers(void * objP, hkClass const & klass, hkPointerMap<void const *, hkClass const *> const & map, int numElements)
    {
        for (int memberIdx = 0; memberIdx < klass.getNumMembers(); ++memberIdx)
        {
            hkClassMember const & member = klass.getMember(memberIdx);
            if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }
            switch (member.getType())
            {
            case hkClassMember::TYPE_VARIANT:
            {
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    setVariantClassPointers(static_cast<hkVariant *>(accessor.asRaw()), count, map);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
            {
                if (member.getSubType() == hkClassMember::TYPE_VARIANT)
                {
                    void * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(obj, &member);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        setVariantClassPointers(static_cast<hkVariant *>(array.m_data), array.m_size, map);
                        obj = hkAddByteOffset(obj, klass.getObjectSize());
                    }
                }
                else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
                {
#line 140
                    HK_ASSERT(0x4b220a34, member.hasClass());
                    void * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(obj, &member);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        resurrectVariantClassPointers(array.m_data, member.getStructClass(), map, array.m_size);
                        obj = hkAddByteOffset(obj, klass.getObjectSize());
                    }
                }
                break;
            }
            case hkClassMember::TYPE_STRUCT:
            {
#line 155
                HK_ASSERT(0x339f5834, member.hasClass());
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    resurrectVariantClassPointers(accessor.asRaw(), member.getStructClass(), map, count);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
#line 169
                HK_ASSERT(0x4a4b6a18, member.getCstyleArraySize() == 0);
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    hkClassMemberAccessor::HomogeneousArray & array = accessor.asHomogeneousArray();
                    if (array.m_data && array.m_class)
                    {
                        resurrectVariantClassPointers(array.m_data, *array.m_class, map, array.m_size);
                    }
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            default:
                break;
            }
        }
    }

    hkResult PackfileObjectsCollector::objectCallback(void const * objP, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & containedPointers)
    {
#line 214
        HK_ASSERT(0x6b56a08d, m_seenObjects.getWithDefault(objP,PackfileObjectsCollector::Flags(0)) < PackfileObjectsCollector::DONE);
        if (hkSerializeLog)
        {
            hkSerializeLog->printf("CollectObject(addr=0x%p,klass=\"%s\")\n", objP, klass.getName());
        }
        hkVariant & v = m_objectsOut.expandOne();
        v.m_class = &klass;
        v.m_object = const_cast<void *>(objP);
        m_seenObjects.insert(objP, DONE);

        {
            hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> remaining;
            remaining.reserveExactly(containedPointers.getSize());
            for (int i = 0; i < containedPointers.getSize(); ++i)
            {
                hkObjectInspector::Pointer & p = containedPointers[i];
                void * objPtr = *p.location;
                if (objPtr && hkSerializeLog)
                {
                    hkSerializeLog->printf("CollectObjectHasPointer(addr=0x%p,klass=\"%s\",klasssig=0x%x,seen=%i)\n", objPtr, p.klass->getName(), p.klass->getSignature(), !!m_seenObjects.hasKey(objPtr));
                }
                if (objPtr && m_seenObjects.hasKey(objPtr) == false)
                {
                    p.klass = m_finishMap.getWithDefault(objPtr, p.klass);
                    m_seenObjects.insert(objPtr, SEEN);
#line 234
                    HK_ASSERT2(0x15a09058, p.klass != HK_NULL, "Cannot walk through an object of unknown type. Are you trying to version old packfile with no meta-data?");
                    hkPackfileReader::updateMetaDataInplace(const_cast<hkClass *>(p.klass), m_fileVersion, m_contentsVersion, m_classesDone);
                    remaining.expandOne() = p;
                }
            }
            containedPointers.swap(remaining);
            resurrectVariantClassPointers(const_cast<void *>(objP), klass, m_finishMap, 1);
        }
        return HK_SUCCESS;
    }

    void PackfilePointersMapListener::updateClassPointers(hkObjectInspector::Pointer & p)
    {
#line 270
        HK_ASSERT2(0x15a09058, p.klass != HK_NULL, "Cannot walk through an object of unknown type. Are you trying to version old packfile with no meta-data?");
        void * objPtr = *p.location;
#line 272
        HK_ASSERT(0x5cf1220f, objPtr);
        hkPackfileReader::updateMetaDataInplace(const_cast<hkClass *>(p.klass), m_fileVersion, m_contentsVersion, m_classesDone);
        if (p.klass->hasVtable())
        {
            char const * className = m_tracker.m_finish.getWithDefault(objPtr, HK_NULL);
#line 279
            HK_ASSERT2(0x15a0905c, className != HK_NULL, "The virtual object at 0x" << objPtr << " is not found in the finish table, base class is " << p.klass->getName());
            p.klass = m_classReg.getClassByName(className);
#line 281
            HK_ASSERT2(0x15a0905d, p.klass != HK_NULL, "The class " << className << " is not registered?");
            hkPackfileReader::updateMetaDataInplace(const_cast<hkClass *>(p.klass), m_fileVersion, m_contentsVersion, m_classesDone);
        }
    }

    hkResult PackfilePointersMapListener::objectCallback(void const * objP, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & containedPointers)
    {
#line 288
        HK_ASSERT(0x7cc342ab, m_seenObjects.getWithDefault(objP,Flags(0)) < DONE);
        m_seenObjects.insert(objP, DONE);
        hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> remaining;
        remaining.reserveExactly(containedPointers.getSize());
        for (int i = 0; i < containedPointers.getSize(); ++i)
        {
            hkObjectInspector::Pointer & p = containedPointers[i];
            void * objPtr = *p.location;
            if (hkSerializeLog)
            {
                hkSerializeLog->printf("ObjectPointedBy(obj=0x%p,loc=0x%p)\n", objPtr, p.location);
            }
            m_tracker.objectPointedBy(objPtr, p.location);
            if (objPtr && m_seenObjects.hasKey(objPtr) == false)
            {
                m_seenObjects.insert(objPtr, SEEN);
                updateClassPointers(p);
                remaining.expandOne() = p;
            }
        }
        containedPointers.swap(remaining);
        return HK_SUCCESS;
    }

    hkResult PackfileCstringListener::objectCallback(void const * objP, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & containedPointers)
    {
#line 331
        HK_ASSERT(0x7cc342ab, m_seenObjects.getWithDefault(objP, Flags(0)) < DONE);
        m_seenObjects.insert(objP, DONE);
        hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> remaining;
        remaining.reserveExactly(containedPointers.getSize());
        for (int i = 0; i < containedPointers.getSize(); ++i)
        {
            hkObjectInspector::Pointer & p = containedPointers[i];
            void * objPtr = *p.location;
            if (objPtr && m_seenObjects.hasKey(objPtr) == false)
            {
                m_seenObjects.insert(objPtr, SEEN);
                remaining.expandOne() = p;
            }
        }
        containedPointers.swap(remaining);
        updateObjectCstrings(const_cast<void *>(objP), klass, 1);
        return HK_SUCCESS;
    }

    void PackfileCstringListener::checkAndReallocateCstrings(char ** strings, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            if (reinterpret_cast<hkUlong>(strings[i]) & 1)
            {
                strings[i] = hkString::strDup(strings[i]);
                m_tracker.addAllocation(strings[i]);
            }
        }
    }

    void PackfileCstringListener::updateObjectCstrings(void * objP, hkClass const & klass, int numElements)
    {
        for (int memberIdx = 0; memberIdx < klass.getNumMembers(); ++memberIdx)
        {
            hkClassMember const & member = klass.getMember(memberIdx);
            if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }
            switch (member.getType())
            {
            case hkClassMember::TYPE_CSTRING:
            {
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    checkAndReallocateCstrings(static_cast<char **>(accessor.asRaw()), count);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
            {
                if (member.getSubType() == hkClassMember::TYPE_STRUCT)
                {
#line 391
                    HK_ASSERT(0x4b220a34, member.hasClass());
                    void * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(obj, &member);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        updateObjectCstrings(array.m_data, member.getStructClass(), array.m_size);
                        obj = hkAddByteOffset(obj, klass.getObjectSize());
                    }
                }
                else if (member.getSubType() == hkClassMember::TYPE_CSTRING)
                {
                    void * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(obj, &member);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        checkAndReallocateCstrings(static_cast<char **>(array.m_data), array.m_size);
                        obj = hkAddByteOffset(obj, klass.getObjectSize());
                    }
                }
                break;
            }
            case hkClassMember::TYPE_STRUCT:
            {
#line 418
                HK_ASSERT(0x339f5834, member.hasClass());
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    updateObjectCstrings(accessor.asRaw(), member.getStructClass(), count);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
#line 432
                HK_ASSERT(0x4a4b6a18, member.getCstyleArraySize() == 0);
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    hkClassMemberAccessor::HomogeneousArray & array = accessor.asHomogeneousArray();
                    if (array.m_data && array.m_class)
                    {
                        updateObjectCstrings(array.m_data, *array.m_class, array.m_size);
                    }
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            default:
                break;
            }
        }
    }

    int findEndFixupIndex(int * fixups, int byteSize, int numIntsPerFixup)
    {
        if (byteSize == 0)
        {
            return 0;
        }
#line 461
        HK_ASSERT(0x770f62e2, (byteSize==0) || (byteSize >= numIntsPerFixup*hkSizeOf(hkInt32)));
        int numInts = byteSize / 4;
        int curIndex = numInts - (numInts % numIntsPerFixup);
        while (true)
        {
            if (fixups[curIndex] >= 0)
            {
                return curIndex + numIntsPerFixup;
            }
            else
            {
#line 472
                HK_ASSERT(0x770f62e2, curIndex >= 0);
                curIndex -= numIntsPerFixup;
            }
        }
    }

    char const * getOriginalContentsVersion(hkPackfileHeader const & header)
    {
        if (static_cast<unsigned char>(header.m_contentsVersion[0]) != 0xffu)
        {
            return header.m_contentsVersion;
        }
        else if (header.m_fileVersion == 1)
        {
            return "Havok-3.0.0";
        }
        else if (header.m_fileVersion == 2)
        {
            return "Havok-3.1.0";
        }
        else
        {
#line 494
            HK_ASSERT(0x4d335da9, 0);
            return HK_NULL;
        }
    }

    hkContentsUpdateTracker::hkContentsUpdateTracker(hkPackfileData * data, hkArray<hkVariant> & objects, hkRefPtr<hkChainedClassNameRegistry> & packfileClassRegistry)
        : hkPackfileObjectUpdateTracker(data)
        , m_dirty(0)
        , m_packfileClassRegistry(packfileClassRegistry)
    {
#line 623
        HK_ASSERT(0x3a95e389, m_packfileClassRegistry);
        for (int i = 0; i < objects.getSize(); ++i)
        {
#line 626
            HK_ASSERT(0x5f3fb842, objects[i].m_class);
            retrackVariantAndHomogeneousClasses(objects[i].m_object, *objects[i].m_class, 1);
        }
    }

    void hkContentsUpdateTracker::retrackVariantClassPointers(hkVariant * variants, int numVariants)
    {
        for (int i = 0; i < numVariants; ++i)
        {
            if (variants[i].m_object && variants[i].m_class)
            {
                objectPointedBy(const_cast<hkClass *>(variants[i].m_class), &variants[i].m_class);
            }
        }
    }

    void hkContentsUpdateTracker::retrackVariantAndHomogeneousClasses(void * objP, hkClass const & klass, int numElements)
    {
        for (int memberIdx = 0; memberIdx < klass.getNumMembers(); ++memberIdx)
        {
            hkClassMember const & member = klass.getMember(memberIdx);
            if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }
            switch (member.getType())
            {
            case hkClassMember::TYPE_VARIANT:
            {
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    retrackVariantClassPointers(static_cast<hkVariant *>(accessor.asRaw()), count);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
            {
                if (member.getSubType() == hkClassMember::TYPE_VARIANT)
                {
                    void * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(obj, &member);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        retrackVariantClassPointers(static_cast<hkVariant *>(array.m_data), array.m_size);
                        obj = hkAddByteOffset(obj, klass.getObjectSize());
                    }
                }
                else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
                {
#line 568
                    HK_ASSERT(0x556380a8, member.hasClass());
                    void * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(obj, &member);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        retrackVariantAndHomogeneousClasses(array.m_data, member.getStructClass(), array.m_size);
                        obj = hkAddByteOffset(obj, klass.getObjectSize());
                    }
                }
                break;
            }
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    hkClassMemberAccessor::HomogeneousArray & arr = accessor.asHomogeneousArray();
                    if (arr.m_class)
                    {
                        objectPointedBy(const_cast<hkClass *>(arr.m_class), &arr.m_class);
                        retrackVariantAndHomogeneousClasses(arr.m_data, *arr.m_class, arr.m_size);
                    }
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_STRUCT:
            {
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(obj, &member);
                    retrackVariantAndHomogeneousClasses(accessor.asRaw(), member.getStructClass(), count);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
                break;
            }
            default:
                break;
            }
        }
    }

    void hkContentsUpdateTracker::setDirty()
    {
        m_dirty = 1;
        m_packfileClassRegistry = HK_NULL;
    }

    void hkContentsUpdateTracker::replaceObject(void * oldObject, void * newObject, hkClass const * newClass)
    {
        setDirty();
        hkPackfileObjectUpdateTracker::replaceObject(oldObject, newObject, newClass);
    }

    void hkContentsUpdateTracker::removeFinish(void * object)
    {
        setDirty();
        hkPackfileObjectUpdateTracker::removeFinish(object);
    }

    void ClassUpdateTracker::addAllocation(void * p)
    {
#line 663
        HK_ASSERT(0x594e2ebe, 0);
        m_data->addAllocation(p);
    }

    void ClassUpdateTracker::addChunk(void * p, int bytes, HK_MEMORY_CLASS memoryClass)
    {
#line 664
        HK_ASSERT(0x594e2ebe, m_copy == HK_NULL);
        m_data->addChunk(p, bytes, memoryClass);
        m_copy = p;
        m_copySize = bytes;
    }

    void ClassUpdateTracker::objectPointedBy(void * obj, void * loc)
    {
        void * oldObject = *static_cast<void **>(loc);
        if (oldObject)
        {
            for (int i = m_pointers.getFirstIndex(oldObject); i != -1; i = m_pointers.getNextIndex(i))
            {
                if (m_pointers.getValue(i) == loc)
                {
                    if (obj == oldObject)
                    {
                        return;
                    }
                    m_pointers.removeByIndex(oldObject, i);
                    break;
                }
            }
        }
        if (obj)
        {
            m_pointers.insert(obj, loc);
        }
        *static_cast<void **>(loc) = obj;
    }

    void ClassUpdateTracker::replaceObject(void * oldObject, void * newObject, hkClass const * newClass)
    {
        int i = m_pointers.getFirstIndex(oldObject);
        if (newObject)
        {
            m_pointers.m_indexMap.insert(newObject, i);
        }
        while (i != -1)
        {
            void * ptrOldObject = m_pointers.getValue(i);
#line 703
            HK_ASSERT(0x7fe24edd, *static_cast<void**>(ptrOldObject) == oldObject);
            *static_cast<void **>(ptrOldObject) = newObject;
            i = m_pointers.getNextIndex(i);
        }
    }

    void fixClassEnumClassPointers(hkClass & klass)
    {
        if (hkString::strCmp(klass.getName(), "hctAttributeDescription") == 0)
        {
            char const * memberName = "enum";
            hkClassMember * m = const_cast<hkClassMember *>(klass.getMemberByName(memberName));
#line 772
            HK_ASSERT(0x45ae0d4a, m);
            if (!m->m_class)
            {
                if (reinterpret_cast<hkUint8 const &>(m->m_type) != hkClassMember::TYPE_POINTER || reinterpret_cast<hkUint8 const &>(m->m_subtype) != hkClassMember::TYPE_STRUCT)
                {
                    if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x45ae0d4b, "m->m_type == hkClassMember::TYPE_POINTER && m->m_subtype == hkClassMember::TYPE_STRUCT", __FILE_HAVOK__, 777))
                    {
                        __debugbreak();
                    }
                }
                m->m_class = &hkClassEnumClass;
            }
        }
    }

    void addNonSerializableClasses(hkRefPtr<hkChainedClassNameRegistry> & reg, int fileVersion)
    {
        hkClass const * classes[4] =
        {
            &hkClassClass,
            &hkClassMemberClass,
            &hkClassEnumClass,
            &hkClassEnumItemClass
        };
        if (fileVersion == 1)
        {
            classes[0] = &hkClassVersion1Class;
            classes[1] = &hkClassMemberVersion1Class;
        }
        for (int i = 0; i < 4; ++i)
        {
            reg->registerClass(classes[i], HK_NULL);
        }
    }

    void validateAndRegisterClasses(hkDynamicClassNameRegistry & reg, hkClass const * klass)
    {
        if (!klass || reg.getClassByName(klass->getName()))
        {
            return;
        }
        reg.registerClass(klass, HK_NULL);
        validateAndRegisterClasses(reg, klass->getParent());
        for (int i = 0; i < klass->getNumDeclaredMembers(); ++i)
        {
            hkClassMember const & m = klass->getDeclaredMember(i);
            validateAndRegisterClasses(reg, m.getClass());
        }
    }

    void findAndRegisterHomogeneousClassesIn(hkDynamicClassNameRegistry & reg, void const * objP, hkClass const & klass, int numElements)
    {
        for (int memberIdx = 0; memberIdx < klass.getNumDeclaredMembers(); ++memberIdx)
        {
            hkClassMember const & m = klass.getDeclaredMember(memberIdx);
            if (m.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }
            switch (m.getType())
            {
            case hkClassMember::TYPE_STRUCT:
            {
#line 843
                HK_ASSERT(0x26bfa446, m.hasClass());
                int count = m.getCstyleArraySize() ? m.getCstyleArraySize() : 1;
                void const * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(const_cast<void *>(obj), &m);
                    findAndRegisterHomogeneousClassesIn(reg, accessor.asRaw(), m.getStructClass(), count);
                    obj = hkAddByteOffsetConst(obj, klass.getObjectSize());
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
            {
                if (m.getSubType() == hkClassMember::TYPE_STRUCT)
                {
#line 860
                    HK_ASSERT(0x5fc65b7b, m.hasClass());
                    void const * obj = objP;
                    int i = numElements;
                    while (--i >= 0)
                    {
                        hkClassMemberAccessor accessor(const_cast<void *>(obj), &m);
                        hkClassMemberAccessor::SimpleArray & array = accessor.asSimpleArray();
                        if (array.m_data && array.m_size)
                        {
                            findAndRegisterHomogeneousClassesIn(reg, array.m_data, m.getStructClass(), array.m_size);
                        }
                        obj = hkAddByteOffsetConst(obj, klass.getObjectSize());
                    }
                }
                break;
            }
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                void const * obj = objP;
                int i = numElements;
                while (--i >= 0)
                {
                    hkClassMemberAccessor accessor(const_cast<void *>(obj), &m);
                    hkClassMemberAccessor::HomogeneousArray & array = accessor.asHomogeneousArray();
                    validateAndRegisterClasses(reg, array.m_class);
                    if (array.m_class && array.m_data && array.m_size)
                    {
                        findAndRegisterHomogeneousClassesIn(reg, array.m_data, *array.m_class, array.m_size);
                    }
                    obj = hkAddByteOffsetConst(obj, klass.getObjectSize());
                }
                break;
            }
            default:
                break;
            }
        }
    }

    hkClassNameRegistry const * getGlobalRegistryForPackfileVersion(char const * version)
    {
        if (!version)
        {
            return HK_NULL;
        }
        if (hkString::strCmp(hkVersionUtil::getCurrentVersion(), version) == 0)
        {
            return hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry();
        }
        return hkSingleton<hkVersionRegistry>::getInstance().getClassNameRegistry(version);
    }

    bool IsPublicClassObject(hkClass const * klass)
    {
        char const * name = klass->getName();
        return hkString::strCmp(name, "hkClass") != 0
            && hkString::strCmp(name, "hkClassMember") != 0
            && hkString::strCmp(name, "hkClassEnum") != 0
            && hkString::strCmp(name, "hkClassEnumItem") != 0;
    }

    bool mayContainWrongMetadata(char const * version)
    {
        for (int i = 0; wrongMetadataVersions[i] != HK_NULL; ++i)
        {
            char const * ver = wrongMetadataVersions[i];
            if (hkString::strNcmp(version, ver, hkString::strLen(ver)) == 0)
            {
                return true;
            }
        }
        return false;
    }

    bool containsCorrectSignatures(char const * version)
    {
        for (int i = 0; correctSignatureVersions[i] != HK_NULL; ++i)
        {
            char const * ver = correctSignatureVersions[i];
            if (hkString::strNcmp(version, ver, hkString::strLen(ver)) == 0)
            {
                return false;
            }
        }
        return true;
    }
}

/* ---------- public code */

hkBinaryPackfileReader::hkBinaryPackfileReader()
    : m_header(HK_NULL)
    , m_sections(HK_NULL)
    , m_sectionData(0)
    , m_streamOffset(0)
    , m_loadedObjects(HK_NULL)
    , m_tracker(HK_NULL)
    , m_packfileClassRegistry(HK_NULL)
{
    m_packfileData = new BinaryPackfileData();
}

hkBinaryPackfileReader::~hkBinaryPackfileReader()
{
    delete m_tracker;
    delete m_loadedObjects;
    m_packfileData->removeReference();
}

hkPackfileData * hkBinaryPackfileReader::getPackfileData() const
{
#line 924
    HK_ASSERT2(0x24e3df45, isVersionUpToDate(), "Make sure the versioning is completed before accessing the packfile data.");
    getLoadedObjects();
    if (!m_packfileData->finishedObjects())
    {
        bool createdTracker = (m_tracker == HK_NULL);
        getUpdateTracker();
        hkClassNameRegistry const * reg = getGlobalRegistryForPackfileVersion(getContentsVersion());
        if (reg)
        {
            useClassesFromRegistry(*reg);
        }
        hkPointerMap<void *, char const *> const & finish = m_tracker->m_finish;
        for (hkPointerMap<void *, char const *>::Iterator it = finish.getIterator(); finish.isValid(it); it = finish.getNext(it))
        {
            void * p = finish.getKey(it);
            char const * name = finish.getValue(it);
            m_packfileData->trackObject(p, name);
        }
        m_packfileData->setPackfileClassNameRegistry(getClassNameRegistry());
        m_packfileData->setContentsWithName(m_tracker->m_topLevelObject, getContentsClassName());
        if (createdTracker)
        {
#line 952
            HK_ASSERT(0x34d650dc, m_tracker->getReferenceCount() == 1);
            m_tracker->removeReference();
            m_tracker = HK_NULL;
        }
    }
    return m_packfileData;
}

hkResult hkBinaryPackfileReader::loadEntireFile(hkStreamReader * reader)
{
#line 964
    HK_ASSERT2(0x7d8aae87, m_packfileData->isDirty() == false, "You must use new reader for each time you load a packfile.");
    if (loadFileHeader(reader) == HK_SUCCESS)
    {
        if (hkSerializeLog)
        {
            hkSerializeLog->printf("\nTrace(func='hkBinaryPackfileReader::loadEntireFile()', fileversion=%d,contentsversion='%s')\n", m_header->m_fileVersion, getOriginalContentsVersion(*m_header));
        }
        if (loadSectionHeadersNoSeek(reader) == HK_SUCCESS)
        {
            for (int i = 0; i < m_header->m_numSections; ++i)
            {
                if (loadSectionNoSeek(reader, i) == HK_FAILURE)
                {
                    return HK_FAILURE;
                }
            }
            if (fixupGlobalReferences() == HK_FAILURE)
            {
                return HK_FAILURE;
            }
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

hkResult hkBinaryPackfileReader::loadEntireFileInplace(void * data, int dataSize)
{
#line 990
    HK_ASSERT2(0x78b7ad37, dataSize > hkSizeOf(hkPackfileHeader), "Packfile is too small");
#line 991
    HK_ASSERT2(0x7d8aae85, (hkUlong(data) & 0xf) == 0, "Data needs to be 16 byte aligned");
#line 992
    HK_ASSERT2(0x7d8aae86, m_packfileData->isDirty() == false, "You must use new reader for each time you load a packfile.");

    hkPackfileHeader defaultHeader;
    hkPackfileHeader * header = static_cast<hkPackfileHeader *>(data);
    if (header->m_magic[0] == defaultHeader.m_magic[0] && header->m_magic[1] == defaultHeader.m_magic[1])
    {
        m_header = header;
        setContentsVersion(getOriginalContentsVersion(*m_header));
    }
    else
    {
#line 1005
        HK_ASSERT2(0xea701934, 0, "Unable to identify binary inplace data. Is this from a binary file? ");
        return HK_FAILURE;
    }

#line 1008
    HK_ASSERT2(0xfe567fe4, m_header->m_layoutRules[0] == hkStructureLayout::HostLayoutRules.m_bytesInPointer, "Trying to load a binary file with a different pointer size than this platform.");
#line 1009
    HK_ASSERT2(0xfe567fe5, m_header->m_layoutRules[1] == hkStructureLayout::HostLayoutRules.m_littleEndian, "Trying to load a binary file with a different endian than this platform.");
#line 1010
    HK_ASSERT2(0xfe567fe6, m_header->m_layoutRules[2] == hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization, "Trying to load a binary file with a different padding optimization than this platform.");
#line 1011
    HK_ASSERT2(0xfe567fe7, m_header->m_layoutRules[3] == hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization, "Trying to load a binary file with a different empty base class optimization than this platform.");

    m_sections = m_header->m_numSections > 0 ? reinterpret_cast<hkPackfileSectionHeader *>(header + 1) : HK_NULL;
    if (m_header->m_fileVersion < 4)
    {
        updateSectionHeaders(m_sections, m_header->m_numSections);
    }

    char * dataBytes = static_cast<char *>(data);
    m_sectionData.setSize(m_header->m_numSections);
    for (int s = 0; s < m_header->m_numSections; ++s)
    {
        hkPackfileSectionHeader * header = &m_sections[s];
        int sectStart = header->m_absoluteDataStart;
        int sectSize = header->m_endOffset;
#line 1029
        HK_ASSERT2(0xff668fe7, ( (sectStart <= dataSize) && ((sectStart + sectSize) <= dataSize) ), "Inplace packfile data is too small. Is it corrupt?");
        char * sectionStart = dataBytes + sectStart;
        int * localFixups = reinterpret_cast<int *>(sectionStart + header->m_localFixupsOffset);
        for (int i = 0; i < header->getLocalSize() / 4; i += 2)
        {
            int srcOff = localFixups[i];
            if (srcOff == -1)
            {
                continue;
            }
#line 1038
            HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
            int dstOff = localFixups[i + 1];
            void ** addrSrc = reinterpret_cast<void **>(sectionStart + srcOff);
            void * dst = sectionStart + dstOff;
#line 1043
            HK_ASSERT2(0x75936f92, *addrSrc == HK_NULL, "Pointer has already been patched. Corrupt file or loadEntireFileInplace called multiple times?");
            *addrSrc = dst;
        }
        m_sectionData[s] = sectionStart;
    }

    {
        int topLevelClassNameSectionIndex = m_header->m_contentsClassNameSectionIndex;
        int topLevelClassNameSectionOffset = m_header->m_contentsClassNameSectionOffset;
        if (topLevelClassNameSectionIndex >= 0 && topLevelClassNameSectionOffset >= 0 && m_header->m_fileVersion < 3)
        {
            hkClass * topClass = static_cast<hkClass *>(getSectionDataByIndex(topLevelClassNameSectionIndex, topLevelClassNameSectionOffset));
            char const * clsName = topClass->getName();
            int newOff = static_cast<int>(clsName - static_cast<char const *>(m_sectionData[topLevelClassNameSectionIndex]));
            m_header->m_contentsClassNameSectionOffset = newOff;
        }
    }
    return fixupGlobalReferences();
}

hkObjectUpdateTracker & hkBinaryPackfileReader::getUpdateTracker() const
{
    if (!m_tracker)
    {
        if (hkSerializeLog)
        {
            hkSerializeLog->printf("\nTrace(func='hkBinaryPackfileReader::getUpdateTracker()')\n");
        }
        hkRefPtr<hkClassNameRegistry const> classReg(getClassNameRegistry());
        m_tracker = new hkContentsUpdateTracker(m_packfileData, getLoadedObjects(), m_packfileClassRegistry);
        hkBool isVersion1(m_header->m_fileVersion == 1);
        for (int s = 0; s < m_header->m_numSections; ++s)
        {
            if (m_sectionData[s])
            {
                hkPackfileSectionHeader * sec = &m_sections[s];
                char * sectionStart = static_cast<char *>(m_sectionData[s]);
                if (isVersion1 == false)
                {
                    int * globalFixups = reinterpret_cast<int *>(sectionStart + sec->m_globalFixupsOffset);
                    for (int i = 0; i < sec->getGlobalSize() / 4; i += 3)
                    {
                        int srcOff = globalFixups[i];
                        if (srcOff == -1)
                        {
                            continue;
                        }
#line 1099
                        HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
                        int dstSec = globalFixups[i + 1];
                        int dstOff = globalFixups[i + 2];
                        void * dstObj = getSectionDataByIndex(dstSec, dstOff);
                        m_tracker->objectPointedBy(dstObj, sectionStart + srcOff);
                    }
                }
                {
                    int * finishFixups = reinterpret_cast<int *>(sectionStart + sec->m_virtualFixupsOffset);
                    for (int i = 0; i < sec->getFinishSize() / 4; i += 3)
                    {
                        int srcOff = finishFixups[i];
                        if (srcOff == -1)
                        {
                            continue;
                        }
#line 1115
                        HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
                        int dstSec = finishFixups[i + 1];
                        int dstOff = finishFixups[i + 2];
                        void * obj = getSectionDataByIndex(s, srcOff);
                        char const * className = static_cast<char const *>(getSectionDataByIndex(dstSec, dstOff));
                        m_tracker->addFinish(obj, className);
                    }
                }
            }
        }
        m_tracker->setTopLevelObject(getOriginalContents(), getOriginalContentsClassName());
        if (isVersion1)
        {
            PackfilePointersMapListener listener(*m_tracker, *classReg, m_header->m_fileVersion, getContentsVersion(), const_cast<hkPointerMap<hkClass const *, int> &>(m_classesDone));
            hkClass const * topLevelClass = classReg->getClassByName(getOriginalContentsClassName());
            hkPackfileReader::updateMetaDataInplace(const_cast<hkClass *>(topLevelClass), m_header->m_fileVersion, getContentsVersion(), const_cast<hkPointerMap<hkClass const *, int> &>(m_classesDone));
            if (hkObjectInspector::walkPointers(m_tracker->m_topLevelObject, *topLevelClass, &listener) == HK_FAILURE)
            {
#line 1137
                HK_WARN(0x5a65ee8e, "Error occured while getting the loaded object list from packfile.");
            }
        }
        if (m_header->m_fileVersion <= 6)
        {
            PackfileCstringListener listener(*m_tracker, *classReg);
            hkClass const * topLevelClass = classReg->getClassByName(getOriginalContentsClassName());
            if (hkObjectInspector::walkPointers(m_tracker->m_topLevelObject, *topLevelClass, &listener) == HK_FAILURE)
            {
#line 1148
                HK_WARN(0x419f5030, "Error occured while checking c-string alignment in packfile.");
            }
        }
    }
    return *m_tracker;
}

void hkBinaryPackfileReader::findClassLocations(hkArray<PackfileObject> & objectsOut) const
{
    if (m_header->m_fileVersion >= 4 || hkString::strCmp(getContentsVersion(), "Havok-4.0.0-b1") == 0)
    {
        for (int s = 0; s < m_header->m_numSections; ++s)
        {
            if (m_sectionData[s])
            {
                hkPackfileSectionHeader * sec = &m_sections[s];
                char * sectionStart = static_cast<char *>(m_sectionData[s]);
                int * finishFixups = reinterpret_cast<int *>(sectionStart + sec->m_virtualFixupsOffset);
                for (int i = 0; i < sec->getFinishSize() / 4; i += 3)
                {
                    int srcOff = finishFixups[i];
                    if (srcOff == -1)
                    {
                        continue;
                    }
#line 1172
                    HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
                    int dstSec = finishFixups[i + 1];
                    int dstOffset = finishFixups[i + 2];
                    char const * className = static_cast<char const *>(getSectionDataByIndex(dstSec, dstOffset));
                    if (hkString::strCmp(className, "hkClass") == 0)
                    {
                        hkClass * klass = reinterpret_cast<hkClass *>(sectionStart + srcOff);
#line 1180
                        HK_ASSERT(0x15a0905a, klass != HK_NULL);
                        PackfileObject & packObj = objectsOut.expandOne();
                        packObj.object = klass;
                        packObj.section = dstSec;
                        packObj.offset = dstOffset;
                    }
                }
            }
        }
    }
    else
    {
        int classIndexSection = getSectionIndex("__classindex__");
        if (classIndexSection >= 0 && m_sections[classIndexSection].getDataSize() != 0 && m_sectionData[classIndexSection])
        {
            int * classIndex = static_cast<int *>(m_sectionData[classIndexSection]);
            int numInts = m_sections[classIndexSection].getDataSize() / 4;
            for (int i = 0; i < numInts; i += 2)
            {
                int sec = classIndex[i];
                if (sec == -1)
                {
                    break;
                }
                int offset = classIndex[i + 1];
                void * obj = getSectionDataByIndex(sec, offset);
                if (obj)
                {
                    PackfileObject & po = objectsOut.expandOne();
                    po.object = obj;
                    po.section = sec;
                    po.offset = offset;
                }
            }
        }
    }
    for (int i = 0; i < objectsOut.getSize(); ++i)
    {
        hkClass * klass = static_cast<hkClass *>(objectsOut[i].object);
        fixClassEnumClassPointers(*klass);
    }
}

hkClassNameRegistry const * hkBinaryPackfileReader::getClassNameRegistry() const
{
    if (m_packfileClassRegistry)
    {
        return m_packfileClassRegistry;
    }
    hkClassNameRegistry const * globalReg = getGlobalRegistryForPackfileVersion(getContentsVersion());
    m_packfileClassRegistry = new hkChainedClassNameRegistry(HK_NULL);
    m_packfileClassRegistry->removeReference();
    if (m_tracker && static_cast<hkContentsUpdateTracker *>(m_tracker)->isDirty())
    {
        m_packfileClassRegistry->setNextRegistry(HK_NULL);
        hkArray<hkVariant> & objects = getLoadedObjects();
        for (int i = 0; i < objects.getSize(); ++i)
        {
            hkClass const * klass = objects[i].m_class;
#line 1242
            HK_ASSERT(0x3dd5cee7, klass);
            validateAndRegisterClasses(*m_packfileClassRegistry, klass);
            findAndRegisterHomogeneousClassesIn(*m_packfileClassRegistry, objects[i].m_object, *klass, 1);
        }
    }
    else
    {
        hkArray<PackfileObject> classObjects;
        findClassLocations(classObjects);
        if (classObjects.getSize() > 0)
        {
            for (int i = 0; i < classObjects.getSize(); ++i)
            {
                hkClass * klass = static_cast<hkClass *>(classObjects[i].object);
                hkPackfileReader::updateMetaDataInplace(klass, m_header->m_fileVersion, getContentsVersion(), const_cast<hkPointerMap<hkClass const *, int> &>(m_classesDone));
                m_packfileClassRegistry->registerClass(klass, klass->getName());
            }
            addNonSerializableClasses(m_packfileClassRegistry, m_header->m_fileVersion);
        }
    }
    m_packfileClassRegistry->setNextRegistry(globalReg);
    return m_packfileClassRegistry;
}

hkArray<hkVariant> & hkBinaryPackfileReader::getLoadedObjects() const
{
    if (!m_loadedObjects)
    {
        if (hkSerializeLog)
        {
            hkSerializeLog->printf("\nTrace(func=\"hkBinaryPackfileReader::getLoadedObjects\")\n");
        }
        hkClassNameRegistry const * classReg = getClassNameRegistry();
        bool checkSig = (m_header->m_fileVersion >= 4) && containsCorrectSignatures(getContentsVersion());
        int typesSec = -1;
        if (mayContainWrongMetadata(getContentsVersion()))
        {
            typesSec = getSectionIndex("__types__");
        }
        hkPointerMap<void const *, hkClass const *> finishMap;
        for (int s = 0; s < m_header->m_numSections; ++s)
        {
            if (m_sectionData[s])
            {
                hkPackfileSectionHeader * sec = &m_sections[s];
                char * sectionStart = static_cast<char *>(m_sectionData[s]);
                int * finishFixups = reinterpret_cast<int *>(sectionStart + sec->m_virtualFixupsOffset);
                for (int i = 0; i < sec->getFinishSize() / 4; i += 3)
                {
                    int srcOff = finishFixups[i];
                    if (srcOff == -1)
                    {
                        continue;
                    }
#line 1306
                    HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
                    int dstSec = finishFixups[i + 1];
                    int dstOffset = finishFixups[i + 2];
                    char const * className = static_cast<char const *>(getSectionDataByIndex(dstSec, dstOffset));
                    hkClass const * klass = classReg->getClassByName(className);
#line 1314
                    HK_ASSERT2(0x15a09058, klass != HK_NULL, "Found an unregistered class " << className);
                    if (typesSec != i && IsPublicClassObject(klass))
                    {
                        if (dstOffset != 0 && static_cast<unsigned char>(className[-1]) == 9u && checkSig)
                        {
                            union
                            {
                                unsigned char bytes[4];
                                hkUint32 sig;
                            } u;
                            u.bytes[0] = static_cast<unsigned char>(className[-5]);
                            u.bytes[1] = static_cast<unsigned char>(className[-4]);
                            u.bytes[2] = static_cast<unsigned char>(className[-3]);
                            u.bytes[3] = static_cast<unsigned char>(className[-2]);
                            hkUint32 sig = klass->getSignature();
#line 1328
                            HK_ASSERT2(0x15a09059, hkUlong(sig) == u.sig, "Signature mismatch " << className << " (0x" << klass << ") - 0x" << reinterpret_cast<void *>(sig) << ", 0x" << reinterpret_cast<void *>(u.sig));
                        }
                        finishMap.insert(sectionStart + srcOff, klass);
                        if (hkSerializeLog)
                        {
                            hkSerializeLog->printf("FinishFixup(addr=0x%p,klass=\"%s\",vtable=%i)\n", sectionStart + srcOff, klass->getName(), !!klass->hasVtable());
                        }
                    }
                }
            }
        }
        m_loadedObjects = new hkArray<hkVariant>();
        PackfileObjectsCollector collector(*m_loadedObjects, finishMap, m_header->m_fileVersion, getContentsVersion(), const_cast<hkPointerMap<hkClass const *, int> &>(m_classesDone));
        m_loadedObjects->reserve(finishMap.getSize());
        hkClass const * baseClass = classReg->getClassByName(getOriginalContentsClassName());
        if (hkObjectInspector::walkPointers(getOriginalContents(), *baseClass, &collector) == HK_FAILURE)
        {
#line 1345
            HK_WARN(0x5a65ee8e, "Error occured while getting the loaded object list from packfile.");
        }
    }
    return *m_loadedObjects;
}

hkVariant hkBinaryPackfileReader::getTopLevelObject() const
{
    hkVariant v;
    v.m_object = m_tracker ? m_tracker->m_topLevelObject : getOriginalContents();
    v.m_class = HK_NULL;
    hkClassNameRegistry const * globalReg = getGlobalRegistryForPackfileVersion(getContentsVersion());
    if (globalReg)
    {
        useClassesFromRegistry(*globalReg);
    }
    v.m_class = getClassNameRegistry()->getClassByName(getContentsClassName());
    return v;
}

void * hkBinaryPackfileReader::getContentsWithRegistry(char const * className, hkTypeInfoRegistry const * finish)
{
    if (finish)
    {
        warnIfNotUpToDate();
    }
    char const * topLevelClassName = getContentsClassName();
    if (className && topLevelClassName)
    {
        hkClassNameRegistry const * classReg = getClassNameRegistry();
#line 1380
        HK_ASSERT(0x31224ab7, classReg);
        hkClass const * expectedClass = classReg->getClassByName(className);
#line 1382
        HK_ASSERT(0x4eff213b, expectedClass);
        hkClass const * topLevelClass = classReg->getClassByName(topLevelClassName);
#line 1384
        HK_ASSERT(0x63ed5156, topLevelClass);
        if (!expectedClass->isSuperClass(*topLevelClass))
        {
#line 1387
            HK_WARN(0x599a0b0c, "Requested " << className << " but file contains " << topLevelClassName);
            return HK_NULL;
        }
    }
    getLoadedObjects();
    if (finish)
    {
        if (finishLoadedObjects(*finish) == HK_FAILURE)
        {
            return HK_NULL;
        }
    }
    else
    {
        hkClassNameRegistry const * globalReg = getGlobalRegistryForPackfileVersion(getContentsVersion());
        if (globalReg)
        {
            useClassesFromRegistry(*globalReg);
        }
        m_packfileData->setPackfileClassNameRegistry(getClassNameRegistry());
    }
    return m_packfileData->getContentsPointer(topLevelClassName, finish);
}

hkResult hkBinaryPackfileReader::loadFileHeader(hkStreamReader * reader, hkPackfileHeader * dst)
{
#line 1421
    HK_ASSERT(0x78b8ad37, reader);
    m_packfileClassRegistry = HK_NULL;
    m_packfileData->setPackfileClassNameRegistry(HK_NULL);
    m_streamOffset = reader->seekTellSupported() ? reader->tell() : 0;
    if (!dst)
    {
        dst = hkAllocate<hkPackfileHeader>(1, HK_MEMORY_CLASS_SERIALIZE);
        m_packfileData->addAllocation(dst);
    }
    if (reader->read(dst, sizeof(hkPackfileHeader)) == sizeof(hkPackfileHeader))
    {
        hkPackfileHeader * header = dst;
        hkPackfileHeader defaultHeader;
        if (header->m_magic[0] == defaultHeader.m_magic[0] && header->m_magic[1] == defaultHeader.m_magic[1])
        {
            m_header = dst;
            setContentsVersion(getOriginalContentsVersion(*m_header));
            return HK_SUCCESS;
        }
    }
    m_header = HK_NULL;
#line 1449
    HK_ASSERT2(0xea701934, 0, "Unable to identify binary file header. Is this a binary file? ");
    return HK_FAILURE;
}

hkPackfileHeader const & hkBinaryPackfileReader::getFileHeader() const
{
#line 1455
    HK_ASSERT2(0xea701935, m_header, "You must load the file header or an entire file first on a proper stream.");
    return *m_header;
}

int hkBinaryPackfileReader::getNumSections() const
{
    return m_header->m_numSections;
}

hkResult hkBinaryPackfileReader::loadSectionHeadersNoSeek(hkStreamReader * reader, hkPackfileSectionHeader * dst)
{
#line 1466
    HK_ASSERT2(0xfe567fe4, m_header->m_layoutRules[0] == hkStructureLayout::HostLayoutRules.m_bytesInPointer, "Trying to load a binary file with a different pointer size than this platform.");
#line 1467
    HK_ASSERT2(0xfe567fe5, m_header->m_layoutRules[1] == hkStructureLayout::HostLayoutRules.m_littleEndian, "Trying to load a binary file with a different endian than this platform.");
#line 1468
    HK_ASSERT2(0xfe567fe6, m_header->m_layoutRules[2] == hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization, "Trying to load a binary file with a different padding optimization than this platform.");
#line 1469
    HK_ASSERT2(0xfe567fe7, m_header->m_layoutRules[3] == hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization, "Trying to load a binary file with a different empty base class optimization than this platform.");
    m_packfileClassRegistry = HK_NULL;
    m_packfileData->setPackfileClassNameRegistry(HK_NULL);
    if (!dst)
    {
        dst = hkAllocate<hkPackfileSectionHeader>(m_header->m_numSections, HK_MEMORY_CLASS_SERIALIZE);
        m_packfileData->addAllocation(dst);
    }
    int size = m_header->m_numSections * hkSizeOf(hkPackfileSectionHeader);
#line 1481
    HK_ASSERT(0x728eeb3a, reader);
    if (reader->read(dst, size) == size)
    {
        m_sections = dst;
        m_sectionData.setSize(m_header->m_numSections, HK_NULL);
        if (m_header->m_fileVersion < 4)
        {
            updateSectionHeaders(m_sections, m_header->m_numSections);
        }
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkPackfileSectionHeader & hkBinaryPackfileReader::getSectionHeader(int idx) const
{
#line 1497
    HK_ASSERT(0x3c0dde36, m_sections);
    return m_sections[idx];
}

hkResult hkBinaryPackfileReader::loadSectionNoSeek(hkStreamReader * reader, int sectionIndex, void * buf)
{
#line 1503
    HK_ASSERT2(0x1c8e05da, m_tracker == HK_NULL, "Can't do versioning and load/unload sections");
#line 1504
    HK_ASSERT2(0x1c8e05db, m_packfileData->finishedObjects() == false, "Can't load section when loaded objects are already finished.");
    m_packfileClassRegistry = HK_NULL;
    m_packfileData->setPackfileClassNameRegistry(HK_NULL);
    hkPackfileSectionHeader * sec = &m_sections[sectionIndex];
    int secSize = sec->m_endOffset;
    if (!buf)
    {
        buf = hkAllocate<char>(secSize, HK_MEMORY_CLASS_SERIALIZE);
        m_packfileData->addAllocation(buf);
    }
    if (reader->read(buf, secSize) == secSize)
    {
        char * sectionStart = static_cast<char *>(buf);
        int * localFixups = reinterpret_cast<int *>(sectionStart + sec->m_localFixupsOffset);
        for (int i = 0; i < sec->getLocalSize() / 4; i += 2)
        {
            int srcOff = localFixups[i];
            if (srcOff == -1)
            {
                continue;
            }
#line 1528
            HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
            int dstOff = localFixups[i + 1];
            *reinterpret_cast<void **>(sectionStart + srcOff) = sectionStart + dstOff;
        }
        {
            hkArray<hkResource::Export> exports;
            sec->getExports(buf, exports);
            for (int i = 0; i < exports.getSize(); ++i)
            {
                m_packfileData->addExport(exports[i].m_name, exports[i].m_data);
            }
        }
        {
            hkArray<hkResource::Import> imports;
            sec->getImports(buf, imports);
            for (int i = 0; i < imports.getSize(); ++i)
            {
                m_packfileData->addImport(imports[i].m_name, imports[i].location);
            }
        }
        m_sectionData[sectionIndex] = buf;
        int topSection = m_header->m_contentsClassNameSectionIndex;
        int classNameSectionOffset = m_header->m_contentsClassNameSectionOffset;
        if (sectionIndex == topSection && classNameSectionOffset >= 0 && m_header->m_fileVersion < 3)
        {
            hkClass * topClass = static_cast<hkClass *>(getSectionDataByIndex(topSection, classNameSectionOffset));
            char const * clsName = topClass->getName();
            int newOff = static_cast<int>(clsName - static_cast<char *>(buf));
            m_header->m_contentsClassNameSectionOffset = newOff;
        }
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkResult hkBinaryPackfileReader::loadSection(hkStreamReader * reader, int sectionIndex, void * buf)
{
#line 1576
    HK_ASSERT2(0x5b2c4574, reader != HK_NULL, "Read from a closed file.");
#line 1577
    HK_ASSERT2(0x09768fa4, reader->seekTellSupported(), "Need seek/tell for individual section load.");
    if (reader->seek(m_sections[sectionIndex].m_absoluteDataStart + m_streamOffset, hkStreamReader::STREAM_SET) == HK_SUCCESS)
    {
        return loadSectionNoSeek(reader, sectionIndex, buf);
    }
    return HK_FAILURE;
}

void hkBinaryPackfileReader::BinaryPackfileData::freeSection(void * p)
{
    for (int i = 0; i < m_memory.getSize(); ++i)
    {
        if (m_memory[i] == p)
        {
            m_memory.removeAt(i);
            hkDeallocate(static_cast<char *>(p));
            break;
        }
    }
}

void hkBinaryPackfileReader::BinaryPackfileData::untrackAndDestructObject(void * o)
{
    char const * name = m_trackedObjects.getWithDefault(o, HK_NULL);
    if (name)
    {
        hkTypeInfo const * info = m_typeInfos.getWithDefault(name, HK_NULL);
        hkTypeInfo::CleanupFunction cleanupFn = info->getCleanupFunction();
        if (cleanupFn)
        {
            cleanupFn(o);
        }
        if (m_topLevelObject == o)
        {
            m_topLevelObject = HK_NULL;
        }
        m_trackedObjects.remove(m_trackedObjects.findKey(o));
    }
}

hkResult hkBinaryPackfileReader::unloadSection(int sectionIndex)
{
#line 1620
    HK_ASSERT2(0x1c8e05da, m_tracker == HK_NULL, "Can't do versioning and load/unload sections");
    hkPackfileSectionHeader * sec = &m_sections[sectionIndex];
    void * sectionStart = m_sectionData[sectionIndex];
    {
        hkArray<hkResource::Import> imports;
        sec->getImports(sectionStart, imports);
        for (int i = 0; i < imports.getSize(); ++i)
        {
            m_packfileData->removeImport(imports[i].location);
        }
    }
    {
        hkArray<hkResource::Export> exports;
        sec->getExports(sectionStart, exports);
        for (int i = 0; i < exports.getSize(); ++i)
        {
            m_packfileData->removeExport(exports[i].m_data);
        }
    }
    {
        int * fixups = reinterpret_cast<int *>(static_cast<char *>(sectionStart) + sec->m_virtualFixupsOffset);
        int endIndex = findEndFixupIndex(fixups, sec->getFinishSize(), 3);
        for (int i = 0; i < endIndex; i += 3)
        {
            int srcOff = fixups[i];
#line 1651
            HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
            void * obj = static_cast<char *>(sectionStart) + srcOff;
            m_packfileData->untrackAndDestructObject(obj);
        }
    }
    m_packfileClassRegistry = HK_NULL;
    m_packfileData->setPackfileClassNameRegistry(HK_NULL);
    m_packfileData->freeSection(m_sectionData[sectionIndex]);
    m_sectionData[sectionIndex] = HK_NULL;
    return HK_SUCCESS;
}

hkResult hkBinaryPackfileReader::fixupGlobalReferences()
{
    for (int s = 0; s < m_header->m_numSections; ++s)
    {
        if (m_sectionData[s])
        {
            hkPackfileSectionHeader * sec = &m_sections[s];
            char * sectionStart = static_cast<char *>(m_sectionData[s]);
            int * globalFixups = reinterpret_cast<int *>(sectionStart + sec->m_globalFixupsOffset);
            for (int i = 0; i < sec->getGlobalSize() / 4; i += 3)
            {
                int srcOff = globalFixups[i];
                if (srcOff == -1)
                {
                    continue;
                }
#line 1681
                HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
                int dstSec = globalFixups[i + 1];
                int dstOff = globalFixups[i + 2];
                void ** addrSrc = reinterpret_cast<void **>(sectionStart + srcOff);
                void * dstObj = getSectionDataByIndex(dstSec, dstOff);
                if (hkSerializeLog)
                {
                    hkSerializeLog->printf("GlobalFixup(obj=0x%p, loc=0x%p)\n", dstObj, addrSrc);
                }
                *addrSrc = dstObj;
            }
        }
    }
    if (m_header->m_fileVersion < 5 && m_tracker == HK_NULL)
    {
        if (m_packfileClassRegistry)
        {
            return HK_SUCCESS;
        }
        {
            m_packfileClassRegistry = new hkChainedClassNameRegistry(getGlobalRegistryForPackfileVersion(getContentsVersion()));
            m_packfileClassRegistry->removeReference();
        }
        hkArray<PackfileObject> classObjects;
        findClassLocations(classObjects);
        if (classObjects.getSize() > 0)
        {
            hkArray<hkVariant> objects;
            hkVariant * v = objects.expandBy(classObjects.getSize());
            for (int i = 0; i < objects.getSize(); ++i)
            {
                v[i].m_object = classObjects[i].object;
                v[i].m_class = &hkClassVersion1Class;
            }
            ClassUpdateTracker tracker(m_packfileData);
            static hkClass const * const classes[] = { &hkClassVersion1PaddedClass, HK_NULL };
            static hkStaticClassNameRegistry staticClassReg(classes, -1, "internal meta-data versioning");
            static hkVersionRegistry::ClassAction actions[] =
            {
                { 0, 0, hkVersionRegistry::VERSION_COPY, "hkClass", HK_NULL },
                { 0, 0, 0, HK_NULL, HK_NULL }
            };
            hkUint32 const oldSigs[] = { 0, 0, 0x0ef90576, 0x0ef90576, 0x0ef90576 };
            if (static_cast<hkUint32>(m_header->m_fileVersion) < 5)
            {
                actions[0].oldSignature = oldSigs[m_header->m_fileVersion];
            }
            static hkVersionRegistry::UpdateDescription desc(HK_NULL, actions, &staticClassReg);
            hkVersionUtil::updateSingleVersion(objects, tracker, desc, &staticClassReg);
            {
                int numSections = m_header->m_numSections;
                hkPackfileSectionHeader * newSections = hkAllocate<hkPackfileSectionHeader>(numSections + 1, HK_MEMORY_CLASS_SERIALIZE);
                m_packfileData->addAllocation(newSections);
                hkString::memCpy(newSections, m_sections, numSections * hkSizeOf(hkPackfileSectionHeader));
                m_sections = newSections;
                ++m_header->m_numSections;
                hkPackfileSectionHeader * typesSection = &m_sections[numSections];
                hkString::strCpy(typesSection->m_sectionTag, "__types__");
                typesSection->m_nullByte = 0;
                typesSection->m_absoluteDataStart = -1;
                typesSection->m_localFixupsOffset = tracker.m_copySize;
                typesSection->m_globalFixupsOffset = tracker.m_copySize;
                typesSection->m_virtualFixupsOffset = tracker.m_copySize;
                typesSection->m_exportsOffset = tracker.m_copySize;
                typesSection->m_importsOffset = tracker.m_copySize;
                typesSection->m_endOffset = tracker.m_copySize;
            }
            int typesSectionIndex = m_sectionData.getSize();
            m_sectionData.pushBack(tracker.m_copy);
            hkPointerMap<void *, int> oldClassMap;
            for (int i = 0; i < objects.getSize(); ++i)
            {
                hkClass * klass = static_cast<hkClass *>(objects[i].m_object);
                oldClassMap.insert(classObjects[i].object, i);
                hkPackfileReader::updateMetaDataInplace(klass, m_header->m_fileVersion, getContentsVersion(), const_cast<hkPointerMap<hkClass const *, int> &>(m_classesDone));
                m_packfileClassRegistry->registerClass(klass, HK_NULL);
            }
            for (int sectionIndex = 0; sectionIndex < m_header->m_numSections; ++sectionIndex)
            {
#line 1778
                HK_ASSERT(0x7ec4e527, m_sectionData[sectionIndex]);
                hkPackfileSectionHeader * sec = &m_sections[sectionIndex];
                char * sectionStart = static_cast<char *>(m_sectionData[sectionIndex]);
                int * globalFixups = reinterpret_cast<int *>(sectionStart + sec->m_globalFixupsOffset);
                for (int i = 0; i < sec->getGlobalSize() / 4; i += 3)
                {
                    int srcOff = globalFixups[i];
                    if (srcOff == -1)
                    {
                        continue;
                    }
#line 1787
                    HK_ASSERT(0xd207ae6b, (srcOff & (sizeof(void*)-1)) == 0);
                    int dstSec = globalFixups[i + 1];
                    int dstOff = globalFixups[i + 2];
                    void * dstObj = getSectionDataByIndex(dstSec, dstOff);
                    int idx = oldClassMap.getWithDefault(dstObj, -1);
                    if (idx != -1)
                    {
                        globalFixups[i + 1] = typesSectionIndex;
                        globalFixups[i + 2] = static_cast<int>(static_cast<char *>(objects[idx].m_object) - static_cast<char *>(tracker.m_copy));
                        void ** ptr = reinterpret_cast<void **>(sectionStart + srcOff);
                        *ptr = objects[idx].m_object;
                    }
                }
            }
        }
    }
    return HK_SUCCESS;
}

hkResult hkBinaryPackfileReader::finishLoadedObjects(hkTypeInfoRegistry const & finish)
{
    getPackfileData();
    if (m_packfileData->getContentsPointer(getContentsClassName(), &finish))
    {
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

int hkBinaryPackfileReader::getSectionIndex(SectionTag sectionTag) const
{
    for (int i = 0; i < m_header->m_numSections; ++i)
    {
        if (hkString::strCmp(m_sections[i].m_sectionTag, sectionTag) == 0)
        {
            return i;
        }
    }
    return -1;
}

void * hkBinaryPackfileReader::getSectionDataByIndex(int sectionIndex, int offset) const
{
    if (m_sectionData[sectionIndex])
    {
        return static_cast<char *>(m_sectionData[sectionIndex]) + offset;
    }
    return HK_NULL;
}

void * hkBinaryPackfileReader::getOriginalContents() const
{
    int sectionIndex = m_header->m_contentsSectionIndex;
    int sectionOffset = m_header->m_contentsSectionOffset;
    return (sectionIndex >= 0 && sectionOffset >= 0)
        ? getSectionDataByIndex(sectionIndex, sectionOffset)
        : getSectionDataByIndex(getSectionIndex("__data__"), 0);
}

char const * hkBinaryPackfileReader::getOriginalContentsClassName() const
{
    int sectionIndex = m_header->m_contentsClassNameSectionIndex;
    int sectionOffset = m_header->m_contentsClassNameSectionOffset;
    return (sectionIndex >= 0 && sectionOffset >= 0)
        ? static_cast<char const *>(getSectionDataByIndex(sectionIndex, sectionOffset))
        : HK_NULL;
}

char const * hkBinaryPackfileReader::getContentsClassName() const
{
    char const * ret;
    if (m_tracker)
    {
        ret = m_tracker->getTopLevelClassName();
    }
    else
    {
        ret = getOriginalContentsClassName();
    }
    return ret;
}

void hkBinaryPackfileReader::useClassesFromRegistry(hkClassNameRegistry const & registry) const
{
    bool createdTracker = (m_tracker == HK_NULL);
    hkObjectUpdateTracker & tracker = getUpdateTracker();
    hkRefPtr<hkChainedClassNameRegistry> localRegistry(const_cast<hkChainedClassNameRegistry *>(static_cast<hkChainedClassNameRegistry const *>(getClassNameRegistry())));
    hkArray<hkClass const *> classes;
    localRegistry->getClasses(classes);
    for (int i = 0; i < classes.getSize(); ++i)
    {
        hkClass const * klass = classes[i];
        hkClass const * registryClass = registry.getClassByName(klass->getName());
        if (registryClass)
        {
            if (registryClass != klass)
            {
#line 1887
                HK_ASSERT2(0x15a0905b, klass->getSignature() == registryClass->getSignature(), "Signature mismatch " << klass->getName() << " (0x" << klass << ") - 0x" << reinterpret_cast<void *>(klass->getSignature()) << ", 0x" << reinterpret_cast<void *>(registryClass->getSignature()));
                localRegistry->registerClass(registryClass, HK_NULL);
                tracker.replaceObject(const_cast<hkClass *>(klass), const_cast<hkClass *>(registryClass), &hkClassClass);
                tracker.removeFinish(const_cast<hkClass *>(registryClass));
            }
        }
        else
        {
#line 1897
            HK_WARN(0x38afeb70, "Class " << klass->getName() << " is not found in the provided registry.");
        }
    }
    if (createdTracker)
    {
#line 1902
        HK_ASSERT(0x482b4147, m_tracker->getReferenceCount() == 1);
        m_tracker->removeReference();
        m_tracker = HK_NULL;
    }
    m_packfileClassRegistry = localRegistry;
}
