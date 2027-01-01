#pragma once
#ifndef __HKCPPRTTIINFOUTIL_H__
#define __HKCPPRTTIINFOUTIL_H__

/* ---------- headers */

#include <typeinfo>
#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkCppTypeInfoHash
{
public:
    hkCppTypeInfoHash(type_info const & info);

    type_info const * m_typeInfo;
    unsigned int m_hash;
};

class hkCppRttiInfoUtil
{
public:
    static char const * getName(type_info const & info);
    static char const * getRawName(type_info const & info);
    static type_info const * getVirtualClassType(void * object);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCPPRTTIINFOUTIL_H__

