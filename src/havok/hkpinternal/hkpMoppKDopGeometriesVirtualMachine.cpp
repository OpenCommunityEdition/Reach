/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkSceneData/hkxIndexBuffer.h" // hkIsPodType<unsigned int>

#include "havok\hkpinternal\hkpMoppKDopGeometriesVirtualMachine.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Machine\\hkpMoppKDopGeometriesVirtualMachine.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMoppKDopGeometriesVirtualMachine::hkpMoppKDopGeometriesVirtualMachine()
{
}

hkpMoppKDopGeometriesVirtualMachine::~hkpMoppKDopGeometriesVirtualMachine()
{
}

void hkpMoppKDopGeometriesVirtualMachine::queryMopp(
    const hkpMoppCode * code, const hkpMoppKDopQuery & query, hkpMoppInfo * output)
{
    m_output = output;
    m_inverseScale = 1.0f / code->m_info.getScale();
    m_offset = code->m_info.m_offset;
    m_done = false;
    m_query = query;

    const unsigned char * data;
    {
    __declspec(align(16)) hkpMoppKDopGeometriesVirtualMachineQuery localQuery;
    localQuery.m_offset[0] = 0;
    localQuery.m_offset[1] = 0;
    localQuery.m_offset[2] = 0;
    localQuery.m_shift = 0;
    localQuery.m_primitiveOffset = 0;
    m_primitiveId = -1;
    m_depth = 0;
    {
    float extent = 16777216.0f * m_inverseScale;
    for (int i = 0; i < 13; ++i)
    {
        if (i < 3)
        {
            m_kdop.setLow(i, -extent * 2.0f);
            m_kdop.setHigh(i, extent * 2.0f);
        }
        else if (i < 9)
        {
            m_kdop.setLow(i, -extent * 2.0f * hkMath::sqrt(2.0f));
            m_kdop.setHigh(i, extent * 2.0f * hkMath::sqrt(2.0f));
        }
        else
        {
            m_kdop.setLow(i, -extent * 2.0f * hkMath::sqrt(3.0f));
            m_kdop.setHigh(i, extent * 2.0f * hkMath::sqrt(3.0f));
        }
    }
    }
    data = &code->m_data[0];
    for (int i = 0; i < 1; ++i)
        localQuery.m_properties[i] = 0;
    queryMoppKDopGeometriesRecurse(&localQuery, data);
    }
}

void hkpMoppKDopGeometriesVirtualMachine::addHit(unsigned int primitiveId, const unsigned int properties[])
{
    if (m_visited.indexOf(primitiveId) == -1)
    {
        hkBool found = m_query.m_filter && primitiveId == m_query.m_primitiveId;
        if (!m_query.m_filter || found)
        {
            pushKDop(true, primitiveId);
            m_query.m_found = m_query.m_found || found;
        }
        m_visited.pushBack(primitiveId);
    }
    if (m_query.m_found)
        m_done = true;
}

void hkpMoppKDopGeometriesVirtualMachine::pushKDop(hkBool terminal, unsigned int primitiveId)
{
    hkpMoppInfo * info = m_output;
    info->m_isTerminal = terminal;
    if (info->m_isTerminal)
        info->m_primitiveId = primitiveId;
    info->m_depth = static_cast<signed char>(m_depth);
    info->m_dop = m_kdop;
    ++m_output;
}

void hkpMoppKDopGeometriesVirtualMachine::popKDop()
{
    --m_output;
}

void doubleCut(hkp26Dop & dop, hkp26Dop::DOP_AXIS axis, float low, float high, float & oldLow, float & oldHigh)
{
    oldLow = dop.getLow(axis);
    oldHigh = dop.getHigh(axis);
    dop.setLow(axis, low);
    dop.setHigh(axis, high);
}

float shiftDopLow(hkp26Dop & dop, hkp26Dop::DOP_AXIS axis, float low)
{
    float old = dop.getLow(axis);
    dop.setLow(axis, low);
    return old;
}

