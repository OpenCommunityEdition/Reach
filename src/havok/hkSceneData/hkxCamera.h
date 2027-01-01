#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkVector4.h"

class hkxCamera : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxCamera * object = static_cast<hkxCamera *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxCamera(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    hkVector4 m_from;
    hkVector4 m_focus;
    hkVector4 m_up;
    float m_fov;
    float m_far;
    float m_near;
    hkBool m_leftHanded;
};
