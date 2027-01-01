#pragma once
#ifndef __HKXMESH_H__
#define __HKXMESH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxAttributeHolder.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkStringPtr.h"

class hkxMeshSection;

class hkxMesh : public hkReferencedObject
{
public:
    class UserChannelInfo : public hkxAttributeHolder
    {
    public:
        static hkClass const & staticClass();

        explicit UserChannelInfo(hkFinishLoadedObjectFlag flag)
            : hkxAttributeHolder(flag), m_name(flag), m_className(flag)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_className;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxMesh * object = static_cast<hkxMesh *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxMesh(hkFinishLoadedObjectFlag flag);
    virtual ~hkxMesh();

    hkArray<hkRefPtr<hkxMeshSection> > m_sections;
    hkArray<hkRefPtr<UserChannelInfo> > m_userChannelInfos;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMESH_H__

