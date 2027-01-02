/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\"

#include "havok/hkpinternal/hkpMoppUsingFloatAabbVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppEarlyExitObbVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppKDopGeometriesVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppModifyVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppObbVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppSphereVirtualMachine.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpMoppVirtualMachine::initQuery(hkArray<hkpMoppPrimitiveInfo> * primitives)
{
    m_primitives = primitives;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Machine/hkpMoppVirtualMachine.inl"

void hkpMoppVirtualMachine::addHit(unsigned int primitiveId, const unsigned int properties[])
{
    m_primitives->expandOne().m_primitiveId = primitiveId;
#line 34
    HK_ASSERT2(0x6dcad53c, properties[0] == 0, "This mopp code format has been deprecated. You need to rebuild your mopp code.");
}

#pragma pop_macro("__FILE_HAVOK__")

int hkpMoppVirtualMachine::read24(unsigned char const * code)
{
    return (code[0] << 16) + (code[1] << 8) + code[2];
}

void hkVector4::_setMul4(class hkMatrix3 const & matrix, hkVector4 const & v)
{
    _setMul3(matrix, v);
}

void hkTransform::setRows4(hkVector4 const & r0, hkVector4 const & r1, hkVector4 const & r2, hkVector4 const & r3)
{
    getColumn(0).set(r0(0), r1(0), r2(0), r3(0));
    getColumn(1).set(r0(1), r1(1), r2(1), r3(1));
    getColumn(2).set(r0(2), r1(2), r2(2), r3(2));
    getColumn(3).set(r0(3), r1(3), r2(3), r3(3));
}

void hkpMoppFindAllVirtualMachine::queryAll(const hkpMoppCode * code, hkArray<hkpMoppPrimitiveInfo> * primitives)
{
    m_primitives = primitives;
    hkpMoppFindAllVirtualMachineQuery query;
    query.m_primitiveOffset = 0;
    query.m_properties[0] = 0;
    queryOnTree(&query, &code->m_data[0]);
}

void hkMoppPlanesQueryObject::initializeQueryObject(const hkpMoppPlanesQueryInput & in, const hkpMoppCode * code)
{
#line 143
    HK_ASSERT2(0x4fca669d, in.m_numPlanes < hkpMoppPlanesQueryInput::HK_MAX_NUM_PLANES, "Maximum number of planes exceeded");

    int roundedCount = in.m_numPlanes & ~3;
    hkTransform * curTrans = m_transforms;
    const hkVector4 * plane = in.m_planes;
    m_numTransforms = 0;
    int i;
    for (i = 0; i < roundedCount; i += 4)
    {
        curTrans->setRows4(plane[0], plane[1], plane[2], plane[3]);
        curTrans++;
        m_numTransforms++;
        plane += 4;
    }

    const hkVector4 * p0 = plane;
    const hkVector4 * p1 = plane + 1;
    const hkVector4 * p2 = plane + 2;
    const hkVector4 * p3 = plane + 3;
    switch (in.m_numPlanes - i)
    {
    case 0:
        break;
    case 1:
        p1 = p0;
    case 2:
        p2 = p0;
    case 3:
        p3 = p0;
        curTrans->setRows4(*p0, *p1, *p2, *p3);
        curTrans++;
        m_numTransforms++;
        break;
    default:
        break;
    }

    hkTransform * absTransform = &m_absTransforms[m_numTransforms];
    absTransform--;
    curTrans--;
    while (curTrans >= m_transforms)
    {
        absTransform->getColumn(0).setAbs4(curTrans->getColumn(0));
        absTransform->getColumn(1).setAbs4(curTrans->getColumn(1));
        absTransform->getColumn(2).setAbs4(curTrans->getColumn(2));
        absTransform->getColumn(3).setZero4();

        hkVector4 tmp;
        tmp._setMul4(curTrans->getRotation(), code->m_info.m_offset);
        curTrans->getColumn(3).add4(tmp);
        curTrans->getColumn(3).add4(curTrans->getColumn(3));
        curTrans--;
        absTransform--;
    }
}

hkpMoppQueryObject::hkpCheckCollisionResult hkMoppPlanesQueryObject::checkCollision(
    const hkAabb & aabb,
    const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
    const unsigned char * code)
{
    int insideAll = 0xf;
    const hkTransform * planesTransform = m_transforms;
    const hkTransform * pAbsPlane = m_absTransforms;
    hkVector4 boxCenter;
    boxCenter.setAdd4(aabb.m_min, aabb.m_max);
    hkVector4 boxHalf;
    boxHalf.setSub4(aabb.m_max, aabb.m_min);
    for (int numTrans = m_numTransforms - 1; numTrans >= 0; numTrans--)
    {
        hkVector4 projRadius;
        projRadius._setMul4(pAbsPlane->getRotation(), boxHalf);
        int testMask;
        hkVector4 localCenter;
        localCenter._setMul4xyz1(*planesTransform, boxCenter);
        hkVector4 minPlaneDist;
        minPlaneDist.setSub4(localCenter, projRadius);
        hkVector4 maxPlaneDist;
        maxPlaneDist.setAdd4(localCenter, projRadius);
        testMask = minPlaneDist.compareLessThanZero4().getMask();
        if (testMask != 0xf)
        {
            return HKT_OUTSIDE;
        }
        insideAll &= maxPlaneDist.compareLessThanZero4().getMask();
        planesTransform++;
        pAbsPlane++;
    }
    if (insideAll == 0xf)
    {
        queryOnTree(query, code);
        return HKT_COMPLETELY_INSIDE;
    }
    return HKT_PARTIALLY_INSIDE;
}

hkpMoppQueryObject::hkpCheckCollisionResult hkMoppPlanesQueryObjectOptimized::checkCollision(
    const hkAabb & aabb,
    const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
    const unsigned char * code)
{
    int insideAll = 0xf;
    const hkTransform * planesTransform = m_transforms;
    const hkTransform * pAbsPlane = m_absTransforms;
    hkVector4 boxCenter;
    boxCenter.setAdd4(aabb.m_min, aabb.m_max);
    hkVector4 boxHalf;
    boxHalf.setSub4(aabb.m_max, aabb.m_min);
    for (int numTrans = m_numTransforms - 1; numTrans >= 0; numTrans--)
    {
        hkVector4 projRadius;
        projRadius._setMul4xyz1(*pAbsPlane, boxHalf);
        int testMask;
        hkVector4 localCenter;
        localCenter._setMul4xyz1(*planesTransform, boxCenter);
        hkVector4 minPlaneDist;
        minPlaneDist.setSub4(localCenter, projRadius);
        hkVector4 maxPlaneDist;
        maxPlaneDist.setAdd4(localCenter, projRadius);
        testMask = minPlaneDist.compareLessThanZero4().getMask();
        if (testMask != 0xf)
        {
            return HKT_OUTSIDE;
        }
        insideAll &= maxPlaneDist.compareLessThanZero4().getMask();
        planesTransform++;
        pAbsPlane++;
    }
    if (insideAll == 0xf)
    {
        queryOnTreeLeft(query, code);
        queryOnTreeRight(query, code);
        return HKT_COMPLETELY_INSIDE;
    }
    return HKT_PARTIALLY_INSIDE;
}

void hkMoppSphereQueryObject::initializeQueryObject(const hkSphere & sphere, const hkpMoppCode * code)
{
    hkVector4 pos;
    pos.setSub4(sphere.getPosition(), code->m_info.m_offset);
    pos.add4(pos);
    m_sphere.setPosition(pos);
    m_sphere.setRadius(sphere.getRadius() * 2.0f);
}

hkpMoppQueryObject::hkpCheckCollisionResult hkMoppSphereQueryObject::checkCollision(
    const hkAabb & aabb,
    const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
    const unsigned char * code)
{
    float maxDistSq;
    float distSq;
    hkVector4 vClamp;
    hkVector4 center2;
    center2.setAdd4(aabb.m_min, aabb.m_max);
    hkVector4 halfExtents;
    halfExtents.setSub4(aabb.m_max, aabb.m_min);
    center2.sub4(m_sphere.getPosition());
    center2.setAbs4(center2);
    vClamp.setMin4(center2, halfExtents);
    hkVector4 deltaVec;
    deltaVec.setSub4(vClamp, center2);
    distSq = deltaVec.lengthSquared3();
    float radiusSqr = m_sphere.getRadius() * m_sphere.getRadius();
    if (distSq > radiusSqr)
    {
        return HKT_OUTSIDE;
    }
    hkVector4 farDiff;
    farDiff.setAdd4(center2, halfExtents);
    maxDistSq = farDiff.lengthSquared3();
    if (maxDistSq < radiusSqr)
    {
        queryOnTree(query, code);
        return HKT_COMPLETELY_INSIDE;
    }
    return HKT_PARTIALLY_INSIDE;
}

hkpMoppQueryObject::hkpCheckCollisionResult hkMoppSphereQueryObjectOptimized::checkCollision(
    const hkAabb & aabb,
    const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
    const unsigned char * code)
{
    float maxDistSq;
    float distSq;
    hkVector4 vClamp;
    hkVector4 center2;
    center2.setAdd4(aabb.m_min, aabb.m_max);
    hkVector4 halfExtents;
    halfExtents.setSub4(aabb.m_max, aabb.m_min);
    center2.sub4(m_sphere.getPosition());
    center2.setAbs4(center2);
    vClamp.setMin4(center2, halfExtents);
    hkVector4 deltaVec;
    deltaVec.setSub4(vClamp, center2);
    distSq = deltaVec.lengthSquared3();
    float radiusSqr = m_sphere.getRadius() * m_sphere.getRadius();
    if (distSq > radiusSqr)
    {
        return HKT_OUTSIDE;
    }
    hkVector4 farDiff;
    farDiff.setAdd4(center2, halfExtents);
    maxDistSq = farDiff.lengthSquared3();
    if (maxDistSq < radiusSqr)
    {
        queryOnTreeLeft(query, code);
        queryOnTreeRight(query, code);
        return HKT_COMPLETELY_INSIDE;
    }
    return HKT_PARTIALLY_INSIDE;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Machine/hkpMoppUsingFloatAabbVirtualMachine.inl"

template<typename QueryInput, typename QueryObject>
void hkpMoppUsingFloatAabbVirtualMachine<QueryInput, QueryObject>::queryMopp(
    const hkpMoppCode * code,
    const QueryInput & query,
    hkArray<hkpMoppPrimitiveInfo> * partialHitsOut,
    hkArray<hkpMoppPrimitiveInfo> * fullyIncludedHitsOut)
{
    const unsigned char * p = &code->m_data[0];
    initQuery(partialHitsOut);
    hkpMoppUsingFloatAabbVirtualMachineQueryInt localQuery;
    hkpMoppTempAabb rootAabb;
    m_invScale = 1.0f / code->m_info.getScale();

    localQuery.m_offset[0] = 0;
    localQuery.m_offset[1] = 0;
    localQuery.m_offset[2] = 0;
    localQuery.m_shift = 16;
    localQuery.m_primitiveOffset = 0;
    for (int i = 0; i < 1; ++i)
    {
        (&localQuery.m_primitiveOffset + 1)[i] = 0;
    }

    rootAabb.m_min.setZero4();
    rootAabb.m_max.setAll3(m_invScale * 16777216.0f);

    m_queryObject.initializeQueryObject(query, code);
    m_queryObject.m_primitives = fullyIncludedHitsOut;
    queryMoppTree(&localQuery, p, rootAabb);
}

#define HK_MOPP_COPY_QUERY \
    if (query != &localQuery) \
    { \
        localQuery = *query; \
        query = &localQuery; \
    }

template<typename QueryInput, typename QueryObject>
void hkpMoppUsingFloatAabbVirtualMachine<QueryInput, QueryObject>::queryMoppTree(
    const hkpMoppUsingFloatAabbVirtualMachineQueryInt * query,
    const unsigned char * code,
    hkpMoppTempAabb & aabb)
{
    int leftOffset;
    hkpMoppUsingFloatAabbVirtualMachineQueryInt localQuery;
    for (;;)
    {
        int offsetRight;
        int command = *code;
        hkpMoppTempAabb aabbRight;
        switch (command)
        {
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        {
            leftOffset = code[3];
            code += 4;
            aabbRight.m_min = aabb.m_min;
            aabbRight.m_max = aabb.m_max;
            queryMoppTree(query, code, aabbRight);
            code += leftOffset;
            continue;
        }
        case 0x10:
        case 0x11:
        case 0x12:
        {
            int axis = command - 0x10;
            aabbRight.m_min = aabb.m_min;
            aabbRight.m_max = aabb.m_max;
            leftOffset = code[1];
            offsetRight = code[2];
            aabb.m_max(axis) = static_cast<float>((leftOffset << query->m_shift) + query->m_offset[axis]) * m_invScale;
            aabbRight.m_min(axis) = static_cast<float>((offsetRight << query->m_shift) + query->m_offset[axis]) * m_invScale;
            offsetRight = 0;
            leftOffset = code[3];
            code += 4;
            goto split_node;
        }
        case 0x20:
        case 0x21:
        case 0x22:
        {
            int axis = command - 0x20;
            aabbRight.m_min = aabb.m_min;
            aabbRight.m_max = aabb.m_max;
            offsetRight = code[1];
            leftOffset = offsetRight + 1;
            offsetRight <<= query->m_shift;
            leftOffset <<= query->m_shift;
            offsetRight += query->m_offset[axis];
            leftOffset += query->m_offset[axis];
            aabbRight.m_min(axis) = static_cast<float>(offsetRight) * m_invScale;
            aabb.m_max(axis) = static_cast<float>(leftOffset) * m_invScale;
            offsetRight = 0;
            leftOffset = code[2];
            code += 3;
            goto split_node;
        }
        case 0x23:
        case 0x24:
        case 0x25:
        {
            int axis = command - 0x23;
            aabbRight.m_min = aabb.m_min;
            aabbRight.m_max = aabb.m_max;
            leftOffset = code[1];
            offsetRight = code[2];
            aabb.m_max(axis) = static_cast<float>((leftOffset << query->m_shift) + query->m_offset[axis]) * m_invScale;
            aabbRight.m_min(axis) = static_cast<float>((offsetRight << query->m_shift) + query->m_offset[axis]) * m_invScale;
            offsetRight = (code[3] << 8) + code[4];
            leftOffset = (code[5] << 8) + code[6];
            code += 7;
        split_node:
            for (;;)
            {
                int cmdLeft = code[offsetRight];
                if (cmdLeft < 0x26 || cmdLeft > 0x2b)
                    break;
                if (cmdLeft >= 0x29)
                {
                    int ax = cmdLeft - 0x29;
                    aabb.m_min(ax) = static_cast<float>(read24(code + offsetRight + 1)) * m_invScale;
                    aabb.m_max(ax) = static_cast<float>(read24(code + offsetRight + 4)) * m_invScale;
                    offsetRight += 7;
                }
                else
                {
                    int ax = cmdLeft - 0x26;
                    aabb.m_min(ax) = static_cast<float>((code[offsetRight + 1] << query->m_shift) + query->m_offset[ax]) * m_invScale;
                    aabb.m_max(ax) = static_cast<float>((code[offsetRight + 2] << query->m_shift) + query->m_offset[ax]) * m_invScale;
                    offsetRight += 3;
                }
            }
            for (;;)
            {
                int cmdRight = code[leftOffset];
                if (cmdRight < 0x26 || cmdRight > 0x2b)
                    break;
                if (cmdRight >= 0x29)
                {
                    int ax = cmdRight - 0x29;
                    aabbRight.m_min(ax) = static_cast<float>(read24(code + leftOffset + 1)) * m_invScale;
                    aabbRight.m_max(ax) = static_cast<float>(read24(code + leftOffset + 4)) * m_invScale;
                    leftOffset += 7;
                }
                else
                {
                    int ax = cmdRight - 0x26;
                    aabbRight.m_min(ax) = static_cast<float>((code[leftOffset + 1] << query->m_shift) + query->m_offset[ax]) * m_invScale;
                    aabbRight.m_max(ax) = static_cast<float>((code[leftOffset + 2] << query->m_shift) + query->m_offset[ax]) * m_invScale;
                    leftOffset += 3;
                }
            }
            {
                typename hkpMoppQueryObject::hkpCheckCollisionResult resLeft;
                typename hkpMoppQueryObject::hkpCheckCollisionResult resRight;
                resLeft = m_queryObject.checkCollision(aabbRight, query, code + leftOffset);
                resRight = m_queryObject.checkCollision(aabb, query, code + offsetRight);
                if (resLeft != hkpMoppQueryObject::HKT_PARTIALLY_INSIDE)
                {
                    if (resRight != hkpMoppQueryObject::HKT_PARTIALLY_INSIDE)
                    {
                        return;
                    }
                    code += offsetRight;
                    continue;
                }
                if (resRight != hkpMoppQueryObject::HKT_PARTIALLY_INSIDE)
                {
                    aabb.m_min = aabbRight.m_min;
                    aabb.m_max = aabbRight.m_max;
                    code += leftOffset;
                    continue;
                }
                queryMoppTree(query, code + leftOffset, aabbRight);
                code += offsetRight;
                continue;
            }
        }
        case 0x29:
        case 0x2a:
        case 0x2b:
        {
            int ax = command - 0x29;
            aabb.m_min(ax) = static_cast<float>(read24(code + 1)) * m_invScale;
            aabb.m_max(ax) = static_cast<float>(read24(code + 4)) * m_invScale;
            code += 7;
            goto filter_check;
        }
        case 0x26:
        case 0x27:
        case 0x28:
        {
            int ax = command - 0x26;
            aabb.m_min(ax) = static_cast<float>((code[1] << query->m_shift) + query->m_offset[ax]) * m_invScale;
            aabb.m_max(ax) = static_cast<float>((code[2] << query->m_shift) + query->m_offset[ax]) * m_invScale;
            code += 3;
        filter_check:
            if (code[0] >= 0x26 && code[0] <= 0x2b)
            {
                continue;
            }
            {
                typename hkpMoppQueryObject::hkpCheckCollisionResult res = m_queryObject.checkCollision(aabb, query, code);
                if (res == hkpMoppQueryObject::HKT_PARTIALLY_INSIDE)
                {
                    continue;
                }
                else
                {
                    return;
                }
            }
        }
        case 0x05:
            offsetRight = code[1];
            code += 2;
            code += offsetRight;
            continue;
        case 0x06:
            leftOffset = code[1];
            offsetRight = code[2];
            code += 3;
            code += (leftOffset << 8) + offsetRight;
            continue;
        case 0x07:
        {
            leftOffset = code[1];
            int mid = code[2];
            offsetRight = code[3];
            code += 4;
            code += (leftOffset << 16) + (mid << 8) + offsetRight;
            continue;
        }
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x04:
        {
            int rescale = command;
            localQuery.m_offset[0] = (code[1] << query->m_shift) + query->m_offset[0];
            localQuery.m_offset[1] = (code[2] << query->m_shift) + query->m_offset[1];
            localQuery.m_offset[2] = (code[3] << query->m_shift) + query->m_offset[2];
            localQuery.m_shift = query->m_shift - rescale;
            for (int i = 0; i < 1; ++i)
            {
                (&localQuery.m_primitiveOffset + 1)[i] = query->m_properties[i];
            }
            localQuery.m_primitiveOffset = query->m_primitiveOffset;
            query = &localQuery;
            code += 4;
            continue;
        }
        case 0x09:
        {
            unsigned int off = code[1];
            HK_MOPP_COPY_QUERY
            localQuery.m_primitiveOffset += off;
            code += 2;
            continue;
        }
        case 0x0a:
        {
            unsigned int off = (code[1] << 8) + code[2];
            HK_MOPP_COPY_QUERY
            localQuery.m_primitiveOffset += off;
            code += 3;
            continue;
        }
        case 0x0b:
        {
            unsigned int off = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
            HK_MOPP_COPY_QUERY
            localQuery.m_primitiveOffset = off;
            code += 5;
            continue;
        }
        case 0x00:
            return;
        case 0x50:
            offsetRight = code[1];
            goto terminal;
        case 0x51:
            leftOffset = code[1];
            leftOffset <<= 8;
            offsetRight = code[2];
            offsetRight += leftOffset;
            goto terminal;
        case 0x52:
            offsetRight = code[1];
            offsetRight <<= 16;
            leftOffset = code[2];
            leftOffset <<= 8;
            leftOffset += code[3];
            offsetRight += leftOffset;
            goto terminal;
        case 0x53:
            offsetRight = code[1];
            offsetRight <<= 24;
            leftOffset = code[2];
            leftOffset <<= 16;
            offsetRight += leftOffset;
            leftOffset = code[3];
            offsetRight += code[4];
            leftOffset <<= 8;
            offsetRight += leftOffset;
            goto terminal;
        case 0x30: case 0x31: case 0x32: case 0x33:
        case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b:
        case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43:
        case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b:
        case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            offsetRight = command - 0x30;
        terminal:
            offsetRight += query->m_primitiveOffset;
            addHit(offsetRight, query->m_properties);
            return;
        case 0x60: case 0x61: case 0x62: case 0x63:
        {
            unsigned int saved;
            {
                unsigned int value;
                unsigned int index = code[0] - 0x60;
                value = code[1];
                code += 2;
                (&localQuery.m_primitiveOffset + 1)[index] = value;
            }
        set_property:
            saved = localQuery.m_properties[0];
            HK_MOPP_COPY_QUERY
            localQuery.m_properties[0] = saved;
            continue;
        }
        case 0x64: case 0x65: case 0x66: case 0x67:
        {
            unsigned int value;
            unsigned int index = code[0] - 0x64;
            value = (code[1] << 8) + code[2];
            (&localQuery.m_primitiveOffset + 1)[index] = value;
            code += 3;
            goto set_property;
        }
        case 0x68: case 0x69: case 0x6a: case 0x6b:
        {
            unsigned int value;
            unsigned int index = code[0] - 0x68;
            value = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
            (&localQuery.m_primitiveOffset + 1)[index] = value;
            code += 5;
            goto set_property;
        }
        default:
#line 301
            HK_ERROR(0x1298fedd, "Unknown command - This mopp data has been corrupted (check for memory trashing), or an hkpMoppBvTreeShape has been pointed at invalid mopp data.\n");
        }
    }
}

#pragma pop_macro("__FILE_HAVOK__")

extern "C" int hkMoppEarlyExitObbVirtualMachine_queryObb(const hkpMoppCode * code, const hkTransform & BvToWorld, const hkVector4 & extent, const float & radius)
{
    hkpMoppEarlyExitObbVirtualMachine vm;
    int hit = vm.queryObb(code, BvToWorld, extent, radius);
    return hit;
}

extern "C" void hkMoppFindAllVirtualMachine_getAllKeys(const hkpMoppCode * code, hkArray<hkpMoppPrimitiveInfo> * primitives_out)
{
    hkpMoppFindAllVirtualMachine vm;
    vm.queryAll(code, primitives_out);
}

extern "C" void hkMoppObbVirtualMachine_queryObb(const hkpMoppCode * code, const hkTransform & BvToWorld, const hkVector4 & halfExtent, const float radius, hkArray<hkpMoppPrimitiveInfo> * primitives_out)
{
    hkpMoppObbVirtualMachine vm;
    vm.queryObb(code, BvToWorld, halfExtent, radius, primitives_out);
}

extern "C" void hkMoppObbVirtualMachine_queryAabb(const hkpMoppCode * code, const hkAabb & aabb, hkArray<hkpMoppPrimitiveInfo> * primitives_out)
{
    hkpMoppObbVirtualMachine vm;
    vm.queryAabb(code, aabb, primitives_out);
}

extern "C" void hkMoppSphereVirtualMachine_querySphere(const hkpMoppCode * code, const hkSphere & sphere, hkArray<hkpMoppPrimitiveInfo> * primitives_out)
{
    hkpMoppSphereVirtualMachine vm;
    vm.querySphere(code, sphere, primitives_out);
}

extern "C" void hkMoppUsingFloatAabbVirtualMachine_queryPlanes(const hkpMoppCode * code, const hkpMoppPlanesQueryInput & query, hkArray<hkpMoppPrimitiveInfo> * partialHitsOut, hkArray<hkpMoppPrimitiveInfo> * fullyIncludedHitsOut)
{
    hkpMoppUsingFloatAabbVirtualMachine<hkpMoppPlanesQueryInput, hkMoppPlanesQueryObject> vm;
    vm.queryMopp(code, query, partialHitsOut, fullyIncludedHitsOut);
}

extern "C" void hkMoppUsingFloatAabbVirtualMachine_queryPlanesOptimized(const hkpMoppCode * code, const hkpMoppPlanesQueryInput & query, hkArray<hkpMoppPrimitiveInfo> * partialHitsOut, hkArray<hkpMoppPrimitiveInfo> * fullyIncludedHitsOut)
{
    hkpMoppUsingFloatAabbVirtualMachine<hkpMoppPlanesQueryInput, hkMoppPlanesQueryObjectOptimized> vm;
    vm.queryMopp(code, query, partialHitsOut, fullyIncludedHitsOut);
}

extern "C" void hkMoppUsingFloatAabbVirtualMachine_querySphere(const hkpMoppCode * code, const hkSphere & query, hkArray<hkpMoppPrimitiveInfo> * partialHitsOut, hkArray<hkpMoppPrimitiveInfo> * fullyIncludedHitsOut)
{
    hkpMoppUsingFloatAabbVirtualMachine<hkSphere, hkMoppSphereQueryObject> vm;
    vm.queryMopp(code, query, partialHitsOut, fullyIncludedHitsOut);
}

extern "C" void hkMoppUsingFloatAabbVirtualMachine_querySphereOptimized(const hkpMoppCode * code, const hkSphere & query, hkArray<hkpMoppPrimitiveInfo> * partialHitsOut, hkArray<hkpMoppPrimitiveInfo> * fullyIncludedHitsOut)
{
    hkpMoppUsingFloatAabbVirtualMachine<hkSphere, hkMoppSphereQueryObjectOptimized> vm;
    vm.queryMopp(code, query, partialHitsOut, fullyIncludedHitsOut);
}

extern "C" void hkMoppModifyVirtualMachine_queryAabb(const hkpMoppCode * code, const hkAabb & aabb, hkpMoppModifier * modifierOut)
{
    hkpMoppModifyVirtualMachine vm;
    vm.queryAabb(code, aabb, modifierOut);
}

extern "C" void hkMoppKDopGeometriesVirtualMachine_query(const hkpMoppCode * code, const hkpMoppKDopQuery & query, hkpMoppInfo * kDopGeometries)
{
    hkpMoppKDopGeometriesVirtualMachine vm;
    vm.queryMopp(code, query, kDopGeometries);
}
