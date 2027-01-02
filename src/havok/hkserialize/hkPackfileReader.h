#pragma once
#ifndef __HKPACKFILEREADER_H__
#define __HKPACKFILEREADER_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamReader;
class hkTypeInfoRegistry;
class hkObjectUpdateTracker;
class hkPackfileData;

class hkPackfileReader : public hkReferencedObject
{
public:
    enum FormatType
    {
        FORMAT_ERROR,
        FORMAT_UNKNOWN,
        FORMAT_BINARY,
        FORMAT_XML
    };

    hkPackfileReader();
    virtual ~hkPackfileReader();
    static void * operator new(unsigned int nbytes)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkReferencedObject * b = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return b;
    }
    static void operator delete(void * p);

    virtual hkResult loadEntireFile(hkStreamReader * stream) = 0;
    virtual void * getContentsWithRegistry(char const * className, hkTypeInfoRegistry const * registry) = 0;
    virtual void * getContents(char const * className);
    virtual char const * getContentsClassName() const = 0;
    virtual hkArray<hkVariant> & getLoadedObjects() const = 0;
    virtual hkVariant getTopLevelObject() const = 0;
    virtual hkObjectUpdateTracker & getUpdateTracker() const = 0;
    virtual char const * getContentsVersion() const;
    virtual void setContentsVersion(char const * version);
    virtual hkPackfileData * getPackfileData() const = 0;

    static void updateMetaDataInplace(hkClass * klass, int classVersion, char const * version, hkPointerMap<hkClass const *, int> & classesDone);
    static hkEnum<FormatType, int> detectFormat(hkStreamReader * stream);
    int isVersionUpToDate() const;
    void warnIfNotUpToDate() const;

protected:
    hkPointerMap<hkClass const *, int> m_classesDone;
    char * m_contentsVersion;
};

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

#endif // __HKPACKFILEREADER_H__
