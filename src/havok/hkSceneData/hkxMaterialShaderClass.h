#pragma once
#ifndef __HKXMATERIALSHADERCLASS_H__
#define __HKXMATERIALSHADERCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkStringPtr.h"

/* ---------- constants */

/* ---------- definitions */

class hkxMaterialShader : public hkReferencedObject
{
public:
    enum ShaderType
    {
        EFFECT_TYPE_INVALID,
        EFFECT_TYPE_UNKNOWN,
        EFFECT_TYPE_HLSL_INLINE,
        EFFECT_TYPE_CG_INLINE,
        EFFECT_TYPE_HLSL_FILENAME,
        EFFECT_TYPE_CG_FILENAME,
        EFFECT_TYPE_MAX_ID
    };

    static hkClass const & staticClass();

    static inline void * operator new(unsigned int, void * p)
    {
        return p;
    }

    static inline void operator delete(void * p)
    {
        hkReferencedObject * b = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
    }

    explicit hkxMaterialShader(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
        , m_name(flag)
        , m_vertexEntryName(flag)
        , m_geomEntryName(flag)
        , m_pixelEntryName(flag)
        , m_data(flag)
    {
    }

    hkStringPtr m_name;
    hkEnum<ShaderType, hkUint8> m_type;
    hkStringPtr m_vertexEntryName;
    hkStringPtr m_geomEntryName;
    hkStringPtr m_pixelEntryName;
    hkArray<hkUint8> m_data;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxMaterialShaderClass;
extern hkTypeInfo const hkxMaterialShaderTypeInfo;
extern hkClassEnum const * hkxMaterialShaderShaderTypeEnum;

/* ---------- public code */

#endif // __HKXMATERIALSHADERCLASS_H__

