/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkString.h"
#include "havok/hkserialize/hkSerializeMultiMap.h"
#include "havok/hkserialize/hkXmlPackfileReader.h"

#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkClassEnumClass.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkClassVersion1PaddedClass.h"
#include "havok/hkbase/hkDefaultClassNameRegistry.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkLineNumberStreamReader.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkChainedClassNameRegistry.h"
#include "havok/hkserialize/hkPackfileData.h"
#include "havok/hkserialize/hkPackfileObjectUpdateTracker.h"
#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkserialize/hkStructureLayout.h"
#include "havok/hkserialize/hkVersionRegistry.h"
#include "havok/hkserialize/hkVersionUtil.h"
#include "havok/hkserialize/hkXmlObjectReader.h"
#include "havok/hkserialize/hkXmlParser.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\Xml\\hkXmlPackfileReader.cpp"

/* ---------- definitions */

template<> struct hkIsPodType<hkVariant> : hkTraitBool<true> {};

#define HK_XMLPACKFILEREADER_INTERNAL
#include "havok/hkserialize/hkXmlPackfileReaderInternal.h"

namespace
{
    char const * const wrongSignatureVersions[] =
    {
        "Havok-3",
        "Havok-4.0",
        "Havok-4.1",
        "Havok-4.5.0-b1",
        "Havok-4.6.0-r1",
        HK_NULL
    };

    char const * const wrongMetadataVersions[] =
    {
        "Havok-5.0.0-b1",
        "Havok-5.0.0-r1",
        "Havok-5.1.0-r1",
        HK_NULL
    };

    bool xmlPackFileReader_containsCorrectSignatures(char const * version)
    {
        for (int i = 0; wrongSignatureVersions[i] != HK_NULL; ++i)
        {
            char const * s = wrongSignatureVersions[i];
            if (hkString::strNcmp(version, s, hkString::strLen(s)) == 0)
            {
                return false;
            }
        }
        return true;
    }

    bool mayContainWrongMetadata(char const * version)
    {
        for (int i = 0; wrongMetadataVersions[i] != HK_NULL; ++i)
        {
            char const * s = wrongMetadataVersions[i];
            if (hkString::strNcmp(version, s, hkString::strLen(s)) == 0)
            {
                return true;
            }
        }
        return false;
    }

    bool xmlPackFileReader_IsPublicClassObject(char const * className)
    {
        return (className != HK_NULL
            && hkString::strCmp(className, "hkClass") != 0
            && hkString::strCmp(className, "hkClassMember") != 0
            && hkString::strCmp(className, "hkClassEnum") != 0
            && hkString::strCmp(className, "hkClassEnumItem") != 0);
    }

}
#define HK_XMLPACKFILEREADER_PARSER_INTERNAL
#include "havok/hkserialize/hkXmlPackfileReaderParserInternal.h"
namespace
{

    hkClassNameRegistry const * getGlobalRegistryForPackfileVersion(char const * version)
    {
        if (version == HK_NULL)
        {
            return HK_NULL;
        }
        if (hkString::strCmp(hkVersionUtil::getCurrentVersion(), version) == 0)
        {
            return hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry();
        }
        return hkSingleton<hkVersionRegistry>::getInstance().getClassNameRegistry(version);
    }

    void fixClassEnumClassPointers(hkClass & klass)
    {
        if (hkString::strCmp(klass.getName(), "hkxSparselyAnimatedEnum") == 0
            || hkString::strCmp(klass.getName(), "hctAttributeDescription") == 0)
        {
            char const * memberName = (hkString::strCmp(klass.getName(), "hkxSparselyAnimatedEnum") == 0) ? "type" : "enum";
            hkClassMember * m = const_cast<hkClassMember *>(klass.getMemberByName(memberName));
#line 218
            HK_ASSERT(0x45ae0d4d, m);
            if (m->m_class == HK_NULL)
            {
#line 223
                if (!(reinterpret_cast<hkInternalClassMember const *>(m)->type == hkClassMember::TYPE_POINTER && reinterpret_cast<hkInternalClassMember const *>(m)->subtype == hkClassMember::TYPE_STRUCT) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x45ae0d4e, "m->m_type == hkClassMember::TYPE_POINTER && m->m_subtype == hkClassMember::TYPE_STRUCT", __FILE_HAVOK__, __LINE__))
                {
                    __debugbreak();
                }
                m->m_class = &hkClassEnumClass;
            }
        }
    }

    void validateAndRegisterClasses(hkDynamicClassNameRegistry & reg, hkClass const * klass)
    {
        if (klass == HK_NULL || reg.getClassByName(klass->getName()) != HK_NULL)
        {
            return;
        }
        reg.registerClass(klass);
        validateAndRegisterClasses(reg, klass->getParent());
        for (int i = 0; i < klass->getNumDeclaredMembers(); ++i)
        {
            hkClassMember const & m = klass->getDeclaredMember(i);
            validateAndRegisterClasses(reg, m.getClass());
        }
    }

    void findAndRegisterHomogeneousClassesIn(hkDynamicClassNameRegistry & reg, void const * data, hkClass const & klass, int numElements)
    {
        for (int i = 0; i < klass.getNumDeclaredMembers(); ++i)
        {
            hkClassMember const & m = klass.getDeclaredMember(i);
            if (m.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }
            switch (m.getType())
            {
            case hkClassMember::TYPE_STRUCT:
                {
#line 273
                    HK_ASSERT(0x13271ead, m.hasClass());
                    int count = m.getCstyleArraySize() ? m.getCstyleArraySize() : 1;
                    void const * obj = data;
                    int k = numElements;
                    while (--k >= 0)
                    {
                        hkClassMemberAccessor accessor(const_cast<void *>(obj), &m);
                        findAndRegisterHomogeneousClassesIn(reg, accessor.asRaw(), m.getStructClass(), count);
                        obj = hkAddByteOffsetConst(obj, klass.getObjectSize());
                    }
                }
                break;
            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
                if (m.getSubType() == hkClassMember::TYPE_STRUCT)
                {
#line 290
                    HK_ASSERT(0x735ff719, m.hasClass());
                    void const * obj = data;
                    int k = numElements;
                    while (--k >= 0)
                    {
                        hkClassMemberAccessor memberAcc(const_cast<void *>(obj), &m);
                        hkClassMemberAccessor::SimpleArray & arr = memberAcc.asSimpleArray();
                        if (arr.m_data && arr.m_size)
                        {
                            findAndRegisterHomogeneousClassesIn(reg, arr.m_data, m.getStructClass(), arr.m_size);
                        }
                        obj = hkAddByteOffsetConst(obj, klass.getObjectSize());
                    }
                }
                break;
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                {
                    void const * obj = data;
                    int k = numElements;
                    while (--k >= 0)
                    {
                        hkClassMemberAccessor memberAcc(const_cast<void *>(obj), &m);
                        hkClassMemberAccessor::HomogeneousArray & arr = memberAcc.asHomogeneousArray();
                        validateAndRegisterClasses(reg, arr.m_class);
                        if (arr.m_class && arr.m_data && arr.m_size)
                        {
                            findAndRegisterHomogeneousClassesIn(reg, arr.m_data, *arr.m_class, arr.m_size);
                        }
                        obj = hkAddByteOffsetConst(obj, klass.getObjectSize());
                    }
                }
                break;
            default:
                break;
            }
        }
    }
}

/* ---------- public code */

hkXmlPackfileUpdateTracker::hkXmlPackfileUpdateTracker(hkPackfileData * data, hkRefPtr<hkChainedClassNameRegistry> & packfileClassRegistry)
    : hkPackfileObjectUpdateTracker(data)
    , m_dirty(0)
    , m_packfileClassRegistry(packfileClassRegistry)
{
}

void hkXmlPackfileUpdateTracker::replaceObject(void * oldObject, void * newObject, hkClass const * newClass)
{
    setDirty();
    hkPackfileObjectUpdateTracker::replaceObject(oldObject, newObject, newClass);
}

void hkXmlPackfileUpdateTracker::removeFinish(void * object)
{
    setDirty();
    hkPackfileObjectUpdateTracker::removeFinish(object);
}

void hkXmlPackfileUpdateTracker::setDirty()
{
    m_dirty = 1;
    m_packfileClassRegistry = HK_NULL;
}

