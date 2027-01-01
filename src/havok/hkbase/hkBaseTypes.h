#pragma once
#ifndef __HKBASETYPES_H__
#define __HKBASETYPES_H__

/* ---------- headers */

/* ---------- constants */

#define HK_NULL 0

/* ---------- definitions */

typedef unsigned char hkUint8;
typedef signed char hkInt8;
typedef unsigned short hkUint16;
typedef short hkInt16;
typedef int hkBool;

template<bool N>
struct hkTraitBool
{
    typedef hkTraitBool<N> type;
};

template<typename T>
struct hkIsPodType : public hkTraitBool<false>
{
};

template<>
struct hkIsPodType<unsigned char> : public hkTraitBool<true>
{
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    inline hkEnum()
    {
    }

    inline hkEnum(ENUM value) : m_storage(static_cast<STORAGE>(value))
    {
    }

    inline void operator=(ENUM value)
    {
        m_storage = static_cast<STORAGE>(value);
    }

private:
    STORAGE m_storage;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBASETYPES_H__

