#pragma once
#ifndef __HKXMATERIAL_H__
#define __HKXMATERIAL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxAttributeHolder.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkRefVariant.h"

class hkxMaterial : public hkxAttributeHolder
{
public:
    enum TextureType
    {
        TEX_UNKNOWN,
        TEX_DIFFUSE,
        TEX_REFLECTION,
        TEX_BUMP,
        TEX_NORMAL,
        TEX_DISPLACEMENT,
        TEX_SPECULAR,
        TEX_SPECULARANDGLOSS,
        TEX_OPACITY,
        TEX_EMISSIVE,
        TEX_REFRACTION,
        TEX_GLOSS,
        TEX_NOTEXPORTED
    };

    struct TextureStage
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkxMaterial::TextureStage))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkxMaterial::TextureStage)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Material/hkxMaterial.h", 65))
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
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(TextureStage));
            }
        }

        explicit TextureStage(hkFinishLoadedObjectFlag flag)
            : m_texture(flag)
        {
        }

        hkRefVariant m_texture;
        hkEnum<TextureType, int> m_usageHint;
        int m_tcoordChannel;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxMaterial * object = static_cast<hkxMaterial *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxMaterial(hkFinishLoadedObjectFlag flag)
        : hkxAttributeHolder(flag), m_name(flag), m_stages(flag), m_subMaterials(flag), m_extraData(flag)
    {
    }

    virtual ~hkxMaterial();
    void sortTextureStageOrder();


    hkStringPtr m_name;
    hkArray<TextureStage> m_stages;
    __declspec(align(16)) float m_diffuseColor[4];
    __declspec(align(16)) float m_ambientColor[4];
    __declspec(align(16)) float m_specularColor[4];
    __declspec(align(16)) float m_emissiveColor[4];
    hkArray<hkRefPtr<hkxMaterial> > m_subMaterials;
    hkRefVariant m_extraData;
};

class _texStageLessFn
{
public:
    hkBool operator()(hkxMaterial::TextureStage const & a, hkxMaterial::TextureStage const & b)
    {
        return a.m_usageHint < b.m_usageHint ||
            (a.m_usageHint == b.m_usageHint && a.m_tcoordChannel < b.m_tcoordChannel);
    }
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMATERIAL_H__

