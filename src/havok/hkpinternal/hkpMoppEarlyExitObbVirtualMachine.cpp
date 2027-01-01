/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpinternal\hkpMoppEarlyExitObbVirtualMachine.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppEarlyExitObbVirtualMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" void hkpProcessFlyingColors(hkBool * enabled);
static hkBool HK_flyingcolors_mopp(false);

#define HK_MOPP_COPY_QUERY \
    if (query != &localQuery) \
    { \
        localQuery = *query; \
        query = &localQuery; \
    }

void hkpMoppEarlyExitObbVirtualMachine::queryOBBOnTree(
    const hkpMoppEarlyExitObbVirtualMachineQuery * query, const unsigned char * code)
{
    hkpMoppEarlyExitObbVirtualMachineQuery localQuery;
    int upper, maximum;
    for (;;)
    {
        int center;
        int command = *code;
        if (m_hit)
            return;
        int lower, radius;
        {
            int minimum;
            switch (command)
            {
            case 0x13:
                upper = code[1] << 1;
                lower = code[2] << 1;
                center = query->m_center[1] + query->m_center[2];
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x14:
                upper = code[1] << 1;
                lower = code[2] << 1;
                center = query->m_center[1] + (255 - query->m_center[2]);
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x15:
                upper = code[1] << 1;
                lower = code[2] << 1;
                center = query->m_center[0] + query->m_center[2];
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x16:
                upper = code[1] << 1;
                lower = code[2] << 1;
                center = query->m_center[0] + (255 - query->m_center[2]);
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x17:
                upper = code[1] << 1;
                lower = code[2] << 1;
                center = query->m_center[0] + query->m_center[1];
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x18:
                upper = code[1] << 1;
                lower = code[2] << 1;
                center = query->m_center[0] + (255 - query->m_center[1]);
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x19:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                center = query->m_center[0] + query->m_center[1] + query->m_center[2];
                radius = query->m_radius << 2;
                goto split;
            case 0x1a:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                center = query->m_center[0] + query->m_center[1] + (255 - query->m_center[2]);
                radius = query->m_radius << 2;
                goto split;
            case 0x1b:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                center = query->m_center[0] + (255 - query->m_center[1]) + query->m_center[2];
                radius = query->m_radius << 2;
                goto split;
            case 0x1c:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                center = query->m_center[0] + (255 - query->m_center[1]) + (255 - query->m_center[2]);
                radius = query->m_radius << 2;
            split:
            {
                code += 4;
                if (center + radius <= lower)
                    continue;
                int offset = code[-1];
                code += offset;
                if (center >= upper + radius)
                    continue;
                queryOBBOnTree(query, code - offset);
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
                    continue;
                int offset = code[-1];
                code += offset;
                if (minimum >= upper)
                    continue;
                queryOBBOnTree(query, code - offset);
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
                queryOBBOnTree(query, code - offset);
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
                    code += offsetLeft;
                    continue;
                }
                int offsetRight = (code[-2] << 8) + code[-1];
                code += offsetRight;
                if (minimum >= upper)
                    continue;
                queryOBBOnTree(query, code - offsetRight + offsetLeft);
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
            case 1: case 2: case 3: case 4:
            {
                int shift = command;
                localQuery.m_offset[0] = (code[1] + query->m_offset[0]) << shift;
                localQuery.m_offset[1] = (code[2] + query->m_offset[1]) << shift;
                localQuery.m_offset[2] = (code[3] + query->m_offset[2]) << shift;
                localQuery.m_shift = query->m_shift + shift;
                int remaining = 16 - localQuery.m_shift;
                localQuery.m_min[0] = m_min[0] >> remaining;
                localQuery.m_min[0] -= localQuery.m_offset[0];
                localQuery.m_min[1] = m_min[1] >> remaining;
                localQuery.m_min[1] -= localQuery.m_offset[1];
                localQuery.m_min[2] = m_min[2] >> remaining;
                localQuery.m_min[2] -= localQuery.m_offset[2];
                localQuery.m_max[0] = m_max[0] >> remaining;
                ++localQuery.m_max[0];
                localQuery.m_max[0] -= localQuery.m_offset[0];
                localQuery.m_max[1] = m_max[1] >> remaining;
                ++localQuery.m_max[1];
                localQuery.m_max[1] -= localQuery.m_offset[1];
                localQuery.m_max[2] = m_max[2] >> remaining;
                ++localQuery.m_max[2];
                localQuery.m_max[2] -= localQuery.m_offset[2];
                localQuery.m_center[0] = m_center[0] >> remaining;
                localQuery.m_center[0] -= localQuery.m_offset[0];
                localQuery.m_center[1] = m_center[1] >> remaining;
                localQuery.m_center[1] -= localQuery.m_offset[1];
                localQuery.m_center[2] = m_center[2] >> remaining;
                localQuery.m_center[2] -= localQuery.m_offset[2];
                localQuery.m_radius = (m_radius >> remaining) + 1;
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
                lower += query->m_primitiveOffset;
                addHit(lower, query->m_properties);
                return;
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
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, 342))
                    __debugbreak();
            }
            }
        }
    }
}

#undef HK_MOPP_COPY_QUERY

void hkpMoppEarlyExitObbVirtualMachine::generateQueryFromNode(
    const hkVector4 & halfExtents, const hkTransform & transform, const float & tolerance,
    hkpMoppEarlyExitObbVirtualMachineQuery & query)
{
    hkVector4 ex, ez, zCol;
    {
        hkVector4 min;
        float boundingRadius;
        {
            float extentLength;
            const hkRotation & rot = transform.getRotation();
            {
                hkVector4 xAxis, ey, axisY;
                ex.setBroadcast3clobberW(halfExtents, 0);
                ey.setBroadcast3clobberW(halfExtents, 1);
                ez.setBroadcast3clobberW(halfExtents, 2);
                xAxis.setMul4(ex, rot.getColumn(0));
                axisY.setMul4(ey, rot.getColumn(1));
                zCol.setMul4(ez, rot.getColumn(2));
                xAxis.setAbs4(xAxis);
                axisY.setAbs4(axisY);
                zCol.setAbs4(zCol);
                {
                    hkVector4 aabbMax, tolerance4;
                    aabbMax.setAdd4(xAxis, axisY);
                    aabbMax.add4(zCol);
                    tolerance4.setAll(tolerance);
                    aabbMax.add4(tolerance4);
                    min.setNeg4(aabbMax);
                    aabbMax.add4(transform.getTranslation());
                    min.add4(transform.getTranslation());

                    m_min[0] = toIntMin((min(0) - m_code->m_info.m_offset(0)) * m_code->m_info.getScale());
                    m_max[0] = toIntMax((aabbMax(0) - m_code->m_info.m_offset(0)) * m_code->m_info.getScale());
                    m_min[1] = toIntMin((min(1) - m_code->m_info.m_offset(1)) * m_code->m_info.getScale());
                    m_max[1] = toIntMax((aabbMax(1) - m_code->m_info.m_offset(1)) * m_code->m_info.getScale());
                    m_min[2] = toIntMin((min(2) - m_code->m_info.m_offset(2)) * m_code->m_info.getScale());
                    m_max[2] = toIntMax((aabbMax(2) - m_code->m_info.m_offset(2)) * m_code->m_info.getScale());
                    m_center[0] = (m_min[0] + m_max[0]) >> 1;
                    m_center[1] = (m_min[1] + m_max[1]) >> 1;
                    m_center[2] = (m_min[2] + m_max[2]) >> 1;
                    extentLength = halfExtents.length3();
                    boundingRadius = extentLength + tolerance;
                    m_radius = toIntMax(boundingRadius * m_code->m_info.getScale());

                    query.m_min[0] = m_min[0] >> 16;
                    query.m_max[0] = (m_max[0] >> 16) + 1;
                    query.m_min[1] = m_min[1] >> 16;
                    query.m_max[1] = (m_max[1] >> 16) + 1;
                    query.m_min[2] = m_min[2] >> 16;
                    query.m_max[2] = (m_max[2] >> 16) + 1;
                    query.m_center[0] = m_center[0] >> 16;
                    query.m_center[1] = m_center[1] >> 16;
                    query.m_center[2] = m_center[2] >> 16;
                    query.m_radius = (m_radius >> 16) + 1;
                    query.m_offset[0] = 0;
                    query.m_offset[1] = 0;
                    query.m_offset[2] = 0;
                    query.m_primitiveOffset = 0;
                    query.m_shift = 0;
                    for (int i = 0; i < 1; ++i)
                        query.m_properties[i] = 0;
                }
            }
        }
    }
}

