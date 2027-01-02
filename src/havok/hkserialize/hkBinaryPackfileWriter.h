#pragma once
#ifndef __HKBINARYPACKFILEWRITER_H__
#define __HKBINARYPACKFILEWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkPackfileWriter.h"

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    static char const * const SECTION_TAG_CLASSNAMES;

    hkBinaryPackfileWriter();
    virtual ~hkBinaryPackfileWriter();
    virtual hkResult save(hkStreamWriter * writer, Options const & options);

private:
    struct SaveContext;
    void fillSectionTags(SaveContext & context);
    void writeClassName(SaveContext & context, hkClass const & klass, int sectionStart);
    void writeAllObjects(SaveContext & context);
    void doDeferredWrites(SaveContext & context, int startOffset);
};

#ifdef HK_BINARY_PACKFILE_WRITER_INTERNAL
#include "havok/hkserialize/hkPackfileSectionHeader.h"
#include "havok/hkserialize/hkPlatformObjectWriter.h"

namespace
{
    struct WriteLocation
    {
        int m_sectionIndex;
        int m_offset;
    };

    template<typename T>
    inline int getArraySizeInBytes(hkArray<T> const & a)
    {
        return a.getSize() * static_cast<int>(sizeof(T));
    }
}

struct hkBinaryPackfileWriter::SaveContext
{
    SaveContext(Options const & options)
        : m_options(options),
          m_objectWriter(options.m_layout),
          m_byteSwap(hkStructureLayout::HostLayoutRules.m_littleEndian != options.m_layout.getRules().m_littleEndian)
    {
    }

    Options const & m_options;
    hkArray<hkPackfileSectionHeader> m_sectionHeaders;
    hkArray<WriteLocation> m_writeLocations;
    hkStreamWriter * m_stream;
    hkPlatformObjectWriter m_objectWriter;
    hkStringMap<int> m_classNameOffsets;
    hkArray<hkRelocationInfo> m_relocations;
    hkBool m_byteSwap;
};
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBINARYPACKFILEWRITER_H__

