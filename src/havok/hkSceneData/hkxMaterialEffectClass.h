#pragma once
#ifndef __HKXMATERIALEFFECTCLASS_H__
#define __HKXMATERIALEFFECTCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkClassEnum.h"

class hkxMaterialEffect : public hkReferencedObject
{
public:
    enum EffectType
    {
        EFFECT_TYPE_INVALID,
        EFFECT_TYPE_UNKNOWN,
        EFFECT_TYPE_HLSL_FX_INLINE,
        EFFECT_TYPE_CG_FX_INLINE,
        EFFECT_TYPE_HLSL_FX_FILENAME,
        EFFECT_TYPE_CG_FX_FILENAME,
        EFFECT_TYPE_MAX_ID
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxMaterialEffect * object = static_cast<hkxMaterialEffect *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxMaterialEffect(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag), m_data(flag)
    {
    }

    hkStringPtr m_name;
    hkEnum<EffectType, unsigned char> m_type;
    hkArray<unsigned char> m_data;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxMaterialEffectClass;
extern hkTypeInfo const hkxMaterialEffectTypeInfo;
extern hkClassEnum const * hkxMaterialEffectEffectTypeEnum;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMATERIALEFFECTCLASS_H__

