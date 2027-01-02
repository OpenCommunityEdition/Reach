/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpCompressedMeshShape.h"
#include "havok/hkpcollide/hkpCompressedMeshShapeClass.h"
#include "havok/hkpcollide/hkpConvexVerticesShapeClass.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpTriangleUtil.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkMathTypes.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Compound\\Collection\\CompressedMesh\\hkpCompressedMeshShape.cpp"
#undef HK_ASSERT
#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond)) \
        { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- definitions */

/* ---------- prototypes */

extern float hkConvexShapeDefaultRadius;
extern float hkDefaultTriangleDegeneracyTolerance;

/* ---------- globals */

hkpConvexVerticesShape::FourVectors rotatedVertices[8];

/* ---------- public code */

hkpCompressedMeshShape::hkpCompressedMeshShape(float radius)
    : hkpShapeCollection(HK_SHAPE_COMPRESSED_MESH, COLLECTION_COMPRESSED_MESH)
    , m_bitsPerIndex(17)
    , m_bitsPerWIndex(m_bitsPerIndex + 1)
    , m_wIndexMask((1 << m_bitsPerWIndex) - 1)
    , m_indexMask((1 << m_bitsPerIndex) - 1)
    , m_radius(radius)
    , m_meshMaterials(HK_NULL)
    , m_materialStriding(0)
    , m_numMaterials(0)
{
    m_weldingType = hkpWeldingUtility::WELDING_TYPE_NONE;
}

hkpCompressedMeshShape::hkpCompressedMeshShape(hkFinishLoadedObjectFlag flag)
    : hkpShapeCollection(flag)
    , m_materials(flag)
    , m_materials16(flag)
    , m_materials8(flag)
    , m_transforms(flag)
    , m_bigVertices(flag)
    , m_bigTriangles(flag)
    , m_chunks(flag)
    , m_convexPieces(flag)
    , m_namedMaterials(flag)
{
    if (flag.m_finishing)
    {
        m_type = HK_SHAPE_COMPRESSED_MESH;
        m_collectionType = COLLECTION_COMPRESSED_MESH;
        if (m_namedMaterials.getSize())
        {
            m_meshMaterials = m_namedMaterials.begin();
        }
    }
}

int hkpCompressedMeshShape::Chunk::getNextIndex(int index, int & winding) const
{
    winding = 0;
    if (index < 0)
    {
        if (m_indices.getSize() != 0)
        {
            return 0;
        }
        return -1;
    }

    index++;

    int strip = 0;
    int numStrips = m_stripLengths.getSize();
    int stripEnd = 0;
    int stripStart = 0;
    if (numStrips != 0)
    {
        stripEnd = m_stripLengths[strip];
        while (index >= stripEnd)
        {
            strip++;
            if (strip >= numStrips)
            {
                break;
            }
            stripStart = stripEnd;
            stripEnd += m_stripLengths[strip];
        }
    }

    if (strip >= numStrips)
    {
        while ((index - stripEnd) % 3 != 0)
        {
            index++;
        }
    }
    else if (index >= stripEnd - 2)
    {
        index = stripEnd;
    }
    else
    {
        winding = (index - stripStart) & 1;
    }

    if (index >= m_indices.getSize())
    {
        return -1;
    }
    return index;
}

hkpShapeKey hkpCompressedMeshShape::getFirstKey() const
{
    if (m_bigTriangles.getSize() != 0)
    {
        return 0;
    }

    if (m_chunks.getSize() != 0)
    {
#line 136
        HK_ASSERT2(0x75e64fb0, m_chunks[0].m_indices.getSize() != 0, "first chunk is empty");
        return 1 << m_bitsPerWIndex;
    }

    if (m_convexPieces.getSize() != 0)
    {
        int bitsPerChunk = 32 - m_bitsPerWIndex;
        int maxChunks = (1 << bitsPerChunk) - 1;
        return maxChunks << m_bitsPerWIndex;
    }

    return HK_INVALID_SHAPE_KEY;
}

hkpShapeKey hkpCompressedMeshShape::getNextKey(hkpShapeKey oldKey) const
{
    int chunkId = oldKey >> m_bitsPerWIndex;
    int bitsPerChunk;
    int maxChunks;
    int index = oldKey & m_indexMask;

    if (chunkId == 0)
    {
        index++;
        if (index < m_bigTriangles.getSize())
        {
            return index;
        }
        else
        {
            chunkId++;
            index = -1;
        }
    }

    bitsPerChunk = 32 - m_bitsPerWIndex;
    maxChunks = (1 << bitsPerChunk) - 1;
    if (chunkId != maxChunks)
    {
        for (int i = chunkId - 1; i < m_chunks.getSize(); i++)
        {
            Chunk const & ch = m_chunks[i];
            int winding = 0;
            int nextIndex = 0;
            if (ch.m_reference != 0xffff)
            {
                nextIndex = m_chunks[ch.m_reference].getNextIndex(index, winding);
            }
            else
            {
                nextIndex = ch.getNextIndex(index, winding);
            }

            if (nextIndex != -1 && nextIndex <= m_indexMask)
            {
                return ((i + 1) << m_bitsPerWIndex) | ((winding & 1) << m_bitsPerIndex) | (nextIndex & m_wIndexMask);
            }

            index = -1;
        }
    }

    index++;
    if (index < m_convexPieces.getSize())
    {
        return (maxChunks << m_bitsPerWIndex) | index;
    }

    return HK_INVALID_SHAPE_KEY;
}

void hkpCompressedMeshShape::getChunkAabb(Chunk const & chunk, hkAabb & bounds)
{
    if (chunk.m_reference == 0xffff)
    {
        chunk.calcAabb(m_error, bounds);
    }
    else
    {
        m_chunks[chunk.m_reference].calcAabb(m_error, bounds);
    }

    if (chunk.m_transformIndex != 0xffff)
    {
        hkTransform t = m_transforms[chunk.m_transformIndex];
        bounds.m_max.setTransformedPos(t, bounds.m_max);
        bounds.m_min.setTransformedPos(t, bounds.m_min);
    }
}

void hkpCompressedMeshShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkpShapeCollection::calcContentStatistics(collector, &hkpShapeCollectionClass);
}

int hkpCompressedMeshShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    return sizeof(hkpCompressedMeshShape);
}

void calculateAabb(hkArray<hkUint16> const & vertices, hkVector4 const & offset, float error, hkAabb & out)
{
    hkUint16 maxX = 0;
    hkUint16 maxY = 0;
    hkUint16 maxZ = 0;
    hkVector4 maxPoint;

    for (int i = 0; i < vertices.getSize() / 3; i++)
    {
        if (vertices[i * 3] > maxX)
        {
            maxX = vertices[i * 3];
        }
        if (vertices[i * 3 + 1] > maxY)
        {
            maxY = vertices[i * 3 + 1];
        }
        if (vertices[i * 3 + 2] > maxZ)
        {
            maxZ = vertices[i * 3 + 2];
        }
    }

    maxPoint.set(static_cast<float>(maxX), static_cast<float>(maxY), static_cast<float>(maxZ), 0.0f);
    out.m_max.setAddMul4(offset, maxPoint, error);
    out.m_min = offset;
}

void hkpCompressedMeshShape::Chunk::calcAabb(float error, hkAabb & out) const
{
    calculateAabb(m_vertices, m_offset, error, out);
}

void hkpCompressedMeshShape::Chunk::getTriangle(int a, int b, int c, float error, hkVector4 & v1, hkVector4 & v2, hkVector4 & v3) const
{
    hkVector4 vert0;
    hkVector4 vert1;
    hkVector4 vert2;
    vert0.set(static_cast<float>(m_vertices[a]), static_cast<float>(m_vertices[a + 1]), static_cast<float>(m_vertices[a + 2]), 0.0f);
    v1.setAddMul4(m_offset, vert0, error);

    vert1.set(static_cast<float>(m_vertices[b]), static_cast<float>(m_vertices[b + 1]), static_cast<float>(m_vertices[b + 2]), 0.0f);
    v2.setAddMul4(m_offset, vert1, error);

    vert2.set(static_cast<float>(m_vertices[c]), static_cast<float>(m_vertices[c + 1]), static_cast<float>(m_vertices[c + 2]), 0.0f);
    v3.setAddMul4(m_offset, vert2, error);
}

int hkpCompressedMeshShape::Chunk::getNumTriangles()
{
    int numTriangles = 0;
    int stripVertices = 0;

    for (int i = 0; i < m_stripLengths.getSize(); i++)
    {
        stripVertices += m_stripLengths[i];
        numTriangles += m_stripLengths[i] - 2;
    }

    numTriangles += (m_indices.getSize() - stripVertices) / 3;
    return numTriangles;
}

void hkpCompressedMeshShape::recalcAabb(hkAabb & out)
{
    out.setEmpty();
    for (int i = 0; i < m_chunks.getSize(); i++)
    {
        hkAabb aabb;
        m_chunks[i].calcAabb(m_error, aabb);
        out.includeAabb(aabb);
    }
}

int hkpCompressedMeshShape::isValidShapeKey(hkpShapeKey key)
{
    int chunkId = key >> m_bitsPerWIndex;
    int index = key & m_wIndexMask;
    int winding = index >> m_bitsPerIndex;
    index &= m_indexMask;

    if (chunkId == 0)
    {
        if (winding != 0)
        {
            return 1;
        }
    }
    else
    {
        chunkId--;
        if (chunkId >= m_chunks.getSize())
        {
            return 2;
        }

        Chunk & chunk = m_chunks[chunkId];
        int w;
        int result = chunk.getNextIndex(index - 1, w);
        if (result != index)
        {
            return 3;
        }
        if (w != winding)
        {
            return 4;
        }
    }

    return 0;
}

void hkpCompressedMeshShape::setWeldingInfo(hkpShapeKey key, short weldingInfo)
{
    int chunkId = key >> m_bitsPerWIndex;
    int index = key & m_wIndexMask;

    if (chunkId == 0)
    {
        m_bigTriangles[index].m_weldingInfo = weldingInfo;
    }
    else
    {
        chunkId--;
        index = key & m_indexMask;
        if (m_chunks[chunkId].m_reference != 0xffff)
        {
            chunkId = m_chunks[chunkId].m_reference;
        }
        m_chunks[chunkId].m_weldingInfo[index] = weldingInfo;
    }
}

void hkpCompressedMeshShape::initWeldingInfo(hkpWeldingUtility::WeldingType weldingType)
{
    m_weldingType = weldingType;
}

hkpMeshMaterial const * hkpCompressedMeshShape::getMaterial(hkpShapeKey childShapeKey)
{
    if (m_meshMaterials == HK_NULL)
    {
        return HK_NULL;
    }

    int chunkId = childShapeKey >> m_bitsPerWIndex;
    int bitsPerChunk;
    int maxChunks;
    int index = childShapeKey & m_indexMask;
    int materialIndex = 0;
    bitsPerChunk = 32 - m_bitsPerWIndex;
    maxChunks = (1 << bitsPerChunk) - 1;

    if (chunkId == 0)
    {
        materialIndex = m_bigTriangles[index].m_material;
    }
    else if (chunkId != maxChunks)
    {
        if (m_chunks[chunkId - 1].m_reference != 0xffff)
        {
            chunkId = m_chunks[chunkId - 1].m_reference;
        }
        else
        {
            chunkId--;
        }

        hkUint32 matInfo = m_chunks[chunkId].m_materialInfo;
        switch (m_materialType)
        {
        case MATERIAL_SINGLE_VALUE_PER_CHUNK:
            materialIndex = matInfo;
            break;
        case MATERIAL_FOUR_BYTES_PER_TRIANGLE:
            materialIndex = m_materials[matInfo + index];
            break;
        case MATERIAL_TWO_BYTES_PER_TRIANGLE:
            materialIndex = m_materials16[matInfo + index];
            break;
        case MATERIAL_ONE_BYTE_PER_TRIANGLE:
            materialIndex = m_materials8[matInfo + index];
            break;
        default:
            return HK_NULL;
        }
    }
    else
    {
        return HK_NULL;
    }

    return hkAddByteOffset(const_cast<hkpMeshMaterial *>(m_meshMaterials), materialIndex * m_materialStriding);
}

void hkpCompressedMeshShape::Chunk::getTriangle(int index, float error, hkVector4 & v1, hkVector4 & v2, hkVector4 & v3) const
{
    int a = m_indices[index] * 3;
    int b = m_indices[index + 1] * 3;
    int c = m_indices[index + 2] * 3;
    getTriangle(a, b, c, error, v1, v2, v3);
}

void hkpCompressedMeshShape::ConvexPiece::getVertices(float quantization, hkTransform const & transform, hkArray<hkVector4> & vertices) const
{
    vertices.setSize(m_vertices.getSize() / 3);
    for (int i = 0; i < m_vertices.getSize(); i += 3)
    {
        hkVector4 v;
        v.set(static_cast<float>(m_vertices[i]), static_cast<float>(m_vertices[i + 1]), static_cast<float>(m_vertices[i + 2]), 0.0f);
        v.setAddMul4(m_offset, v, quantization);
        v.setTransformedPos(transform, v);
        vertices[i / 3] = v;
    }
}

void hkpCompressedMeshShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpCompressedMeshShape const * thisObj = this;
    hkVector4 center;
    thisObj->m_bounds.getCenter(center);
    hkVector4 halfExtents;
    thisObj->m_bounds.getHalfExtents(halfExtents);
    hkAabbUtil::calcAabb(localToWorld, halfExtents, center, tolerance, out);
}

hkpShape const * hkpCompressedMeshShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    hkpCompressedMeshShape * thisObj = const_cast<hkpCompressedMeshShape *>(this);
    int chunkId = key >> thisObj->m_bitsPerWIndex;
    int index = key & thisObj->m_wIndexMask;
    int winding = index >> thisObj->m_bitsPerIndex;

    if (chunkId == ((1 << (32 - thisObj->m_bitsPerWIndex)) - 1))
    {
        hkTransform t;
        t = hkTransform::getIdentity();

        hkpConvexVerticesShape * ret = new (buffer) hkpConvexVerticesShape(thisObj->m_radius);

        if (m_convexPieces[index].m_transformIndex != 0xffff)
        {
            t = m_transforms[m_convexPieces[index].m_transformIndex];
        }
        if (m_convexPieces[index].m_reference != 0xffff)
        {
            index = m_convexPieces[index].m_reference;
        }

        ConvexPiece const * piece = &m_convexPieces[index];
        int numVertices = piece->m_vertices.getSize() / 3;
#line 600
        HK_ASSERT2(0x593f7a2f, numVertices <= MAX_CONVEX_VERTICES, " too many vertices in the convex piece");

        int v4Count = (numVertices + 3) & ~3;
        int numRotated = v4Count >> 2;

        {
            hkVector4 vBuf[4];
            hkUint16 const * pData = piece->m_vertices.begin();
            hkVector4 const * vOfs = &piece->m_offset;
            hkSimdReal vertIndex(thisObj->m_error);
            int vi = 0;

            for (int i = 0; i < numRotated; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    hkVector4 tmp;
                    tmp.set(static_cast<float>(pData[0]), static_cast<float>(pData[1]), static_cast<float>(pData[2]), 0.0f);
                    tmp.setAddMul4(*vOfs, tmp, vertIndex);
                    vBuf[j].setTransformedPos(t, tmp);
                    if (vi < numVertices - 1)
                    {
                        vi++;
                        pData += 3;
                    }
                }

                {
                    __vector4 mrg1 = __vmrghw(vBuf[0], vBuf[2]);
                    __vector4 mrg0 = __vmrghw(vBuf[1], vBuf[3]);
                    __vector4 mrg3 = __vmrglw(vBuf[0], vBuf[2]);
                    __vector4 mrg2 = __vmrglw(vBuf[1], vBuf[3]);
                    vBuf[0] = __vmrghw(mrg1, mrg0);
                    vBuf[1] = __vmrglw(mrg1, mrg0);
                    vBuf[2] = __vmrghw(mrg3, mrg2);
                    vBuf[3] = __vmrglw(mrg3, mrg2);
                }

                rotatedVertices[i].m_x = vBuf[0];
                rotatedVertices[i].m_y = vBuf[1];
                rotatedVertices[i].m_z = vBuf[2];
            }
        }

        ret->m_rotatedVertices.setOwnedData(rotatedVertices, numRotated, 8);
        ret->m_numVertices = numVertices;
        ret->m_convexPiece = piece;
        return ret;
    }

