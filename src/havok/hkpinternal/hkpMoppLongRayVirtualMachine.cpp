/* ---------- headers */

#define HK_MOPPLONGRAYVM_INTERNAL
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpinternal/hkpMoppLongRayVirtualMachine.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpcollide/hkpShape.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppLongRayVirtualMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

extern "C" void hkpProcessFlyingColors(hkBool * enabled);
extern "C" float const hkUInt8ToReal[256];

/* ---------- globals */

static hkBool HK_flyingcolors_mopp(false);

/* ---------- public code */

#define HK_MOPP_COPY_QUERY \
    if (query != &localQuery) \
    { \
        localQuery = *query; \
        query = &localQuery; \
    }

void hkpMoppLongRayVirtualMachine::queryRayOnTree(
    QueryInt const * query, unsigned char const * code, QueryFloat * const queryFloat, int chunkOffset)
{
    if (!HK_flyingcolors_mopp)
    {
        hkpProcessFlyingColors(&HK_flyingcolors_mopp);
        if (!HK_flyingcolors_mopp)
        {
            return;
        }
    }

    QueryInt localQuery;
    for (;;)
    {
        unsigned int hi;
        float toVal;
        {
            int command = *code;
            {
                float lower;
                {
                    float upper;
                    {
                        int offsetRight;
                        {
                            unsigned int primitiveId;
                            int axis = 999;
                            {
                                float fromVal;
                                int offsetLeft;

        switch (command)
        {
        case 0x13:
            upper = static_cast<float>(code[1] << 1);
            lower = static_cast<float>(code[2] << 1);
            fromVal = queryFloat->m_p[0](1) + queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](1) + queryFloat->m_p[1](2);
            goto split;
        case 0x14:
            upper = static_cast<float>((code[1] << 1) - 255);
            lower = static_cast<float>((code[2] << 1) - 255);
            fromVal = queryFloat->m_p[0](1) - queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](1) - queryFloat->m_p[1](2);
            goto split;
        case 0x15:
            upper = static_cast<float>(code[1] << 1);
            lower = static_cast<float>(code[2] << 1);
            fromVal = queryFloat->m_p[0](0) + queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](0) + queryFloat->m_p[1](2);
            goto split;
        case 0x16:
            upper = static_cast<float>((code[1] << 1) - 255);
            lower = static_cast<float>((code[2] << 1) - 255);
            fromVal = queryFloat->m_p[0](0) - queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](0) - queryFloat->m_p[1](2);
            goto split;
        case 0x17:
            upper = static_cast<float>(code[1] << 1);
            lower = static_cast<float>(code[2] << 1);
            fromVal = queryFloat->m_p[0](0) + queryFloat->m_p[0](1);
            toVal = queryFloat->m_p[1](0) + queryFloat->m_p[1](1);
            goto split;
        case 0x18:
            upper = static_cast<float>((code[1] << 1) - 255);
            lower = static_cast<float>((code[2] << 1) - 255);
            fromVal = queryFloat->m_p[0](0) - queryFloat->m_p[0](1);
            toVal = queryFloat->m_p[1](0) - queryFloat->m_p[1](1);
            goto split;
        case 0x19:
            upper = static_cast<float>(code[1] * 3);
            lower = static_cast<float>(code[2] * 3);
            fromVal = queryFloat->m_p[0](0) + queryFloat->m_p[0](1) + queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](0) + queryFloat->m_p[1](1) + queryFloat->m_p[1](2);
            goto split;
        case 0x1a:
            upper = static_cast<float>(code[1] * 3 - 255);
            lower = static_cast<float>(code[2] * 3 - 255);
            fromVal = queryFloat->m_p[0](0) + queryFloat->m_p[0](1) - queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](0) + queryFloat->m_p[1](1) - queryFloat->m_p[1](2);
            goto split;
        case 0x1b:
            upper = static_cast<float>(code[1] * 3 - 255);
            lower = static_cast<float>(code[2] * 3 - 255);
            fromVal = queryFloat->m_p[0](0) - queryFloat->m_p[0](1) + queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](0) - queryFloat->m_p[1](1) + queryFloat->m_p[1](2);
            goto split;
        case 0x1c:
            upper = static_cast<float>(code[1] * 3 - 510);
            lower = static_cast<float>(code[2] * 3 - 510);
            fromVal = queryFloat->m_p[0](0) - queryFloat->m_p[0](1) - queryFloat->m_p[0](2);
            toVal = queryFloat->m_p[1](0) - queryFloat->m_p[1](1) - queryFloat->m_p[1](2);
            goto split;
        case 0x20: case 0x21: case 0x22:
            axis = command - 0x20;
            lower = hkUInt8ToReal[code[1]];
            upper = lower + 1.0f;
            fromVal = (&queryFloat->m_p[0](0))[axis];
            toVal = (&queryFloat->m_p[1](0))[axis];
            code += 3;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto splitCheck;
        case 0x23: case 0x24: case 0x25:
            axis = command - 0x23;
            upper = hkUInt8ToReal[code[1]];
            lower = hkUInt8ToReal[code[2]];
            fromVal = (&queryFloat->m_p[0](0))[axis];
            toVal = (&queryFloat->m_p[1](0))[axis];
            offsetLeft = (code[3] << 8) + code[4];
            code += 7;
            offsetRight = (code[-2] << 8) + code[-1];
            goto splitCheck;
        case 0x10: case 0x11: case 0x12:
            axis = command - 0x10;
            upper = hkUInt8ToReal[code[1]];
            lower = hkUInt8ToReal[code[2]];
            fromVal = (&queryFloat->m_p[0](0))[axis];
            toVal = (&queryFloat->m_p[1](0))[axis];
        split:
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
        splitCheck:
        {
            if (toVal < lower && fromVal < lower)
            {
                code += offsetLeft;
                continue;
            }
            code += offsetRight;
            if (fromVal > upper && toVal > upper)
            {
                continue;
            }
            float d[2][2];
            d[0][1] = fromVal - upper;
            d[0][0] = fromVal - lower;
            d[1][1] = toVal - upper;
            d[1][0] = toVal - lower;
            QueryFloat subQuery;
            subQuery.m_p[0] = queryFloat->m_p[0];
            subQuery.m_p[1] = queryFloat->m_p[1];
            if (d[0][1] < d[1][1])
            {
                if (d[0][1] * d[1][1] < 0.0f)
                {
                    float t = d[0][1] / (d[0][1] - d[1][1]);
                    subQuery.m_p[1].setInterpolate4(queryFloat->m_p[0], queryFloat->m_p[1], t);
                }
                queryRayOnTree(query, code - offsetRight + offsetLeft, &subQuery, chunkOffset);
                if (d[0][0] * d[1][0] < 0.0f)
                {
                    float t = d[0][0] / (d[0][0] - d[1][0]);
                    queryFloat->m_p[0].setInterpolate4(queryFloat->m_p[0], queryFloat->m_p[1], t);
                }
                if (m_earlyOutHitFraction < 1.0f)
                {
                    hkVector4 p;
                    float earlyOut = m_earlyOutHitFraction;
                    p.setInterpolate4(m_input.m_from, m_input.m_to, earlyOut);
                    queryFloat->m_p[1].setSub4(p, m_mopp->m_info.m_offset);
                    queryFloat->m_p[1].mul4(query->m_scale);
                    queryFloat->m_p[1].sub4(query->m_offset);
                    if (axis < 3 && (&queryFloat->m_p[1](0))[axis] < lower)
                    {
                        return;
                    }
                }
                continue;
            }
            else
            {
                if (d[0][0] * d[1][0] < 0.0f)
                {
                    float t = d[0][0] / (d[0][0] - d[1][0]);
                    subQuery.m_p[1].setInterpolate4(queryFloat->m_p[0], queryFloat->m_p[1], t);
                }
                queryRayOnTree(query, code, &subQuery, chunkOffset);
                if (d[0][1] * d[1][1] < 0.0f)
                {
                    float t = d[0][1] / (d[0][1] - d[1][1]);
                    queryFloat->m_p[0].setInterpolate4(queryFloat->m_p[0], queryFloat->m_p[1], t);
                }
                if (m_earlyOutHitFraction < 1.0f)
                {
                    hkVector4 p;
                    float earlyOut = m_earlyOutHitFraction;
                    p.setInterpolate4(m_input.m_from, m_input.m_to, earlyOut);
                    queryFloat->m_p[1].setSub4(p, m_mopp->m_info.m_offset);
                    queryFloat->m_p[1].mul4(query->m_scale);
                    queryFloat->m_p[1].sub4(query->m_offset);
                    if (axis < 3 && (&queryFloat->m_p[1](0))[axis] > upper)
                    {
                        return;
                    }
                }
                code = (code - offsetRight) + offsetLeft;
                continue;
            }
        }
        case 0x29: case 0x2a: case 0x2b:
            axis = command - 0x29;
            lower = static_cast<float>(read24(code + 1)) * m_invScale;
            upper = static_cast<float>(read24(code + 4)) * m_invScale;
            lower = lower * query->m_scale;
            upper = upper * query->m_scale;
            lower -= query->m_offset(axis);
            upper -= query->m_offset(axis);
            code += 7;
            goto filter;
        case 0x26: case 0x27: case 0x28:
            axis = command - 0x26;
            lower = hkUInt8ToReal[code[1]];
            upper = hkUInt8ToReal[code[2]];
            code += 3;
        filter:
        {
            fromVal = queryFloat->m_p[0](axis);
            toVal = queryFloat->m_p[1](axis);
            int flip;
            if (fromVal < toVal)
            {
                if (toVal < lower || fromVal > upper)
                {
                    return;
                }
                flip = 0;
            }
            else
            {
                if (fromVal < lower || toVal > upper)
                {
                    return;
                }
                flip = 1;
            }
            hkVector4 toCopy;
            hkVector4 fromCopy;
            reinterpret_cast<__vector4 &>(fromCopy) = reinterpret_cast<__vector4 const &>(queryFloat->m_p[0]);
            reinterpret_cast<__vector4 &>(toCopy) = reinterpret_cast<__vector4 const &>(queryFloat->m_p[1]);
            {
                float dToUpper = fromVal - upper;
                float dFromUpper = toVal - upper;
                if (dToUpper * dFromUpper < 0.0f)
                {
                    float t = dToUpper / (dToUpper - dFromUpper);
                    queryFloat->m_p[1 - flip].setInterpolate4(fromCopy, toCopy, t);
                }
            }
            {
                float dToLower;
                float dFromLower;
                dFromLower = fromVal - lower;
                dToLower = toVal - lower;
                if (dFromLower * dToLower < 0.0f)
                {
                    float t = dFromLower / (dFromLower - dToLower);
                    queryFloat->m_p[flip].setInterpolate4(fromCopy, toCopy, t);
                }
            }
            continue;
        }
        case 5:
            primitiveId = code[1];
            code += 2;
            code += primitiveId;
            continue;
        case 6:
            hi = code[1];
            primitiveId = code[2];
            code += 3;
            code += (hi << 8) + primitiveId;
            continue;
        case 7:
        {
            hi = code[1];
            unsigned int mid = code[2];
            primitiveId = code[3];
            code += 4;
            code += (hi << 16) + (mid << 8) + primitiveId;
            continue;
        }
        case 0x0c:
        {
            unsigned int chunkIndex = (code[1] << 8) | code[2];
            chunkOffset = chunkIndex * HK_MOPP_CHUNK_SIZE;
            goto jumpChunk;
        }
        case 0x70:
            chunkOffset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
        jumpChunk:
        {
            unsigned char const * newCode = m_mopp->m_data.begin() + chunkOffset;
            code = newCode;
            continue;
        }
        case 0x0d:
            code += 5;
            continue;
        case 1: case 2: case 3: case 4:
        {
            int shift = command;
            hkVector4 offset;
            offset.set(hkUInt8ToReal[code[1]], hkUInt8ToReal[code[2]], hkUInt8ToReal[code[3]], 0.0f);
            float scale = static_cast<float>(1 << shift);
            queryFloat->m_p[0].sub4(offset);
            queryFloat->m_p[1].sub4(offset);
            queryFloat->m_p[0].mul4(scale);
            queryFloat->m_p[1].mul4(scale);
            localQuery.m_offset.setAdd4(query->m_offset, offset);
            localQuery.m_offset.mul4(scale);
            localQuery.m_shift = query->m_shift + shift;
            localQuery.m_scale = query->m_scale * scale;
            for (int i = 0; i < 1; ++i)
            {
                localQuery.m_properties[i] = query->m_properties[i];
            }
            localQuery.m_primitiveOffset = query->m_primitiveOffset;
            query = &localQuery;
            code += 4;
            continue;
        }
        case 0:
            return;
        case 0x50:
            primitiveId = code[1];
            goto terminal;
        case 0x51:
            hi = code[1];
            hi <<= 8;
            primitiveId = code[2];
            primitiveId += hi;
            goto terminal;
        case 0x52:
            primitiveId = code[1];
            primitiveId <<= 16;
            hi = code[2];
            hi <<= 8;
            hi += code[3];
            primitiveId += hi;
            goto terminal;
        case 0x53:
            primitiveId = code[1];
            primitiveId <<= 24;
            hi = code[2];
            hi <<= 16;
            primitiveId += hi;
            hi = code[3];
            primitiveId += code[4];
            hi <<= 8;
            primitiveId += hi;
            goto terminal;
        case 0x30: case 0x31: case 0x32: case 0x33:
        case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b:
        case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43:
        case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b:
        case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            primitiveId = command - 0x30;
        terminal:
            primitiveId += query->m_primitiveOffset;
            {
                int chunkIndex = chunkOffset >> 9;
                {
                    unsigned int id = ((chunkIndex << 8) & m_chunkMask) | primitiveId;
                    addHit(id, query->m_properties);
                }
            }
            return;
        case 0x09:
        {
            unsigned int offset = code[1];
            HK_MOPP_COPY_QUERY
            localQuery.m_primitiveOffset += offset;
            code += 2;
            continue;
        }
        case 0x0a:
        {
            unsigned int offset = (code[1] << 8) + code[2];
            HK_MOPP_COPY_QUERY
            localQuery.m_primitiveOffset += offset;
            code += 3;
            continue;
        }
        case 0x0b:
        {
            unsigned int offset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
            HK_MOPP_COPY_QUERY
            localQuery.m_primitiveOffset = offset;
            code += 5;
            continue;
        }
        case 0x60: case 0x61: case 0x62: case 0x63:
        {
            unsigned int savedProperty;
            {
                unsigned int index = code[0] - 0x60;
                unsigned int value = code[1];
                code += 2;
                localQuery.m_properties[index] = value;
            }
        setProperty:
            savedProperty = localQuery.m_properties[0];
            HK_MOPP_COPY_QUERY
            localQuery.m_properties[0] = savedProperty;
            continue;
        }
        case 0x64: case 0x65: case 0x66: case 0x67:
        {
            unsigned int index = code[0] - 0x64;
            unsigned int value = (code[1] << 8) + code[2];
            localQuery.m_properties[index] = value;
            code += 3;
            goto setProperty;
        }
        case 0x68: case 0x69: case 0x6a: case 0x6b:
        {
            unsigned int index = code[0] - 0x68;
            unsigned int value = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
            localQuery.m_properties[index] = value;
            code += 5;
            goto setProperty;
        }
        default:
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "Unknown command - This mopp data has been corrupted (check for memory trashing), "
                    "or an hkpMoppBvTreeShape has been pointed at invalid mopp data.\n";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, 554))
            {
                __debugbreak();
            }
            break;
        }
        }
        }
        }
        }
        }
        }
        }
        }
}

#undef HK_MOPP_COPY_QUERY

hkBool hkpMoppLongRayVirtualMachine::queryLongRay(
    hkpShapeContainer const * container,
    hkpMoppCode const * code,
    hkpShapeRayCastInput const & input,
    hkpShapeRayCastOutput & output)
{
    m_shapeContainer = container;
    m_rayResultPtr = &output;
    m_earlyOutHitFraction = 1.0f;
    queryLongRaySub(code, input);
    return m_hit;
}

void hkpMoppLongRayVirtualMachine::queryLongRay(
    hkpShapeContainer const * container,
    hkpMoppCode const * code,
    hkpShapeRayCastInput const & input,
    hkpCdBody const & body,
    hkpRayHitCollector & collector)
{
    m_shapeContainer = container;
    m_rayResultPtr = 0;
    m_parent = &body;
    m_collector = &collector;
    m_earlyOutHitFraction = m_collector->m_earlyOutHitFraction;
    queryLongRaySub(code, input);
}

void hkpMoppLongRayVirtualMachine::addHit(unsigned int primitiveId, unsigned int const properties[])
{
    hkpShapeBuffer buffer;
    hkpShape const * child = m_shapeContainer->getChildShape(primitiveId, buffer);
    if (m_input.m_rayShapeCollectionFilter &&
        !m_input.m_rayShapeCollectionFilter->isCollisionEnabled(m_input, *child, *m_shapeContainer, primitiveId))
    {
        return;
    }

    if (m_rayResultPtr)
    {
        m_rayResultPtr->changeLevel(1);
        hkBool hit = child->castRay(m_input, *m_rayResultPtr);
        m_rayResultPtr->changeLevel(-1);
        if (hit)
        {
            m_hit = hit;
            m_earlyOutHitFraction = m_rayResultPtr->m_hitFraction;
            m_rayResultPtr->setKey(primitiveId);
        }
    }
    else
    {
        hkpCdBody childBody(m_parent);
        childBody.setShape(child, primitiveId);
        child->castRayWithCollector(m_input, childBody, *m_collector);
        m_earlyOutHitFraction = m_collector->m_earlyOutHitFraction;
    }
}

void hkpMoppLongRayVirtualMachine::queryLongRaySub(hkpMoppCode const * code, hkpShapeRayCastInput const & input)
{
    m_mopp = code;
    unsigned char const * data;
    QueryFloat queryFloat;
    data = &m_mopp->m_data[0];
    {
        __declspec(align(16)) QueryInt query;
        query.m_offset.setZero4();
        m_invScale = 1.0f / m_mopp->m_info.getScale();
        query.m_scale = m_mopp->m_info.getScale() / 65536.0f;

        queryFloat.m_p[0].setSub4(input.m_from, code->m_info.m_offset);
        queryFloat.m_p[1].setSub4(input.m_to, code->m_info.m_offset);
        queryFloat.m_p[0].mul4(query.m_scale);
        queryFloat.m_p[1].mul4(query.m_scale);

        m_input = input;
        m_hit = false;
        query.m_primitiveOffset = 0;
        query.m_shift = 0;
        for (int i = 0; i < 1; ++i)
        {
            query.m_properties[i] = 0;
        }
        m_chunkMask = (*data == 0x0d) ? -1 : 0;
        queryRayOnTree(&query, data, &queryFloat, 0);
    }
}
