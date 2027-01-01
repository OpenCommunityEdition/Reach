/* ---------- headers */

#include "havok/hkbase/hkMath.h"

#include "havok\hkpinternal\hkpMoppRayVirtualMachine.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppRayVirtualMachine.cpp"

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

void hkpMoppRayVirtualMachine::queryRayOnTree(
    const hkpMoppRayVirtualMachineQuery * query, const unsigned char * code)
{
    hkpMoppRayVirtualMachineQuery localQuery;
    int upper, end;
    for (;;)
    {
        int lower, radius;
        int command = *code;
        {
            int start;
            switch (command)
            {
            case 0x13:
                upper = code[1] << 1;
                lower = code[2] << 1;
                start = query->m_from[1] + query->m_from[2];
                end = query->m_to[1] + query->m_to[2];
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x14:
                upper = code[1] << 1;
                lower = code[2] << 1;
                start = query->m_from[1] + (255 - query->m_from[2]);
                end = query->m_to[1] + (255 - query->m_to[2]);
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x15:
                upper = code[1] << 1;
                lower = code[2] << 1;
                start = query->m_from[0] + query->m_from[2];
                end = query->m_to[0] + query->m_to[2];
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x16:
                upper = code[1] << 1;
                lower = code[2] << 1;
                start = query->m_from[0] + (255 - query->m_from[2]);
                end = query->m_to[0] + (255 - query->m_to[2]);
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x17:
                upper = code[1] << 1;
                lower = code[2] << 1;
                start = query->m_from[0] + query->m_from[1];
                end = query->m_to[0] + query->m_to[1];
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x18:
                upper = code[1] << 1;
                lower = code[2] << 1;
                start = query->m_from[0] + (255 - query->m_from[1]);
                end = query->m_to[0] + (255 - query->m_to[1]);
                radius = query->m_radius + (query->m_radius >> 1) + 1;
                goto split;
            case 0x19:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                start = query->m_from[0] + query->m_from[1] + query->m_from[2];
                end = query->m_to[0] + query->m_to[1] + query->m_to[2];
                radius = query->m_radius << 2;
                goto split;
            case 0x1a:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                start = query->m_from[0] + query->m_from[1] + (255 - query->m_from[2]);
                end = query->m_to[0] + query->m_to[1] + (255 - query->m_to[2]);
                radius = query->m_radius << 2;
                goto split;
            case 0x1b:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                start = query->m_from[0] + (255 - query->m_from[1]) + query->m_from[2];
                end = query->m_to[0] + (255 - query->m_to[1]) + query->m_to[2];
                radius = query->m_radius << 2;
                goto split;
            case 0x1c:
                upper = (code[1] << 1) + code[1];
                lower = (code[2] << 1) + code[2];
                start = query->m_from[0] + (255 - query->m_from[1]) + (255 - query->m_from[2]);
                end = query->m_to[0] + (255 - query->m_to[1]) + (255 - query->m_to[2]);
                radius = query->m_radius << 2;
                goto split;
            case 0x10: case 0x11: case 0x12:
                upper = code[1];
                lower = code[2];
                start = query->m_from[command - 0x10];
                end = query->m_to[command - 0x10];
                radius = query->m_radius;
            split:
            {
                code += 4;
                if (end + radius < lower && start + radius < lower)
                    continue;
                int offset = code[-1];
                code += offset;
                if (start > upper + radius && end > upper + radius)
                    continue;
                queryRayOnTree(query, code - offset);
                continue;
            }
            case 0x20: case 0x21: case 0x22:
            {
                lower = code[1];
                start = query->m_from[command - 0x20];
                end = query->m_to[command - 0x20];
                radius = query->m_radius;
                code += 3;
                if (end + radius < lower && start + radius < lower)
                    continue;
                int offset = code[-1];
                code += offset;
                if (start > lower + radius + 1 && end > lower + radius + 1)
                    continue;
                queryRayOnTree(query, code - offset);
                continue;
            }
            case 0x23: case 0x24: case 0x25:
            {
                upper = code[1];
                lower = code[2];
                start = query->m_from[command - 0x23];
                end = query->m_to[command - 0x23];
                radius = query->m_radius;
                int offsetLeft = (code[3] << 8) + code[4];
                code += 7;
                if (end + radius < lower && start + radius < lower)
                {
                    code += offsetLeft;
                    continue;
                }
                int offsetRight = (code[-2] << 8) + code[-1];
                code += offsetRight;
                if (start > upper + radius && end > upper + radius)
                    continue;
                queryRayOnTree(query, code - offsetRight + offsetLeft);
                continue;
            }
            case 0x26: case 0x27: case 0x28:
                start = query->m_from[command - 0x26];
                end = query->m_to[command - 0x26];
                lower = code[1];
                upper = code[2];
                radius = query->m_radius;
                if ((end + radius < lower && start + radius < lower) ||
                    (start > upper + radius && end > upper + radius))
                    return;
                code += 3;
                continue;
            case 0x29: case 0x2a: case 0x2b:
                start = m_from[command - 0x29];
                end = m_to[command - 0x29];
                lower = read24(code + 1);
                upper = read24(code + 4);
                radius = query->m_radius;
                if ((end + radius < lower && start + radius < lower) ||
                    (start > upper + radius && end > upper + radius))
                    return;
                code += 7;
                continue;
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
                int newShift = 16 - localQuery.m_shift;
                localQuery.m_from[0] = m_from[0] >> newShift;
                localQuery.m_from[0] -= localQuery.m_offset[0];
                localQuery.m_from[1] = m_from[1] >> newShift;
                localQuery.m_from[1] -= localQuery.m_offset[1];
                localQuery.m_from[2] = m_from[2] >> newShift;
                localQuery.m_from[2] -= localQuery.m_offset[2];
                localQuery.m_to[0] = m_to[0] >> newShift;
                localQuery.m_to[0] -= localQuery.m_offset[0];
                localQuery.m_to[1] = m_to[1] >> newShift;
                localQuery.m_to[1] -= localQuery.m_offset[1];
                localQuery.m_to[2] = m_to[2] >> newShift;
                localQuery.m_to[2] -= localQuery.m_offset[2];
                localQuery.m_radius = (m_radius >> newShift) + 1;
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
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, 309))
                    __debugbreak();
            }
            }
        }
    }
}

#undef HK_MOPP_COPY_QUERY

void hkpMoppRayVirtualMachine::queryRay(const hkpMoppCode * code, const hkVector4 & from,
    const hkVector4 & to, float radius, hkArray<hkpMoppPrimitiveInfo> * primitives)
{
    if (!HK_flyingcolors_mopp)
    {
        hkpProcessFlyingColors(&HK_flyingcolors_mopp);
        if (!HK_flyingcolors_mopp)
            return;
    }
    const unsigned char * data = &code->m_data[0];
    initQuery(primitives);
    m_from[0] = toIntMin((from(0) - code->m_info.m_offset(0)) * code->m_info.getScale());
    m_from[1] = toIntMin((from(1) - code->m_info.m_offset(1)) * code->m_info.getScale());
    m_from[2] = toIntMin((from(2) - code->m_info.m_offset(2)) * code->m_info.getScale());
    m_to[0] = toIntMax((to(0) - code->m_info.m_offset(0)) * code->m_info.getScale());
    m_to[1] = toIntMax((to(1) - code->m_info.m_offset(1)) * code->m_info.getScale());
    m_to[2] = toIntMax((to(2) - code->m_info.m_offset(2)) * code->m_info.getScale());
    m_radius = toIntMax(radius * code->m_info.getScale());

    {
        __declspec(align(16)) hkpMoppRayVirtualMachineQuery query;
        query.m_from[0] = m_from[0] >> 16;
        query.m_from[1] = m_from[1] >> 16;
        query.m_from[2] = m_from[2] >> 16;
        query.m_to[0] = m_to[0] >> 16;
        query.m_to[1] = m_to[1] >> 16;
        query.m_to[2] = m_to[2] >> 16;
        query.m_radius = (m_radius >> 16) + 1;
        query.m_offset[0] = 0;
        query.m_offset[1] = 0;
        query.m_offset[2] = 0;
        query.m_primitiveOffset = 0;
        query.m_shift = 0;
        for (int i = 0; i < 1; ++i)
            query.m_properties[i] = 0;
        queryRayOnTree(&query, data);
    }
}

int hkpMoppVirtualMachine::toIntMin(float value)
{
    return hkMath::hkToIntFast(value) - 1;
}

int hkpMoppVirtualMachine::toIntMax(float value)
{
    return hkMath::hkToIntFast(value) + 1;
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: void hkpMoppRayVirtualMachine::queryRayOnTree(struct hkpMoppRayVirtualMachineQuery const *, unsigned char const *);
// public: void hkpMoppRayVirtualMachine::queryRay(class hkpMoppCode const *, class hkVector4const &, class hkVector4const &, float, class hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator> *);
// protected: static int hkpMoppVirtualMachine::toIntMin(float);
// protected: static int hkpMoppVirtualMachine::toIntMax(float);

//protected: void hkpMoppRayVirtualMachine::queryRayOnTree(struct hkpMoppRayVirtualMachineQuery const *, unsigned char const *)
//{
//    mangled_ppc("?queryRayOnTree@hkpMoppRayVirtualMachine@@IAAXPBUhkpMoppRayVirtualMachineQuery@@PBE@Z");
//};

//public: void hkpMoppRayVirtualMachine::queryRay(class hkpMoppCode const *, class hkVector4const &, class hkVector4const &, float, class hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator> *)
//{
//    mangled_ppc("?queryRay@hkpMoppRayVirtualMachine@@QAAXPBVhkpMoppCode@@ABVhkVector4@@1MPAV?$hkArray@VhkpMoppPrimitiveInfo@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: static int hkpMoppVirtualMachine::toIntMin(float)
//{
//    mangled_ppc("?toIntMin@hkpMoppVirtualMachine@@KAHM@Z");
//};

//protected: static int hkpMoppVirtualMachine::toIntMax(float)
//{
//    mangled_ppc("?toIntMax@hkpMoppVirtualMachine@@KAHM@Z");
//};