#line 648
    HK_ASSERT(0x73f97fa7, sizeof( hkpTriangleShape ) <= HK_SHAPE_BUFFER_SIZE);

    hkpTriangleShape * ts = new (buffer) hkpTriangleShape(hkConvexShapeDefaultRadius, 0, hkpWeldingUtility::WELDING_TYPE_NONE);
    ts->setWeldingType(thisObj->m_weldingType);

    if (chunkId == 0)
    {
#line 665
        HK_ASSERT2(0x593f7a2f, index >= 0 && index < thisObj->m_bigTriangles.getSize(), "hkpShapeKey invalid");
        ts->setWeldingInfo(thisObj->m_bigTriangles[index].m_weldingInfo);
        ts->setVertex(0, thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_a]);
        ts->setVertex(1, thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_b]);
        ts->setVertex(2, thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_c]);
        if (!(!hkpTriangleUtil::isDegenerate(thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_a], thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_b], thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_c], hkDefaultTriangleDegeneracyTolerance)))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "!hkpTriangleUtil::isDegenerate( thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_a], thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_b] , thisObj->m_bigVertices[thisObj->m_bigTriangles[index].m_c] )" << "\n";
            ostr << "degenerate triangle";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x593f7a2f, buf, __FILE_HAVOK__, 676))
            {
                __debugbreak();
            }
        }
    }
    else
    {
        index &= thisObj->m_indexMask;
        chunkId--;

        hkTransform t;
        t.setIdentity();
        if (m_chunks[chunkId].m_transformIndex != 0xffff)
        {
            t = m_transforms[m_chunks[chunkId].m_transformIndex];
        }
        if (m_chunks[chunkId].m_reference != 0xffff)
        {
            chunkId = m_chunks[chunkId].m_reference;
        }

        Chunk const * chunk = &m_chunks[chunkId];
        ts->setWeldingInfo(chunk->m_weldingInfo[index]);
#line 747
        HK_ASSERT2(0x593f7a2f, index >= 0 && index < chunk->m_indices.getSize() - 2, "hkpShapeKey invalid");

        int a = chunk->m_indices[index] * 3;
        int b = chunk->m_indices[index + 1] * 3;
        int c = chunk->m_indices[index + 2] * 3;

        hkVector4 va, p0, tri1;
        chunk->getTriangle(a, b, c, thisObj->m_error, va, p0, tri1);
        va.setTransformedPos(t, va);
        p0.setTransformedPos(t, p0);
        tri1.setTransformedPos(t, tri1);

        ts->setVertex(winding * 2, va);
        ts->setVertex(1, p0);
        ts->setVertex((winding ^ 1) * 2, tri1);
    }

    return ts;
}

/* ---------- private code */

/* ---------- reverse engineering */
