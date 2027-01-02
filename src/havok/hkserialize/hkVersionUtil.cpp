/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_VERSIONUTIL_INTERNAL
#include "havok\hkserialize\hkVersionUtil.h"

#include "havok/hkbase/hkBufferedStreamWriter.h"
#include "havok/hkbase/hkClassClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkClassMemberClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObjectClass.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkTypedUnion.h"
#include "havok/hkserialize/hkPackfileObjectUpdateTracker.h"
#include "havok/hkserialize/hkPackfileReader.h"
#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkserialize/hkRenamedClassNameRegistry.h"
#include "havok/hkserialize/hkStructureLayout.h"

template<> struct hkIsPodType<hkVariant> : hkTraitBool<true> {};

template<typename Key, typename Value, typename Allocator>
inline hkPointerMap<Key, Value, Allocator>::hkPointerMap()
    : m_map(0)
{
}

template<typename Key, typename Value, typename Allocator>
inline hkPointerMap<Key, Value, Allocator>::~hkPointerMap()
{
}

template<typename Key, typename Value, typename Allocator>
inline int hkPointerMap<Key, Value, Allocator>::insert(Key key, Value value)
{
    return m_map.insert((unsigned long)(key), (unsigned long)(value));
}

template<typename Key, typename Value, typename Allocator>
inline Value hkPointerMap<Key, Value, Allocator>::getWithDefault(Key key, Value fallback) const
{
    return (Value)(m_map.getWithDefault((unsigned long)(key), (unsigned long)(fallback)));
}

template<typename Key, typename Value, typename Allocator>
inline typename hkPointerMap<Key, Value, Allocator>::Iterator hkPointerMap<Key, Value, Allocator>::getIterator() const
{
    return m_map.getIterator();
}

template<typename Key, typename Value, typename Allocator>
inline Value hkPointerMap<Key, Value, Allocator>::getValue(Iterator it) const
{
    return (Value)(m_map.getValue(it));
}

template<typename Key, typename Value, typename Allocator>
inline typename hkPointerMap<Key, Value, Allocator>::Iterator hkPointerMap<Key, Value, Allocator>::getNext(Iterator it) const
{
    return m_map.getNext(it);
}

template<typename Key, typename Value, typename Allocator>
inline hkBool hkPointerMap<Key, Value, Allocator>::isValid(Iterator it) const
{
    return m_map.isValid(it);
}

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Version\\hkVersionUtil.cpp"

/* ---------- definitions */

/* ---------- prototypes */

void updateVariantInternal(void * obj, int numObj, hkClassNameRegistry const & reg);
void updateVariantClassPointersWithTracker(
    hkObjectUpdateTracker & tracker,
    void * obj,
    hkClass const & klass,
    hkClassNameRegistry & reg,
    int numObj,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses);
void updateVariantInternalWithTracker(
    hkObjectUpdateTracker & tracker,
    void * obj,
    int numObj,
    hkClassNameRegistry const & reg,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses);
void updateHomogeneousArrayClassPointersWithTracker(
    hkObjectUpdateTracker & tracker,
    void * obj,
    hkClass const & klass,
    hkClassNameRegistry & reg,
    int numObj,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses);
void updateHomogeneousArrayInternalWithTracker(
    hkObjectUpdateTracker & tracker,
    hkClassMemberAccessor::HomogeneousArray & array,
    hkClassNameRegistry const & reg,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses);

namespace
{
    void generateEnum(char const * enumName, hkClassEnum const & enumInfo, hkStringBuf & buf);
    void generateDefaults(hkClass const & klass, hkArray<int, hkContainerHeapAllocator> & memIdxWithDefault, hkStringBuf & buf);
    void generateMemberDefaultValue(hkTypedUnion const & value, hkClassMember::Type type, hkClassMember::Type subtype, hkStringBuf & buf);
    void generateMemberTypeNameForDefaults(hkClassMember::Type type, hkClassMember::Type subtype, hkStringBuf & buf);
    void * copySomeObjects(
        hkArrayBase<hkVariant> const & objectsIn,
        hkArray<hkVariant, hkContainerHeapAllocator> & objectsOut,
        hkArray<int, hkContainerTempAllocator> const & indices,
        hkObjectUpdateTracker & tracker);

    template<typename T>
    int getNumElements(T ** elements)
    {
        int count = 0;
        while (*elements != HK_NULL)
        {
            ++count;
            ++elements;
        }
        return count;
    }

    template<typename T>
    T const & lookupMember(void const * p)
    {
        return *static_cast<T const *>(p);
    }
}

/* ---------- globals */

/* ---------- public code */

namespace
{
    PackfileObjectCopier::PackfileObjectCopier(hkStructureLayout const & layoutIn, hkStructureLayout const & layoutOut)
        : hkObjectCopier(layoutIn, layoutOut, hkObjectCopier::FLAGS_NONE)
    {
    }

    int PackfileObjectCopier::areMembersCompatible(hkClassMember const & src, hkClassMember const & dst)
    {
        bool typeCompat =
            (src.getType() == dst.getType()) ||
            (src.getType() == hkClassMember::TYPE_SIMPLEARRAY && dst.getType() == hkClassMember::TYPE_ARRAY);
        bool cstringToStringPtr =
            (src.getType() == hkClassMember::TYPE_CSTRING && dst.getType() == hkClassMember::TYPE_STRINGPTR);
        bool variantToRefPtr =
            (src.getType() == hkClassMember::TYPE_VARIANT &&
             dst.getType() == hkClassMember::TYPE_POINTER &&
             dst.getSubType() == hkClassMember::TYPE_STRUCT &&
             dst.getClass() != HK_NULL &&
             hkString::strCmp(hkReferencedObjectClass.getName(), dst.getStructClass().getName()) == 0);

        bool sameSubType =
            (src.getSubType() == dst.getSubType()) ||
            (src.getSubType() == hkClassMember::TYPE_CSTRING && dst.getSubType() == hkClassMember::TYPE_STRINGPTR);
        bool subVariantToRefPtr =
            (src.getSubType() == hkClassMember::TYPE_VARIANT &&
             dst.getSubType() == hkClassMember::TYPE_POINTER &&
             dst.getClass() != HK_NULL &&
             hkString::strCmp(hkReferencedObjectClass.getName(), dst.getStructClass().getName()) == 0);

        return (hkObjectCopier::areMembersCompatible(src, dst) ||
                cstringToStringPtr ||
                variantToRefPtr ||
                (typeCompat && (sameSubType || subVariantToRefPtr))) ? 1 : 0;
    }

    ActionFromClassName::ActionFromClassName(
        hkVersionRegistry::UpdateDescription const & updateDescription,
        hkArray<hkVariant, hkContainerHeapAllocator> & objectsInOut,
        hkArray<int, hkContainerTempAllocator> & matchingIndicesOut)
    {
        hkArray<hkVersionRegistry::ClassAction const *, hkContainerTempAllocator> actionArrays;
        hkVersionRegistry::UpdateDescription const * desc = &updateDescription;
        while (desc != HK_NULL)
        {
            if (desc->m_actions != HK_NULL)
            {
                actionArrays.insertAt(0, desc->m_actions);
            }
            desc = desc->m_next;
        }

        for (int i = 0; i < objectsInOut.getSize(); ++i)
        {
            hkClass const * klass = objectsInOut[i].m_class;
            hkVersionRegistry::ClassAction const * action = HK_NULL;
            if (get(klass->getName(), &action) != HK_SUCCESS)
            {
                action = findActionForClass(actionArrays, *klass);
                insert(klass->getName(), action);
            }
            if (action != HK_NULL)
            {
                matchingIndicesOut.pushBack(i);
            }
        }
    }

    hkVersionRegistry::ClassAction const * ActionFromClassName::findActionForClass(
        hkArrayBase<hkVersionRegistry::ClassAction const *> const & actionArrays,
        hkClass const & klass) const
    {
        hkStringMap<hkClass const *> hierarchy;
        hkClass const * c = &klass;
        while (c != HK_NULL)
        {
            hierarchy.insert(c->getName(), c);
            c = c->getParent();
        }

        for (int i = 0; i < actionArrays.getSize(); ++i)
        {
            for (hkVersionRegistry::ClassAction const * action = actionArrays[i]; action->oldClassName != HK_NULL; ++action)
            {
                hkClass const * match = hierarchy.getWithDefault(action->oldClassName, HK_NULL);
                if (match != HK_NULL)
                {
                    return action;
                }
            }
        }
        return HK_NULL;
    }

    void generateEnum(char const * enumName, hkClassEnum const & enumInfo, hkStringBuf & buf)
    {
        buf.appendPrintf("\tstatic const hkInternalClassEnumItem %sEnumItems[] =\r\n\t{\r\n", enumName);
        for (int i = 0; i < enumInfo.getNumItems(); ++i)
        {
            hkClassEnum::Item const & item = enumInfo.getItem(i);
            buf.appendPrintf("\t\t{%d, \"%s\"},\r\n", item.getValue(), item.getName());
        }
        buf += "\t};\r\n";
    }

