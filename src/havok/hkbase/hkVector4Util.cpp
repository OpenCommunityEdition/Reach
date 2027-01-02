/* ---------- headers */

#include "havok\hkbase\hkVector4Util.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float hkVector4Util::getFloatToInt16FloorCorrection()
{
    float low = 10.0f;
    float high = 11.0f;
    hkVector4 scale;
    scale.setAll(1.0f);
    for (int i = 0; i < 23; ++i)
    {
        float midpoint = (low + high) * 0.5f;
        hkVector4 v;
        v.setAll(midpoint);
        hkIntUnion64 result;
        convertToUint16(v, hkVector4::getZero(), scale, result);
        if (result.m_uint16[0] < 11)
            low = midpoint;
        else
            high = midpoint;
    }
    return (low + high) * 0.5f - 11.0f;
}

float hkVector4Util::getFloatToInt32FloorCorrection()
{
    float low = 10.0f;
    float high = 11.0f;
    hkVector4 scale;
    scale.setAll(1.0f);
    for (int i = 0; i < 23; ++i)
    {
        float midpoint = (low + high) * 0.5f;
        hkVector4 v;
        v.setAll(midpoint);
        unsigned int result[4];
        convertToUint32(v, hkVector4::getZero(), scale, result);
        if (result[0] < 11)
            low = midpoint;
        else
            high = midpoint;
    }
    return (low + high) * 0.5f - 11.0f;
}

unsigned int hkVector4Util::packQuaternionIntoInt32(hkVector4 const & quaternion)
{
    // The bias places the rounded components at bit six in the mantissa.
    static const __vector4 scale = { 128.0f / 1.1f, 128.0f / 1.1f, 128.0f / 1.1f, 128.0f / 1.1f };
    static const __vector4 bias = { 196736.5f, 196736.5f, 196736.5f, 196736.5f };
    hkVector4 scaledQuat;
    scaledQuat.setMul4(quaternion, reinterpret_cast<hkVector4 const &>(scale));
    hkVector4 scaled;
    scaled.setAdd4(scaledQuat, reinterpret_cast<hkVector4 const &>(bias));
    __vector4 quad = scaled.getQuad();
    unsigned int x = quad.vector4_u32[0] >> 6;
    {
        unsigned int yByte = quad.vector4_u32[1] >> 6;
        unsigned int zByte = quad.vector4_u32[2] >> 6;
        unsigned int wByte = quad.vector4_u32[3] >> 6;
        x &= 0xff;
        yByte &= 0xff;
        zByte &= 0xff;
        wByte &= 0xff;
        x |= yByte << 8;
        zByte |= wByte << 8;
        x |= zByte << 16;
    }
    return x;
}

char const * hkVector4Util::toString3(hkVector4 const & v, hkStringBuf & buffer, char separator)
{
    buffer.printf("%f%c%f%c%f", v(0), separator, v(1), separator, v(2));
    return buffer;
}

char const * hkVector4Util::toString4(hkVector4 const & v, hkStringBuf & buffer, char separator)
{
    buffer.printf("%f%c%f%c%f%c%f", v(0), separator, v(1), separator, v(2), separator, v(3));
    return buffer;
}

void hkVector4Util::convertToUint32(hkVector4 const & v, hkVector4 const & offset, hkVector4 const & scale, unsigned int * result)
{
    hkVector4 scaled;
    scaled.setAdd4(v, offset);
    scaled.mul4(scale);
    result[0] = hkMath::hkToIntFast(scaled(0));
    result[1] = hkMath::hkToIntFast(scaled(1));
    result[2] = hkMath::hkToIntFast(scaled(2));
    result[3] = hkMath::hkToIntFast(scaled(3));
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct __vector4hkVector4Util::hkAabbUint32MaxVal; // "?hkAabbUint32MaxVal@hkVector4Util@@3U__vector4@@A"
// unsigned int hkVector4Util::m_reservedRegisters; // "?m_reservedRegisters@hkVector4Util@@3IA"

// float hkVector4Util::getFloatToInt16FloorCorrection(void);
// float hkVector4Util::getFloatToInt32FloorCorrection(void);
// unsigned int hkVector4Util::packQuaternionIntoInt32(class hkVector4const &);
// char const * hkVector4Util::toString3(class hkVector4const &, class hkStringBuf &, char);
// char const * hkVector4Util::toString4(class hkVector4const &, class hkStringBuf &, char);
// void hkVector4Util::convertToUint32(class hkVector4const &, class hkVector4const &, class hkVector4const &, unsigned int *);

//float hkVector4Util::getFloatToInt16FloorCorrection(void)
//{
//    mangled_ppc("?getFloatToInt16FloorCorrection@hkVector4Util@@YAMXZ");
//};

//float hkVector4Util::getFloatToInt32FloorCorrection(void)
//{
//    mangled_ppc("?getFloatToInt32FloorCorrection@hkVector4Util@@YAMXZ");
//};

//unsigned int hkVector4Util::packQuaternionIntoInt32(class hkVector4const &)
//{
//    mangled_ppc("?packQuaternionIntoInt32@hkVector4Util@@YAIABVhkVector4@@@Z");
//};

//char const * hkVector4Util::toString3(class hkVector4const &, class hkStringBuf &, char)
//{
//    mangled_ppc("?toString3@hkVector4Util@@YAPBDABVhkVector4@@AAVhkStringBuf@@D@Z");
//};

//char const * hkVector4Util::toString4(class hkVector4const &, class hkStringBuf &, char)
//{
//    mangled_ppc("?toString4@hkVector4Util@@YAPBDABVhkVector4@@AAVhkStringBuf@@D@Z");
//};

//void hkVector4Util::convertToUint32(class hkVector4const &, class hkVector4const &, class hkVector4const &, unsigned int *)
//{
//    mangled_ppc("?convertToUint32@hkVector4Util@@YAXABVhkVector4@@00PAI@Z");
//};
