/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkSceneData\hkxScene.h"

#include "havok/hkSceneData/hkxNode.h"
#include "havok/hkbase/hkString.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkxScene::hkxScene()
    : m_sceneLength(0.0f)
    , m_appliedTransform(hkMatrix3::getIdentity())
{
}

hkxScene::~hkxScene()
{
}

hkxNode * hkxScene::findNodeByName(char const * name) const
{
    if (!name || !m_rootNode)
        return HK_NULL;
    else if (m_rootNode->m_name && hkString::strCasecmp(m_rootNode->m_name, name) == 0)
        return m_rootNode;
    else
        return m_rootNode->findDescendantByName(name);
}

hkResult hkxScene::getFullPathToNode(hkxNode const * node, hkArray<hkxNode const *> & path) const
{
    return m_rootNode->getPathToNode(node, path);
}

hkResult hkxScene::getWorldFromNodeTransform(hkxNode const * node, hkMatrix4 & transform, int keyFrame) const
{
    hkInplaceArray<hkxNode const *, 32> path;
    hkResult result = getFullPathToNode(node, path);
    if (result != HK_SUCCESS)
        return HK_FAILURE;

    transform.setIdentity();
    for (int i = 0; i < path.getSize(); ++i)
    {
        int frame = keyFrame < path[i]->m_keyFrames.getSize() ? keyFrame : path[i]->m_keyFrames.getSize() - 1;
        hkMatrix4 const & local = path[i]->m_keyFrames[frame];
        transform.mul(local);
    }
    return HK_SUCCESS;
}

void hkMatrix4::setIdentity()
{
    setZero();
    float one = 1.0f;
    (*this)(0, 0) = one;
    (*this)(1, 1) = one;
    (*this)(2, 2) = one;
    (*this)(3, 3) = one;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkxScene::hkxScene(void);
// public: virtual hkxScene::~hkxScene(void);
// public: class hkxNode * hkxScene::findNodeByName(char const *) const;
// public: enum hkResult hkxScene::getFullPathToNode(class hkxNode const *, class hkArray<class hkxNode const *, struct hkContainerHeapAllocator> &) const;
// public: enum hkResult hkxScene::getWorldFromNodeTransform(class hkxNode const *, class hkMatrix4&, int) const;
// public: hkArray<class hkRefPtr<class hkxMaterial>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMaterial>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>::~hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>(void);
// public: class hkMatrix4const & hkArrayBase<class hkMatrix4>::operator[](int) const;
// public: int hkArrayBase<class hkMatrix4>::getSize(void) const;
// public: hkArrayBase<class hkRefPtr<class hkxMaterial> >::hkArrayBase<class hkRefPtr<class hkxMaterial> >(void);
// public: hkRefPtr<class hkxNode>::hkRefPtr<class hkxNode>(void);
// public: void hkMatrix4::setIdentity(void);
// public: hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >(void);
// public: hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::~hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >(void);
// public: hkArrayBase<class hkRefPtr<class hkxCamera> >::hkArrayBase<class hkRefPtr<class hkxCamera> >(void);
// public: hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxCamera> >::~hkArrayBase<class hkRefPtr<class hkxCamera> >(void);
// public: hkArrayBase<class hkRefPtr<class hkxLight> >::hkArrayBase<class hkRefPtr<class hkxLight> >(void);
// public: hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxLight> >::~hkArrayBase<class hkRefPtr<class hkxLight> >(void);
// public: hkArrayBase<class hkRefPtr<class hkxMesh> >::hkArrayBase<class hkRefPtr<class hkxMesh> >(void);
// public: hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxMesh> >::~hkArrayBase<class hkRefPtr<class hkxMesh> >(void);
// public: hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::hkArrayBase<class hkRefPtr<class hkxTextureInplace> >(void);
// public: hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::~hkArrayBase<class hkRefPtr<class hkxTextureInplace> >(void);
// public: hkArrayBase<class hkRefPtr<class hkxTextureFile> >::hkArrayBase<class hkRefPtr<class hkxTextureFile> >(void);
// public: hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxTextureFile> >::~hkArrayBase<class hkRefPtr<class hkxTextureFile> >(void);
// public: hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::hkArrayBase<class hkRefPtr<class hkxSkinBinding> >(void);
// public: hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::~hkArrayBase<class hkRefPtr<class hkxSkinBinding> >(void);
// public: class hkxNode const *& hkArrayBase<class hkxNode const *>::operator[](int);
// public: int hkArrayBase<class hkxNode const *>::getSize(void) const;
// public: hkArray<class hkxNode const *, struct hkContainerHeapAllocator>::~hkArray<class hkxNode const *, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>::hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>(int);
// public: void hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<class hkxNode const *, struct hkContainerHeapAllocator>::hkArray<class hkxNode const *, struct hkContainerHeapAllocator>(class hkxNode const **, int, int);
// public: void hkArray<class hkxNode const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxCamera> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxLight> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxMesh> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxTextureFile> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: hkArrayBase<class hkxNode const *>::hkArrayBase<class hkxNode const *>(class hkxNode const **, int, int);
// public: hkArrayBase<class hkxNode const *>::~hkArrayBase<class hkxNode const *>(void);
// public: void hkArrayBase<class hkxNode const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxCamera> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxCamera> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxLight> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxLight> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxMesh> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxMesh> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxTextureFile> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxTextureFile> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::clear(void);
// public: void hkArrayBase<class hkxNode const *>::clear(void);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxNodeSelectionSet> >(class hkRefPtr<class hkxNodeSelectionSet> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxCamera> >(class hkRefPtr<class hkxCamera> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxLight> >(class hkRefPtr<class hkxLight> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMesh> >(class hkRefPtr<class hkxMesh> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxTextureInplace> >(class hkRefPtr<class hkxTextureInplace> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxTextureFile> >(class hkRefPtr<class hkxTextureFile> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxSkinBinding> >(class hkRefPtr<class hkxSkinBinding> *, int, struct hkTraitBool<0>);
// public: void * hkRefPtr<class hkxNodeSelectionSet>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxCamera>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxLight>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxMesh>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxTextureInplace>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxTextureFile>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxSkinBinding>::`scalar deleting destructor'(unsigned int);
// public: static void hkRefPtr<class hkxMesh>::operator delete(void *);
// public: static void hkRefPtr<class hkxNodeSelectionSet>::operator delete(void *);
// public: static void hkRefPtr<class hkxCamera>::operator delete(void *);
// public: static void hkRefPtr<class hkxLight>::operator delete(void *);
// public: static void hkRefPtr<class hkxTextureInplace>::operator delete(void *);
// public: static void hkRefPtr<class hkxTextureFile>::operator delete(void *);
// public: static void hkRefPtr<class hkxSkinBinding>::operator delete(void *);
// public: hkRefPtr<class hkxNodeSelectionSet>::~hkRefPtr<class hkxNodeSelectionSet>(void);
// public: hkRefPtr<class hkxCamera>::~hkRefPtr<class hkxCamera>(void);
// public: hkRefPtr<class hkxLight>::~hkRefPtr<class hkxLight>(void);
// public: hkRefPtr<class hkxTextureInplace>::~hkRefPtr<class hkxTextureInplace>(void);
// public: hkRefPtr<class hkxTextureFile>::~hkRefPtr<class hkxTextureFile>(void);
// public: hkRefPtr<class hkxSkinBinding>::~hkRefPtr<class hkxSkinBinding>(void);

//public: hkxScene::hkxScene(void)
//{
//    mangled_ppc("??0hkxScene@@QAA@XZ");
//};

//public: virtual hkxScene::~hkxScene(void)
//{
//    mangled_ppc("??1hkxScene@@UAA@XZ");
//};

//public: class hkxNode * hkxScene::findNodeByName(char const *) const
//{
//    mangled_ppc("?findNodeByName@hkxScene@@QBAPAVhkxNode@@PBD@Z");
//};

//public: enum hkResult hkxScene::getFullPathToNode(class hkxNode const *, class hkArray<class hkxNode const *, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?getFullPathToNode@hkxScene@@QBA?AW4hkResult@@PBVhkxNode@@AAV?$hkArray@PBVhkxNode@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: enum hkResult hkxScene::getWorldFromNodeTransform(class hkxNode const *, class hkMatrix4&, int) const
//{
//    mangled_ppc("?getWorldFromNodeTransform@hkxScene@@QBA?AW4hkResult@@PBVhkxNode@@AAVhkMatrix4@@H@Z");
//};

//public: hkArray<class hkRefPtr<class hkxMaterial>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMaterial>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxMaterial@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxNodeSelectionSet@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxCamera@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxLight@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxMesh@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxTextureInplace@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxTextureFile@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxSkinBinding@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>::~hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@PBVhkxNode@@$0CA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: class hkMatrix4const & hkArrayBase<class hkMatrix4>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@VhkMatrix4@@@@QBAABVhkMatrix4@@H@Z");
//};

//public: int hkArrayBase<class hkMatrix4>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkMatrix4@@@@QBAHXZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMaterial> >::hkArrayBase<class hkRefPtr<class hkxMaterial> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxMaterial@@@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxNode>::hkRefPtr<class hkxNode>(void)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkxNode@@@@QAA@XZ");
//};

//public: void hkMatrix4::setIdentity(void)
//{
//    mangled_ppc("?setIdentity@hkMatrix4@@QAAXXZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxNodeSelectionSet@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxNodeSelectionSet@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::~hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxNodeSelectionSet@@@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxCamera> >::hkArrayBase<class hkRefPtr<class hkxCamera> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxCamera@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxCamera@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxCamera> >::~hkArrayBase<class hkRefPtr<class hkxCamera> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxCamera@@@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxLight> >::hkArrayBase<class hkRefPtr<class hkxLight> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxLight@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxLight@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxLight> >::~hkArrayBase<class hkRefPtr<class hkxLight> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxLight@@@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMesh> >::hkArrayBase<class hkRefPtr<class hkxMesh> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxMesh@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxMesh@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMesh> >::~hkArrayBase<class hkRefPtr<class hkxMesh> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxMesh@@@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::hkArrayBase<class hkRefPtr<class hkxTextureInplace> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxTextureInplace@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxTextureInplace@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::~hkArrayBase<class hkRefPtr<class hkxTextureInplace> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxTextureInplace@@@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxTextureFile> >::hkArrayBase<class hkRefPtr<class hkxTextureFile> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxTextureFile@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxTextureFile@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxTextureFile> >::~hkArrayBase<class hkRefPtr<class hkxTextureFile> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxTextureFile@@@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::hkArrayBase<class hkRefPtr<class hkxSkinBinding> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxSkinBinding@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxSkinBinding@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::~hkArrayBase<class hkRefPtr<class hkxSkinBinding> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxSkinBinding@@@@@@QAA@XZ");
//};

//public: class hkxNode const *& hkArrayBase<class hkxNode const *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PBVhkxNode@@@@QAAAAPBVhkxNode@@H@Z");
//};

//public: int hkArrayBase<class hkxNode const *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PBVhkxNode@@@@QBAHXZ");
//};

//public: hkArray<class hkxNode const *, struct hkContainerHeapAllocator>::~hkArray<class hkxNode const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBVhkxNode@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>::hkInplaceArray<class hkxNode const *, 32, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@PBVhkxNode@@$0CA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: void hkArray<class hkRefPtr<class hkxNodeSelectionSet>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxNodeSelectionSet@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxCamera>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxCamera@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxLight>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxLight@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxMesh>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxMesh@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxTextureInplace>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxTextureInplace@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxTextureFile>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxTextureFile@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxSkinBinding>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxSkinBinding@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<class hkxNode const *, struct hkContainerHeapAllocator>::hkArray<class hkxNode const *, struct hkContainerHeapAllocator>(class hkxNode const **, int, int)
//{
//    mangled_ppc("??0?$hkArray@PBVhkxNode@@UhkContainerHeapAllocator@@@@QAA@PAPBVhkxNode@@HH@Z");
//};

//public: void hkArray<class hkxNode const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBVhkxNode@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxNodeSelectionSet@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxCamera> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxCamera@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxLight> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxLight@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMesh> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxMesh@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxTextureInplace@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxTextureFile> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxTextureFile@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxSkinBinding@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: hkArrayBase<class hkxNode const *>::hkArrayBase<class hkxNode const *>(class hkxNode const **, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@PBVhkxNode@@@@QAA@PAPBVhkxNode@@HH@Z");
//};

//public: hkArrayBase<class hkxNode const *>::~hkArrayBase<class hkxNode const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBVhkxNode@@@@QAA@XZ");
//};

//public: void hkArrayBase<class hkxNode const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBVhkxNode@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxNodeSelectionSet@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxNodeSelectionSet> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxNodeSelectionSet@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxCamera> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxCamera@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxCamera> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxCamera@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxLight> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxLight@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxLight> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxLight@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxMesh> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxMesh@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMesh> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxMesh@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxTextureInplace@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxTextureInplace> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxTextureInplace@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxTextureFile> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxTextureFile@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxTextureFile> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxTextureFile@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxSkinBinding@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxSkinBinding> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxSkinBinding@@@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkxNode const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBVhkxNode@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxNodeSelectionSet> >(class hkRefPtr<class hkxNodeSelectionSet> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxNodeSelectionSet@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxNodeSelectionSet@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxCamera> >(class hkRefPtr<class hkxCamera> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxCamera@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxCamera@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxLight> >(class hkRefPtr<class hkxLight> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxLight@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxLight@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMesh> >(class hkRefPtr<class hkxMesh> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxMesh@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxMesh@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxTextureInplace> >(class hkRefPtr<class hkxTextureInplace> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxTextureInplace@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxTextureInplace@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxTextureFile> >(class hkRefPtr<class hkxTextureFile> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxTextureFile@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxTextureFile@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxSkinBinding> >(class hkRefPtr<class hkxSkinBinding> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxSkinBinding@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxSkinBinding@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkRefPtr<class hkxNodeSelectionSet>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxNodeSelectionSet@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxCamera>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxCamera@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxLight>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxLight@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxMesh>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxMesh@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxTextureInplace>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxTextureInplace@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxTextureFile>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxTextureFile@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxSkinBinding>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxSkinBinding@@@@QAAPAXI@Z");
//};

//public: static void hkRefPtr<class hkxMesh>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxMesh@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxNodeSelectionSet>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxNodeSelectionSet@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxCamera>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxCamera@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxLight>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxLight@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxTextureInplace>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxTextureInplace@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxTextureFile>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxTextureFile@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxSkinBinding>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxSkinBinding@@@@SAXPAX@Z");
//};

//public: hkRefPtr<class hkxNodeSelectionSet>::~hkRefPtr<class hkxNodeSelectionSet>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxNodeSelectionSet@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxCamera>::~hkRefPtr<class hkxCamera>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxCamera@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxLight>::~hkRefPtr<class hkxLight>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxLight@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxTextureInplace>::~hkRefPtr<class hkxTextureInplace>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxTextureInplace@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxTextureFile>::~hkRefPtr<class hkxTextureFile>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxTextureFile@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxSkinBinding>::~hkRefPtr<class hkxSkinBinding>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxSkinBinding@@@@QAA@XZ");
//};

