#pragma once
#ifndef __HKALIGNSCENETONODEOPTIONS_H__
#define __HKALIGNSCENETONODEOPTIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkStringPtr.h"

class hkAlignSceneToNodeOptions : public hkReferencedObject
{
public:
    static hkInternalClassMember const Members[];

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkAlignSceneToNodeOptions * object = static_cast<hkAlignSceneToNodeOptions *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkAlignSceneToNodeOptions();

    explicit hkAlignSceneToNodeOptions(hkFinishLoadedObjectFlag flag);

    hkStringPtr const & getNodeName();
    void setNodeName(char const * name);

    hkBool m_invert;
    hkBool m_transformPositionX;
    hkBool m_transformPositionY;
    hkBool m_transformPositionZ;
    hkBool m_transformRotation;
    hkBool m_transformScale;
    hkBool m_transformSkew;
    int m_keyframe;
    hkStringPtr m_nodeName;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKALIGNSCENETONODEOPTIONS_H__

