#include "havok/hkserialize/hkPackfileHeaderClass.h"
#include <stddef.h>

static hkInternalClassMember const hkPackfileHeaderMembers[] =
{
    { "magic", 0, 0, 7, 0, 2, 0, offsetof(hkPackfileHeader, m_magic), 0 },
    { "userTag", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_userTag), 0 },
    { "fileVersion", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_fileVersion), 0 },
    { "layoutRules", 0, 0, 4, 0, 4, 0, offsetof(hkPackfileHeader, m_layoutRules), 0 },
    { "numSections", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_numSections), 0 },
    { "contentsSectionIndex", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_contentsSectionIndex), 0 },
    { "contentsSectionOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_contentsSectionOffset), 0 },
    { "contentsClassNameSectionIndex", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_contentsClassNameSectionIndex), 0 },
    { "contentsClassNameSectionOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileHeader, m_contentsClassNameSectionOffset), 0 },
    { "contentsVersion", 0, 0, 2, 0, 16, 0, offsetof(hkPackfileHeader, m_contentsVersion), 0 },
    { "pad", 0, 0, 7, 0, 2, 0, offsetof(hkPackfileHeader, m_pad), 0 },
};

hkClass const hkPackfileHeaderClass(
    "hkPackfileHeader", 0, sizeof(hkPackfileHeader), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkPackfileHeaderMembers),
    sizeof(hkPackfileHeaderMembers) / sizeof(hkPackfileHeaderMembers[0]), 0, 0, 0, 0);

hkClass const & hkPackfileHeader::staticClass()
{
    return hkPackfileHeaderClass;
}

void cleanupLoadedObjecthkPackfileHeader(void * object)
{
    static_cast<hkPackfileHeader *>(object)->~hkPackfileHeader();
}

hkTypeInfo const hkPackfileHeaderTypeInfo("hkPackfileHeader", 0, cleanupLoadedObjecthkPackfileHeader, 0);