int hkXmlPackfileUpdateTracker::isDirty()
{
    return m_dirty;
}

int hkXmlPackfileUpdateTracker::addPendingValue(void * loc, int nextIndex)
{
    return m_pointers.addPendingValue(loc, nextIndex);
}

void hkXmlPackfileUpdateTracker::realizePendingPointer(void * obj, int index)
{
    int i = index;
    while (i != -1)
    {
        void ** loc = static_cast<void **>(m_pointers.getValue(i));
        *loc = obj;
        i = m_pointers.getNextIndex(i);
    }
    m_pointers.realizePendingKey(obj, index);
}

void hkXmlPackfileUpdateTracker::setVariantClassPointers(
    hkVariant * variants,
    int numVariants,
    hkPointerMap<void const *, hkClass const *> const & objectToClassMap)
{
    for (int i = 0; i < numVariants; ++i)
    {
        if (variants[i].m_object && !variants[i].m_class)
        {
            variants[i].m_class = objectToClassMap.getWithDefault(variants[i].m_object, HK_NULL);
            if (!variants[i].m_class)
            {
#line 349
                HK_WARN(0x067fde46, "Can not find class pointer for an object at 0x" << variants[i].m_object << ".\n" << "You will have to set manually corresponding class pointer in the variant. Otherwise you have to store metadata in the packfile.");
            }
            else
            {
                objectPointedBy(const_cast<hkClass *>(variants[i].m_class), &variants[i].m_class);
            }
        }
    }
}

void hkXmlPackfileUpdateTracker::retrackVariantAndHomogeneousClasses(
    void * object,
    hkClass const & klass,
    hkPointerMap<void const *, hkClass const *> const & objectToClassMap,
    int count)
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
                int numElem = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = object;
                int k = count;
                while (--k >= 0)
                {
                    hkClassMemberAccessor acc(obj, &member);
                    setVariantClassPointers(static_cast<hkVariant *>(acc.asRaw()), numElem, objectToClassMap);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            if (member.getSubType() == hkClassMember::TYPE_VARIANT)
            {
                void * obj = object;
                int k = count;
                while (--k >= 0)
                {
                    hkClassMemberAccessor memberAcc(obj, &member);
                    hkClassMemberAccessor::SimpleArray & arr = memberAcc.asSimpleArray();
                    setVariantClassPointers(static_cast<hkVariant *>(arr.m_data), arr.m_size, objectToClassMap);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
            }
            else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
            {
#line 401
                HK_ASSERT(0x556380a8, member.hasClass());
                void * obj = object;
                int k = count;
                while (--k >= 0)
                {
                    hkClassMemberAccessor memberAcc(obj, &member);
                    hkClassMemberAccessor::SimpleArray & arr = memberAcc.asSimpleArray();
                    retrackVariantAndHomogeneousClasses(arr.m_data, member.getStructClass(), objectToClassMap, arr.m_size);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                void * obj = object;
                int k = count;
                while (--k >= 0)
                {
                    hkClassMemberAccessor acc(obj, &member);
                    hkClassMemberAccessor::HomogeneousArray & arr = acc.asHomogeneousArray();
                    if (arr.m_class)
                    {
                        objectPointedBy(const_cast<hkClass *>(arr.m_class), &arr.m_class);
                        retrackVariantAndHomogeneousClasses(arr.m_data, *arr.m_class, objectToClassMap, arr.m_size);
                    }
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
            }
            break;
        case hkClassMember::TYPE_STRUCT:
            {
#line 433
                HK_ASSERT(0x230b134a, member.hasClass());
                int numElem = member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
                void * obj = object;
                int k = count;
                while (--k >= 0)
                {
                    hkClassMemberAccessor acc(obj, &member);
                    retrackVariantAndHomogeneousClasses(acc.asRaw(), member.getStructClass(), objectToClassMap, numElem);
                    obj = hkAddByteOffset(obj, klass.getObjectSize());
                }
            }
            break;
        default:
            break;
        }
    }
}

void hkXmlPackfileUpdateTracker::fixAndTrackVariantAndHomogeneousClasses(
    hkArray<hkVariant> & objects,
    hkPointerMap<void const *, hkClass const *> const & objectToClassMap)
{
    for (int i = 0; i < objects.getSize(); ++i)
    {
#line 504
        HK_ASSERT(0x2c5efa3a, objects[i].m_class);
        retrackVariantAndHomogeneousClasses(objects[i].m_object, *objects[i].m_class, objectToClassMap, 1);
    }
}

hkPackfileData * hkXmlPackfileReader::getPackfileData() const
{
#line 516
    HK_ASSERT2(0x24e3df46, isVersionUpToDate(), "Make sure the versioning is completed before accessing the packfile data.");
    if (hkClassNameRegistry const * classRegistry = getGlobalRegistryForPackfileVersion(getContentsVersion()))
    {
        useClassesFromRegistry(*classRegistry);
    }
    m_data->setPackfileClassNameRegistry(getClassNameRegistry());
    if (!m_data->finishedObjects())
    {
        for (int i = 0; i < m_loadedObjects.getSize(); ++i)
        {
            hkVariant & loadedObj = m_loadedObjects[i];
            char const * finishName = m_tracker->m_finish.getWithDefault(loadedObj.m_object, HK_NULL);
            if (finishName)
            {
#line 531
                HK_ASSERT(0x4c45f944, hkString::strCmp(finishName, loadedObj.m_class->getName()) == 0);
                m_data->trackObject(loadedObj.m_object, loadedObj.m_class->getName());
            }
        }
        m_data->setContentsWithName(m_tracker->m_topLevelObject, getContentsClassName());
    }
    return m_data;
}

hkArray<hkVariant> & hkXmlPackfileReader::getLoadedObjects() const
{
    return m_loadedObjects;
}

hkVariant hkXmlPackfileReader::getTopLevelObject() const
{
#line 547
    HK_ASSERT(0x7df3a55e, m_tracker);
    hkVariant v;
    v.m_object = m_tracker->m_topLevelObject;
    v.m_class = HK_NULL;
    hkClassNameRegistry const * reg = getGlobalRegistryForPackfileVersion(getContentsVersion());
    if (reg)
    {
        useClassesFromRegistry(*reg);
    }
    v.m_class = getClassNameRegistry()->getClassByName(getContentsClassName());
    return v;
}

hkObjectUpdateTracker & hkXmlPackfileReader::getUpdateTracker() const
{
    return *m_tracker;
}

hkXmlPackfileReader::hkXmlPackfileReader()
{
    char * dataSection = "__data__";
    m_knownSections.pushBack(dataSection);
    m_sectionTagToIndex.insert(m_knownSections.back(), 0);
    m_data = new hkPackfileData();
    m_tracker = new hkXmlPackfileUpdateTracker(m_data, m_packfileClassRegistry);
}

hkXmlPackfileReader::~hkXmlPackfileReader()
{
    delete m_tracker;
    m_data->removeReference();
}

hkClass const * hkXmlPackfileReader::getClassByName(
    char const * name,
    hkStringMap<hkClass *> & localClasses,
    hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & classesDone,
    int classVersion,
    char const * contentsVersion) const
{
    hkClass const * ret = m_packfileClassRegistry->getClassByName(name);
    if (ret == HK_NULL)
    {
        hkStringMap<hkClass *>::Iterator it = localClasses.findKey(name);
        if (localClasses.isValid(it))
        {
            hkClass * localClass = localClasses.getValue(it);
            localClasses.remove(it);
            updateMetaDataInplace(localClass, classVersion, contentsVersion, const_cast<hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> &>(m_classesDone));
            hkStructureLayout layout;
            layout.computeMemberOffsetsInplace(*localClass, classesDone, 1);
            fixClassEnumClassPointers(*localClass);
            m_packfileClassRegistry->registerClass(localClass);
            return localClass;
        }
    }
    return ret;
}

void hkXmlPackfileReader::handleInterObjectReferences(
    char const * objectName,
    void * object,
    hkRelocationInfo const & reloc,
    hkStringMap<void *> const & nameToObject,
    hkStringMap<int> & unresolvedPtrs)
{
    hkStringMap<int>::Iterator it = unresolvedPtrs.findKey(objectName);
    if (unresolvedPtrs.isValid(it))
    {
        int pendingIndex = unresolvedPtrs.getValue(it);
        m_tracker->realizePendingPointer(object, pendingIndex);
        unresolvedPtrs.remove(it);
    }

    if (reloc.m_finish.getSize() != 0)
    {
        hkRelocationInfo::Finish const & f = reloc.m_finish[0];
        void * finObj = static_cast<char *>(object) + f.m_fromOffset;
        m_tracker->addFinish(finObj, f.m_className);
    }

    for (int i = 0; i < reloc.m_imports.getSize(); ++i)
    {
        hkRelocationInfo::Import const & imp = reloc.m_imports[i];
        void * toObj = HK_NULL;
        if (nameToObject.get(imp.m_identifier, &toObj) == HK_SUCCESS)
        {
            void * loc = static_cast<char *>(object) + imp.m_fromOffset;
            m_tracker->objectPointedBy(toObj, loc);
        }
        else
        {
            int curIdx = unresolvedPtrs.getWithDefault(imp.m_identifier, -1);
            int pendingIndex = m_tracker->addPendingValue(static_cast<char *>(object) + imp.m_fromOffset, curIdx);
            unresolvedPtrs.insert(imp.m_identifier, pendingIndex);
        }
    }
}

hkResult readPackfileAttributes(hkXmlParser::StartElement * start, int & version, char ** contentsVersion, char ** topLevelObjectName)
{
    *topLevelObjectName = HK_NULL;
    char const * tlo = start->getAttribute("toplevelobject", HK_NULL);
    if (tlo)
    {
        *topLevelObjectName = hkString::strDup(tlo);
    }

    char const * cvAttr = start->getAttribute("classversion", HK_NULL);
    if (cvAttr)
    {
        version = hkString::atoi(cvAttr, 0);
        switch (version)
        {
        case 1:
            *contentsVersion = hkString::strDup("Havok-3.0.0");
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            {
                char const * contentsVerAttr = start->getAttribute("contentsversion", HK_NULL);
                *contentsVersion = contentsVerAttr ? hkString::strDup(contentsVerAttr) : hkString::strDup("Havok-3.1.0");
            }
            break;
        default:
#line 695
            HK_ASSERT2(0x256758e6, 0, "Unsupported metadata version " << version);
            return HK_FAILURE;
        }
    }
    else
    {
        *contentsVersion = hkString::strDup("Havok-3.0.0");
    }
    return HK_SUCCESS;
}

hkResult hkXmlPackfileReader::loadEntireFile(hkStreamReader * stream)
{
    return loadEntireFileWithRegistry(stream, HK_NULL);
}

hkResult hkXmlPackfileReader::loadEntireFileWithRegistry(hkStreamReader * stream, hkClassNameRegistry const * classNameRegistry)
{
#line 714
    HK_ASSERT2(0x6088f580, m_data->isDirty() == false, "You must use new reader for each time you load a packfile.");

    hkLocalArray<char> objData(16384);
    bool classRegistryAutoDetected = false;
    int sectionId = 0;
    hkLineNumberStreamReader lineStream(stream);
    hkPatchClassInstanceXmlParser patchParser;
    hkRelocationInfo reloc;
    hkStorageStringMap<int> stringPool;
    hkPointerMap<hkClass const *, int> visitedClasses;
    hkStringMap<hkClass *> newClasses;
    hkStringMap<int> unresolvedReferences;
    hkStringMap<void *> nameToObject;
    hkXmlObjectReader itemReader(&patchParser, &nameToObject);
    hkPointerMap<void const *, hkClass const *> objToClassMap;
    char * topLevelObjectName = HK_NULL;

    getClassNameRegistry();
    m_packfileClassRegistry->registerClass(&hkClassVersion1PaddedClass);
    m_packfileClassRegistry->registerClass(&hkClassEnumVersion1PaddedClass);

    if (classNameRegistry)
    {
        hkArray<hkClass const *> classes;
        classNameRegistry->getClasses(classes);
        for (int i = 0; i < classes.getSize(); ++i)
        {
#line 747
            HK_ASSERT(0x1044b08d, classes[i]);
            m_packfileClassRegistry->registerClass(classes[i]);
        }
    }

    nameToObject.insert("null", HK_NULL);

    int fileVersion = 1;
    bool sigCheck = false;
    hkXmlParser::Node * node;

    while (patchParser.nextNode(&node, &lineStream) == HK_SUCCESS)
    {
        hkXmlParser::StartElement * start = node->asStart();
        if (start)
        {
            if (start->m_name == "hkobject")
            {
                hkClass const * klass = HK_NULL;
                char const * objectName = HK_NULL;
                char const * exportName = HK_NULL;

                {
                    char const * className = start->getAttribute("class", HK_NULL);
#line 771
                    HK_ASSERT2(0x6087f47f, className != HK_NULL, "Found XML element without a 'class' attribute.");
                    klass = getClassByName(className, newClasses, visitedClasses, fileVersion, getContentsVersion());

                    objectName = start->getAttribute("name", HK_NULL);
#line 775
                    HK_ASSERT2(0x6088e48e, objectName!= HK_NULL, "Found XML element with no 'name' attribute.");
#line 776
                    HK_ASSERT2(0x6088f48f, klass!= HK_NULL, "Found '" << objectName << "' with an unregistered type '" << className << "'");

                    objectName = stringPool.insert(objectName, 0);

                    exportName = start->getAttribute("export", HK_NULL);
                    if (exportName)
                    {
                        char * expDup = hkString::strDup(exportName);
                        exportName = expDup;
                        m_data->addAllocation(expDup);
                    }

                    if (sigCheck && xmlPackFileReader_IsPublicClassObject(className))
                    {
                        char const * sigStr = start->getAttribute("signature", HK_NULL);
                        if (sigStr)
                        {
                            unsigned int lsig = hkString::atoi(sigStr, 0);
                            unsigned int msig = klass->getSignature(0);
#line 796
                            HK_ASSERT2(0x26fd9749, msig == lsig, "metadata signature mismatch");
                        }
                    }
                }

                patchParser.putBack(node);
                node = HK_NULL;

                objData.clear();
                if (itemReader.readObject(&lineStream, objData, *klass, reloc) != HK_SUCCESS)
                {
                    return HK_FAILURE;
                }

#line 811
                HK_ASSERT2(0x2dbfd9dd, reloc.m_global.getSize() == 0, "Object has read global relocations during XML read.");

                void * object = HK_NULL;
                if (hkString::strCmp(klass->getName(), "hkClass") == 0)
                {
                    reloc.applyLocalAndGlobal(objData.begin());
                    hkClass const * regClass = getClassByName(
                        reinterpret_cast<hkClass *>(objData.begin())->getName(),
                        newClasses,
                        visitedClasses,
                        fileVersion,
                        getContentsVersion());
                    if (regClass)
                    {
                        object = const_cast<hkClass *>(regClass);
                        reloc.clear();
                    }
                }

                if (object == HK_NULL)
                {
                    object = hkAllocate<char>(objData.getSize(), 5);
                    hkString::memCpy(object, objData.begin(), objData.getSize());
                    reloc.applyLocalAndGlobal(object);
                    m_data->addAllocation(object);
                }

                if (exportName)
                {
                    m_data->addExport(exportName, object);
                }

                nameToObject.insert(objectName, object);
                handleInterObjectReferences(objectName, object, reloc, nameToObject, unresolvedReferences);

                if (hkString::strCmp(klass->getName(), "hkClass") == 0)
                {
                    hkClass * newClass = static_cast<hkClass *>(object);
                    newClasses.insert(newClass->getName(), newClass);
                }
                else if (xmlPackFileReader_IsPublicClassObject(klass->getName()))
                {
                    hkVariant & v = m_loadedObjects.expandOne();
                    v.m_class = klass;
                    v.m_object = object;
                    objToClassMap.insert(object, klass);

                    if (sectionId == 0 && m_tracker->m_topLevelObject == HK_NULL)
                    {
                        if ((topLevelObjectName == HK_NULL && fileVersion < 6)
                            || hkString::strCmp(topLevelObjectName, objectName) == 0)
                        {
                            m_tracker->setTopLevelObject(v.m_object, v.m_class->getName());
                        }
                    }
                }

                reloc.clear();
            }
            else if (start->m_name == "hksection")
            {
                char const * sectionName = start->getAttribute("name", "__data__");
#line 869
                HK_ASSERT(0x470b6e11, getContentsVersion() != HK_NULL);
                if (mayContainWrongMetadata(getContentsVersion()))
                {
                    patchParser.allowClassInstancesOnly(hkString::strCmp(sectionName, "__types__") == 0);
                }
                if (m_sectionTagToIndex.get(sectionName, &sectionId) != HK_SUCCESS)
                {
                    sectionId = m_knownSections.getSize();
                    char * sectionDup = hkString::strDup(sectionName);
                    m_data->addAllocation(sectionDup);
                    m_knownSections.pushBack(sectionDup);
                    m_sectionTagToIndex.insert(m_knownSections.back(), sectionId);
                }
            }
            else if (start->m_name == "hkpackfile")
            {
                char * contentsVersion = HK_NULL;
                readPackfileAttributes(start, fileVersion, &contentsVersion, &topLevelObjectName);
                setContentsVersion(contentsVersion);
                hkDeallocate<char>(contentsVersion);
                contentsVersion = HK_NULL;

                if (fileVersion >= 6)
                {
#line 891
                    HK_ASSERT2(0x5c4378fa, topLevelObjectName, "XML file version " << fileVersion << " must have 'toplevelobject' attribute.");
                }

                if (fileVersion >= 5)
                {
                    m_packfileClassRegistry->registerClass(&hkClassClass);
                    m_packfileClassRegistry->registerClass(&hkClassEnumClass);
                }
                else if (fileVersion >= 2)
                {
                    m_packfileClassRegistry->registerClass(&hkClassVersion2PaddedClass);
                }

                if (getContentsVersion() != HK_NULL)
                {
                    hkClassNameRegistry const * reg = getGlobalRegistryForPackfileVersion(getContentsVersion());
                    if (reg)
                    {
#line 907
                        HK_ASSERT2(0x470b6e07, classRegistryAutoDetected == false, "Duplicate <packfile> element found");
                        m_packfileClassRegistry->setNextRegistry(reg);
                        classRegistryAutoDetected = true;
                    }
                }

                sigCheck = xmlPackFileReader_containsCorrectSignatures(getContentsVersion());
            }
            else
            {
#line 919
                HK_WARN(0x5c4378f9, "Unhandled xml tag " << start->m_name);
                return HK_FAILURE;
            }
        }
        else if (hkXmlParser::EndElement * end = node->asEnd())
        {
            if (!(end->m_name == "hksection" || end->m_name == "hkpackfile"))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "end->name == \"hksection\" || end->name == \"hkpackfile\"" << "\n";
                ostr << "Mismatched xml end tag " << end->m_name;
#line 926
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x68293525, buf, __FILE_HAVOK__, __LINE__))
                {
                    __debugbreak();
                }
            }
        }
        else if (hkXmlParser::Characters * chars = node->asCharacters())
        {
            chars->canonicalize(HK_NULL);
            if (chars->m_text.getLength() > 0)
            {
                return HK_FAILURE;
            }
        }
        else
        {
#line 939
            HK_ERROR(0x5ef4e5a3, "Unhandled tag in XML");
        }
        delete node;
    }

    hkDeallocate<char>(topLevelObjectName);

    hkBool unresolvedLocals = false;
    for (hkStringMap<int>::Iterator it = unresolvedReferences.getIterator();
         unresolvedReferences.isValid(it);
         it = unresolvedReferences.getNext(it))
    {
        char const * key = unresolvedReferences.getKey(it);
        if (key[0] == '#')
        {
#line 953
            HK_WARN(0x52a902e9, "undefined reference to '" << key << "'");
            unresolvedLocals = true;
        }
        else if (key[0] == '@')
        {
            char * importName = hkString::strDup(key + 1);
            key = importName;
            m_data->addAllocation(importName);
            int head = unresolvedReferences.getValue(it);
            while (head != -1)
            {
                void ** loc = static_cast<void **>(m_tracker->m_pointers.getValue(head));
                m_data->addImport(key, loc);
                head = m_tracker->m_pointers.getNextIndex(head);
            }
        }
        else
        {
#line 972
            HK_ASSERT2(0xafdee3b9, 0, "Unrecognised symbol name '" << key << "'");
        }
    }

