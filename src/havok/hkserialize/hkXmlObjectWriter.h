#pragma once
#ifndef __HKXMLOBJECTWRITER_H__
#define __HKXMLOBJECTWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamWriter.h"

class hkRelocationInfo;

class hkObjectWriter : public hkReferencedObject
{
public:
    hkObjectWriter();
    virtual ~hkObjectWriter();
    static void operator delete(void * ptr);

    virtual hkResult writeObject(hkStreamWriter * writer, void const * object, hkClass const & klass, hkRelocationInfo & relocations) = 0;
    virtual hkResult writeRaw(hkStreamWriter * writer, void const * data, int size) = 0;
};

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkPointerMap.h"

class hkXmlObjectWriter : public hkObjectWriter
{
public:
    struct NameFromAddress
    {
        virtual ~NameFromAddress();
        virtual int nameFromAddress(void const * address, char * buffer, int size) = 0;
    };

    struct SequentialNameFromAddress : public NameFromAddress
    {
        virtual int nameFromAddress(void const * address, char * buffer, int size);

        hkPointerMap<void const *, int, hkContainerHeapAllocator> m_names;
    };

    explicit hkXmlObjectWriter(NameFromAddress & names);
    virtual ~hkXmlObjectWriter();
    void beginElement(hkStreamWriter * writer, char const * name, char const * const * attributes, hkBool indent);
    void endElement(hkStreamWriter * writer, char const * name, hkBool indent);
    static hkResult base64write(hkStreamWriter * writer, void const * data, int size);
    virtual hkResult writeObjectWithElement(hkStreamWriter * writer, void const * object, hkClass const & klass, char const * name, char const * const * attributes);
    virtual hkResult writeObject(hkStreamWriter * writer, void const * object, hkClass const & klass, hkRelocationInfo & relocations);
    virtual hkResult writeRaw(hkStreamWriter * writer, void const * data, int size);
    void adjustIndent(int delta);
    int nameFromAddress(void const * address, char * buffer, int size)
    {
        return m_names.nameFromAddress(address, buffer, size);
    }

private:
    hkInplaceArray<char, 16> m_indent;
    NameFromAddress & m_names;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLOBJECTWRITER_H__

