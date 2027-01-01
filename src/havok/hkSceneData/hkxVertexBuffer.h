#pragma once
#ifndef __HKXVERTEXBUFFER_H__
#define __HKXVERTEXBUFFER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxVertexDescription.h"
#include "havok/hkbase/hkVector4.h"

class hkxVertexBuffer : public hkReferencedObject
{
public:
    int getNumVertices() const { return m_data.m_numVerts; }
    hkxVertexDescription const & getVertexDesc() const { return m_desc; }
    struct VertexData
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(VertexData))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(VertexData)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Mesh/hkxVertexBuffer.h", 50))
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
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(VertexData));
            }
        }

        explicit VertexData(hkFinishLoadedObjectFlag flag)
            : m_vectorData(flag), m_floatData(flag), m_uint32Data(flag), m_uint16Data(flag), m_uint8Data(flag)
        {
        }

        void clear();
        void setSize(int numVerts);

        hkArray<hkVector4> m_vectorData;
        hkArray<float> m_floatData;
        hkArray<unsigned int> m_uint32Data;
        hkArray<unsigned short> m_uint16Data;
        hkArray<unsigned char> m_uint8Data;
        unsigned int m_numVerts;
        unsigned int m_vectorStride;
        unsigned int m_floatStride;
        unsigned int m_uint32Stride;
        unsigned int m_uint16Stride;
        unsigned int m_uint8Stride;
    };

    static hkInternalClassMember const Members[];

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxVertexBuffer * object = static_cast<hkxVertexBuffer *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxVertexBuffer(hkFinishLoadedObjectFlag flag);

    void setNumVertices(int numVerts, hkxVertexDescription const & desc);
    void * getVertexDataPtr(hkxVertexDescription::ElementDecl const & decl);
    void const * getVertexDataPtr(hkxVertexDescription::ElementDecl const & decl) const;
    void copy(hkxVertexBuffer const & source, bool resize);
    void copyVertex(hkxVertexBuffer const & source, int from, int to);

    VertexData m_data;
    hkxVertexDescription m_desc;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXVERTEXBUFFER_H__