#line 975
    HK_ASSERT2(0x371105b7, unresolvedLocals == false, "File has unresolved references");

    m_tracker->fixAndTrackVariantAndHomogeneousClasses(m_loadedObjects, objToClassMap);

    for (hkStringMap<hkClass *>::Iterator it = newClasses.getIterator();
         newClasses.isValid(it);
         it = newClasses.getNext(it))
    {
        hkClass * klass = newClasses.getValue(it);
#line 985
        HK_ASSERT(0x675b72fe, klass);
        if (m_packfileClassRegistry->getClassByName(klass->getName()) == HK_NULL)
        {
            m_packfileClassRegistry->registerClass(klass);
        }
    }

    return HK_SUCCESS;
}

void * hkXmlPackfileReader::getContentsWithRegistry(char const * className, hkTypeInfoRegistry const * registry)
{
    if (registry)
    {
        warnIfNotUpToDate();
        getPackfileData();
    }
    else
    {
        if (getContentsVersion() == HK_NULL)
        {
            return HK_NULL;
        }
        hkClassNameRegistry const * reg = getGlobalRegistryForPackfileVersion(getContentsVersion());
        if (reg)
        {
            useClassesFromRegistry(*reg);
        }
        m_data->setPackfileClassNameRegistry(m_packfileClassRegistry);
    }
    return m_data->getContentsPointer(className, registry);
}

