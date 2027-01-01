#pragma once
#ifndef __HKXSKINBINDINGCLASS_H__
#define __HKXSKINBINDINGCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMatrix4.h"
#include "havok/hkbase/hkRefPtr.h"

class hkxMesh;
class hkxNode;

template<>
struct hkIsPodType<hkxNode *> : public hkTraitBool<true>
{
};

class hkxSkinBinding : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxSkinBinding * object = static_cast<hkxSkinBinding *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxSkinBinding(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_mesh(flag), m_mapping(flag), m_bindPose(flag)
    {
    }

    hkRefPtr<hkxMesh> m_mesh;
    hkArray<hkxNode *> m_mapping;
    hkArray<hkMatrix4> m_bindPose;
    hkMatrix4 m_initSkinTransform;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxMeshClass;
extern hkClass const hkxNodeClass;
extern hkClass const hkxSkinBindingClass;
extern hkTypeInfo const hkxSkinBindingTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXSKINBINDINGCLASS_H__

