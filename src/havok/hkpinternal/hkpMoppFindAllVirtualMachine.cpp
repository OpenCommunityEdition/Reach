/* ---------- headers */

#include "havok\hkpinternal\hkpMoppFindAllVirtualMachine.h"

#include "havok\hkbase\hkError.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppFindAllVirtualMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define HK_MOPP_COPY_QUERY \
    if (query != &localQuery) \
    { \
        localQuery = *query; \
        query = &localQuery; \
    }

// Jumps, offsets, terminals and properties are independent of split traversal.
#define HK_MOPP_COMMON_COMMANDS(line) \
    case 0x26: case 0x27: case 0x28: \
        code += 3; \
        continue; \
    case 0x29: case 0x2a: case 0x2b: \
        code += 7; \
        continue; \
    case 5: \
        primitiveId = code[1]; \
        code += 2; \
        code += primitiveId; \
        continue; \
    case 6: \
        high = code[1]; \
        primitiveId = code[2]; \
        code += 3; \
        code += (high << 8) + primitiveId; \
        continue; \
    case 7: \
    { \
        high = code[1]; \
        unsigned int middle = code[2]; \
        primitiveId = code[3]; \
        code += 4; \
        code += (high << 16) + (middle << 8) + primitiveId; \
        continue; \
    } \
    case 1: case 2: case 3: case 4: \
        code += 4; \
        continue; \
    case 9: \
    { \
        unsigned int offset = code[1]; \
        HK_MOPP_COPY_QUERY \
        localQuery.m_primitiveOffset += offset; \
        code += 2; \
        continue; \
    } \
    case 10: \
    { \
        unsigned int offset = (code[1] << 8) + code[2]; \
        HK_MOPP_COPY_QUERY \
        localQuery.m_primitiveOffset += offset; \
        code += 3; \
        continue; \
    } \
    case 11: \
    { \
        unsigned int offset = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4]; \
        HK_MOPP_COPY_QUERY \
        localQuery.m_primitiveOffset = offset; \
        code += 5; \
        continue; \
    } \
    case 0: \
        return; \
    case 0x50: \
        primitiveId = code[1]; \
        goto terminal; \
    case 0x51: \
        high = code[1]; \
        high <<= 8; \
        primitiveId = code[2]; \
        primitiveId += high; \
        goto terminal; \
    case 0x52: \
        primitiveId = code[1]; \
        primitiveId <<= 16; \
        high = code[2]; \
        high <<= 8; \
        high += code[3]; \
        primitiveId += high; \
        goto terminal; \
    case 0x53: \
        primitiveId = code[1]; \
        primitiveId <<= 24; \
        high = code[2]; \
        high <<= 16; \
        primitiveId += high; \
        high = code[3]; \
        primitiveId += code[4]; \
        high <<= 8; \
        primitiveId += high; \
        goto terminal; \
    case 0x30: case 0x31: case 0x32: case 0x33: \
    case 0x34: case 0x35: case 0x36: case 0x37: \
    case 0x38: case 0x39: case 0x3a: case 0x3b: \
    case 0x3c: case 0x3d: case 0x3e: case 0x3f: \
    case 0x40: case 0x41: case 0x42: case 0x43: \
    case 0x44: case 0x45: case 0x46: case 0x47: \
    case 0x48: case 0x49: case 0x4a: case 0x4b: \
    case 0x4c: case 0x4d: case 0x4e: case 0x4f: \
        primitiveId = command - 0x30; \
    terminal: \
        primitiveId += query->m_primitiveOffset; \
        addHit(primitiveId, query->m_properties); \
        return; \
    case 0x60: case 0x61: case 0x62: case 0x63: \
    { \
        unsigned int savedProperty; \
        { \
            unsigned int index = code[0] - 0x60; \
            unsigned int value = code[1]; \
            code += 2; \
            localQuery.m_properties[index] = value; \
        } \
    setProperty: \
        savedProperty = localQuery.m_properties[0]; \
        HK_MOPP_COPY_QUERY \
        localQuery.m_properties[0] = savedProperty; \
        continue; \
    } \
    case 0x64: case 0x65: case 0x66: case 0x67: \
    { \
        unsigned int index = code[0] - 0x64; \
        unsigned int value = (code[1] << 8) + code[2]; \
        localQuery.m_properties[index] = value; \
        code += 3; \
        goto setProperty; \
    } \
    case 0x68: case 0x69: case 0x6a: case 0x6b: \
    { \
        unsigned int index = code[0] - 0x68; \
        unsigned int value = (code[1] << 24) + (code[2] << 16) + (code[3] << 8) + code[4]; \
        localQuery.m_properties[index] = value; \
        code += 5; \
        goto setProperty; \
    } \
    default: \
    { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << "Unknown command - This mopp data has been corrupted (check for memory trashing), " \
                "or an hkpMoppBvTreeShape has been pointed at invalid mopp data.\n"; \
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, line)) \
            __debugbreak(); \
    }

