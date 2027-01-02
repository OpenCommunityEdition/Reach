#include "havok/hkserialize/hkPackfileSectionHeader.h"
#include "havok/hkbase/hkError.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\Binary\\hkPackfileSectionHeader.cpp"

namespace
{
    template <typename T>
    T extractAndAdvance(void * base, int & off)
    {
        T * p = reinterpret_cast<T *>(static_cast<char *>(base) + off);
        off += sizeof(T);
        return *p;
    }
}

namespace
{
    char * extractAndAdvanceString(void * p, int & off)
    {
        // asserts at lines 23, 24
        HK_ASSERT(0x4dd0156a, (hkUlong(p)&3) == 0);
        HK_ASSERT(0x7984746d, (off&3) == 0);
        char * s = static_cast<char *>(p) + off;
        int i;
        for (i = 0; s[i] != 0; ++i)
        {
        }
        for (++i; (i & 3) != 0; ++i)
        {
        }
        off += i;
        return s;
    }
}
void hkPackfileSectionHeader::getExports(void * sectionBegin, hkArray<hkResource::Export> & exports)
{
    void * data = hkAddByteOffset(sectionBegin, m_exportsOffset);
    int pos = 0;
    while (pos < getExportsSize())
    {
        int off = extractAndAdvance<int>(data, pos);
        if (off == -1) break;
        HK_ASSERT(0x4208950c, unsigned(off) < unsigned(getDataSize()));
        char * name = extractAndAdvanceString(data, pos);
        hkResource::Export & e = exports.expandOne();
        e.m_name = name;
        e.m_data = hkAddByteOffset(sectionBegin, off);
    }
}


void hkPackfileSectionHeader::getImports(void * sectionBegin, hkArray<hkResource::Import> & imports)
{
    void * data = hkAddByteOffset(sectionBegin, m_importsOffset);
    int pos = 0;
    while (pos < getImportsSize())
    {
        int off = extractAndAdvance<int>(data, pos);
        if (off == -1)
            break;
        HK_ASSERT(0x3b2e4f83, unsigned(off) < unsigned(getDataSize()));
        HK_ASSERT(0xd207ae6b, (off & (sizeof(void*)-1)) == 0);
        char * name = extractAndAdvanceString(data, pos);
        hkResource::Import & imp = imports.expandOne();
        imp.m_name = name;
        imp.location = static_cast<void **>(hkAddByteOffset(sectionBegin, off));
    }
}