    void generateMemberDefaultValue(hkTypedUnion const & value, hkClassMember::Type type, hkClassMember::Type subtype, hkStringBuf & buf)
    {
        void const * storage = &value.getStorage();
        switch (type)
        {
        case hkClassMember::TYPE_BOOL:
            buf = lookupMember<hkBool>(storage) ? "true" : "false";
            break;
        case hkClassMember::TYPE_CHAR:
            buf.printf("'%c'", lookupMember<char>(storage));
            break;
        case hkClassMember::TYPE_INT8:
            {
                int v = lookupMember<signed char>(storage);
                buf.printf("%i", v);
            }
            break;
        case hkClassMember::TYPE_UINT8:
            buf.printf("%u", lookupMember<unsigned char>(storage));
            break;
        case hkClassMember::TYPE_INT16:
            buf.printf("%i", lookupMember<short>(storage));
            break;
        case hkClassMember::TYPE_UINT16:
            buf.printf("%u", lookupMember<unsigned short>(storage));
            break;
        case hkClassMember::TYPE_INT32:
            buf.printf("%i", lookupMember<int>(storage));
            break;
        case hkClassMember::TYPE_UINT32:
            buf.printf("%u", lookupMember<unsigned int>(storage));
            break;
        case hkClassMember::TYPE_INT64:
            buf.printf("%I64i", lookupMember<__int64>(storage));
            break;
        case hkClassMember::TYPE_UINT64:
            buf.printf("%I64u", lookupMember<unsigned __int64>(storage));
            break;
        case hkClassMember::TYPE_ULONG:
            buf.printf("%u", lookupMember<unsigned long>(storage));
            break;
        case hkClassMember::TYPE_REAL:
            buf.printf("%ff", lookupMember<float>(storage));
            break;
        case hkClassMember::TYPE_HALF:
            buf.printf("%ff", static_cast<float>(lookupMember<hkHalf>(storage)));
            break;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
            {
                float const * f = static_cast<float const *>(storage);
                buf.printf("{%ff, %ff, %ff, %ff}", f[0], f[1], f[2], f[3]);
            }
            break;
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
            {
                float const * f = static_cast<float const *>(storage);
                buf.printf("{%ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff}",
                    f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9], f[10], f[11]);
            }
            break;
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
            {
                float const * f = static_cast<float const *>(storage);
                buf.printf("{%ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff, %ff}",
                    f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9], f[10], f[11], f[12], f[13], f[14], f[15]);
            }
            break;
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
            generateMemberDefaultValue(value, subtype, hkClassMember::TYPE_VOID, buf);
            break;
        default:
#line 243
            HK_ASSERT2(0x10cb67f1, 0, "Unhandled type '" << hkClassMember::getClassMemberTypeProperties(type).m_name << "'.");
            break;
        }
    }

    void generateMemberTypeNameForDefaults(hkClassMember::Type type, hkClassMember::Type subtype, hkStringBuf & buf)
    {
        buf = "";
        if ((type >= hkClassMember::TYPE_BOOL && type <= hkClassMember::TYPE_TRANSFORM) ||
            type == hkClassMember::TYPE_ULONG)
        {
            if (type == hkClassMember::TYPE_BOOL ||
                (type >= hkClassMember::TYPE_VECTOR4 && type <= hkClassMember::TYPE_TRANSFORM))
            {
                buf = "_";
            }
            buf += hkClassMember::getClassMemberTypeProperties(type).m_name;
        }
        else if (type == hkClassMember::TYPE_ENUM || type == hkClassMember::TYPE_FLAGS)
        {
            buf = hkClassMember::getClassMemberTypeProperties(subtype).m_name;
        }
        else
        {
#line 267
            HK_ASSERT2(0x10cb67f2, false, "Unhandled type '" << hkClassMember::getClassMemberTypeProperties(type).m_name << "'.");
        }
    }

    void generateDefaults(hkClass const & klass, hkArray<int, hkContainerHeapAllocator> & memIdxWithDefault, hkStringBuf & buf)
    {
#line 273
        HK_ASSERT(0x10cb67f3, memIdxWithDefault.getSize() > 0);
        buf = "\tnamespace\r\n\t{\r\n";

        int defaultIdx = 0;
        hkStringBuf membersStr;
        for (int i = 0; i < memIdxWithDefault.getSize(); ++i)
        {
#line 280
            HK_ASSERT(0x10cb67f4, memIdxWithDefault[i] < klass.getNumDeclaredMembers());
            hkClassMember const & mem = klass.getDeclaredMember(memIdxWithDefault[i]);
            hkStringBuf typeStr;
            generateMemberTypeNameForDefaults(mem.getType(), mem.getSubType(), typeStr);
            membersStr.appendPrintf("\t\t\t%s m_%s;\r\n", typeStr.cString(), mem.getName());
        }

        buf.appendPrintf(
            "\t\tstruct %s_DefaultStruct\r\n\t\t{\r\n\t\t\tint s_defaultOffsets[%d];\r\n"
            "\t\t\ttypedef hkInt8 _hkBool;\r\n"
            "\t\t\ttypedef hkReal _hkVector4[4];\r\n"
            "\t\t\ttypedef hkReal _hkQuaternion[4];\r\n"
            "\t\t\ttypedef hkReal _hkMatrix3[12];\r\n"
            "\t\t\ttypedef hkReal _hkRotation[12];\r\n"
            "\t\t\ttypedef hkReal _hkQsTransform[12];\r\n"
            "\t\t\ttypedef hkReal _hkMatrix4[16];\r\n"
            "\t\t\ttypedef hkReal _hkTransform[16];\r\n"
            "%s\t\t};\r\n",
            klass.getName(),
            klass.getNumDeclaredMembers(),
            membersStr.cString());

        hkStringBuf offsetsBuf;
        hkStringBuf valuesBuf;
        for (int i = 0; i < klass.getNumDeclaredMembers(); ++i)
        {
            if (defaultIdx < memIdxWithDefault.getSize() && memIdxWithDefault[defaultIdx] == i)
            {
                hkClassMember const & mem = klass.getDeclaredMember(i);
                offsetsBuf.appendPrintf("HK_OFFSET_OF(%s_DefaultStruct,m_%s)", klass.getName(), mem.getName());
                offsetsBuf += ",";
                hkTypedUnion defaultVal;
                hkResult res = klass.getDefault(klass.getMemberIndexByName(mem.getName()), defaultVal);
#line 300
                HK_ASSERT(0x10cb67f5, res == HK_SUCCESS);
                hkStringBuf valStr;
                generateMemberDefaultValue(defaultVal, mem.getType(), mem.getSubType(), valStr);
                valuesBuf.appendJoin(valStr, ",", HK_NULL, HK_NULL, HK_NULL, HK_NULL);
                ++defaultIdx;
            }
            else
            {
                offsetsBuf += "-1,";
            }
        }

        buf.appendPrintf(
            "\t\tconst %s_DefaultStruct %s_Default =\r\n\t\t{\r\n\t\t\t{%s},\r\n\t\t\t%s\r\n\t\t};\r\n",
            klass.getName(),
            klass.getName(),
            offsetsBuf.cString(),
            valuesBuf.cString());
        buf += "\t}\r\n";
    }

    void * copySomeObjects(
        hkArrayBase<hkVariant> const & objectsIn,
        hkArray<hkVariant, hkContainerHeapAllocator> & objectsOut,
        hkArray<int, hkContainerTempAllocator> const & indices,
        hkObjectUpdateTracker & tracker)
    {
        hkArray<char, hkContainerHeapAllocator> memBuf;
        hkOstream os(memBuf);
        hkRelocationInfo reloc;
        hkPointerMap<void const *, int, hkContainerHeapAllocator> objMap;

        for (int i = 0; i < indices.getSize(); ++i)
        {
            int curIdx = indices[i];
            hkVariant const & srcVar = objectsIn[curIdx];
            PackfileObjectCopier copier(
                hkStructureLayout::HostLayoutRules,
                hkStructureLayout::HostLayoutRules);
            hkClass const * dClass = objectsOut[curIdx].m_class;
            objectsOut[curIdx].m_object = reinterpret_cast<void *>(memBuf.getSize());
            objMap.insert(srcVar.m_object, memBuf.getSize());
            copier.copyObject(srcVar.m_object, *srcVar.m_class, os.getStreamWriter(), *dClass, reloc);
        }

        if (memBuf.getSize() != 0)
        {
            char * newMem = hkAllocateChunk<char>(memBuf.getSize(), static_cast<HK_MEMORY_CLASS>(5));
            tracker.addChunk(newMem, memBuf.getSize(), static_cast<HK_MEMORY_CLASS>(5));
            hkString::memCpy(newMem, memBuf.begin(), memBuf.getSize());

            for (int i = 0; i < indices.getSize(); ++i)
            {
                int idx = indices[i];
                hkVariant & dst = objectsOut[idx];
                dst.m_object = newMem + reinterpret_cast<int>(dst.m_object);
            }

            hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator> & localReloc = reloc.m_local;
            for (int i = 0; i < localReloc.getSize(); ++i)
            {
                *reinterpret_cast<void **>(newMem + localReloc[i].m_fromOffset) = newMem + localReloc[i].m_toOffset;
            }

            hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator> & globalReloc = reloc.m_global;
            for (int i = 0; i < globalReloc.getSize(); ++i)
            {
                void * to = globalReloc[i].m_toAddress;
                void * from = newMem + globalReloc[i].m_fromOffset;
                tracker.objectPointedBy(to, from);
            }

            return newMem;
        }
        return HK_NULL;
    }
}

CollectClassDefinitions::CollectClassDefinitions(
    hkArray<hkClass const *, hkContainerHeapAllocator> const & originalClassList,
    hkPointerMap<hkClassEnum const *, char *, hkContainerHeapAllocator> & enumNameFromPointer,
    hkStringMap<int> & enumDoneFlagFromName)
    : m_originalClassList(originalClassList)
    , m_enumNameFromPointer(enumNameFromPointer)
    , m_enumDoneFlagFromName(enumDoneFlagFromName)
{
    m_classMemberEnumType = hkClassMemberClass.getEnumByName("Type");
}

char const * CollectClassDefinitions::getClassExternList() const
{
    return m_classExternList;
}

char const * CollectClassDefinitions::getClassDefinitionList() const
{
    return m_classDefinitionList;
}