float shiftDopHigh(hkp26Dop & dop, hkp26Dop::DOP_AXIS axis, float high)
{
    float old = dop.getHigh(axis);
    dop.setHigh(axis, high);
    return old;
}

hkpMoppKDopQuery::hkpMoppKDopQuery()
{
    m_found = false;
    m_maxDepth = -1;
    m_filter = false;
    m_primitiveId = 0;
}

void hkp26Dop::setLow(int axis, float value)
{
    m_distances[axis * 2] = value;
}

void hkp26Dop::setHigh(int axis, float value)
{
    (m_distances + 1)[axis * 2] = value;
}

float hkp26Dop::getLow(int axis) const
{
    return m_distances[axis * 2];
}

float hkp26Dop::getHigh(int axis) const
{
    return (m_distances + 1)[axis * 2];
}

#define HK_MOPP_COPY_QUERY \
    if (query != &localQuery) \
    { \
        localQuery = *query; \
        query = &localQuery; \
    }

void hkpMoppKDopGeometriesVirtualMachine::queryMoppKDopGeometriesRecurse(
    const hkpMoppKDopGeometriesVirtualMachineQuery * query, const unsigned char * code)
{
    hkpMoppKDopGeometriesVirtualMachineQuery localQuery;
    float upper;
    for (;;)
    {
        int command = *code;
        if (m_done)
            return;
        hkp26Dop::DOP_AXIS queryAxis;
        {
        unsigned int offsetRight;
        int splitAxis = 999;
        float lower;
        int offsetLeft;
        switch (command)
        {
        case 0x13:
            upper = float((code[1] * 2) << (16 - query->m_shift)) + float(query->m_offset[1] + query->m_offset[2]);
            lower = float((code[2] * 2) << (16 - query->m_shift)) + float(query->m_offset[1] + query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::YZ;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x14:
            upper = float((code[1] * 2 - 255) << (16 - query->m_shift)) + float(query->m_offset[1] - query->m_offset[2]);
            lower = float((code[2] * 2 - 255) << (16 - query->m_shift)) + float(query->m_offset[1] - query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::Y_Z;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x15:
            upper = float((code[1] * 2) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[2]);
            lower = float((code[2] * 2) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::XZ;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x16:
            upper = float((code[1] * 2 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[2]);
            lower = float((code[2] * 2 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::X_Z;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x17:
            upper = float((code[1] * 2) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[1]);
            lower = float((code[2] * 2) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[1]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::XY;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x18:
            upper = float((code[1] * 2 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[1]);
            lower = float((code[2] * 2 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[1]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::X_Y;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x19:
            upper = float((code[1] * 3) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[1] + query->m_offset[2]);
            lower = float((code[2] * 3) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[1] + query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::XYZ;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x1a:
            upper = float((code[1] * 3 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[1] - query->m_offset[2]);
            lower = float((code[2] * 3 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] + query->m_offset[1] - query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::XY_Z;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x1b:
            upper = float((code[1] * 3 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[1] + query->m_offset[2]);
            lower = float((code[2] * 3 - 255) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[1] + query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::X_YZ;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x1c:
            upper = float((code[1] * 3 - 510) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[1] - query->m_offset[2]);
            lower = float((code[2] * 3 - 510) << (16 - query->m_shift)) + float(query->m_offset[0] - query->m_offset[1] - query->m_offset[2]);
            upper *= m_inverseScale;
            lower *= m_inverseScale;
            queryAxis = hkp26Dop::X_Y_Z;
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x10: case 0x11: case 0x12:
            splitAxis = command - 0x10;
            upper = ((code[1] << (16 - query->m_shift)) + query->m_offset[splitAxis]) * m_inverseScale;
            lower = ((code[2] << (16 - query->m_shift)) + query->m_offset[splitAxis]) * m_inverseScale;
            queryAxis = static_cast<hkp26Dop::DOP_AXIS>(splitAxis);
            code += 4;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x20: case 0x21: case 0x22:
            splitAxis = command - 0x20;
            lower = (code[1] << (16 - query->m_shift)) + query->m_offset[splitAxis];
            upper = lower + (1 << (16 - query->m_shift));
            lower *= m_inverseScale;
            upper *= m_inverseScale;
            queryAxis = static_cast<hkp26Dop::DOP_AXIS>(splitAxis);
            code += 3;
            offsetLeft = 0;
            offsetRight = code[-1];
            goto split;
        case 0x23: case 0x24: case 0x25:
            splitAxis = command - 0x23;
            upper = ((code[1] << (16 - query->m_shift)) + query->m_offset[splitAxis]) * m_inverseScale;
            lower = ((code[2] << (16 - query->m_shift)) + query->m_offset[splitAxis]) * m_inverseScale;
            queryAxis = static_cast<hkp26Dop::DOP_AXIS>(splitAxis);
            offsetLeft = (code[3] << 8) + code[4];
            code += 7;
            offsetRight = (code[-2] << 8) + code[-1];
        split:
        {
            float old = shiftDopHigh(m_kdop, queryAxis, upper);
#line 365
            HK_ASSERT(0x51a79a3b, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            code += offsetLeft;
            queryMoppKDopGeometriesRecurse(query, code);
            shiftDopHigh(m_kdop, queryAxis, old);
            old = shiftDopLow(m_kdop, queryAxis, lower);
#line 374
            HK_ASSERT(0x7410e967, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            code -= offsetLeft - offsetRight;
            queryMoppKDopGeometriesRecurse(query, code);
            shiftDopLow(m_kdop, queryAxis, old);
#line 381
            HK_ASSERT(0x7aaae93e, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            return;
        }
        case 0x26: case 0x27: case 0x28:
        {
            splitAxis = command - 0x26;
            lower = ((code[1] << (16 - query->m_shift)) + query->m_offset[splitAxis]) * m_inverseScale;
            upper = ((code[2] << (16 - query->m_shift)) + query->m_offset[splitAxis]) * m_inverseScale;
            queryAxis = static_cast<hkp26Dop::DOP_AXIS>(splitAxis);
            float oldLow;
            {
            hkBool saveDop = m_query.m_maxDepth == 0 || m_depth < m_query.m_maxDepth;
            if (saveDop)
                pushKDop(false, -1);
            float oldHigh;
            doubleCut(m_kdop, queryAxis, lower, upper, oldLow, oldHigh);
#line 413
            HK_ASSERT(0x0870919c, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            code += 3;
            ++m_depth;
            queryMoppKDopGeometriesRecurse(query, code);
            --m_depth;
            if (saveDop && m_query.m_filter && !m_done)
                popKDop();
            doubleCut(m_kdop, queryAxis, oldLow, oldHigh, lower, upper);
#line 429
            HK_ASSERT(0x35dc532b, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            }
            return;
        }
        case 0x29: case 0x2a: case 0x2b:
        {
            splitAxis = command - 0x29;
            lower = read24(code + 1) * m_inverseScale;
            upper = read24(code + 4) * m_inverseScale;
            queryAxis = static_cast<hkp26Dop::DOP_AXIS>(splitAxis);
            float oldLow;
            {
            hkBool saveDop = m_query.m_maxDepth == 0 || m_depth < m_query.m_maxDepth;
            if (saveDop)
                pushKDop(false, -1);
            float oldHigh;
            doubleCut(m_kdop, queryAxis, lower, upper, oldLow, oldHigh);
#line 453
            HK_ASSERT(0x6930a37a, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            code += 7;
            ++m_depth;
            queryMoppKDopGeometriesRecurse(query, code);
            --m_depth;
            if (saveDop && m_query.m_filter)
                popKDop();
            doubleCut(m_kdop, queryAxis, oldLow, oldHigh, lower, upper);
#line 468
            HK_ASSERT(0x188e5d6b, m_kdop.getHigh( queryAxis ) > m_kdop.getLow( queryAxis ));
            }
            return;
        }
        case 5:
            offsetLeft = code[1];
            code += 2;
            code += offsetLeft;
            continue;
        case 6:
            offsetRight = code[1];
            offsetLeft = code[2];
            code += 3;
            code += (offsetRight << 8) + offsetLeft;
            continue;
        case 7:
        {
            offsetRight = code[1];
            unsigned int middle = code[2];
            offsetLeft = code[3];
            code += 4;
            code += (offsetRight << 16) + (middle << 8) + offsetLeft;
            continue;
        }
        case 0: case 1: case 2: case 3: case 4:
        {
            int shift = command;
            localQuery.m_offset[0] = (code[1] << (16 - query->m_shift)) + query->m_offset[0];
            localQuery.m_offset[1] = (code[2] << (16 - query->m_shift)) + query->m_offset[1];
            localQuery.m_offset[2] = (code[3] << (16 - query->m_shift)) + query->m_offset[2];
            localQuery.m_shift = query->m_shift + shift;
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
        case 0x50:
            m_primitiveId = code[1];
            goto terminal;
        case 0x51:
            splitAxis = code[1];
            splitAxis <<= 8;
            m_primitiveId = code[2];
            m_primitiveId += splitAxis;
            goto terminal;
        case 0x52:
            splitAxis = code[1];
            splitAxis <<= 16;
            m_primitiveId = code[2];
            m_primitiveId <<= 8;
            m_primitiveId += code[3];
            m_primitiveId += splitAxis;
            goto terminal;
        case 0x30: case 0x31: case 0x32: case 0x33:
        case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b:
        case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43:
        case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b:
        case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            m_primitiveId = command - 0x30;
        terminal:
            m_primitiveId += query->m_primitiveOffset;
            addHit(m_primitiveId, query->m_properties);
            m_primitiveId = -1;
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
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buf, __FILE_HAVOK__, 609))
                __debugbreak();
        }
        }
        }
    }
}

#undef HK_MOPP_COPY_QUERY

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpMoppKDopGeometriesVirtualMachine::hkpMoppKDopGeometriesVirtualMachine(void);
// public: hkpMoppKDopGeometriesVirtualMachine::~hkpMoppKDopGeometriesVirtualMachine(void);
// public: void hkpMoppKDopGeometriesVirtualMachine::queryMopp(class hkpMoppCode const *, struct hkpMoppKDopQuery const &, struct hkpMoppInfo *);
// protected: void hkpMoppKDopGeometriesVirtualMachine::addHit(unsigned int, unsigned int const *const);
// protected: void hkpMoppKDopGeometriesVirtualMachine::pushKDop(class hkBool, unsigned int);
// protected: void hkpMoppKDopGeometriesVirtualMachine::queryMoppKDopGeometriesRecurse(struct hkpMoppKDopGeometriesVirtualMachine::hkpMoppKDopGeometriesVirtualMachineQuery const *, unsigned char const *);
// void doubleCut(class hkp26Dop &, enum hkp26Dop::DOP_AXIS, float, float, float &, float &);
// float shiftDopLow(class hkp26Dop &, enum hkp26Dop::DOP_AXIS, float);
// float shiftDopHigh(class hkp26Dop &, enum hkp26Dop::DOP_AXIS, float);
// public: hkpMoppKDopQuery::hkpMoppKDopQuery(void);
// public: void hkp26Dop::setLow(int, float);
// public: void hkp26Dop::setHigh(int, float);
// public: float hkp26Dop::getLow(int) const;
// public: float hkp26Dop::getHigh(int) const;
// protected: void hkpMoppKDopGeometriesVirtualMachine::popKDop(void);

//public: hkpMoppKDopGeometriesVirtualMachine::hkpMoppKDopGeometriesVirtualMachine(void)
//{
//    mangled_ppc("??0hkpMoppKDopGeometriesVirtualMachine@@QAA@XZ");
//};

//public: hkpMoppKDopGeometriesVirtualMachine::~hkpMoppKDopGeometriesVirtualMachine(void)
//{
//    mangled_ppc("??1hkpMoppKDopGeometriesVirtualMachine@@QAA@XZ");
//};

//public: void hkpMoppKDopGeometriesVirtualMachine::queryMopp(class hkpMoppCode const *, struct hkpMoppKDopQuery const &, struct hkpMoppInfo *)
//{
//    mangled_ppc("?queryMopp@hkpMoppKDopGeometriesVirtualMachine@@QAAXPBVhkpMoppCode@@ABUhkpMoppKDopQuery@@PAUhkpMoppInfo@@@Z");
//};

//protected: void hkpMoppKDopGeometriesVirtualMachine::addHit(unsigned int, unsigned int const *const)
//{
//    mangled_ppc("?addHit@hkpMoppKDopGeometriesVirtualMachine@@IAAXIQBI@Z");
//};

//protected: void hkpMoppKDopGeometriesVirtualMachine::pushKDop(class hkBool, unsigned int)
//{
//    mangled_ppc("?pushKDop@hkpMoppKDopGeometriesVirtualMachine@@IAAXVhkBool@@I@Z");
//};

//protected: void hkpMoppKDopGeometriesVirtualMachine::queryMoppKDopGeometriesRecurse(struct hkpMoppKDopGeometriesVirtualMachine::hkpMoppKDopGeometriesVirtualMachineQuery const *, unsigned char const *)
//{
//    mangled_ppc("?queryMoppKDopGeometriesRecurse@hkpMoppKDopGeometriesVirtualMachine@@IAAXPBUhkpMoppKDopGeometriesVirtualMachineQuery@1@PBE@Z");
//};

//void doubleCut(class hkp26Dop &, enum hkp26Dop::DOP_AXIS, float, float, float &, float &)
//{
//    mangled_ppc("?doubleCut@@YAXAAVhkp26Dop@@W4DOP_AXIS@1@MMAAM2@Z");
//};

//float shiftDopLow(class hkp26Dop &, enum hkp26Dop::DOP_AXIS, float)
//{
//    mangled_ppc("?shiftDopLow@@YAMAAVhkp26Dop@@W4DOP_AXIS@1@M@Z");
//};

//float shiftDopHigh(class hkp26Dop &, enum hkp26Dop::DOP_AXIS, float)
//{
//    mangled_ppc("?shiftDopHigh@@YAMAAVhkp26Dop@@W4DOP_AXIS@1@M@Z");
//};

//public: hkpMoppKDopQuery::hkpMoppKDopQuery(void)
//{
//    mangled_ppc("??0hkpMoppKDopQuery@@QAA@XZ");
//};

//public: void hkp26Dop::setLow(int, float)
//{
//    mangled_ppc("?setLow@hkp26Dop@@QAAXHM@Z");
//};

//public: void hkp26Dop::setHigh(int, float)
//{
//    mangled_ppc("?setHigh@hkp26Dop@@QAAXHM@Z");
//};

//public: float hkp26Dop::getLow(int) const
//{
//    mangled_ppc("?getLow@hkp26Dop@@QBAMH@Z");
//};

//public: float hkp26Dop::getHigh(int) const
//{
//    mangled_ppc("?getHigh@hkp26Dop@@QBAMH@Z");
//};

//protected: void hkpMoppKDopGeometriesVirtualMachine::popKDop(void)
//{
//    mangled_ppc("?popKDop@hkpMoppKDopGeometriesVirtualMachine@@IAAXXZ");
//};

