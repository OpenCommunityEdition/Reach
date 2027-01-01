#define HK_LIBRARY_BUILD

#include "havok/hkserialize/hkPackfileWriter.h"
#include "havok/hkbase/hkOffsetOnlyStreamWriter.h"
#include "havok/hkbase/hkVtableClassRegistry.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkPlatformObjectWriter.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\hkPackfileWriter.cpp"

hkPackfileWriter::hkPackfileWriter()
    : m_contentsIndex(INDEX_IGNORE), m_contentsClassIndex(INDEX_IGNORE), m_numObjects(0), m_numClasses(0)
{
    m_knownObjects.insert(&hkClassEnumClass, INDEX_IGNORE);
    m_knownObjects.insert(&hkClassMemberClass, INDEX_IGNORE);
    m_knownObjects.insert(&hkClassClass, INDEX_IGNORE);
}

hkPackfileWriter::~hkPackfileWriter()
{
    for (int i = 0; i < m_sectionTags.getSize(); ++i)
        hkDeallocate(m_sectionTags[i]);
}

void hkPackfileWriter::setContentsWithRegistry(void const * object, hkClass const & klass,
    hkVtableClassRegistry const * registry, AddObjectListener * listener)
{
#line 54
    HK_ASSERT2(0xb7b45a9d, m_pendingWrites.getSize() == 0, "You can't reuse hkPackfileWriters. Please make a new one for each setContents call.");
    hkVtableClassRegistry const * vtableReg = registry ? registry : hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry();
#line 57
    HK_ASSERT(0x3d392f50, vtableReg);
    hkClass const * actualClass = klass.hasVtable() ? vtableReg->getClassFromVirtualInstance(object) : &klass;
    HK_ASSERT(0x149cff9c, actualClass);
    addObject(object, *actualClass, registry, listener, SECTION_TAG_DATA);
    m_contentsIndex = m_knownObjects.getWithDefault(object, INDEX_IGNORE);
    m_contentsClassIndex = m_knownObjects.getWithDefault(actualClass, INDEX_IGNORE);
}

void hkPackfileWriter::setContents(void const * object, hkClass const & klass, AddObjectListener * listener)
{
    setContentsWithRegistry(object, klass, hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry(), listener);
}

void hkPackfileWriter::addImport(void const * object, char const * name)
{
    int index = m_knownObjects.getWithDefault(object, INDEX_IGNORE);
    if (index >= 0)
        m_pendingWrites[index].m_sectionIndex = INDEX_IMPORT;
    m_knownObjects.insert(object, INDEX_IMPORT);
    m_imports.insert(object, name);
}

void hkPackfileWriter::addExport(void const * object, char const * name)
{
#line 86
    HK_ASSERT2(0x676c83ae, m_knownObjects.getWithDefault( object, INDEX_ERROR) != INDEX_ERROR, "Cannot export an unknown object");
    m_exports.insert(object, name);
}

unsigned int hkPackfileWriter::sectionTagToIndex(char const * tag)
{
    int index;
    if (m_sectionIndices.get(tag, &index) != HK_SUCCESS)
    {
        char * newTag = hkString::strDup(tag);
        index = m_sectionTags.getSize();
        m_sectionIndices.insert(newTag, index);
        m_sectionTags.pushBack(newTag);
    }
    return index;
}

unsigned int hkPackfileWriter::findSectionFor(void const * object, hkClass const & klass, char const * defaultSection)
{
    hkUint32 sectionIndex = m_sectionForPointer.getWithDefault(object, hkUint32(-1));
    if (sectionIndex == hkUint32(-1))
    {
        hkClass const * current = &klass;
        for (;;)
        {
            sectionIndex = m_sectionForClass.getWithDefault(current->getName(), hkUint32(-1));
            if (sectionIndex == hkUint32(-1))
            {
                current = current->getParent();
                if (!current)
                {
                    sectionIndex = sectionTagToIndex(defaultSection);
                    break;
                }
            }
            else
                break;
        }
    }
#line 128
    HK_ASSERT2(0x48ba6115, sectionIndex != hkUint32(-1), "Could not find section for requested pointer.");
    return sectionIndex;
}

void hkPackfileWriter::addPendingWrite(void const * object, hkClass const & klass, void const * originalObject,
    hkClass const & originalClass, char const * section)
{
    PendingWrite pending;
    pending.m_object = object;
    pending.m_class = &klass;
    pending.m_originalObject = originalObject;
    pending.m_originalClass = &originalClass;
    pending.m_sectionIndex = findSectionFor(originalObject, originalClass, section);
    pending.m_offset = -1;
    m_pendingWrites.pushBack(pending);
    m_numClasses += &klass == &hkClassClass;
    m_numObjects += &klass != &hkClassClass;
}

int hkPackfileWriter::notDuplicateMetaData(void const * pointer, hkClass const * klass)
{
    if (hkString::strCmp(klass->getName(), "hkClass") == 0)
    {
        hkClass const * thisOne = static_cast<hkClass const *>(pointer);
        if (hkClass const * previous = m_knownClasses.getWithDefault(thisOne->getName(), HK_NULL))
        {
#line 174
            HK_ASSERT(0xe1493f15, thisOne != previous);
            HK_ASSERT(0x4d7ecdcd, m_knownObjects.hasKey(previous));
            if (thisOne->getSignature() != previous->getSignature())
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "Conflicting metadata found for class " << thisOne->getName()
                     << ". Perhaps you have called setContents on data which has not been updated to the current version.";
#line 179
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x2518721c, buf, __FILE_HAVOK__, __LINE__))
                    __debugbreak();
            }
            m_knownObjects.insert(pointer, m_knownObjects.getWithDefault(previous, INDEX_IGNORE));
            m_replacements.insert(pointer, previous);
            return 0;
        }
        else
        {
            m_knownClasses.insert(thisOne->getName(), thisOne);
            return 1;
        }
    }
    else if (hkString::strCmp(klass->getName(), "hkClassEnum") == 0)
    {
        hkClassEnum const * thisOne = static_cast<hkClassEnum const *>(pointer);
        if (hkClassEnum const * previous = m_knownEnums.getWithDefault(thisOne->getName(), HK_NULL))
        {
#line 196
            HK_ASSERT(0x0675fe40, thisOne != previous);
#line 199
            HK_ASSERT2(0x0675fe41, thisOne->getSignature() == previous->getSignature(), "\nEnum " << thisOne->getName() << " signatures check failed (0x" << reinterpret_cast<void *>(thisOne->getSignature()) << " != 0x" << reinterpret_cast<void *>(previous->getSignature()) << "). Make sure the enum name is unique. The enum first items are '" << thisOne->getName() << "::" << thisOne->getItem(0).getName() << "' and '" << previous->getName() << "::" << previous->getItem(0).getName() << "'.");
            HK_ASSERT(0x0675fe42, m_knownObjects.hasKey(previous));
            m_knownObjects.insert(pointer, m_knownObjects.getWithDefault(previous, INDEX_IGNORE));
            m_replacements.insert(pointer, previous);
            return 0;
        }
        else
        {
            m_knownEnums.insert(thisOne->getName(), thisOne);
            return 1;
        }
    }
    return 1;
}

hkClass const * getExactClass(void const * object, hkClass const & klass, hkVtableClassRegistry const * registry)
{
    if (klass.hasVtable())
        return registry ? registry->getClassFromVirtualInstance(object) : HK_NULL;
    return &klass;
}

void chasePointers(void const * object, hkClass const & klass, hkRelocationInfo & relocations)
{
    hkStructureLayout layout;
    hkPlatformObjectWriter writer(layout);
    hkOffsetOnlyStreamWriter stream;
    writer.writeObject(&stream, object, klass, relocations);
}

void hkPackfileWriter::addObject(void const * pointerIn, hkClass const & klassIn,
    hkVtableClassRegistry const * registry, AddObjectListener * listener, char const * section)
{
#line 216
    HK_ASSERT(0x45364543, pointerIn);
    HK_ASSERT(0x45364544, &klassIn);

    if (m_knownObjects.hasKey(pointerIn) == false)
    {
        hkClass const * actualClass = getExactClass(pointerIn, klassIn, registry);
        if (actualClass)
        {
            void const * pointer = pointerIn;
            hkClass const * klass = actualClass;
            if (listener)
                listener->addObjectCallback(pointer, klass);

            if (pointer)
            {
#line 234
                HK_ASSERT2(0x6087f47e, klass != HK_NULL, "Trying to add an object with no class in packfile writer.");
                if (notDuplicateMetaData(pointer, klass) &&
                    (pointerIn == pointer || m_knownObjects.hasKey(pointer) == false))
                {
                    m_knownObjects.insert(pointerIn, m_pendingWrites.getSize());
                    if (pointer != pointerIn)
                    {
                        m_knownObjects.insert(pointer, m_pendingWrites.getSize());
                        m_replacements.insert(pointer, pointerIn);
                    }
                    addPendingWrite(pointer, *klass, pointerIn, klassIn, section);
                    hkRelocationInfo relocations;
                    chasePointers(pointer, *klass, relocations);
                    for (int i = 0; i < relocations.m_global.getSize(); ++i)
                    {
                        void const * child = relocations.m_global[i].m_toAddress;
                        hkClass const * childClass = relocations.m_global[i].m_toClass;
                        if (childClass && child)
                        {
                            if (relocations.m_global[i].m_related && !m_sectionForPointer.hasKey(child))
                                m_sectionForPointer.insert(child, m_sectionForPointer.getWithDefault(pointer, sectionTagToIndex(section)));
                            addObject(child, *childClass, registry, listener, section);
                            if (pointer != child)
                            {
                                int index = m_knownObjects.getWithDefault(child, INDEX_IGNORE);
                                if (index != INDEX_IGNORE)
                                    m_references.insert(pointer, index);
                            }
                        }
                    }
                    addObject(klass, hkClassClass, registry, listener, SECTION_TAG_TYPES);
                }
            }
            else
            {
                m_knownObjects.insert(pointerIn, INDEX_IGNORE);
            }
        }
        else
        {
#line 290
            HK_WARN(0xabbaabba, "Found an un-registered class derived from " << klassIn.getName() << ". Derived class will not be serialized unless added to class registry.\n" << "All saved pointers to this object will be set to NULL.\n" << "Saved file will not generate warnings (or asserts) on load but NULL pointers may cause runtime crashes.");
            m_knownObjects.insert(pointerIn, INDEX_IGNORE);
            hkVariant skipped = { const_cast<void *>(pointerIn), &klassIn };
            m_skippedObjects.pushBack(skipped);
        }
    }
}

void hkPackfileWriter::addSection(char const * tag)
{
    sectionTagToIndex(tag);
}

void hkPackfileWriter::setSectionForPointer(void const * pointer, char const * tag)
{
    m_sectionForPointer.insert(pointer, sectionTagToIndex(tag));
}

void hkPackfileWriter::setSectionForClass(hkClass const & klass, char const * tag)
{
    m_sectionForClass.insert(klass.getName(), sectionTagToIndex(tag));
}

void hkPackfileWriter::getCurrentVersion(char * buffer, int size)
{
    hkString::snprintf(buffer, size, "Havok-%i.%i.%i-%s", 7, 0, 0, "r1");
}
