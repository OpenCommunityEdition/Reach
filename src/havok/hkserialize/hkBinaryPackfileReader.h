#pragma once
#ifndef __HKBINARYPACKFILEREADER_H__
#define __HKBINARYPACKFILEREADER_H__

/* ---------- headers */

#include "havok/hkserialize/hkPackfileReader.h"
#include "havok/hkserialize/hkPackfileData.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkRefPtr.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamReader;
class hkPackfileHeader;
class hkPackfileSectionHeader;
class hkTypeInfoRegistry;
class hkClassNameRegistry;
class hkChainedClassNameRegistry;
class hkPackfileObjectUpdateTracker;
typedef hkPackfileObjectUpdateTracker hkBinaryPackfileUpdateTracker;

class hkBinaryPackfileReader : public hkPackfileReader
{
public:
    hkBinaryPackfileReader();
    virtual ~hkBinaryPackfileReader();

    virtual hkResult loadEntireFile(hkStreamReader * reader);
    virtual hkResult loadEntireFileInplace(void * data, int dataSize);
    virtual void * getContentsWithRegistry(char const * className, hkTypeInfoRegistry const * finish);
    virtual char const * getContentsClassName() const;
    virtual hkPackfileData * getPackfileData() const;
    virtual hkArray<hkVariant> & getLoadedObjects() const;
    virtual hkVariant getTopLevelObject() const;
    virtual hkObjectUpdateTracker & getUpdateTracker() const;

    hkResult loadFileHeader(hkStreamReader * reader, hkPackfileHeader * dst = HK_NULL);
    hkPackfileHeader const & getFileHeader() const;
    int getNumSections() const;
    hkResult loadSectionHeadersNoSeek(hkStreamReader * reader, hkPackfileSectionHeader * dst = HK_NULL);
    hkPackfileSectionHeader & getSectionHeader(int idx) const;
    hkResult loadSection(hkStreamReader * reader, int sectionIndex, void * buf = HK_NULL);
    hkResult unloadSection(int sectionIndex);
    hkResult fixupGlobalReferences();
    hkResult finishLoadedObjects(hkTypeInfoRegistry const & finish);
    hkResult loadSectionNoSeek(hkStreamReader * reader, int sectionIndex, void * buf = HK_NULL);

protected:
    hkClassNameRegistry const * getClassNameRegistry() const;
    typedef char const * SectionTag;

    virtual int getSectionIndex(SectionTag sectionTag) const;
    virtual void * getSectionDataByIndex(int sectionIndex, int offset = 0) const;

    void * getOriginalContents() const;
    char const * getOriginalContentsClassName() const;

    struct PackfileObject
    {
        void * object;
        int section;
        int offset;
    };

    void findClassLocations(hkArray<PackfileObject> & objectsOut) const;
    void useClassesFromRegistry(hkClassNameRegistry const & registry) const;

private:
    class BinaryPackfileData : public hkPackfileData
    {
    public:
        BinaryPackfileData() {}
        void freeSection(void * p);
        void untrackAndDestructObject(void * o);
    };

    BinaryPackfileData * m_packfileData;
    hkPackfileHeader * m_header;
    hkPackfileSectionHeader * m_sections;
    hkInplaceArray<void *, 16> m_sectionData;
    int m_streamOffset;
    mutable hkArray<hkVariant> * m_loadedObjects;
    mutable hkBinaryPackfileUpdateTracker * m_tracker;
    mutable hkRefPtr<hkChainedClassNameRegistry> m_packfileClassRegistry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBINARYPACKFILEREADER_H__

