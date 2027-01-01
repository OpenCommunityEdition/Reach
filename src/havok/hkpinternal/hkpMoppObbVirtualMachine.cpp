/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpinternal\hkpMoppObbVirtualMachine.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppObbVirtualMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

template<typename T>
inline T hkPadSpu<T>::operator->() const
{
    return m_value;
}

extern "C" void hkpProcessFlyingColors(hkBool * enabled);
static hkBool HK_flyingcolors_mopp(false);

#define HK_MOPP_COPY_QUERY \
    if (query != &localQuery) \
    { \
        localQuery = *query; \
        query = &localQuery; \
    }

void hkpMoppObbVirtualMachine::queryAabbOnTree(
    const hkpMoppObbVirtualMachineQuery * query, const unsigned char * code, int chunkOffset)
{
    hkpMoppObbVirtualMachineQuery localQuery;
    int upper, maximum;
    if (!HK_flyingcolors_mopp)
    {
        hkpProcessFlyingColors(&HK_flyingcolors_mopp);
        if (!HK_flyingcolors_mopp)
            return;
    }
    for (;;)
    {
        int lower;
        int command = *code;
        {
            int minimum;
            switch (command)
            {
            case 0x13:
                upper = code[1] << 1;
                lower = code[2] << 1;
                upper -= 0;
                lower -= 0;
                minimum = query->m_min[1] + query->m_min[2];
                maximum = query->m_max[1] + query->m_max[2];
                goto split;
            case 0x14:
                upper = code[1] << 1;
                lower = code[2] << 1;
                upper -= 255;
                lower -= 255;
                minimum = query->m_min[1] - query->m_max[2];
                maximum = query->m_max[1] - query->m_min[2];
                goto split;
            case 0x15:
                upper = code[1] << 1;
                lower = code[2] << 1;
                upper -= 0;
                lower -= 0;
                minimum = query->m_min[0] + query->m_min[2];
                maximum = query->m_max[0] + query->m_max[2];
                goto split;
            case 0x16:
                upper = code[1] << 1;
                lower = code[2] << 1;
                upper -= 255;
                lower -= 255;
                minimum = query->m_min[0] - query->m_max[2];
                maximum = query->m_max[0] - query->m_min[2];
                goto split;
            case 0x17:
                upper = code[1] << 1;
                lower = code[2] << 1;
                upper -= 0;
                lower -= 0;
                minimum = query->m_min[0] + query->m_min[1];
                maximum = query->m_max[0] + query->m_max[1];
                goto split;
            case 0x18:
                upper = code[1] << 1;
                lower = code[2] << 1;
                upper -= 255;
                lower -= 255;
                minimum = query->m_min[0] - query->m_max[1];
                maximum = query->m_max[0] - query->m_min[1];
                goto split;
            case 0x19:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                upper -= 0;
                lower -= 0;
                minimum = query->m_min[0] + query->m_min[1] + query->m_min[2];
                maximum = query->m_max[0] + query->m_max[1] + query->m_max[2];
                goto split;
            case 0x1a:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                upper -= 255;
                lower -= 255;
                minimum = query->m_min[0] + query->m_min[1] - query->m_max[2];
                maximum = query->m_max[0] + query->m_max[1] - query->m_min[2];
                goto split;
            case 0x1b:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                upper -= 255;
                lower -= 255;
                minimum = query->m_min[0] - query->m_max[1] + query->m_min[2];
                maximum = query->m_max[0] - query->m_min[1] + query->m_max[2];
                goto split;
            case 0x1c:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                upper -= 510;
                lower -= 510;
                minimum = query->m_min[0] - query->m_max[1] - query->m_max[2];
                maximum = query->m_max[0] - query->m_min[1] - query->m_min[2];
            split:
            {
                code += 4;
                if (maximum <= lower)
                {
                    if (minimum < upper)
                        continue;
                    return;
                }
                int offset = code[-1];
                if (minimum >= upper)
                {
                    code += offset;
                    continue;
                }
                queryAabbOnTree(query, code, chunkOffset);
                code += offset;
                continue;
            }
            case 0x10: case 0x11: case 0x12:
            {
                upper = code[1];
                lower = code[2];
                minimum = query->m_min[command - 0x10];
                maximum = query->m_max[command - 0x10];
                code += 4;
                if (maximum <= lower)
                {
                    if (minimum < upper)
                        continue;
                    return;
                }
                int offset = code[-1];
                code += offset;
                if (minimum >= upper)
                    continue;
                queryAabbOnTree(query, code - offset, chunkOffset);
                continue;
            }
            case 0x20: case 0x21: case 0x22:
            {
                lower = code[1];
                minimum = query->m_min[command - 0x20];
                maximum = query->m_max[command - 0x20];
                code += 3;
                if (maximum <= lower)
                    continue;
                int offset = code[-1];
                code += offset;
                if (minimum > lower)
                    continue;
                queryAabbOnTree(query, code - offset, chunkOffset);
                continue;
            }
            case 0x23: case 0x24: case 0x25:
            {
                upper = code[1];
                lower = code[2];
                minimum = query->m_min[command - 0x23];
                maximum = query->m_max[command - 0x23];
                int offsetLeft = (code[3] << 8) + code[4];
                code += 7;
                if (maximum <= lower)
                {
                    if (minimum < upper)
                    {
                        code += offsetLeft;
                        continue;
                    }
                    return;
                }
                int offsetRight = (code[-2] << 8) + code[-1];
                code += offsetRight;
                if (minimum >= upper)
                    continue;
                queryAabbOnTree(query, code - offsetRight + offsetLeft, chunkOffset);
                continue;
            }
            case 0x26: case 0x27: case 0x28:
                minimum = query->m_min[command - 0x26];
                maximum = query->m_max[command - 0x26];
                lower = code[1];
                upper = code[2];
                if (maximum < lower || minimum >= upper)
                    return;
                else
                {
                    code += 3;
                    continue;
                }
            case 0x29: case 0x2a: case 0x2b:
                minimum = m_min[command - 0x29];
                maximum = m_max[command - 0x29];
                lower = read24(code + 1);
                upper = read24(code + 4);
                if (maximum >= lower && minimum <= upper)
                {
                    code += 7;
                    continue;
                }
                else
                    return;
            case 5:
                lower = code[1];
                code += 2;
                code += lower;
                continue;
            case 6:
                upper = code[1];
                lower = code[2];
                code += 3;
                code += (upper << 8) + lower;
                continue;
            case 7:
            {
                upper = code[1];
                unsigned int middle = code[2];
                lower = code[3];
                code += 4;
                code += (upper << 16) + (middle << 8) + lower;
                continue;
            }
            case 12:
            {
                int chunk = (code[1] << 8) | code[2];
                chunkOffset = chunk << 9;
                goto jumpChunk;
            }
            case 0x70:
            {
                chunkOffset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
            jumpChunk:
                const unsigned char * target = m_code->m_data.begin() + chunkOffset;
                code = target;
                continue;
            }
            case 13:
                code += 5;
                continue;
            case 1: case 2: case 3: case 4:
            {
                int shift = command;
                hkpMoppObbVirtualMachineQuery * next = &localQuery;
                next->m_offset[0] = (code[1] + query->m_offset[0]) << shift;
                next->m_offset[1] = (code[2] + query->m_offset[1]) << shift;
                next->m_offset[2] = (code[3] + query->m_offset[2]) << shift;
                next->m_shift = query->m_shift + shift;
                int remaining = 16 - localQuery.m_shift;
                next->m_min[0] = (m_min[0] >> remaining) - next->m_offset[0];
                next->m_min[1] = (m_min[1] >> remaining) - next->m_offset[1];
                next->m_min[2] = (m_min[2] >> remaining) - next->m_offset[2];
                next->m_max[0] = (m_max[0] >> remaining) + (1 - next->m_offset[0]);
                next->m_max[1] = (m_max[1] >> remaining) + (1 - next->m_offset[1]);
                next->m_max[2] = (m_max[2] >> remaining) + (1 - next->m_offset[2]);
                for (int i = 0; i < 1; ++i)
                    localQuery.m_properties[i] = query->m_properties[i];
                localQuery.m_primitiveOffset = query->m_primitiveOffset;
                query = &localQuery;
                code += 4;
                continue;
            }
            case 9:
            {
                unsigned int offset = code[1];
                HK_MOPP_COPY_QUERY
                localQuery.m_primitiveOffset += offset;
                code += 2;
                continue;
            }
            case 10:
            {
                unsigned int offset = (code[1] << 8) + code[2];
                HK_MOPP_COPY_QUERY
                localQuery.m_primitiveOffset += offset;
                code += 3;
                continue;
            }
            case 11:
            {
                unsigned int offset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
                HK_MOPP_COPY_QUERY
                localQuery.m_primitiveOffset = offset;
                code += 5;
                continue;
            }
            case 0:
                return;
            case 0x50:
                lower = code[1];
                goto terminal;
            case 0x51:
                upper = code[1];
                upper <<= 8;
                lower = code[2];
                lower += upper;
                goto terminal;
            case 0x52:
                lower = code[1];
                lower <<= 16;
                upper = code[2];
                upper <<= 8;
                upper += code[3];
                lower += upper;
                goto terminal;
            case 0x53:
                lower = code[1];
                lower <<= 24;
                upper = code[2];
                upper <<= 16;
                lower += upper;
                upper = code[3];
                lower += code[4];
                upper <<= 8;
                lower += upper;
                goto terminal;
            case 0x30: case 0x31: case 0x32: case 0x33:
            case 0x34: case 0x35: case 0x36: case 0x37:
            case 0x38: case 0x39: case 0x3a: case 0x3b:
            case 0x3c: case 0x3d: case 0x3e: case 0x3f:
            case 0x40: case 0x41: case 0x42: case 0x43:
            case 0x44: case 0x45: case 0x46: case 0x47:
            case 0x48: case 0x49: case 0x4a: case 0x4b:
            case 0x4c: case 0x4d: case 0x4e: case 0x4f:
                lower = command - 0x30;
            terminal:
            {
                lower += query->m_primitiveOffset;
                int chunkIndex = chunkOffset >> 9;
                {
                    unsigned int primitiveId = ((chunkIndex << 8) & m_chunkMask) | lower;
                    addHit(primitiveId, query->m_properties);
                    return;
                }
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
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, 459))
                    __debugbreak();
            }
            }
        }
    }
}

#undef HK_MOPP_COPY_QUERY

void hkpMoppObbVirtualMachine::queryObb(const hkpMoppCode * code, const hkTransform & transform,
    const hkVector4 & halfExtents, float tolerance, hkArray<hkpMoppPrimitiveInfo> * primitives)
{
    m_code = code;
    initQuery(primitives);
    const unsigned char * data;
    {
        hkpMoppObbVirtualMachineQuery query;
        generateQueryFromNode(halfExtents, transform, tolerance, query);
        data = &m_code->m_data[0];
        m_chunkMask = -(data[0] == 13);
        queryAabbOnTree(&query, data, 0);
    }
}

void hkpMoppObbVirtualMachine::queryAabb(
    const hkpMoppCode * code, const hkAabb & aabb, hkArray<hkpMoppPrimitiveInfo> * primitives)
{
    m_code = code;
    initQuery(primitives);
    const unsigned char * data;
    {
        hkpMoppObbVirtualMachineQuery query;
        generateQueryFromAabb(aabb.m_min, aabb.m_max, query);
        data = &code->m_data[0];
        m_chunkMask = -(data[0] == 13);
        queryAabbOnTree(&query, data, 0);
    }
}

void hkpMoppObbVirtualMachine::generateQueryFromNode(
    const hkVector4 & halfExtents, const hkTransform & transform, float tolerance, hkpMoppObbVirtualMachineQuery & query)
{
    const hkRotation & rotation = transform.getRotation();
    hkVector4 ex, ez, zCol;
    {
        hkVector4 ey;
        ex.setBroadcast3clobberW(halfExtents, 0);
        ey.setBroadcast3clobberW(halfExtents, 1);
        ez.setBroadcast3clobberW(halfExtents, 2);
        hkVector4 xAxis, axisY;
        xAxis.setMul4(ex, rotation.getColumn(0));
        axisY.setMul4(ey, rotation.getColumn(1));
        zCol.setMul4(ez, rotation.getColumn(2));
        xAxis.setAbs4(xAxis);
        axisY.setAbs4(axisY);
        zCol.setAbs4(zCol);
        {
            hkVector4 aabbMax, tolerance4, min, offset;
            aabbMax.setAdd4(xAxis, axisY);
            aabbMax.add4(zCol);
            tolerance4.setAll(tolerance);
            aabbMax.add4(tolerance4);
            min.setNeg4(aabbMax);
            offset.setSub4(transform.getTranslation(), m_code->m_info.m_offset);
            aabbMax.add4(offset);
            min.add4(offset);
            hkSimdReal scale(m_code->m_info.getScale());
            aabbMax.mul4(scale);
            min.mul4(scale);
            m_min[0] = toIntMin(min(0));
            m_max[0] = toIntMax(aabbMax(0));
            m_min[1] = toIntMin(min(1));
            m_max[1] = toIntMax(aabbMax(1));
            m_min[2] = toIntMin(min(2));
            m_max[2] = toIntMax(aabbMax(2));

            query.m_min[0] = m_min[0] >> 16;
            query.m_max[0] = (m_max[0] >> 16) + 1;
            query.m_min[1] = m_min[1] >> 16;
            query.m_max[1] = (m_max[1] >> 16) + 1;
            query.m_min[2] = m_min[2] >> 16;
            query.m_max[2] = (m_max[2] >> 16) + 1;
            query.m_offset[0] = 0;
            query.m_offset[1] = 0;
            query.m_offset[2] = 0;
            query.m_primitiveOffset = 0;
            query.m_shift = 0;
            query.m_properties[0] = 0;
        }
    }
}

void hkpMoppObbVirtualMachine::generateQueryFromAabb(
    const hkVector4 & aabbMin, const hkVector4 & aabbMax, hkpMoppObbVirtualMachineQuery & query)
{
    const hkpMoppCode::CodeInfo & info = m_code->m_info;
    const hkVector4 & aabbUpper = aabbMax;
    float scale, xOff, yOffset, zOff;
    {
        const hkVector4 & lowerBound = aabbMin;
        scale = info.getScale();
        xOff = info.m_offset(0);
        m_min[0] = toIntMin((lowerBound(0) - xOff) * scale);
        m_max[0] = toIntMax((aabbUpper(0) - xOff) * scale);
        yOffset = info.m_offset(1);
        m_min[1] = toIntMin((lowerBound(1) - yOffset) * scale);
        m_max[1] = toIntMax((aabbUpper(1) - yOffset) * scale);
        zOff = info.m_offset(2);
        m_min[2] = toIntMin((lowerBound(2) - zOff) * scale);
        m_max[2] = toIntMax((aabbUpper(2) - zOff) * scale);
    }

    query.m_min[0] = m_min[0] >> 16;
    query.m_max[0] = (m_max[0] >> 16) + 1;
    query.m_min[1] = m_min[1] >> 16;
    query.m_max[1] = (m_max[1] >> 16) + 1;
    query.m_min[2] = m_min[2] >> 16;
    query.m_max[2] = (m_max[2] >> 16) + 1;
    query.m_offset[0] = 0;
    query.m_offset[1] = 0;
    query.m_offset[2] = 0;
    query.m_primitiveOffset = 0;
    query.m_shift = 0;
    query.m_properties[0] = 0;
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: void hkpMoppObbVirtualMachine::queryAabbOnTree(struct hkpMoppObbVirtualMachineQuery const *, unsigned char const *, int);
// public: void hkpMoppObbVirtualMachine::queryObb(class hkpMoppCode const *, class hkTransform const &, class hkVector4const &, float, class hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator> *);
// public: void hkpMoppObbVirtualMachine::queryAabb(class hkpMoppCode const *, class hkAabb const &, class hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator> *);
// protected: void hkpMoppObbVirtualMachine::generateQueryFromNode(class hkVector4const &, class hkTransform const &, float, struct hkpMoppObbVirtualMachineQuery &);
// protected: void hkpMoppObbVirtualMachine::generateQueryFromAabb(class hkVector4const &, class hkVector4const &, struct hkpMoppObbVirtualMachineQuery &);
// public: void hkPadSpu<class hkpMoppCode const *>::operator=(class hkpMoppCode const *);
// public: class hkpMoppCode const * hkPadSpu<class hkpMoppCode const *>::operator->(void) const;

//protected: void hkpMoppObbVirtualMachine::queryAabbOnTree(struct hkpMoppObbVirtualMachineQuery const *, unsigned char const *, int)
//{
//    mangled_ppc("?queryAabbOnTree@hkpMoppObbVirtualMachine@@IAAXPBUhkpMoppObbVirtualMachineQuery@@PBEH@Z");
//};

//public: void hkpMoppObbVirtualMachine::queryObb(class hkpMoppCode const *, class hkTransform const &, class hkVector4const &, float, class hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator> *)
//{
//    mangled_ppc("?queryObb@hkpMoppObbVirtualMachine@@QAAXPBVhkpMoppCode@@ABVhkTransform@@ABVhkVector4@@MPAV?$hkArray@VhkpMoppPrimitiveInfo@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkpMoppObbVirtualMachine::queryAabb(class hkpMoppCode const *, class hkAabb const &, class hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator> *)
//{
//    mangled_ppc("?queryAabb@hkpMoppObbVirtualMachine@@QAAXPBVhkpMoppCode@@ABVhkAabb@@PAV?$hkArray@VhkpMoppPrimitiveInfo@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: void hkpMoppObbVirtualMachine::generateQueryFromNode(class hkVector4const &, class hkTransform const &, float, struct hkpMoppObbVirtualMachineQuery &)
//{
//    mangled_ppc("?generateQueryFromNode@hkpMoppObbVirtualMachine@@IAAXABVhkVector4@@ABVhkTransform@@MAAUhkpMoppObbVirtualMachineQuery@@@Z");
//};

//protected: void hkpMoppObbVirtualMachine::generateQueryFromAabb(class hkVector4const &, class hkVector4const &, struct hkpMoppObbVirtualMachineQuery &)
//{
//    mangled_ppc("?generateQueryFromAabb@hkpMoppObbVirtualMachine@@IAAXABVhkVector4@@0AAUhkpMoppObbVirtualMachineQuery@@@Z");
//};

//public: void hkPadSpu<class hkpMoppCode const *>::operator=(class hkpMoppCode const *)
//{
//    mangled_ppc("??4?$hkPadSpu@PBVhkpMoppCode@@@@QAAXPBVhkpMoppCode@@@Z");
//};

//public: class hkpMoppCode const * hkPadSpu<class hkpMoppCode const *>::operator->(void) const
//{
//    mangled_ppc("??C?$hkPadSpu@PBVhkpMoppCode@@@@QBAPBVhkpMoppCode@@XZ");
//};

