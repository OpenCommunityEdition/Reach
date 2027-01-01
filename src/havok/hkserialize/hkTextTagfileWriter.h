#pragma once
#ifndef __HKTEXTTAGFILEWRITER_H__
#define __HKTEXTTAGFILEWRITER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkserialize/hkDataObject.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkOStream.h"
#include "havok/hkbase/hkStringBuf.h"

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

class hkTextTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const & obj, hkStreamWriter * stream, AddDataObjectListener * listener);
};

class Context
{
public:
    struct HandleOps
    {
        static void invalidate(hkDataObject::Handle & h) { h.p0 = reinterpret_cast<void const *>(-1); }
        static int isValid(hkDataObject::Handle & h) { return h.p0 != reinterpret_cast<void const *>(-1); }
        static unsigned int hash(hkDataObject::Handle const & h, unsigned int mod)
        {
            return ((reinterpret_cast<unsigned int>(h.p0) >> 4) * 0x9e3779b1) & mod;
        }
        static int equal(hkDataObject::Handle const & a, hkDataObject::Handle const & b)
        {
            return a.p0 == b.p0 && a.p1 == b.p1;
        }
    };

    struct Details
    {
        int refCount;
        int wasWritten;
        void clear();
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
        hkArray<hkDataObject *, hkContainerHeapAllocator> m_objects;
    };

    Context(hkStreamWriter * stream, hkTagfileWriter::AddDataObjectListener * listener);
    void scanObject(hkDataObject const & input);
    int isFirstTimeSeeing(hkDataObject const & obj);
    void scanObjectMembers(hkDataObject const & obj);
    void writeObject(hkDataObject const & input);
    char const * getIndent() const;
    int getObjectIndex(hkDataObject const & obj) const;
    void writeObjectMembers(hkDataObject const & obj);
    void pushIndent();
    void popIndent();
    template<typename T> void writeValue(T const & value);
    void writeArray(hkDataArray const & array);

private:
    int m_indentWidth;
    hkArray<char> m_indent;
    hkArray<Details> m_details;
    hkMap<hkDataObject::Handle, int, HandleOps> m_indices;
    hkStreamWriter * m_stream;
    hkArray<char> m_buffer;
    hkOstream m_out;
    ListenerCache m_cache;
};

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

#endif // __HKTEXTTAGFILEWRITER_H__

