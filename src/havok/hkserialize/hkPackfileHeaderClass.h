#pragma once
#ifndef __HKPACKFILEHEADERCLASS_H__
#define __HKPACKFILEHEADERCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"



class hkPackfileHeader
{
public:
    static hkClass const & staticClass();

    hkPackfileHeader();
    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex;
    int m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex;
    int m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_pad[2];
};

#ifdef HK_LIBRARY_BUILD
#include "havok/hkbase/hkString.h"
inline hkPackfileHeader::hkPackfileHeader()
{
    hkString::memSet(this, -1, sizeof(*this));
    m_magic[0] = 0x57e0e057;
    m_magic[1] = 0x10c0c010;
    m_contentsVersion[0] = 0;
}
#endif

extern hkClass const hkPackfileHeaderClass;
extern hkTypeInfo const hkPackfileHeaderTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPACKFILEHEADERCLASS_H__

