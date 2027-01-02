#pragma once
#ifndef __HKPACKFILESECTIONHEADER_H__
#define __HKPACKFILESECTIONHEADER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkserialize/hkResource.h"
#ifdef HK_LIBRARY_BUILD
#include "havok/hkbase/hkString.h"
#endif



class hkPackfileSectionHeader
{
public:
    static hkClass const & staticClass();

#ifdef HK_LIBRARY_BUILD
    hkPackfileSectionHeader()
    {
        hkString::memSet(this, 0, sizeof(this));
    }
#endif

    int getDataSize() const { return m_localFixupsOffset; }
    int getLocalSize() const { return m_globalFixupsOffset - m_localFixupsOffset; }
    int getGlobalSize() const { return m_virtualFixupsOffset - m_globalFixupsOffset; }
    int getFinishSize() const { return m_exportsOffset - m_virtualFixupsOffset; }
    int getExportsSize() const { return m_importsOffset - m_exportsOffset; }
    int getImportsSize() const { return m_endOffset - m_importsOffset; }

    void getExports(void * sectionBegin, hkArray<hkResource::Export> & exports);
    void getImports(void * sectionBegin, hkArray<hkResource::Import> & imports);

    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPACKFILESECTIONHEADER_H__

