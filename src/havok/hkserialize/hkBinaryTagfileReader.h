#pragma once
#ifndef __HKBINARYTAGFILEREADER_H__
#define __HKBINARYTAGFILEREADER_H__

/* ---------- headers */

#include "havok/hkserialize/hkTagfileReader.h"
#include "havok/hkserialize/hkDataObject.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkIArchive.h"
#include "havok/hkbase/hkStreamReader.h"

/* ---------- constants */

/* ---------- definitions */

class hkBinaryTagfileReader : public hkTagfileReader
{
public:
    hkBinaryTagfileReader();
    virtual hkDataObject load(hkStreamReader * stream, hkDataWorld & world);
};

class Reader
{
public:
    enum Tag
    {
        TAG_FILE_INFO = 1,
        TAG_METADATA = 2,
        TAG_OBJECT = 3,
        TAG_OBJECT_REMEMBER = 4,
        TAG_OBJECT_BACKREF = 5,
        TAG_OBJECT_NULL = 6
    };

    Reader(hkStreamReader * stream, hkDataWorld & world);
    ~Reader();
    hkDataObject readObjectTree();
    hkDataObject readObject(int tag = -1);
    void readBitfield(int count, hkLocalArray<hkUint8> & bout);
    void readBinaryValue(hkDataObject::Value value, hkDataClass::MemberInfo const & member);
    char const * readString();
    float readFloat();
    void _readArrayItems(hkDataArray & array, int count);
    hkResult readClass();
    template<typename T> T readInt();

private:
    hkIArchive m_archive;
    hkDataWorld & m_world;
    hkDataWorld * m_ownedWorld;
    hkArray<hkDataClassImpl *> m_classes;
    hkArray<char *> m_strings;
    hkArray<hkDataObjectImpl *> m_objects;
};

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

#endif // __HKBINARYTAGFILEREADER_H__

