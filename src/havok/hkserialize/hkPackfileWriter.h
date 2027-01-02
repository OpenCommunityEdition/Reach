#pragma once
#ifndef __HKPACKFILEWRITER_H__
#define __HKPACKFILEWRITER_H__

/* ---------- headers */

/* ---------- constants */

#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkserialize/hkSerializeMultiMap.h"
#include "havok/hkbase/hkClassMemberClass.h"

/* ---------- definitions */

class hkVtableClassRegistry;

template<> struct hkIsPodType<hkVariant> : hkTraitBool<true> {};
template<> struct hkIsPodType<hkSerializeMultiMap<void const *, int>::Value> : hkTraitBool<true> {};

class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(void const * & object, hkClass const * & klass) = 0;
    };

    static char const * SECTION_TAG_DATA;
    static char const * SECTION_TAG_TYPES;

    hkPackfileWriter();
    virtual ~hkPackfileWriter();
    static void * operator new(unsigned int nbytes)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkReferencedObject * b = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return b;
    }
    static void operator delete(void * p)
    {
        hkReferencedObject * b = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
    }
    virtual void setContentsWithRegistry(void const * object, hkClass const & klass,
        hkVtableClassRegistry const * registry, AddObjectListener * listener);
    virtual void setContents(void const * object, hkClass const & klass, AddObjectListener * listener);
    virtual void addImport(void const * object, char const * name);
    virtual void addExport(void const * object, char const * name);
    struct Options;
    virtual hkResult save(hkStreamWriter * writer, Options const & options) = 0;
    virtual void addSection(char const * tag);
    virtual void setSectionForPointer(void const * pointer, char const * tag);
    virtual void setSectionForClass(hkClass const & klass, char const * tag);
    static void getCurrentVersion(char * buffer, int size);

protected:
    typedef unsigned int hkUint32;
    enum { INDEX_IGNORE = -1, INDEX_IMPORT = -2, INDEX_ERROR = -3 };

public:
    struct PendingWrite
    {
        void const * m_object;
        union
        {
            hkClass const * m_class;
            hkClass const * m_klass;
        };
        void const * m_originalObject;
        hkClass const * m_originalClass;
        int m_sectionIndex;
        int m_offset;
    };

protected:
    unsigned int sectionTagToIndex(char const * tag);
    unsigned int findSectionFor(void const * object, hkClass const & klass, char const * defaultSection);
    void addPendingWrite(void const * object, hkClass const & klass, void const * originalObject,
        hkClass const & originalClass, char const * section);
    int notDuplicateMetaData(void const * pointer, hkClass const * klass);
    void addObject(void const * pointerIn, hkClass const & klassIn, hkVtableClassRegistry const * registry,
        AddObjectListener * listener, char const * section);

    hkArray<PendingWrite> m_pendingWrites;
    hkPointerMap<void const *, int> m_knownObjects;
    hkPointerMap<void const *, char const *> m_imports;
    hkPointerMap<void const *, char const *> m_exports;
    hkStringMap<hkClass const *> m_knownClasses;
    hkStringMap<hkClassEnum const *> m_knownEnums;
    hkPointerMap<void const *, void const *> m_replacements;
    hkArray<char *> m_sectionTags;
    hkStringMap<int> m_sectionIndices;
    hkArray<hkVariant> m_skippedObjects;
    int m_contentsIndex;
    union
    {
        int m_contentsClassIndex;
        int m_contentsClassPWIndex;
    };
    int m_numObjects;
    int m_numClasses;
    hkPointerMap<void const *, unsigned int> m_sectionForPointer;
    hkStringMap<unsigned int> m_sectionForClass;
    hkSerializeMultiMap<void const *, int> m_references;
};

#include "havok/hkserialize/hkStructureLayout.h"

struct hkPackfileWriter::Options
{
    Options()
        : m_userTag(0),
          m_writeMetaInfo(true),
          m_contentsVersion(HK_NULL)
    {
    }

    unsigned int m_userTag;
    hkStructureLayout m_layout;
    hkBool m_writeMetaInfo;
    char const * m_contentsVersion;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPACKFILEWRITER_H__