char const * hkXmlPackfileReader::getContentsClassName() const
{
    return m_tracker->getTopLevelClassName();
}

hkClassNameRegistry const * hkXmlPackfileReader::getClassNameRegistry() const
{
    if (m_packfileClassRegistry != HK_NULL)
    {
        return m_packfileClassRegistry;
    }

    hkClassNameRegistry const * registry = getGlobalRegistryForPackfileVersion(getContentsVersion());
    m_packfileClassRegistry = new hkChainedClassNameRegistry(HK_NULL);
    m_packfileClassRegistry->removeReference();

    hkXmlPackfileUpdateTracker * tracker = static_cast<hkXmlPackfileUpdateTracker *>(&getUpdateTracker());
    if (tracker->isDirty())
    {
        hkArray<hkVariant> & objects = m_loadedObjects;
        for (int i = 0; i < objects.getSize(); ++i)
        {
            hkClass const * klass = objects[i].m_class;
#line 1043
            HK_ASSERT(0x1775fdc0, klass);
            validateAndRegisterClasses(*m_packfileClassRegistry, klass);
            findAndRegisterHomogeneousClassesIn(*m_packfileClassRegistry, objects[i].m_object, *klass, 1);
        }
    }

    m_packfileClassRegistry->setNextRegistry(registry);
    return m_packfileClassRegistry;
}

void hkXmlPackfileReader::useClassesFromRegistry(hkClassNameRegistry const & registry) const
{
    hkRefPtr<hkChainedClassNameRegistry> packfileRegistry(static_cast<hkChainedClassNameRegistry *>(const_cast<hkClassNameRegistry *>(getClassNameRegistry())));
    hkArray<hkClass const *> classes;
    packfileRegistry->getClasses(classes);
    for (int i = 0; i < classes.getSize(); ++i)
    {
        hkClass const * klass = classes[i];
        hkClass const * registryClass = registry.getClassByName(klass->getName());
        if (registryClass)
        {
            if (registryClass != klass)
            {
#line 1069
                HK_ASSERT2(0x741cc3a5, klass->getSignature() == registryClass->getSignature(), "Signature mismatch " << klass->getName() << " (0x" << (void *)klass << ") - 0x" << (void *)klass->getSignature() << ", 0x" << (void *)registryClass->getSignature());
                packfileRegistry->registerClass(registryClass);
            }
        }
        else
        {
#line 1077
            HK_WARN(0x7bfbc4c0, "Class " << klass->getName() << " is not found in the provided registry.");
        }
    }
}

/* ---------- private code */
