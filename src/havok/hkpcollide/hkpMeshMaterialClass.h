#pragma once
#ifndef __HKPMESHMATERIALCLASS_H__
#define __HKPMESHMATERIALCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"



class hkpMeshMaterial
{
public:
    static hkClass const & staticClass();

    unsigned int m_filterInfo;
};

extern hkClass const hkpMeshMaterialClass;
extern hkTypeInfo const hkpMeshMaterialTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMESHMATERIALCLASS_H__

