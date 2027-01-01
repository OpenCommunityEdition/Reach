/* ---------- headers */

#include "havok\hkpinternal\hkpMoppModifyVirtualMachine.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppModifyVirtualMachine.cpp"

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

inline int hkPointerToInt32(void const * p)
{
    return reinterpret_cast<int>(p);
}

hkBool hkpMoppModifyVirtualMachine::queryModicationPointsRecursive(
    const hkpMoppObbVirtualMachineQuery * query, const unsigned char * code, int chunkOffset)
{
    hkpMoppObbVirtualMachineQuery localQuery;
    int upper, maximum;
    for (;;)
    {
        int command = *code;
        int offsetRight;
        int lower;
        {
            int minimum, offsetLeft;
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
                goto split;
            case 0x10: case 0x11: case 0x12:
                upper = code[1];
                lower = code[2];
                minimum = query->m_min[command - 0x10];
                maximum = query->m_max[command - 0x10];
                goto split;
            case 0x20: case 0x21: case 0x22:
                lower = code[1];
                upper = lower + 1;
                minimum = query->m_min[command - 0x20];
                maximum = query->m_max[command - 0x20];
                --code;
                goto split;
            case 0x23: case 0x24: case 0x25:
                upper = code[1];
                lower = code[2];
                minimum = query->m_min[command - 0x23];
                maximum = query->m_max[command - 0x23];
                offsetLeft = (code[3] << 8) + code[4];
                offsetRight = (code[5] << 8) + code[6];
                code += 7;
                goto visit;
            split:
                code += 4;
                offsetLeft = 0;
                offsetRight = code[-1];
            visit:
            {
                hkBool removeLeftChild(false);
                hkBool rightRemoved(false);
                do
                {
                    if (maximum <= lower)
                    {
                        if (minimum < upper)
                        {
                            removeLeftChild = queryModicationPointsRecursive(query, code + offsetLeft, chunkOffset);
                            break;
                        }
                        return false;
                    }
                    if (minimum >= upper)
                    {
                        rightRemoved = queryModicationPointsRecursive(query, code + offsetRight, chunkOffset);
                        break;
                    }
                    removeLeftChild = queryModicationPointsRecursive(query, code + offsetLeft, chunkOffset);
                    rightRemoved = queryModicationPointsRecursive(query, code + offsetRight, chunkOffset);
                    break;
                } while (true);
                if (removeLeftChild & !rightRemoved)
                    m_modifier->addTerminalRemoveInfo(hkPointerToInt32(code) + offsetLeft - hkPointerToInt32(&m_code->m_data[0]));
                if (rightRemoved & !removeLeftChild)
                    m_modifier->addTerminalRemoveInfo(hkPointerToInt32(code) + offsetRight - hkPointerToInt32(&m_code->m_data[0]));
                return removeLeftChild & rightRemoved;
            }
            case 0x26: case 0x27: case 0x28:
                minimum = query->m_min[command - 0x26];
                maximum = query->m_max[command - 0x26];
                lower = code[1];
                upper = code[2];
                if (maximum < lower || minimum >= upper)
                    return false;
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
                    return false;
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
                const unsigned char * chunkStart;
                {
                    int chunkNumber = (code[1] << 8) | code[2];
                    chunkOffset = chunkNumber << 9;
                }
                chunkStart = m_code->m_data.begin() + chunkOffset;
                code = chunkStart;
                continue;
            }
            case 0x70:
            {
                chunkOffset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4];
                const unsigned char * chunkStart = m_code->m_data.begin() + chunkOffset;
                code = chunkStart;
                continue;
            }
            case 13:
                code += 5;
                continue;
            case 1: case 2: case 3: case 4:
            {
                int shift = command;
                localQuery.m_offset[0] = (code[1] + query->m_offset[0]) << shift;
                localQuery.m_offset[1] = (code[2] + query->m_offset[1]) << shift;
                localQuery.m_offset[2] = (code[3] + query->m_offset[2]) << shift;
                localQuery.m_shift = query->m_shift + shift;
                int remaining = 16 - localQuery.m_shift;
                localQuery.m_min[0] = (m_min[0] >> remaining) - localQuery.m_offset[0];
                localQuery.m_min[1] = (m_min[1] >> remaining) - localQuery.m_offset[1];
                localQuery.m_min[2] = (m_min[2] >> remaining) - localQuery.m_offset[2];
                localQuery.m_max[0] = (m_max[0] >> remaining) + (1 - localQuery.m_offset[0]);
                localQuery.m_max[1] = (m_max[1] >> remaining) + (1 - localQuery.m_offset[1]);
                localQuery.m_max[2] = (m_max[2] >> remaining) + (1 - localQuery.m_offset[2]);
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
                goto done;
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
                    unsigned int primitiveId = ((chunkIndex << 8) & m_chunkIdMask) | lower;
                    addHit(primitiveId, query->m_properties, 0);
                    goto done;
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
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, 293))
                    __debugbreak();
            }
            }
        }
    }
done:
    return m_remove;
}

#undef HK_MOPP_COPY_QUERY

void hkpMoppModifyVirtualMachine::queryAabb(
    const hkpMoppCode * code, const hkAabb & aabb, hkpMoppModifier * modifier)
{
    if (!HK_flyingcolors_mopp)
    {
        hkpProcessFlyingColors(&HK_flyingcolors_mopp);
        if (!HK_flyingcolors_mopp)
            return;
    }
    m_code = code;
    m_modifier = modifier;
    initQuery(0);
    {
        const unsigned char * codeBegin;
        hkpMoppObbVirtualMachineQuery query;
        generateQueryFromAabb(aabb.m_min, aabb.m_max, query);
        codeBegin = &m_code->m_data[0];
        m_chunkIdMask = -(codeBegin[0] == 13);
        hkBool removeAll = queryModicationPointsRecursive(&query, codeBegin, 0);
        if (removeAll)
        {
            int offset = m_code->m_data[0] == 13 ? 5 : 0;
            modifier->addTerminalRemoveInfo(offset);
        }
    }
}

void hkpMoppModifyVirtualMachine::addHit(
    unsigned int primitiveId, const unsigned int properties[], unsigned long)
{
    m_remove = m_modifier->shouldTerminalBeRemoved(primitiveId, properties);
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: class hkBool hkpMoppModifyVirtualMachine::queryModicationPointsRecursive(struct hkpMoppObbVirtualMachineQuery const *, unsigned char const *, int);
// public: void hkpMoppModifyVirtualMachine::queryAabb(class hkpMoppCode const *, class hkAabb const &, class hkpMoppModifier *);
// int hkPointerToInt32(void const *);
// protected: void hkpMoppModifyVirtualMachine::addHit(unsigned int, unsigned int const *const, unsigned long);

//protected: class hkBool hkpMoppModifyVirtualMachine::queryModicationPointsRecursive(struct hkpMoppObbVirtualMachineQuery const *, unsigned char const *, int)
//{
//    mangled_ppc("?queryModicationPointsRecursive@hkpMoppModifyVirtualMachine@@IAA?AVhkBool@@PBUhkpMoppObbVirtualMachineQuery@@PBEH@Z");
//};

//public: void hkpMoppModifyVirtualMachine::queryAabb(class hkpMoppCode const *, class hkAabb const &, class hkpMoppModifier *)
//{
//    mangled_ppc("?queryAabb@hkpMoppModifyVirtualMachine@@QAAXPBVhkpMoppCode@@ABVhkAabb@@PAVhkpMoppModifier@@@Z");
//};

//int hkPointerToInt32(void const *)
//{
//    mangled_ppc("?hkPointerToInt32@@YAHPBX@Z");
//};

//protected: void hkpMoppModifyVirtualMachine::addHit(unsigned int, unsigned int const *const, unsigned long)
//{
//    mangled_ppc("?addHit@hkpMoppModifyVirtualMachine@@IAAXIQBIK@Z");
//};

