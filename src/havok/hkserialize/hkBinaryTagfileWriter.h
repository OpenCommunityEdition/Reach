#pragma once
#ifndef __HKBINARYTAGFILEWRITER_H__
#define __HKBINARYTAGFILEWRITER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkserialize/hkDataObject.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkbase/hkStringMap.h"

class hkStreamWriter;

/* ---------- constants */

/* ---------- definitions */

class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObject(hkDataObject const & obj) = 0;
    };

    virtual hkResult save(hkDataObject const & obj, hkStreamWriter * stream, AddDataObjectListener * listener) = 0;
};

class hkBinaryTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const & obj, hkStreamWriter * stream, AddDataObjectListener * listener);
};

class Writer
{
public:
    struct HandleOps
    {
        static void invalidate(hkDataObject::Handle & h) { h.p0 = HK_NULL; }
        static int isValid(hkDataObject::Handle & h) { return h.p0 != HK_NULL; }
        static unsigned int hash(hkDataObject::Handle const & h, unsigned int mod)
        {
            return ((reinterpret_cast<unsigned int>(h.p0) >> 4) * 0x9e3779b1) & mod;
        }
        static int equal(hkDataObject::Handle const & a, hkDataObject::Handle const & b)
        {
            return a.p0 == b.p0 && a.p1 == b.p1;
        }
    };

    struct ObjectDetails
    {
        int wasWritten;
        int index;
        int offset;
        int refCount;
        hkDataObject::Handle handle;
    };

    class __declspec(align(16)) MemberWriteFlags
    {
    public:
        MemberWriteFlags(int n);
        int getNumBytes() const;
        void toBytes(hkUint8 * dst);
        void fromBytes(hkUint8 const * src, int n);
        hkUint8 & memberInteresting(int i);

    private:
        hkArray<hkUint8, hkContainerTempAllocator> m_flags;
    };

    class ListenerCache
    {
    public:
        ListenerCache(hkTagfileWriter::AddDataObjectListener * listener);
        ~ListenerCache();
        hkDataObject getCachedDataObject(hkDataObject const & obj);
        hkDataObject callListenerAndCache(hkDataObject const & obj);

    private:
        hkTagfileWriter::AddDataObjectListener * m_listener;
        hkMap<hkDataObject::Handle, int, HandleOps> m_index;
        hkArray<hkDataObject *, hkContainerTempAllocator> m_objects;
    };

    Writer(hkStreamWriter * stream, hkTagfileWriter::AddDataObjectListener * listener);
    hkResult writeObjectTree(hkDataObject const & root);
    void scanObject(hkDataObject const & input, int isStruct);
    int writeClass(hkDataClass const & klass);
    void writeInt(__int64 value);
    void writeString(char const * s);
    void writeObject(hkDataObject const & input);
    void writeBinaryValue(hkDataObject::Value const & value, hkDataClass::MemberInfo const & mi);
    void writeFloat(float value);
    void writeFloatArray(float const * values, int n);
    void _writeArrayItems(hkDataArray const & array, int count);
    void writeHeader();
    template<typename T> int worthWriting(T const & value);

private:
    hkOArchive m_archive;
    hkStringMap<int> m_strings;
    hkStringMap<int> m_classes;
    int m_numWritten;
    hkMap<hkDataObject::Handle, int, HandleOps> m_detailIndexFromObject;
    hkArray<hkUint8, hkContainerTempAllocator> m_bytes;
    hkArray<ObjectDetails, hkContainerTempAllocator> m_details;
    ListenerCache m_cache;
};

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

#endif // __HKBINARYTAGFILEWRITER_H__

