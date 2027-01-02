#pragma once
#ifndef __HKXMLPACKFILEWRITER_H__
#define __HKXMLPACKFILEWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkPackfileWriter.h"

class hkXmlPackfileWriter : public hkPackfileWriter
{
public:
    hkXmlPackfileWriter();
    virtual hkResult save(hkStreamWriter * writer, Options const & options);
};

#ifdef HK_XML_PACKFILE_WRITER_INTERNAL
#include "havok/hkserialize/hkXmlObjectWriter.h"

namespace
{
    struct PackfileNameFromAddress : public hkXmlObjectWriter::NameFromAddress
    {
        PackfileNameFromAddress(
            hkPointerMap<void const *, int> const & knownObjects,
            hkPointerMap<void const *, void const *> const & replacements,
            hkPointerMap<void const *, char const *> const & imports)
            : m_knownObjects(knownObjects),
              m_replacements(replacements),
              m_imports(imports)
        {
        }

        void ignore(void const * p)
        {
            m_names.insert(p, 0);
        }

        virtual int nameFromAddress(void const * addr, char * buf, int bufSize);

        hkPointerMap<void const *, int> const & m_knownObjects;
        hkPointerMap<void const *, void const *> const & m_replacements;
        hkPointerMap<void const *, char const *> const & m_imports;
        hkPointerMap<void const *, int> m_names;
    };
}
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLPACKFILEWRITER_H__