hkBool hkpMoppEarlyExitObbVirtualMachine::queryObb(
    const hkpMoppCode * code, const hkTransform & transform, const hkVector4 & halfExtents, const float & tolerance)
{
    if (!HK_flyingcolors_mopp)
    {
        hkpProcessFlyingColors(&HK_flyingcolors_mopp);
        if (!HK_flyingcolors_mopp)
            return false;
    }
    m_code = code;
    const unsigned char * data = &m_code->m_data[0];
    {
        __declspec(align(16)) hkpMoppEarlyExitObbVirtualMachineQuery query;
        generateQueryFromNode(halfExtents, transform, tolerance, query);
        query.m_properties[0] = 0;
        m_hit = false;
        queryOBBOnTree(&query, data);
        return m_hit;
    }
}

void hkpMoppEarlyExitObbVirtualMachine::addHit(unsigned int, const unsigned int[])
{
    m_hit = true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: void hkpMoppEarlyExitObbVirtualMachine::queryOBBOnTree(struct hkpMoppEarlyExitObbVirtualMachineQuery const *, unsigned char const *);
// protected: void hkpMoppEarlyExitObbVirtualMachine::generateQueryFromNode(class hkVector4const &, class hkTransform const &, float const &, struct hkpMoppEarlyExitObbVirtualMachineQuery &);
// public: class hkBool hkpMoppEarlyExitObbVirtualMachine::queryObb(class hkpMoppCode const *, class hkTransform const &, class hkVector4const &, float const &);
// protected: void hkpMoppEarlyExitObbVirtualMachine::addHit(unsigned int, unsigned int const *const);

//protected: void hkpMoppEarlyExitObbVirtualMachine::queryOBBOnTree(struct hkpMoppEarlyExitObbVirtualMachineQuery const *, unsigned char const *)
//{
//    mangled_ppc("?queryOBBOnTree@hkpMoppEarlyExitObbVirtualMachine@@IAAXPBUhkpMoppEarlyExitObbVirtualMachineQuery@@PBE@Z");
//};

//protected: void hkpMoppEarlyExitObbVirtualMachine::generateQueryFromNode(class hkVector4const &, class hkTransform const &, float const &, struct hkpMoppEarlyExitObbVirtualMachineQuery &)
//{
//    mangled_ppc("?generateQueryFromNode@hkpMoppEarlyExitObbVirtualMachine@@IAAXABVhkVector4@@ABVhkTransform@@ABMAAUhkpMoppEarlyExitObbVirtualMachineQuery@@@Z");
//};

//public: class hkBool hkpMoppEarlyExitObbVirtualMachine::queryObb(class hkpMoppCode const *, class hkTransform const &, class hkVector4const &, float const &)
//{
//    mangled_ppc("?queryObb@hkpMoppEarlyExitObbVirtualMachine@@QAA?AVhkBool@@PBVhkpMoppCode@@ABVhkTransform@@ABVhkVector4@@ABM@Z");
//};

//protected: void hkpMoppEarlyExitObbVirtualMachine::addHit(unsigned int, unsigned int const *const)
//{
//    mangled_ppc("?addHit@hkpMoppEarlyExitObbVirtualMachine@@IAAXIQBI@Z");
//};

