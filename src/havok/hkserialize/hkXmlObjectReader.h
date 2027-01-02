#pragma once
#ifndef __HKXMLOBJECTREADER_H__
#define __HKXMLOBJECTREADER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkStringMap.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

class hkClass;
class hkRelocationInfo;
class hkStreamReader;
class hkXmlParser;

class hkObjectReader : public hkReferencedObject
{
public:
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    virtual int readObject(hkStreamReader * reader, void * buf, int bufLen, hkClass const & klass, hkRelocationInfo & reloc) = 0;
    virtual hkResult readRaw(hkStreamReader * reader, void * buf, int bufLen) = 0;
};

class hkXmlObjectReader : public hkObjectReader
{
public:
    hkXmlObjectReader(hkXmlParser * parser, hkStringMap<void *> * nameToObject);
    virtual ~hkXmlObjectReader();

    virtual int readObject(hkStreamReader * reader, void * buf, int bufLen, hkClass const & klass, hkRelocationInfo & reloc);
    hkResult readObject(hkStreamReader * reader, hkArray<char> & buf, hkClass const & klass, hkRelocationInfo & reloc);
    virtual hkResult readRaw(hkStreamReader * reader, void * buf, int bufLen);

    static hkResult base64read(hkStreamReader * sr, void * buf, int decodedLength);

protected:
    hkXmlParser * m_parser;
    hkStringMap<void *> * m_nameToObject;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLOBJECTREADER_H__