void hkpMoppFindAllVirtualMachine::queryOnTree(
    const hkpMoppFindAllVirtualMachineQuery * query, const unsigned char * code)
{
    unsigned int high;
    hkpMoppFindAllVirtualMachineQuery localQuery;
    for (;;)
    {
        unsigned int primitiveId;
        unsigned int command = *code;
        switch (command)
        {
        case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x14: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c:
        {
            unsigned int offsetRight = code[3];
            code += 4;
            queryOnTree(query, code);
            code += offsetRight;
            continue;
        }
        case 0x20: case 0x21: case 0x22:
        {
            unsigned int offsetRight = code[2];
            code += 3;
            queryOnTree(query, code);
            code += offsetRight;
            continue;
        }
        case 0x23: case 0x24: case 0x25:
        {
            unsigned int offsetLeft = (code[3] << 8) + code[4];
            unsigned int offsetRight = (code[5] << 8) + code[6];
            code += 7;
            queryOnTree(query, code + offsetLeft);
            code += offsetRight;
            continue;
        }
        HK_MOPP_COMMON_COMMANDS(113)
        }
    }
}

void hkpMoppFindAllVirtualMachine::queryOnTreeRight(
    const hkpMoppFindAllVirtualMachineQuery * query, const unsigned char * code)
{
    unsigned int high;
    hkpMoppFindAllVirtualMachineQuery localQuery;
    for (;;)
    {
        unsigned int primitiveId;
        unsigned int command = *code;
        switch (command)
        {
        case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x14: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c:
        {
            unsigned int offsetRight = code[3];
            code += 4;
            code += offsetRight;
            continue;
        }
        case 0x20: case 0x21: case 0x22:
        {
            unsigned int offsetRight = code[2];
            code += 3;
            code += offsetRight;
            continue;
        }
        case 0x23: case 0x24: case 0x25:
        {
            unsigned int offsetRight = (code[5] << 8) + code[6];
            code += 7;
            code += offsetRight;
            continue;
        }
        HK_MOPP_COMMON_COMMANDS(211)
        }
    }
}

void hkpMoppFindAllVirtualMachine::queryOnTreeLeft(
    const hkpMoppFindAllVirtualMachineQuery * query, const unsigned char * code)
{
    unsigned int high;
    hkpMoppFindAllVirtualMachineQuery localQuery;
    for (;;)
    {
        unsigned int primitiveId;
        unsigned int command = *code;
        switch (command)
        {
        case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x14: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c:
        {
            code += 4;
            continue;
        }
        case 0x20: case 0x21: case 0x22:
        {
            code += 3;
            continue;
        }
        case 0x23: case 0x24: case 0x25:
        {
            unsigned int offsetLeft = (code[3] << 8) + code[4];
            code += 7;
            code += offsetLeft;
            continue;
        }
        HK_MOPP_COMMON_COMMANDS(305)
        }
    }
}

#undef HK_MOPP_COMMON_COMMANDS
#undef HK_MOPP_COPY_QUERY


/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpMoppFindAllVirtualMachine::queryOnTree(struct hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery const *, unsigned char const *);
// public: void hkpMoppFindAllVirtualMachine::queryOnTreeRight(struct hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery const *, unsigned char const *);
// public: void hkpMoppFindAllVirtualMachine::queryOnTreeLeft(struct hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery const *, unsigned char const *);

//public: void hkpMoppFindAllVirtualMachine::queryOnTree(struct hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery const *, unsigned char const *)
//{
//    mangled_ppc("?queryOnTree@hkpMoppFindAllVirtualMachine@@QAAXPBUhkpMoppFindAllVirtualMachineQuery@1@PBE@Z");
//};

//public: void hkpMoppFindAllVirtualMachine::queryOnTreeRight(struct hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery const *, unsigned char const *)
//{
//    mangled_ppc("?queryOnTreeRight@hkpMoppFindAllVirtualMachine@@QAAXPBUhkpMoppFindAllVirtualMachineQuery@1@PBE@Z");
//};

//public: void hkpMoppFindAllVirtualMachine::queryOnTreeLeft(struct hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery const *, unsigned char const *)
//{
//    mangled_ppc("?queryOnTreeLeft@hkpMoppFindAllVirtualMachine@@QAAXPBUhkpMoppFindAllVirtualMachineQuery@1@PBE@Z");
//};

