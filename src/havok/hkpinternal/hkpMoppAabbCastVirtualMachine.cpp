/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkbase/hkMath.h"
#include "havok/hkpinternal/hkpMoppAabbCastVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpcollide/hkpMoppBvTreeShape.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppAabbCastVirtualMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern "C" void hkpProcessFlyingColors(hkBool * enabled);
static hkBool HK_flyingcolors_mopp(false);

/* ---------- public code */

#define HK_MOPP_COPY_QUERY \
    if (queryInt != &localQuery) \
    { \
        localQuery = *queryInt; \
        queryInt = &localQuery; \
    }

void hkpMoppAabbCastVirtualMachine::queryRayOnTree(
    const hkpMoppAabbCastVirtualMachineQueryInt * queryInt,
    const unsigned char * code,
    hkpMoppAabbCastVirtualMachineQueryFloat * const ray,
    int chunkOffset)
{
    hkpMoppAabbCastVirtualMachineQueryInt localQuery;
    for (;;)
    {
        unsigned int high;
        float toCoord;
        int command = *code;
        float planeLo;
        float upper;
        unsigned int rightSkip;
        unsigned int offset;
        int splitAxis = 999;
        float startCoord;
        unsigned int offsetLeft;

        switch (command)
        {
        case 0x13:
        {
            upper = static_cast<float>(code[1] << 1);
            planeLo = static_cast<float>(code[2] << 1);
            float halfExt = 2.0f * (queryInt->m_halfExtents(1) + queryInt->m_halfExtents(2));
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(1) + ray[0].m_pos(2);
            toCoord = ray[1].m_pos(1) + ray[1].m_pos(2);
            goto split_10;
        }
        case 0x14:
        {
            upper = static_cast<float>((code[1] << 1) - 255);
            planeLo = static_cast<float>((code[2] << 1) - 255);
            float halfExt = 2.0f * (queryInt->m_halfExtents(1) + queryInt->m_halfExtents(2));
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(1) - ray[0].m_pos(2);
            toCoord = ray[1].m_pos(1) - ray[1].m_pos(2);
            goto split_10;
        }
        case 0x15:
        {
            upper = static_cast<float>(code[1] << 1);
            planeLo = static_cast<float>(code[2] << 1);
            float halfExt = 2.0f * (queryInt->m_halfExtents(0) + queryInt->m_halfExtents(2));
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) + ray[0].m_pos(2);
            toCoord = ray[1].m_pos(0) + ray[1].m_pos(2);
            goto split_10;
        }
        case 0x16:
        {
            upper = static_cast<float>((code[1] << 1) - 255);
            planeLo = static_cast<float>((code[2] << 1) - 255);
            float halfExt = 2.0f * (queryInt->m_halfExtents(0) + queryInt->m_halfExtents(2));
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) - ray[0].m_pos(2);
            toCoord = ray[1].m_pos(0) - ray[1].m_pos(2);
            goto split_10;
        }
        case 0x17:
        {
            upper = static_cast<float>(code[1] << 1);
            planeLo = static_cast<float>(code[2] << 1);
            float halfExt = 2.0f * (queryInt->m_halfExtents(0) + queryInt->m_halfExtents(1));
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) + ray[0].m_pos(1);
            toCoord = ray[1].m_pos(0) + ray[1].m_pos(1);
            goto split_10;
        }
        case 0x18:
        {
            upper = static_cast<float>((code[1] << 1) - 255);
            planeLo = static_cast<float>((code[2] << 1) - 255);
            float halfExt = 2.0f * (queryInt->m_halfExtents(0) + queryInt->m_halfExtents(1));
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) - ray[0].m_pos(1);
            toCoord = ray[1].m_pos(0) - ray[1].m_pos(1);
            goto split_10;
        }
        case 0x19:
        {
            upper = static_cast<float>(code[1] * 3);
            planeLo = static_cast<float>(code[2] * 3);
            float halfExt = queryInt->m_radius;
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) + ray[0].m_pos(1) + ray[0].m_pos(2);
            toCoord = ray[1].m_pos(0) + ray[1].m_pos(1) + ray[1].m_pos(2);
            goto split_10;
        }
        case 0x1a:
        {
            upper = static_cast<float>(code[1] * 3 - 255);
            planeLo = static_cast<float>(code[2] * 3 - 255);
            float halfExt = queryInt->m_radius;
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) + ray[0].m_pos(1) - ray[0].m_pos(2);
            toCoord = ray[1].m_pos(0) + ray[1].m_pos(1) - ray[1].m_pos(2);
            goto split_10;
        }
        case 0x1b:
        {
            upper = static_cast<float>(code[1] * 3 - 255);
            planeLo = static_cast<float>(code[2] * 3 - 255);
            float halfExt = queryInt->m_radius;
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) - ray[0].m_pos(1) + ray[0].m_pos(2);
            toCoord = ray[1].m_pos(0) - ray[1].m_pos(1) + ray[1].m_pos(2);
            goto split_10;
        }
        case 0x1c:
        {
            upper = static_cast<float>(code[1] * 3 - 510);
            planeLo = static_cast<float>(code[2] * 3 - 510);
            float halfExt = queryInt->m_radius;
            planeLo -= halfExt;
            upper += halfExt;
            startCoord = ray[0].m_pos(0) - ray[0].m_pos(1) - ray[0].m_pos(2);
            toCoord = ray[1].m_pos(0) - ray[1].m_pos(1) - ray[1].m_pos(2);
            goto split_10;
        }
        case 0x20:
        case 0x21:
        case 0x22:
        {
            splitAxis = command - 0x20;
            planeLo = static_cast<float>(code[1]);
            upper = planeLo + 1.0f;
            planeLo -= queryInt->m_halfExtents(splitAxis);
            upper += queryInt->m_halfExtents(splitAxis);
            startCoord = (&ray[0].m_pos(0))[splitAxis];
            toCoord = (&ray[1].m_pos(0))[splitAxis];
            code += 3;
            offsetLeft = 0;
            rightSkip = code[-1];
            goto split;
        }
        case 0x23:
        case 0x24:
        case 0x25:
        {
            splitAxis = command - 0x23;
            upper = static_cast<float>(code[1]);
            planeLo = static_cast<float>(code[2]);
            planeLo -= queryInt->m_halfExtents(splitAxis);
            upper += queryInt->m_halfExtents(splitAxis);
            startCoord = (&ray[0].m_pos(0))[splitAxis];
            toCoord = (&ray[1].m_pos(0))[splitAxis];
            offsetLeft = (code[3] << 8) + code[4];
            code += 7;
            rightSkip = (code[-2] << 8) + code[-1];
            goto split;
        }
        case 0x10:
        case 0x11:
        case 0x12:
        {
            splitAxis = command - 0x10;
            upper = static_cast<float>(code[1]);
            planeLo = static_cast<float>(code[2]);
            planeLo -= queryInt->m_halfExtents(splitAxis);
            upper += queryInt->m_halfExtents(splitAxis);
            startCoord = (&ray[0].m_pos(0))[splitAxis];
            toCoord = (&ray[1].m_pos(0))[splitAxis];
        split_10:
            code += 4;
            offsetLeft = 0;
            rightSkip = code[-1];
        split:
            if (toCoord < planeLo && startCoord < planeLo)
            {
                code += offsetLeft;
                continue;
            }
            code += rightSkip;
            if (startCoord > upper && toCoord > upper)
            {
                continue;
            }
            {
                float startUpperD = startCoord - upper;
                float startLowerD = startCoord - planeLo;
                float endUpperD = toCoord - upper;
                float endLowerD = toCoord - planeLo;
                hkpMoppAabbCastVirtualMachineQueryFloat localRay[2];
                localRay[0].m_pos = ray[0].m_pos;
                localRay[1].m_pos = ray[1].m_pos;
                if (startUpperD < endUpperD)
                {
                    if (startUpperD * endUpperD < 0.0f)
                    {
                        float t = startUpperD / (startUpperD - endUpperD);
                        localRay[1].m_pos.setInterpolate4(ray[0].m_pos, ray[1].m_pos, t);
                    }
                    queryRayOnTree(queryInt, code - rightSkip + offsetLeft, localRay, chunkOffset);
                    if (startLowerD * endLowerD < 0.0f)
                    {
                        float t = startLowerD / (startLowerD - endLowerD);
                        ray[0].m_pos.setInterpolate4(ray[0].m_pos, ray[1].m_pos, t);
                    }
                    if (m_earlyOutDistance < m_startEarlyOutDistance)
                    {
                        m_startEarlyOutDistance = m_earlyOutDistance;
                        hkVector4 pos;
                        {
                            float t = m_earlyOutDistance;
                            pos.setInterpolate4(m_input->m_from, m_input->m_to, t);
                        }
                        ray[1].m_pos.setSub4(pos, m_code->m_info.m_offset);
                        ray[1].m_pos.mul4(queryInt->m_scale);
                        ray[1].m_pos.sub4(queryInt->m_offset);
                        if (splitAxis < 3 && (&ray[1].m_pos(0))[splitAxis] < planeLo)
                        {
                            return;
                        }
                    }
                    continue;
                }
                else
                {
                    if (startLowerD * endLowerD < 0.0f)
                    {
                        float t = startLowerD / (startLowerD - endLowerD);
                        localRay[1].m_pos.setInterpolate4(ray[0].m_pos, ray[1].m_pos, t);
                    }
                    queryRayOnTree(queryInt, code, localRay, chunkOffset);
                    if (startUpperD * endUpperD < 0.0f)
                    {
                        float t = startUpperD / (startUpperD - endUpperD);
                        ray[0].m_pos.setInterpolate4(ray[0].m_pos, ray[1].m_pos, t);
                    }
                    if (m_earlyOutDistance < m_startEarlyOutDistance)
                    {
                        m_startEarlyOutDistance = m_earlyOutDistance;
                        hkVector4 pos;
                        {
                            float t = m_earlyOutDistance;
                            pos.setInterpolate4(m_input->m_from, m_input->m_to, t);
                        }
                        ray[1].m_pos.setSub4(pos, m_code->m_info.m_offset);
                        ray[1].m_pos.mul4(queryInt->m_scale);
                        ray[1].m_pos.sub4(queryInt->m_offset);
                        if (splitAxis < 3 && (&ray[1].m_pos(0))[splitAxis] > upper)
                        {
                            return;
                        }
                    }
                    code = code - rightSkip + offsetLeft;
                    continue;
                }
            }
        }
        case 0x29:
        case 0x2a:
        case 0x2b:
        {
            splitAxis = command - 0x29;
            planeLo = static_cast<float>(read24(code + 1)) * m_scale;
            upper = static_cast<float>(read24(code + 4)) * m_scale;
            planeLo *= queryInt->m_scale;
            upper *= queryInt->m_scale;
            planeLo -= queryInt->m_offset(splitAxis);
            upper -= queryInt->m_offset(splitAxis);
            planeLo -= queryInt->m_halfExtents(splitAxis);
            upper += queryInt->m_halfExtents(splitAxis);
            code += 7;
            goto filter;
        }
        case 0x26:
        case 0x27:
        case 0x28:
        {
            splitAxis = command - 0x26;
            planeLo = static_cast<float>(code[1]);
            upper = static_cast<float>(code[2]);
            planeLo -= queryInt->m_halfExtents(splitAxis);
            upper += queryInt->m_halfExtents(splitAxis);
            code += 3;
        filter:
            startCoord = ray[0].m_pos(splitAxis);
            toCoord = ray[1].m_pos(splitAxis);
            hkVector4 origEnd;
            {
                hkVector4 origStart;
                {
                    int nearIdx;
                    if (startCoord < toCoord)
                    {
                        if (toCoord < planeLo || startCoord > upper)
                        {
                            return;
                        }
                        nearIdx = 0;
                    }
                    else
                    {
                        if (startCoord < planeLo || toCoord > upper)
                        {
                            return;
                        }
                        nearIdx = 1;
                    }
                    reinterpret_cast<__vector4 &>(origStart) = reinterpret_cast<const __vector4 &>(ray[0].m_pos);
                    reinterpret_cast<__vector4 &>(origEnd) = reinterpret_cast<const __vector4 &>(ray[1].m_pos);
                    {
                        float upperStart = startCoord - upper;
                        float upperEnd = toCoord - upper;
                        if (upperStart * upperEnd < 0.0f)
                        {
                            float t = upperStart / (upperStart - upperEnd);
                            ray[1 - nearIdx].m_pos.setInterpolate4(origStart, origEnd, t);
                        }
                    }
                    {
                        float d2 = startCoord - planeLo;
                        float d3 = toCoord - planeLo;
                        if (d2 * d3 < 0.0f)
                        {
                            float t = d2 / (d2 - d3);
                            ray[nearIdx].m_pos.setInterpolate4(origStart, origEnd, t);
                        }
                    }
                }
            }
            continue;
        }
        case 0x05:
        {
            offset = code[1];
            code += 2;
            code += offset;
            continue;
        }
        case 0x06:
        {
            high = code[1];
            offset = code[2];
            code += 3;
            code += (high << 8) + offset;
            continue;
        }
        case 0x07:
        {
            high = code[1];
            unsigned int mid = code[2];
            offset = code[3];
            code += 4;
            code += (high << 16) + (mid << 8) + offset;
            continue;
        }
        case 0x0c:
        {
            unsigned int off = (code[1] << 8) | code[2];
            chunkOffset = off << 9;
            goto jump_chunk;
        }
        case 0x70:
        {
            chunkOffset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
        jump_chunk:
        {
            const unsigned char * nextCode = m_code->m_data.begin() + chunkOffset;
            code = nextCode;
            continue;
        }
        }
        case 0x0d:
        {
            code += 5;
            continue;
        }
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x04:
        {
            int shift = command;
            hkVector4 offsetVec;
            hkVector4 rescaleVec;
            offsetVec.set(static_cast<float>(code[1]), static_cast<float>(code[2]), static_cast<float>(code[3]), 0.0f);
            float scale = static_cast<float>(1 << shift);
            rescaleVec.setAll3(scale);
            ray[0].m_pos.sub4(offsetVec);
            ray[1].m_pos.sub4(offsetVec);
            ray[0].m_pos.mul4(rescaleVec);
            ray[1].m_pos.mul4(rescaleVec);
            localQuery.m_offset.setAdd4(queryInt->m_offset, offsetVec);
            localQuery.m_offset.mul4(rescaleVec);
            localQuery.m_shift = queryInt->m_shift + shift;
            localQuery.m_scale = queryInt->m_scale * scale;
            localQuery.m_halfExtents.setMul4(rescaleVec, queryInt->m_halfExtents);
            localQuery.m_radius = queryInt->m_radius * scale;
            for (int i = 0; i < 1; ++i)
            {
                localQuery.m_properties[i] = queryInt->m_properties[i];
            }
            localQuery.m_primitiveOffset = queryInt->m_primitiveOffset;
            queryInt = &localQuery;
            code += 4;
            continue;
        }
        case 0x00:
            return;
        case 0x50:
            offset = code[1];
            goto terminal;
        case 0x51:
            high = code[1];
            high <<= 8;
            offset = code[2];
            offset += high;
            goto terminal;
        case 0x52:
            offset = code[1];
            offset <<= 16;
            high = code[2];
            high <<= 8;
            high += code[3];
            offset += high;
            goto terminal;
        case 0x53:
            offset = code[1];
            offset <<= 24;
            high = code[2];
            high <<= 16;
            offset += high;
            high = code[3];
            offset += code[4];
            high <<= 8;
            offset += high;
            goto terminal;
        case 0x30: case 0x31: case 0x32: case 0x33:
        case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b:
        case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43:
        case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b:
        case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            offset = command - 0x30;
        terminal:
        {
            offset += queryInt->m_primitiveOffset;
            unsigned int chunkId = chunkOffset >> 9;
            unsigned int hitId = ((chunkId << 8) & m_useChunks) | offset;
            addHit(hitId, queryInt->m_properties, 0);
            return;
        }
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
#line 521
            HK_ERROR(0x1298fedd, "Unknown command - This mopp data has been corrupted (check for memory trashing), or an hkpMoppBvTreeShape has been pointed at invalid mopp data.\n");
        }
        }
    }
}

