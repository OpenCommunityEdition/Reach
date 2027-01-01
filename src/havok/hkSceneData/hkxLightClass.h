#pragma once
#ifndef __HKXLIGHTCLASS_H__
#define __HKXLIGHTCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkxLight : public hkReferencedObject
{
public:
    enum LightType
    {
        POINT_LIGHT,
        DIRECTIONAL_LIGHT,
        SPOT_LIGHT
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

    explicit hkxLight(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
    {
    }

    hkEnum<LightType, hkInt8> m_type;
    __declspec(align(16)) float m_position[4];
    __declspec(align(16)) float m_direction[4];
    unsigned int m_color;
    float m_angle;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * const hkxLightLightTypeEnum;
extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxLightClass;
extern hkTypeInfo const hkxLightTypeInfo;

/* ---------- public code */

#endif // __HKXLIGHTCLASS_H__

