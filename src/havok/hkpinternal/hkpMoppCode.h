#pragma once
#ifndef __HKPMOPPCODE_H__
#define __HKPMOPPCODE_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayUtil.h"
#include "havok\hkbase\hkBaseTypes.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include "havok\hkbase\hkReferencedObject.h"
#include "havok\hkbase\hkVector4.h"

/* ---------- constants */

#define HK_MOPP_CHUNK_SIZE 512

/* ---------- definitions */

struct hkpMoppCodeReindexedTerminal
{
    hkUint32 m_origShapeKey;
    hkUint32 m_reindexedShapeKey;
};

class hkpMoppCode : public hkReferencedObject
{
public:
    hkpMoppCode();
    static void * operator new(unsigned int size);
    enum BuildType
    {
        BUILT_WITH_CHUNK_SUBDIVISION = 0,
        BUILT_WITHOUT_CHUNK_SUBDIVISION = 1,
        BUILD_NOT_SET = 2
    };

    struct CodeInfo
    {
        hkVector4 m_offset;

        float getScale() const;
        void setScale(float scale);
    };

    void initialize(CodeInfo const & info, hkUint8 const * data, int size);

    static inline void * operator new(unsigned int, void * p)
    {
        return p;
    }

    static inline void operator delete(void * p)
    {
        hkReferencedObject * b = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
    }

    inline hkpMoppCode(CodeInfo const & info, hkUint8 const * data, int size)
        : m_info(info)
        , m_data(const_cast<hkUint8 *>(data), size, size)
    {
    }

    virtual ~hkpMoppCode()
    {
    }

    inline int getCodeSize() const
    {
        return m_data.getSize();
    }

    CodeInfo m_info;
    hkArray<hkUint8> m_data;
    hkEnum<BuildType, hkInt8> m_buildType;
};

#ifdef HK_LIBRARY_BUILD
inline void * hkpMoppCode::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * b = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)));
    b->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return b;
}

inline hkpMoppCode::hkpMoppCode()
{
    m_info.m_offset.setZero4();
}

inline void hkpMoppCode::CodeInfo::setScale(float scale)
{
    m_offset(3) = scale;
}
#endif

#endif // __HKPMOPPCODE_H__