#undef HK_MOPP_COPY_QUERY

void hkpMoppAabbCastVirtualMachine::aabbCast(
    const hkpAabbCastInput & input,
    hkpCdPointCollector & collector,
    hkpCdPointCollector * startCollector)
{
    if (!HK_flyingcolors_mopp)
    {
        hkpProcessFlyingColors(&HK_flyingcolors_mopp);
        if (!HK_flyingcolors_mopp)
        {
            return;
        }
    }

    m_input = &input;
    const hkpMoppBvTreeShape * bvTreeShape = static_cast<const hkpMoppBvTreeShape *>(m_input->m_bodyB->getShape());
    m_code = bvTreeShape->getMoppCode();
    m_collector = &collector;
    m_startCollector = startCollector;
    m_shapeType = input.m_bodyA->getShape()->getType();
    m_earlyOutDistance = 1.0f;
    m_startEarlyOutDistance = m_earlyOutDistance;

    {
        __declspec(align(16)) hkpMoppAabbCastVirtualMachineQueryFloat ray[2];
        const unsigned char * data = &m_code->m_data[0];

        {
            __declspec(align(16)) hkpMoppAabbCastVirtualMachineQueryInt queryInt;
            queryInt.m_offset.setZero4();
            m_scale = 1.0f / m_code->m_info.getScale();
            queryInt.m_scale = m_code->m_info.getScale() / 65536.0f;
            queryInt.m_halfExtents.setMul4(queryInt.m_scale, input.m_halfExtents);
            queryInt.m_radius = input.m_halfExtents.horizontalAdd3();
            queryInt.m_radius = queryInt.m_radius * 3.0f;

            ray[0].m_pos.setSub4(input.m_from, m_code->m_info.m_offset);
            ray[1].m_pos.setSub4(input.m_to, m_code->m_info.m_offset);
            ray[0].m_pos.mul4(queryInt.m_scale);
            ray[1].m_pos.mul4(queryInt.m_scale);

            queryInt.m_primitiveOffset = 0;
            queryInt.m_shift = 0;
            for (int i = 0; i < 1; ++i)
            {
                queryInt.m_properties[i] = 0;
            }

            m_useChunks = (*data == 0x0d) ? -1 : 0;
            queryRayOnTree(&queryInt, data, ray, 0);
        }
    }
}

void hkpMoppAabbCastVirtualMachine::addHit(unsigned int hitId, const unsigned int properties[], unsigned long flags)
{
    const hkpShapeContainer * shapeContainer = 0;
    __declspec(align(16)) hkpShapeBuffer buffer;
    {
        const hkpMoppBvTreeShape * moppShape = static_cast<const hkpMoppBvTreeShape *>(m_input->m_bodyB->getShape());
        shapeContainer = moppShape->getShapeCollection();
    }
    const hkpShape * shape = shapeContainer->getChildShape(hitId, buffer);
    if (!m_input->m_collisionInput->m_filter->isCollisionEnabled(*m_input->m_collisionInput, *m_input->m_bodyA, *m_input->m_bodyB, *shapeContainer, hitId))
    {
        return;
    }
    hkpCdBody bodyB(m_input->m_bodyB);
    bodyB.setShape(shape, hitId);
    {
        hkpCollisionDispatcher::LinearCastFunc func;
        {
            hkpShapeType shapeTypeB = shape->getType();
            func = m_input->m_collisionInput->m_dispatcher->getLinearCastFunc(m_shapeType, shapeTypeB);
        }
        func(*m_input->m_bodyA, bodyB, static_cast<const hkpLinearCastCollisionInput &>(*m_input->m_collisionInput), *m_collector, m_startCollector);
    }
    m_earlyOutDistance = m_collector->getEarlyOutDistance();
}

/* ---------- private code */
