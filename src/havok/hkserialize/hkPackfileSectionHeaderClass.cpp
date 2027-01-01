#include "havok/hkserialize/hkPackfileSectionHeaderClass.h"
#include <stddef.h>

static hkInternalClassMember const hkPackfileSectionHeaderMembers[] =
{
    { "sectionTag", 0, 0, 2, 0, 19, 0, offsetof(hkPackfileSectionHeader, m_sectionTag), 0 },
    { "nullByte", 0, 0, 2, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_nullByte), 0 },
    { "absoluteDataStart", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_absoluteDataStart), 0 },
    { "localFixupsOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_localFixupsOffset), 0 },
    { "globalFixupsOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_globalFixupsOffset), 0 },
    { "virtualFixupsOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_virtualFixupsOffset), 0 },
    { "exportsOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_exportsOffset), 0 },
    { "importsOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_importsOffset), 0 },
    { "endOffset", 0, 0, 7, 0, 0, 0, offsetof(hkPackfileSectionHeader, m_endOffset), 0 },
};

hkClass const hkPackfileSectionHeaderClass(
    "hkPackfileSectionHeader", 0, sizeof(hkPackfileSectionHeader), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkPackfileSectionHeaderMembers),
    sizeof(hkPackfileSectionHeaderMembers) / sizeof(hkPackfileSectionHeaderMembers[0]), 0, 0, 0, 0);

hkClass const & hkPackfileSectionHeader::staticClass()
{
    return hkPackfileSectionHeaderClass;
}

void cleanupLoadedObjecthkPackfileSectionHeader(void * object)
{
    static_cast<hkPackfileSectionHeader *>(object)->~hkPackfileSectionHeader();
}

hkTypeInfo const hkPackfileSectionHeaderTypeInfo("hkPackfileSectionHeader", 0, cleanupLoadedObjecthkPackfileSectionHeader, 0);
