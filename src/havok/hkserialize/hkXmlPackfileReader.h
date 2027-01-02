#pragma once
#ifndef __HKXMLPACKFILEREADER_H__
#define __HKXMLPACKFILEREADER_H__

/* ---------- headers */

#include "havok/hkserialize/hkPackfileReader.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkStringMap.h"

/* ---------- constants */

/* ---------- definitions */

class hkChainedClassNameRegistry;
class hkXmlPackfileUpdateTracker;

class hkXmlPackfileReader : public hkPackfileReader
{
public:
    hkXmlPackfileReader();
    virtual ~hkXmlPackfileReader();

    virtual hkResult loadEntireFile(hkStreamReader * stream);
    virtual hkResult loadEntireFileWithRegistry(hkStreamReader * stream, hkClassNameRegistry const * reg);
    virtual void * getContentsWithRegistry(char const * className, hkTypeInfoRegistry const * registry);
    virtual char const * getContentsClassName() const;
    virtual hkPackfileData * getPackfileData() const;
    virtual hkArray<hkVariant> & getLoadedObjects() const;
    virtual hkVariant getTopLevelObject() const;
    virtual hkObjectUpdateTracker & getUpdateTracker() const;

protected:
    class AllocatedData;

    AllocatedData * m_data;
    hkArray<char *> m_knownSections;
    hkStringMap<int> m_sectionTagToIndex;
    mutable hkArray<hkVariant> m_loadedObjects;
    hkXmlPackfileUpdateTracker * m_tracker;
    mutable hkRefPtr<hkChainedClassNameRegistry> m_packfileClassRegistry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLPACKFILEREADER_H__
