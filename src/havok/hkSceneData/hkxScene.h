#pragma once
#ifndef __HKXSCENE_H__
#define __HKXSCENE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkStringPtr.h"

#include "havok/hkbase/hkResult.h"

class hkMatrix4;
class hkxNode;
class hkxNodeSelectionSet;
class hkxCamera;
class hkxLight;
class hkxMesh;
class hkxMaterial;
class hkxTextureInplace;
class hkxTextureFile;
class hkxSkinBinding;

class hkxScene : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxScene * object = static_cast<hkxScene *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxScene(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
        , m_modeller(flag)
        , m_asset(flag)
        , m_rootNode(flag)
        , m_selectionSets(flag)
        , m_cameras(flag)
        , m_lights(flag)
        , m_meshes(flag)
        , m_materials(flag)
        , m_inplaceTextures(flag)
        , m_externalTextures(flag)
        , m_skinBindings(flag)
    {
    }

    virtual ~hkxScene();

    hkxScene();
    hkxNode * findNodeByName(char const * name) const;
    hkResult getFullPathToNode(hkxNode const * node, hkArray<hkxNode const *> & path) const;
    hkResult getWorldFromNodeTransform(hkxNode const * node, hkMatrix4 & transform, int keyFrame) const;

    hkStringPtr m_modeller;
    hkStringPtr m_asset;
    float m_sceneLength;
    hkRefPtr<hkxNode> m_rootNode;
    hkArray<hkRefPtr<hkxNodeSelectionSet> > m_selectionSets;
    hkArray<hkRefPtr<hkxCamera> > m_cameras;
    hkArray<hkRefPtr<hkxLight> > m_lights;
    hkArray<hkRefPtr<hkxMesh> > m_meshes;
    hkArray<hkRefPtr<hkxMaterial> > m_materials;
    hkArray<hkRefPtr<hkxTextureInplace> > m_inplaceTextures;
    hkArray<hkRefPtr<hkxTextureFile> > m_externalTextures;
    hkArray<hkRefPtr<hkxSkinBinding> > m_skinBindings;
    hkMatrix3 m_appliedTransform;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXSCENE_H__

