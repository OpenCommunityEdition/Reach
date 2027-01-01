#pragma once
#ifndef __HKXNODE_H__
#define __HKXNODE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxAttributeHolder.h"
#include "havok/hkbase/hkMatrix4.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkRefVariant.h"
#include "havok/hkbase/hkStringPtr.h"

class hkxNode : public hkxAttributeHolder
{
public:
    struct AnnotationData
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkxNode::AnnotationData))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkxNode::AnnotationData)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Graph/hkxNode.h", 34))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(AnnotationData));
            }
        }

        explicit AnnotationData(hkFinishLoadedObjectFlag flag)
            : m_description(flag)
        {
        }

        float m_time;
        hkStringPtr m_description;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxNode * object = static_cast<hkxNode *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxNode(hkFinishLoadedObjectFlag flag)
        : hkxAttributeHolder(flag), m_name(flag), m_object(flag),
          m_keyFrames(flag), m_children(flag), m_annotations(flag), m_userProperties(flag)
    {
    }

    virtual ~hkxNode();

    hkxNode * findChildByName(char const * name) const;
    hkRefVariant findVariantByObject(hkReferencedObject const * object) const;
    void replaceAllObjects(hkReferencedObject const * oldObject, hkReferencedObject const * newObject);
    int getNumDescendants() const;
    hkxNode * findDescendantByName(char const * name) const;
    hkResult getPathToNode(hkxNode const * node, hkArray<hkxNode const *> & path) const;

    hkStringPtr m_name;
    hkRefVariant m_object;
    hkArray<hkMatrix4> m_keyFrames;
    hkArray<hkRefPtr<hkxNode> > m_children;
    hkArray<AnnotationData> m_annotations;
    hkStringPtr m_userProperties;
    hkBool m_selected;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXNODE_H__

