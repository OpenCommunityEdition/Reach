#pragma once
#ifndef __HKXVERTEXDESCRIPTION_H__
#define __HKXVERTEXDESCRIPTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE,
        HKX_DT_UINT8,
        HKX_DT_INT16,
        HKX_DT_UINT32,
        HKX_DT_FLOAT,
        HKX_DT_FLOAT2,
        HKX_DT_FLOAT3,
        HKX_DT_FLOAT4
    };

    enum DataUsage
    {
        HKX_DU_NONE,
        HKX_DU_POSITION = 1,
        HKX_DU_COLOR = 2,
        HKX_DU_NORMAL = 4,
        HKX_DU_TANGENT = 8,
        HKX_DU_BINORMAL = 16,
        HKX_DU_TEXCOORD = 32,
        HKX_DU_BLENDWEIGHTS = 64,
        HKX_DU_BLENDINDICES = 128,
        HKX_DU_USERDATA = 256
    };

    struct ElementDecl
    {
        static hkClass const & staticClass();

        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0)
        {
        }

        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkxVertexDescription))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkxVertexDescription)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Mesh/hkxVertexDescription.h", 20))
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
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkxVertexDescription));
        }
    }

    explicit hkxVertexDescription(hkFinishLoadedObjectFlag flag);

    bool operator==(hkxVertexDescription const & other) const;

    ElementDecl const * getElementDecl(DataUsage usage, int index) const;
    ElementDecl * getElementDecl(DataUsage usage, int index);

    hkArray<ElementDecl> m_decls;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXVERTEXDESCRIPTION_H__

