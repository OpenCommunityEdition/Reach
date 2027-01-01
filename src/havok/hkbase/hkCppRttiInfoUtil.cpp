/* ---------- headers */

#include "havok\hkbase\hkCppRttiInfoUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkCppTypeInfoHash::hkCppTypeInfoHash(type_info const & info)
{
    char const * name = hkCppRttiInfoUtil::getRawName(info);
    unsigned int hash = 0;
    for (; *name; ++name)
    {
        hash = hash * 31 + *name;
    }
    m_hash = hash;
    m_typeInfo = &info;
}

char const * hkCppRttiInfoUtil::getName(type_info const & info)
{
    return info.name();
}

char const * hkCppRttiInfoUtil::getRawName(type_info const & info)
{
    return info.raw_name();
}

type_info const * hkCppRttiInfoUtil::getVirtualClassType(void * object)
{
    hkBaseObject * base = static_cast<hkBaseObject *>(object);
    return &typeid(*base);
}