void CollectClassDefinitions::defineClassClass(hkClass const & klass)
{
    if (m_doneClasses.hasKey(klass.getName()))
    {
        return;
    }

    m_doneClasses.insert(klass.getName(), 1);
    if (klass.getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
    {
        if (klass.getParent() != HK_NULL)
        {
            defineClassClass(*klass.getParent());
        }
        return;
    }

    hkStringBuf buffer;
    buffer.printf("\textern hkClass %sClass; /* 0x%p */\r\n", klass.getName(), klass.getSignature(0));
    m_classExternList += buffer;

    bool hasClass = false;
    for (int i = 0; i < m_originalClassList.getSize(); ++i)
    {
        if (&klass == m_originalClassList[i])
        {
            hasClass = true;
            break;
        }
    }
    if (!hasClass)
    {
        return;
    }

    if (klass.getParent() != HK_NULL)
    {
#line 475
        HK_ASSERT2(0x215d081e, !klass.getParent()->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE),
            "Class '" << klass.getName() << "' is serializable, but parent class '" << klass.getParent()->getName() << "' is not serializable.");
        defineClassClass(*klass.getParent());
    }

    hkStringBuf parentStr("HK_NULL");
    hkStringBuf interfaces("HK_NULL");
    hkStringBuf enumBuf("HK_NULL");
    hkStringBuf members("HK_NULL");
    hkStringBuf memberCountStr("0");
    hkStringBuf defaultsBuf("HK_NULL");
    hkStringBuf enumItemStr;
    hkStringBuf enumsDefStr;
    hkStringBuf enumPtrs;
    hkStringBuf clsBuf;

    if (klass.getParent() != HK_NULL)
    {
        parentStr.printf("&%sClass", klass.getParent()->getName());
    }

    klass.getNumDeclaredInterfaces();

    if (klass.getNumDeclaredEnums() > 0)
    {
        enumBuf.printf("reinterpret_cast<const hkClassEnum*>(%sEnums)", klass.getName());
        buffer.printf("\tstatic const hkInternalClassEnum %sEnums[] =\r\n\t{\r\n", klass.getName());
        enumsDefStr += buffer;
        for (int i = 0; i < klass.getNumDeclaredEnums(); ++i)
        {
            hkClassEnum const & enumInfo = klass.getDeclaredEnum(i);
            char * enumName = m_enumNameFromPointer.getWithDefault(&enumInfo, HK_NULL);
            if (m_enumDoneFlagFromName.hasKey(enumName))
            {
                continue;
            }
            m_enumDoneFlagFromName.insert(enumName, 1);
            generateEnum(enumName, enumInfo, enumItemStr);
            buffer.printf("\t\t{\"%s\", %sEnumItems, %d, HK_NULL, %d },\r\n",
                enumInfo.getName(), enumName, enumInfo.getNumItems(), enumInfo.getFlags().get());
            enumsDefStr += buffer;
            buffer.printf("\textern const hkClassEnum* %sEnum = reinterpret_cast<const hkClassEnum*>(&%sEnums[%d]);\r\n",
                enumName, klass.getName(), i);
            enumPtrs += buffer;
        }
        enumsDefStr += "\t};\r\n";
    }
    enumsDefStr += enumPtrs;
    clsBuf += enumItemStr;
    clsBuf += enumsDefStr;

    if (klass.getNumDeclaredMembers() > 0)
    {
        hkArray<int, hkContainerHeapAllocator> memIdxWithDefault;
        hkTypedUnion defaultVal;
        members.printf("reinterpret_cast<const hkClassMember*>(%sClass_Members)", klass.getName());
        memberCountStr.printf("int(sizeof(%sClass_Members)/sizeof(hkInternalClassMember))", klass.getName());
        buffer.printf("\tstatic hkInternalClassMember %sClass_Members[] =\r\n\t{\r\n", klass.getName());
        clsBuf += buffer;

        for (int i = 0; i < klass.getNumDeclaredMembers(); ++i)
        {
            hkStringBuf subClassBuf("HK_NULL");
            hkStringBuf enStrBuf("HK_NULL");
            hkClassMember const & curMember = klass.getDeclaredMember(i);
            if (klass.getDefault(klass.getMemberIndexByName(curMember.m_name), defaultVal) == HK_SUCCESS)
            {
                memIdxWithDefault.pushBack(i);
            }
            if (curMember.m_class != HK_NULL)
            {
                if (!curMember.m_class->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
                {
                    subClassBuf.printf("&%sClass", curMember.m_class->getName());
                }
                defineClassClass(*curMember.m_class);
            }
            if (curMember.m_enum != HK_NULL)
            {
                char * enumName = m_enumNameFromPointer.getWithDefault(curMember.m_enum, HK_NULL);
#line 564
                HK_ASSERT(0x215d081b, enumName != HK_NULL);
                enStrBuf.printf("%sEnum", enumName);
            }

            char const * typeText;
            hkResult res = m_classMemberEnumType->getNameOfValue(reinterpret_cast<hkInternalClassMember const &>(curMember).type, &typeText);
#line 569
            HK_ASSERT(0x215d081c, res == HK_SUCCESS);
            char const * stName;
            res = m_classMemberEnumType->getNameOfValue(reinterpret_cast<hkInternalClassMember const &>(curMember).subtype, &stName);
#line 572
            HK_ASSERT(0x215d081d, res == HK_SUCCESS);
            buffer.printf("\t\t{ \"%s\", %s, %s, hkClassMember::%s, hkClassMember::%s, %d, %d, 0, HK_NULL },\r\n",
                curMember.m_name, subClassBuf.cString(), enStrBuf.cString(),
                typeText, stName,
                reinterpret_cast<hkInternalClassMember const &>(curMember).arraySize,
                reinterpret_cast<hkInternalClassMember const &>(curMember).flags);
            clsBuf += buffer;
        }
        clsBuf += "\t};\r\n";

        if (memIdxWithDefault.getSize() > 0)
        {
            defaultsBuf.printf("&%s_Default", klass.getName());
            generateDefaults(klass, memIdxWithDefault, buffer);
            clsBuf += buffer;
        }
    }

    buffer.printf(
        "\thkClass %sClass(\r\n"
        "\t\t\"%s\",\r\n"
        "\t\t%s,\r\n"
        "\t\t0,\r\n"
        "\t\t%s,\r\n"
        "\t\t%d,\r\n"
        "\t\t%s,\r\n"
        "\t\t%d,\r\n"
        "\t\t%s,\r\n"
        "\t\t%s,\r\n"
        "\t\t%s\r\n"
        "\t);\r\n",
        klass.getName(),
        klass.getName(),
        parentStr.cString(),
        interfaces.cString(),
        klass.getNumDeclaredInterfaces(),
        enumBuf.cString(),
        klass.getNumDeclaredEnums(),
        members.cString(),
        memberCountStr.cString(),
        defaultsBuf.cString());
    clsBuf += buffer;
    m_classDefinitionList += clsBuf;
}

char const * hkVersionUtil::getCurrentVersion()
{
    return "Havok-7.0.0-r1";
}

void hkVersionUtil::renameMember(hkVariant & oldObj, char const * oldName, hkVariant & newObj, char const * newName)
{
    hkClassMemberAccessor oldMember(oldObj, oldName);
    hkClassMemberAccessor newMember(newObj, newName);
    if (oldMember.isOk() && newMember.isOk())
    {
#line 619
        HK_ASSERT(0x2912efc3, oldMember.getClassMember().getSizeInBytes() == newMember.getClassMember().getSizeInBytes());
        hkString::memCpy(newMember.asRaw(), oldMember.asRaw(), newMember.getClassMember().getSizeInBytes());
    }
}

void hkVersionUtil::copyDefaults(void * obj, hkClass const & oldClass, hkClass const & newClass)
{
    hkBufferedStreamWriter writer(obj, newClass.getObjectSize(), false);
    for (int i = 0; i < newClass.getNumMembers(); ++i)
    {
        hkClassMember const & member = newClass.getMember(i);
        if (oldClass.getMemberByName(member.getName()) == HK_NULL)
        {
            writer.seek(member.getOffset(), hkStreamWriter::STREAM_SET);
            newClass.getDefault(i, &writer);
        }
    }
}

void * hkVersionUtil::copyObjects(
    hkArrayBase<hkVariant> const & objectsIn,
    hkArray<hkVariant, hkContainerHeapAllocator> & objectsOut,
    hkObjectUpdateTracker & tracker)
{
    hkArray<int, hkContainerTempAllocator> indices;
    indices.setSize(objectsIn.getSize());
    for (int i = 0; i < objectsIn.getSize(); ++i)
    {
        indices[i] = i;
    }
    return copySomeObjects(objectsIn, objectsOut, indices, tracker);
}

void hkVersionUtil::recomputeClassMemberOffsets(hkClass * const * classes, int classVersion)
{
#line 651
    HK_ASSERT(0x67b28c08, classVersion > 0);
    hkClass::updateMetadataInplace(const_cast<hkClass **>(classes), classVersion);
    hkStructureLayout layout;
    hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> classesDone;
    for (int i = 0; classes[i] != HK_NULL; ++i)
    {
        layout.computeMemberOffsetsInplace(*classes[i], classesDone, 1);
    }
}

void updateVariantInternal(void * obj, int numObj, hkClassNameRegistry const & reg)
{
    hkVariant * v = static_cast<hkVariant *>(obj);
    for (int i = 0; i < numObj; ++i)
    {
        if (v[i].m_class != HK_NULL)
        {
            v[i].m_class = reg.getClassByName(v[i].m_class->getName());
        }
    }
}

void updateVariantInternalWithTracker(
    hkObjectUpdateTracker & tracker,
    void * obj,
    int numObj,
    hkClassNameRegistry const & reg,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses)
{
    hkVariant * v = static_cast<hkVariant *>(obj);
    for (int i = 0; i < numObj; ++i)
    {
        if (v[i].m_class != HK_NULL && !doneClasses.hasKey(v[i].m_class))
        {
            hkClass const * newClass = reg.getClassByName(v[i].m_class->getName());
            if (newClass != HK_NULL)
            {
                doneClasses.insert(newClass, v[i].m_class);
                tracker.replaceObject(const_cast<hkClass *>(v[i].m_class), const_cast<hkClass *>(newClass), &hkClassClass);
                tracker.removeFinish(const_cast<hkClass *>(newClass));
            }
            else
            {
                tracker.replaceObject(const_cast<hkClass *>(v[i].m_class), HK_NULL, HK_NULL);
            }
#line 692
            HK_ASSERT(0x2ed3f13f, v[i].m_class == newClass);
        }
    }
}

void updateHomogeneousArrayInternalWithTracker(
    hkObjectUpdateTracker & tracker,
    hkClassMemberAccessor::HomogeneousArray & array,
    hkClassNameRegistry const & reg,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses)
{
    if (array.m_class != HK_NULL && !doneClasses.hasKey(array.m_class))
    {
        hkClass const * newClass = reg.getClassByName(array.m_class->getName());
        if (newClass != HK_NULL)
        {
            doneClasses.insert(newClass, array.m_class);
            tracker.replaceObject(const_cast<hkClass *>(array.m_class), const_cast<hkClass *>(newClass), &hkClassClass);
            tracker.removeFinish(const_cast<hkClass *>(newClass));
        }
        else
        {
            tracker.replaceObject(const_cast<hkClass *>(array.m_class), HK_NULL, HK_NULL);
        }
    }
}

void hkVersionUtil::updateVariantClassPointers(void * obj, hkClass const & klass, hkClassNameRegistry & reg, int numObj)
{
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        hkClassMember const & member = klass.getMember(i);
        if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
        {
            continue;
        }

        switch (member.getType())
        {
        case hkClassMember::TYPE_VARIANT:
            {
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    updateVariantInternal(acc.asRaw(), count, reg);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            if (member.getSubType() == hkClassMember::TYPE_VARIANT)
            {
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    hkClassMemberAccessor::SimpleArray & sa = acc.asSimpleArray();
                    updateVariantInternal(sa.m_data, sa.m_size, reg);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
            {
#line 756
                HK_ASSERT(0x2746110b, member.hasClass());
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    hkClassMemberAccessor::SimpleArray & sa = acc.asSimpleArray();
                    updateVariantClassPointers(sa.m_data, member.getStructClass(), reg, sa.m_size);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_STRUCT:
            {
#line 771
                HK_ASSERT(0x5a45c73f, member.hasClass());
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    updateVariantClassPointers(acc.asRaw(), member.getStructClass(), reg, count);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        default:
            break;
        }
    }
}

void updateVariantClassPointersWithTracker(
    hkObjectUpdateTracker & tracker,
    void * obj,
    hkClass const & klass,
    hkClassNameRegistry & reg,
    int numObj,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses)
{
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        hkClassMember const & member = klass.getMember(i);
        if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
        {
            continue;
        }

        switch (member.getType())
        {
        case hkClassMember::TYPE_VARIANT:
            {
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    updateVariantInternalWithTracker(tracker, acc.asRaw(), count, reg, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            if (member.getSubType() == hkClassMember::TYPE_VARIANT)
            {
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    hkClassMemberAccessor::SimpleArray & sa = acc.asSimpleArray();
                    updateVariantInternalWithTracker(tracker, sa.m_data, sa.m_size, reg, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
            {
#line 832
                HK_ASSERT(0x23aeddf8, member.hasClass());
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    hkClassMemberAccessor::SimpleArray & sa = acc.asSimpleArray();
                    updateVariantClassPointersWithTracker(tracker, sa.m_data, member.getStructClass(), reg, sa.m_size, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_STRUCT:
            {
#line 847
                HK_ASSERT(0x339f5834, member.hasClass());
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    updateVariantClassPointersWithTracker(tracker, acc.asRaw(), member.getStructClass(), reg, count, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        default:
            break;
        }
    }
}

void updateHomogeneousArrayClassPointersWithTracker(
    hkObjectUpdateTracker & tracker,
    void * obj,
    hkClass const & klass,
    hkClassNameRegistry & reg,
    int numObj,
    hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> & doneClasses)
{
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        hkClassMember const & member = klass.getMember(i);
        if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
        {
            continue;
        }

        switch (member.getType())
        {
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    hkClassMemberAccessor::HomogeneousArray & sa = acc.asHomogeneousArray();
                    updateHomogeneousArrayInternalWithTracker(tracker, sa, reg, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            if (member.getSubType() == hkClassMember::TYPE_STRUCT)
            {
#line 896
                HK_ASSERT(0x1da7c311, member.hasClass());
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    hkClassMemberAccessor::SimpleArray & sa = acc.asSimpleArray();
                    updateHomogeneousArrayClassPointersWithTracker(tracker, sa.m_data, member.getStructClass(), reg, sa.m_size, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_STRUCT:
            {
#line 911
                HK_ASSERT(0x73a8868f, member.hasClass());
                int count = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * ptr = obj;
                int n = numObj;
                while (--n >= 0)
                {
                    hkClassMemberAccessor acc(ptr, &member);
                    updateHomogeneousArrayClassPointersWithTracker(tracker, acc.asRaw(), member.getStructClass(), reg, count, doneClasses);
                    ptr = hkAddByteOffset(ptr, klass.getObjectSize());
                }
            }
            break;
        default:
            break;
        }
    }
}

hkResult hkVersionUtil::updateSingleVersion(
    hkArray<hkVariant, hkContainerHeapAllocator> & objectsInOut,
    hkObjectUpdateTracker & tracker,
    hkVersionRegistry::UpdateDescription const & updateDescription,
    hkClassNameRegistry const * newClassRegistry)
{
    hkRenamedClassNameRegistry reg(updateDescription.m_renames, newClassRegistry);
    hkVersionRegistry::UpdateDescription const * d = updateDescription.m_next;
    while (d != HK_NULL)
    {
        reg.registerRenames(d->m_renames);
        d = d->m_next;
    }

    hkArray<int, hkContainerTempAllocator> updatedIndices;
    ActionFromClassName actMap(updateDescription, objectsInOut, updatedIndices);
    hkArray<int, hkContainerTempAllocator> objToCopy;
    hkArray<int, hkContainerTempAllocator> deprecated;
    hkArray<hkVariant, hkContainerTempAllocator> srcObjects;
    srcObjects = objectsInOut;
    {
        hkArray<int, hkContainerTempAllocator> indicesVariant;
        hkArray<int, hkContainerTempAllocator> homogIndices;

        for (int i = 0; i < updatedIndices.getSize(); ++i)
        {
            int objIdx = updatedIndices[i];
            char const * oldClassName = objectsInOut[objIdx].m_class->getName();
            hkVersionRegistry::ClassAction const * action = actMap.getWithDefault(oldClassName, HK_NULL);
#line 1037
            HK_ASSERT(0x3b5dbb52, action != HK_NULL);
            hkClass const * newClass = reg.getClassByName(oldClassName);

            if (action->versionFlags & hkVersionRegistry::VERSION_REMOVED)
            {
#line 1042
                HK_ASSERT(0x41ea0ee9, newClass == HK_NULL);
                hkVariant & v = objectsInOut[objIdx];
                tracker.removeFinish(v.m_object);
                deprecated.pushBack(objIdx);
            }
            else
            {
                objectsInOut[objIdx].m_class = newClass;
                if (newClass == HK_NULL)
                {
#line 1052
                    HK_ASSERT2(0x29b61c04, false, "Class '" << oldClassName << "' needs to be copied but I can't find it.");
                    return HK_FAILURE;
                }

                if (action->versionFlags & hkVersionRegistry::VERSION_MANUAL)
                {
                }
                else if (action->versionFlags & hkVersionRegistry::VERSION_COPY)
                {
                    objToCopy.pushBack(objIdx);
                }
                else if (action->versionFlags & hkVersionRegistry::VERSION_INPLACE)
                {
                    hkVariant & oldObj = srcObjects[objIdx];
                    hkVersionUtil::copyDefaults(oldObj.m_object, *oldObj.m_class, *newClass);
                    tracker.removeFinish(oldObj.m_object);
                    tracker.addFinish(oldObj.m_object, newClass->getName());
                }

                if (action->versionFlags & hkVersionRegistry::VERSION_VARIANT)
                {
                    indicesVariant.pushBack(objIdx);
                }
                if (action->versionFlags & hkVersionRegistry::VERSION_HOMOGENEOUSARRAY)
                {
                    homogIndices.pushBack(objIdx);
                }

                if (hkString::strCmp(newClass->getName(), oldClassName) != 0)
                {
                    hkVariant & oldObj = srcObjects[objIdx];
                    tracker.removeFinish(oldObj.m_object);
                    tracker.addFinish(oldObj.m_object, newClass->getName());
                }
            }
        }

        copySomeObjects(srcObjects, objectsInOut, objToCopy, tracker);

        hkPointerMap<hkClass const *, hkClass const *, hkContainerHeapAllocator> doneClasses;
        for (int i = 0; i < indicesVariant.getSize(); ++i)
        {
            int idx = indicesVariant[i];
            hkVariant & v = objectsInOut[idx];
            updateVariantClassPointersWithTracker(tracker, v.m_object, *v.m_class, reg, 1, doneClasses);
        }
        for (int i = 0; i < homogIndices.getSize(); ++i)
        {
            int idx = homogIndices[i];
            hkVariant & v = objectsInOut[idx];
            updateHomogeneousArrayClassPointersWithTracker(tracker, v.m_object, *v.m_class, reg, 1, doneClasses);
        }
    }

    {
        int curUpdate = objectsInOut.getSize() + 1;
        int nextEntry = 0;
        int nextObjIdx = (updatedIndices.getSize() != 0) ? updatedIndices[nextEntry] : curUpdate;
        for (int i = 0; i < objectsInOut.getSize(); ++i)
        {
            if (i < nextObjIdx)
            {
                hkVariant & v = objectsInOut[i];
                char const * rename = reg.getRename(v.m_class->getName());
                if (rename != HK_NULL)
                {
                    tracker.removeFinish(v.m_object);
                    tracker.addFinish(v.m_object, rename);
                }
                char const * name = v.m_class->getName();
                v.m_class = reg.getClassByName(name);
                if (v.m_class == HK_NULL)
                {
#line 1128
                    HK_ASSERT2(0x138f548f, false, "Can't update to version '" << newClassRegistry->getName() << "', class '" << name << "' is not registered.");
                    return HK_FAILURE;
                }
            }
            else if (i == nextObjIdx)
            {
                ++nextEntry;
                nextObjIdx = (nextEntry < updatedIndices.getSize()) ? updatedIndices[nextEntry] : curUpdate;
            }
            else
            {
#line 1141
                HK_ASSERT(0x5f1c66a4, 0);
            }
        }
    }

    for (int i = 0; i < updatedIndices.getSize(); ++i)
    {
        int idx = updatedIndices[i];
        hkVariant & oldObj = srcObjects[idx];
        hkVariant & newObj = objectsInOut[idx];
        hkVersionRegistry::ClassAction const * action = actMap.getWithDefault(oldObj.m_class->getName(), HK_NULL);
#line 1154
        HK_ASSERT(0x138c549f, action != HK_NULL);
        if (action != HK_NULL && action->versionFunc != HK_NULL)
        {
            action->versionFunc(oldObj, newObj, tracker);
        }
    }

    for (int i = 0; i < objToCopy.getSize(); ++i)
    {
        int idx = objToCopy[i];
        tracker.replaceObject(srcObjects[idx].m_object, objectsInOut[idx].m_object, objectsInOut[idx].m_class);
    }

    for (int i = deprecated.getSize() - 1; i >= 0; --i)
    {
        int idx = deprecated[i];
#line 1175
        HK_WARN(0x651f7aa5, "removing deprecated object of type " << srcObjects[idx].m_class->getName());
        tracker.replaceObject(srcObjects[idx].m_object, HK_NULL, HK_NULL);
        objectsInOut.removeAt(idx);
    }

    return HK_SUCCESS;
}

hkResult hkVersionUtil::updateBetweenVersions(
    hkArray<hkVariant, hkContainerHeapAllocator> & objectsInOut,
    hkObjectUpdateTracker & tracker,
    hkVersionRegistry const & reg,
    char const * fromVersion,
    char const * toVersion)
{
    toVersion = (toVersion != HK_NULL) ? toVersion : getCurrentVersion();
    hkArray<hkVersionRegistry::Updater const *, hkContainerTempAllocator> path;
    if (reg.getVersionPath(fromVersion, toVersion, path) == HK_SUCCESS)
    {
        hkResult res = HK_SUCCESS;
        if (hkSerializeLog)
        {
            hkSerializeLog->printf("\nTrace(func=\"hkVersionUtil::updateBetweenVersions()\", fromVersion=\"%s\", toVersion=\"%s\")\n",
                fromVersion, toVersion);
        }
        for (int i = 0; res == HK_SUCCESS && i < path.getSize(); ++i)
        {
            if (path[i]->optionalCustomFunction != HK_NULL)
            {
                res = path[i]->optionalCustomFunction(objectsInOut, tracker);
            }
            else
            {
                res = updateSingleVersion(objectsInOut, tracker, *path[i]->desc, reg.getClassNameRegistry(path[i]->toVersion));
            }
        }
        return res;
    }
    else
    {
#line 1213
        HK_WARN(0x394c3ad7, "No version path from " << fromVersion << " to " << getCurrentVersion());
        return HK_FAILURE;
    }
}

hkResult hkVersionUtil::updateToCurrentVersion(hkPackfileReader & reader, hkVersionRegistry const & reg)
{
    char const * contentsVersion = reader.getContentsVersion();
    if (hkString::strCmp(contentsVersion, getCurrentVersion()) != 0)
    {
        hkArray<hkVariant, hkContainerHeapAllocator> & objects = reader.getLoadedObjects();
        if (objects.getSize() != 0 &&
            updateBetweenVersions(objects, reader.getUpdateTracker(), reg, contentsVersion, getCurrentVersion()) == HK_SUCCESS)
        {
            reader.setContentsVersion(getCurrentVersion());
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

hkResult hkVersionUtil::generateCppExternClassList(
    hkOstream & os,
    char const * headerMacro,
    hkClass const * const * classesToGenerate,
    char const * registryVariableName)
{
    if (classesToGenerate == HK_NULL || registryVariableName == HK_NULL)
    {
        return HK_FAILURE;
    }
    if (headerMacro != HK_NULL)
    {
        os.printf("#ifndef %s\r\n#define %s\r\n", headerMacro, headerMacro);
        os << "\r\n";
    }
    os << "#include <Common/Base/Reflection/hkClass.h>\r\n"
          "#include <Common/Base/Reflection/hkInternalClassMember.h>\r\n\r\n"
          "#include <Common/Compat/hkHavokAllClasses.h>\r\n\r\n";

    hkStringBuf versionNamespace(getCurrentVersion());
    versionNamespace.replace("Havok", "", hkStringBuf::REPLACE_ALL);
    versionNamespace.replace("-", "", hkStringBuf::REPLACE_ALL);
    versionNamespace.replace(".", "", hkStringBuf::REPLACE_ALL);

    os.printf("namespace hkHavok%sClasses\r\n{\r\n", versionNamespace.cString());
    os.printf("\textern const char VersionString[];\r\n\textern const int ClassVersion;\r\n\textern const hkStaticClassNameRegistry %s;\r\n", registryVariableName);
    os << "\r\n";

    hkClass const * const * clsList = classesToGenerate;
    hkStringMap<int> visited;
    int i;
    for (i = 0; clsList != HK_NULL && clsList[i] != HK_NULL; ++i)
    {
        hkClass const * curClass = clsList[i];
        if (visited.hasKey(curClass->getName()))
        {
            continue;
        }
        else
        {
            visited.insert(curClass->getName(), 1);
            if (!curClass->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
            {
                os.printf("\textern hkClass %sClass; /* 0x%p */\r\n", clsList[i]->getName(), clsList[i]->getSignature(0));
            }
        }
    }

    os.printf("} // namespace hkHavok%sClasses\r\n", versionNamespace.cString());
    if (headerMacro != HK_NULL)
    {
        os.printf("#endif // %s", headerMacro);
        os << "\r\n";
    }
    return HK_SUCCESS;
}

hkResult hkVersionUtil::generateCppClassList(
    hkOstream & os,
    hkClass const * const * classesToGenerate,
    char const * pchfilename,
    char const * registryVariableName)
{
    if (classesToGenerate == HK_NULL || registryVariableName == HK_NULL)
    {
        return HK_FAILURE;
    }
    if (pchfilename != HK_NULL)
    {
        os << "#include <";
        os << pchfilename;
        os << ">\r\n";
    }
    os << "#include <Common/Base/Reflection/hkClass.h>\r\n"
          "#include <Common/Base/Reflection/hkInternalClassMember.h>\r\n\r\n"
          "#include <Common/Compat/hkHavokAllClasses.h>\r\n\r\n";

    hkStringBuf buffer;
    hkStringBuf versionStr(getCurrentVersion());
    versionStr.replace("Havok", "", hkStringBuf::REPLACE_ALL);
    versionStr.replace("-", "", hkStringBuf::REPLACE_ALL);
    versionStr.replace(".", "", hkStringBuf::REPLACE_ALL);

    os.printf("namespace hkHavok%sClasses\r\n{\r\n", versionStr.cString());
    os.printf("\textern const char VersionString[];\r\n\textern const int ClassVersion;\r\n\textern const hkStaticClassNameRegistry %s;\r\n", registryVariableName);
    os << "\r\n";

    int numClasses = getNumElements(const_cast<hkClass const **>(classesToGenerate));
    hkArray<hkClass const *, hkContainerHeapAllocator> classes(const_cast<hkClass const **>(classesToGenerate), numClasses, numClasses);
    hkPointerMap<hkClassEnum const *, char *, hkContainerHeapAllocator> enumNameFromPointer;
    hkStringMap<int> enumDoneFlagFromName;
    hkStringBuf enumExternsBuf;

    {
        hkStringBuf fullEnumName;
        for (int i = 0; i < classes.getSize(); ++i)
        {
            hkClass const * klass = classes[i];
            for (int j = 0; j < klass->getNumDeclaredEnums(); ++j)
            {
                hkClassEnum const & enumInfo = klass->getDeclaredEnum(j);
                if (enumNameFromPointer.hasKey(&enumInfo))
                {
                    continue;
                }
                fullEnumName.printf("%s%s", klass->getName(), enumInfo.getName());
                enumNameFromPointer.insert(&enumInfo, hkString::strDup(fullEnumName.cString()));
                buffer.printf("\textern const hkClassEnum* %sEnum;\r\n", fullEnumName.cString());
                enumExternsBuf += buffer;
            }
        }
    }

    int shared = 0;
    hkStringBuf sharedEnumItems;
    hkStringBuf sharedEnumDefBuf;
    hkStringBuf sharedEnumPtrs;
    hkStringBuf sharedEnumDecl;
    hkStringBuf clsTable;
    int sharedIdx = 0;

    for (int i = 0; i < classes.getSize(); ++i)
    {
        hkClass const * klass = classes[i];
        if (klass->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
        {
            continue;
        }
        for (int j = 0; j < klass->getNumDeclaredMembers(); ++j)
        {
            hkClassMember const & mem = klass->getDeclaredMember(j);
            if (mem.m_enum != HK_NULL)
            {
                if (enumNameFromPointer.hasKey(mem.m_enum))
                {
                    continue;
                }
                hkClassEnum const * enumInfo = mem.m_enum;
                char * enumName = hkString::strDup(enumInfo->getName());
                enumNameFromPointer.insert(enumInfo, enumName);
                enumDoneFlagFromName.insert(enumName, 1);
                if (!shared)
                {
                    shared = 1;
                    buffer.printf("\tstatic const hkInternalClassEnum %sEnums[] =\r\n\t{\r\n", "");
                    sharedEnumDefBuf += buffer;
                }
                generateEnum(enumName, *enumInfo, sharedEnumItems);
                buffer.printf("\t\t{\"%s\", %sEnumItems, %d, HK_NULL, %d },\r\n",
                    enumInfo->getName(), enumName, enumInfo->getNumItems(), enumInfo->getFlags().get());
                sharedEnumDefBuf += buffer;
                buffer.printf("\textern const hkClassEnum* %sEnum = reinterpret_cast<const hkClassEnum*>(&%sEnums[%d]);\r\n",
                    enumName, "", sharedIdx++);
                sharedEnumPtrs += buffer;
            }
        }
    }

    if (shared)
    {
        sharedEnumDefBuf += "\t};\r\n";
        sharedEnumDefBuf += sharedEnumPtrs;
        clsTable += sharedEnumItems;
        clsTable += sharedEnumDefBuf;
    }

    CollectClassDefinitions builder(classes, enumNameFromPointer, enumDoneFlagFromName);
    for (int i = 0; i < classes.getSize(); ++i)
    {
        builder.defineClassClass(*classes[i]);
    }

    os << builder.getClassExternList();
    os << "\r\n";
    if (enumExternsBuf.getLength() > 0)
    {
        os << enumExternsBuf.cString();
        os << "\r\n";
    }
    os << builder.getClassDefinitionList();

    clsTable = "";
    for (int i = 0; i < classes.getSize(); ++i)
    {
        if (classes[i]->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
        {
            continue;
        }
        buffer.printf("\t\t&%sClass,\r\n", classes[i]->getName());
        clsTable += buffer;
    }

    os.printf(
        "\tstatic hkClass* const Classes[] =\r\n\t{\r\n%s\t\tHK_NULL\r\n\t};\r\n\r\n"
        "\tconst hkStaticClassNameRegistry %s(Classes, ClassVersion, VersionString);\r\n",
        clsTable.cString(), registryVariableName);
    os.printf("} // namespace hkHavok%sClasses\r\n", versionStr.cString());

    hkPointerMap<hkClassEnum const *, char *, hkContainerHeapAllocator>::Iterator cur = enumNameFromPointer.getIterator();
    while (enumNameFromPointer.isValid(cur))
    {
        char * enumName = enumNameFromPointer.getValue(cur);
        hkDeallocate(enumName);
        cur = enumNameFromPointer.getNext(cur);
    }

    return HK_SUCCESS;
}

hkRenamedClassNameRegistry::hkRenamedClassNameRegistry(
    hkVersionRegistry::ClassRename const * renames,
    hkClassNameRegistry const * originalRegistry)
    : m_originalRegistry(HK_NULL)
{
    setOriginalRegistry(originalRegistry);
    registerRenames(renames);
}

hkRenamedClassNameRegistry::~hkRenamedClassNameRegistry()
{
    if (m_originalRegistry != HK_NULL)
    {
        m_originalRegistry->removeReference();
    }
}

char const * hkRenamedClassNameRegistry::getName() const
{
    return m_originalRegistry ? m_originalRegistry->getName() : HK_NULL;
}

void hkRenamedClassNameRegistry::getClasses(hkArray<hkClass const *, hkContainerHeapAllocator> & classes) const
{
    if (m_originalRegistry != HK_NULL)
    {
        m_originalRegistry->getClasses(classes);
    }
}

hkClass const * hkRenamedClassNameRegistry::getClassByName(char const * oldName) const
{
    char const * newName = m_renames.getWithDefault(oldName, oldName);
    return m_originalRegistry ? m_originalRegistry->getClassByName(newName) : HK_NULL;
}

void hkRenamedClassNameRegistry::setOriginalRegistry(hkClassNameRegistry const * originalRegistry)
{
    if (originalRegistry != HK_NULL)
    {
        originalRegistry->addReference();
    }
    if (m_originalRegistry != HK_NULL)
    {
        m_originalRegistry->removeReference();
    }
    m_originalRegistry = originalRegistry;
}

char const * hkRenamedClassNameRegistry::getRename(char const * oldName) const
{
    return m_renames.getWithDefault(oldName, HK_NULL);
}

void hkRenamedClassNameRegistry::registerRenames(hkVersionRegistry::ClassRename const * renames)
{
    if (renames != HK_NULL)
    {
        for (hkVersionRegistry::ClassRename const * r = renames; r->oldName != HK_NULL; ++r)
        {
            m_renames.insert(r->oldName, r->newName);
        }
    }
}

/* ---------- private code */
