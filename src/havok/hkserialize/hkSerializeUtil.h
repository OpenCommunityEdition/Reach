#pragma once
#ifndef __HKSERIALIZEUTIL_H__
#define __HKSERIALIZEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkserialize/hkPackfileWriter.h"

class hkResource;
class hkObjectResource;
class hkClass;
class hkDataObject;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader;
class hkStreamWriter;

namespace hkSerializeUtil
{
    struct ErrorDetails
    {
        enum ErrorID
        {
            ERRORID_NONE = 0,
            ERRORID_READ_FAILED,
            ERRORID_UNSUPPORTED_FORMAT,
            ERRORID_PACKFILE_PLATFORM,
            ERRORID_VERSIONING_FAILED,
            ERRORID_NONHEAP_OBJECT,
            ERRORID_MAX_ID
        };

        ErrorDetails() : m_id(ERRORID_NONE)
        {
        }

        hkEnum<ErrorID, int> m_id;
        hkStringPtr m_defaultMessage;
    };

    hkResource * load(hkStreamReader * stream);
    hkResource * load(char const * filename);
    hkResource * load(void const * buf, int buflen);
    hkResource * loadWithDetails(hkStreamReader * reader, ErrorDetails & details, hkClassNameRegistry const * registry);

    hkObjectResource * loadOnHeap(hkStreamReader * stream);
    hkObjectResource * loadOnHeap(char const * filename);
    hkObjectResource * loadOnHeap(void const * buf, int buflen);
    hkObjectResource * loadOnHeapWithDetails(hkStreamReader * stream, ErrorDetails & details, hkClassNameRegistry const * classReg, hkTypeInfoRegistry const * typeReg);

    hkResult savePackfile(void const * object, hkClass const & klass, hkStreamWriter * writer, hkPackfileWriter::Options const & options, int binary = true, hkPackfileWriter::AddObjectListener * userListener = HK_NULL);
    hkResult saveTagfile(void const * object, hkClass const & klass, hkStreamWriter * writer, int binary = true, hkPackfileWriter::AddObjectListener * userListener = HK_NULL);
    hkResult saveTagfile(hkDataObject const & object, hkStreamWriter * writer, int binary = true);
}

#ifdef HK_SERIALIZE_UTIL_INTERNAL
#include "havok/hkserialize/hkDataObjectNative.h"
#include "havok/hkserialize/hkTagfileWriter.h"

class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener
{
public:
    ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener * listener, hkDataWorldNative & world);
    virtual hkDataObject addDataObjectCallback(hkDataObject const & obj);

private:
    hkDataObject wrapObject(void * obj, hkClass const & klass) const;

    hkPackfileWriter::AddObjectListener * m_listener;
    hkDataWorldNative & m_world;
};
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSERIALIZEUTIL_H__
