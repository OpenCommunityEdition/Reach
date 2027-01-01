#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkSceneData/hkxVertexBuffer.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkString.h"

#define __FILE_HAVOK__ ".\\Mesh\\hkxVertexBuffer.cpp"

void hkxVertexBuffer::VertexData::clear()
{
    m_vectorData.clear();
    m_floatData.clear();
    m_uint32Data.clear();
    m_uint16Data.clear();
    m_uint8Data.clear();
    m_numVerts = 0;
    m_vectorStride = 0;
    m_floatStride = 0;
    m_uint32Stride = 0;
    m_uint16Stride = 0;
    m_uint8Stride = 0;
}

void hkxVertexBuffer::VertexData::setSize(int numVerts)
{
    m_numVerts = numVerts;
    m_uint8Data.setSize(numVerts * m_uint8Stride / sizeof(unsigned char));
    m_uint16Data.setSize(numVerts * m_uint16Stride / sizeof(unsigned short));
    m_uint32Data.setSize(numVerts * m_uint32Stride / sizeof(unsigned int));
    m_floatData.setSize(numVerts * m_floatStride / sizeof(float));
    m_vectorData.setSize(numVerts * m_vectorStride / sizeof(hkVector4));
}

hkxVertexBuffer::hkxVertexBuffer(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_data(flag), m_desc(flag)
{
}

void hkxVertexBuffer::setNumVertices(int numVerts, hkxVertexDescription const & desc)
{
    if (numVerts == (int)m_data.m_numVerts && desc == m_desc)
        return;

    m_desc.m_decls.clear();
    m_data.clear();

    for (int i = 0; i < desc.m_decls.getSize(); ++i)
    {
        hkxVertexDescription::ElementDecl const & srcDecl = desc.m_decls[i];
        hkxVertexDescription::ElementDecl & dstDecl = m_desc.m_decls.expandOne();
        dstDecl.m_type = srcDecl.m_type;
        dstDecl.m_usage = srcDecl.m_usage;
        switch (srcDecl.m_type)
        {
        case hkxVertexDescription::HKX_DT_UINT8:
            dstDecl.m_byteOffset = m_data.m_uint8Stride;
            m_data.m_uint8Stride += 4;
            break;
        case hkxVertexDescription::HKX_DT_INT16:
            dstDecl.m_byteOffset = m_data.m_uint16Stride;
            m_data.m_uint16Stride += 4;
            break;
        case hkxVertexDescription::HKX_DT_UINT32:
            dstDecl.m_byteOffset = m_data.m_uint32Stride;
            m_data.m_uint32Stride += 4;
            break;
        case hkxVertexDescription::HKX_DT_FLOAT:
            dstDecl.m_byteOffset = m_data.m_floatStride;
            m_data.m_floatStride += 4;
            break;
        case hkxVertexDescription::HKX_DT_FLOAT2:
            dstDecl.m_byteOffset = m_data.m_floatStride;
            m_data.m_floatStride += 8;
            break;
        case hkxVertexDescription::HKX_DT_FLOAT3:
        case hkxVertexDescription::HKX_DT_FLOAT4:
            dstDecl.m_byteOffset = m_data.m_vectorStride;
            m_data.m_vectorStride += 16;
            break;
        }
    }
    for (int i = 0; i < m_desc.m_decls.getSize(); ++i)
    {
        hkxVertexDescription::ElementDecl & decl = m_desc.m_decls[i];
        switch (decl.m_type)
        {
        case hkxVertexDescription::HKX_DT_UINT8:
            decl.m_byteStride = m_data.m_uint8Stride;
            break;
        case hkxVertexDescription::HKX_DT_INT16:
            decl.m_byteStride = m_data.m_uint16Stride;
            break;
        case hkxVertexDescription::HKX_DT_UINT32:
            decl.m_byteStride = m_data.m_uint32Stride;
            break;
        case hkxVertexDescription::HKX_DT_FLOAT:
            decl.m_byteStride = m_data.m_floatStride;
            break;
        case hkxVertexDescription::HKX_DT_FLOAT2:
            decl.m_byteStride = m_data.m_floatStride;
            break;
        case hkxVertexDescription::HKX_DT_FLOAT3:
        case hkxVertexDescription::HKX_DT_FLOAT4:
            decl.m_byteStride = m_data.m_vectorStride;
            break;
        }
    }
    m_data.m_numVerts = numVerts;
    m_data.m_uint8Data.setSize(numVerts * m_data.m_uint8Stride / sizeof(unsigned char));
    m_data.m_uint16Data.setSize(numVerts * m_data.m_uint16Stride / sizeof(unsigned short));
    m_data.m_uint32Data.setSize(numVerts * m_data.m_uint32Stride / sizeof(unsigned int));
    m_data.m_floatData.setSize(numVerts * m_data.m_floatStride / sizeof(float));
    m_data.m_vectorData.setSize(numVerts * m_data.m_vectorStride / sizeof(hkVector4));
}

void * hkxVertexBuffer::getVertexDataPtr(hkxVertexDescription::ElementDecl const & decl)
{
    void * data;
    switch (decl.m_type)
    {
    case hkxVertexDescription::HKX_DT_UINT8:
        data = m_data.m_uint8Data.begin();
        break;
    case hkxVertexDescription::HKX_DT_INT16:
        data = m_data.m_uint16Data.begin();
        break;
    case hkxVertexDescription::HKX_DT_UINT32:
        data = m_data.m_uint32Data.begin();
        break;
    case hkxVertexDescription::HKX_DT_FLOAT:
    case hkxVertexDescription::HKX_DT_FLOAT2:
        data = m_data.m_floatData.begin();
        break;
    case hkxVertexDescription::HKX_DT_FLOAT3:
    case hkxVertexDescription::HKX_DT_FLOAT4:
        data = m_data.m_vectorData.begin();
        break;
    default:
#line 149
        HK_WARN(0x234fce, "hkxVertexBuffer::getVertexDataPtr : Invalid ElementDecl");
        return 0;
    }
    return hkAddByteOffset(data, decl.m_byteOffset);
}

void const * hkxVertexBuffer::getVertexDataPtr(hkxVertexDescription::ElementDecl const & decl) const
{
    return const_cast<hkxVertexBuffer *>(this)->getVertexDataPtr(decl);
}

void hkxVertexBuffer::copy(hkxVertexBuffer const & source, bool resize)
{
    bool sameFormat = m_desc == source.m_desc;
    if (resize)
        setNumVertices(source.m_data.m_numVerts, m_desc);

    if (sameFormat)
    {
        unsigned int count = hkMath::min2(source.m_data.m_numVerts, m_data.m_numVerts);
        if (m_data.m_uint8Stride > 0)
            hkString::memCpy(m_data.m_uint8Data.begin(), source.m_data.m_uint8Data.begin(), m_data.m_uint8Stride * count);
        if (m_data.m_uint16Stride > 0)
            hkString::memCpy(m_data.m_uint16Data.begin(), source.m_data.m_uint16Data.begin(), m_data.m_uint16Stride * count);
        if (m_data.m_uint32Stride > 0)
            hkString::memCpy(m_data.m_uint32Data.begin(), source.m_data.m_uint32Data.begin(), m_data.m_uint32Stride * count);
        if (m_data.m_floatStride > 0)
            hkString::memCpy(m_data.m_floatData.begin(), source.m_data.m_floatData.begin(), m_data.m_floatStride * count);
        if (m_data.m_vectorStride > 0)
            hkString::memCpy(m_data.m_vectorData.begin(), source.m_data.m_vectorData.begin(), m_data.m_vectorStride * count);
    }
    else
    {
        for (unsigned int i = 0; i < source.m_data.m_numVerts; ++i)
            copyVertex(source, i, i);
    }
}

void hkxVertexBuffer::copyVertex(hkxVertexBuffer const & source, int from, int to)
{
    bool sameFormat = m_desc == source.m_desc;
    int usageCount[hkxVertexDescription::HKX_DU_USERDATA + 1];
    hkString::memSet(usageCount, 0, sizeof(usageCount));
    if (to < (int)m_data.m_numVerts && from < (int)source.m_data.m_numVerts)
    {
        if (sameFormat)
        {
            if (m_data.m_uint8Stride > 0)
                hkString::memCpy(m_data.m_uint8Data.begin(), source.m_data.m_uint8Data.begin(), m_data.m_uint8Stride);
            if (m_data.m_uint16Stride > 0)
                hkString::memCpy(m_data.m_uint16Data.begin(), source.m_data.m_uint16Data.begin(), m_data.m_uint16Stride);
            if (m_data.m_uint32Stride > 0)
                hkString::memCpy(m_data.m_uint32Data.begin(), source.m_data.m_uint32Data.begin(), m_data.m_uint32Stride);
            if (m_data.m_floatStride > 0)
                hkString::memCpy(m_data.m_floatData.begin(), source.m_data.m_floatData.begin(), m_data.m_floatStride);
            if (m_data.m_vectorStride > 0)
                hkString::memCpy(m_data.m_vectorData.begin(), source.m_data.m_vectorData.begin(), m_data.m_vectorStride);
        }
        else
        {
            for (int i = 0; i < m_desc.m_decls.getSize(); ++i)
            {
                hkxVertexDescription::ElementDecl & dstDecl = m_desc.m_decls[i];
                hkxVertexDescription::ElementDecl const * srcDecl = source.m_desc.getElementDecl(dstDecl.m_usage, usageCount[dstDecl.m_usage]);
                if (srcDecl && dstDecl.m_type == srcDecl->m_type)
                {
                    ++usageCount[dstDecl.m_usage];
                    char * dstData = static_cast<char *>(getVertexDataPtr(dstDecl));
                    char const * srcData = static_cast<char const *>(source.getVertexDataPtr(*srcDecl));
                    int size = 0;
                    switch (dstDecl.m_type)
                    {
                    case hkxVertexDescription::HKX_DT_UINT8:
                        size = 4;
                        break;
                    case hkxVertexDescription::HKX_DT_INT16:
                        size = 4;
                        break;
                    case hkxVertexDescription::HKX_DT_UINT32:
                        size = 4;
                        break;
                    case hkxVertexDescription::HKX_DT_FLOAT:
                        size = 4;
                        break;
                    case hkxVertexDescription::HKX_DT_FLOAT2:
                        size = 8;
                        break;
                    case hkxVertexDescription::HKX_DT_FLOAT3:
                    case hkxVertexDescription::HKX_DT_FLOAT4:
                        size = 16;
                        break;
                    }
                    hkString::memCpy(dstData + to * dstDecl.m_byteStride, srcData + from * srcDecl->m_byteStride, size);
                }
                if (srcDecl && dstDecl.m_type != srcDecl->m_type)
                {
#line 253
                    HK_WARN(0x0efe34ce, "copyVertex does not support differemt base types.");
                }
            }
        }
    }
    else
    {
#line 259
        HK_WARN(0x0efe34ce, "hkxVertexBuffer::copyVertex: 'to' or 'from' index of of range");
    }
}

hkxVertexDescription::ElementDecl const * hkxVertexDescription::getElementDecl(DataUsage usage, int index) const
{
    return const_cast<hkxVertexDescription *>(this)->getElementDecl(usage, index);
}

hkxVertexDescription::ElementDecl * hkxVertexDescription::getElementDecl(DataUsage usage, int index)
{
    int count = 0;
    for (int i = 0; i < m_decls.getSize(); ++i)
    {
        if (m_decls[i].m_usage == usage)
        {
            if (count == index)
                return &m_decls[i];
            else
                ++count;
        }
    }
    return 0;
}
