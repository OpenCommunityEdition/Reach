#pragma once
#ifndef __HKBASETYPES_H__
#define __HKBASETYPES_H__

/* ---------- headers */

/* ---------- constants */

#define HK_NULL 0

/* ---------- definitions */

class hkUFloat8
{
public:
    hkUFloat8();
    hkUFloat8 & operator=(float const & fv);
    inline hkUFloat8(float value)
    {
        *this = value;
    }
    operator float() const;

private:
    unsigned char m_value;
};

class hkHalf
{
public:
    operator float() const;
    hkHalf();
    hkHalf(float const & value)
    {
        int t = *reinterpret_cast<int const *>(&value);
        m_value = static_cast<short>(t >> 16);
    }
    hkHalf & operator=(float const & value);

private:
    short m_value;
};

typedef unsigned long hkUlong;
typedef unsigned int hkUint32;
typedef unsigned char hkUint8;
typedef signed char hkInt8;
typedef unsigned short hkUint16;
typedef short hkInt16;
#if defined(__HAVOK_BASE_H__)
typedef int hkBool;
#else
class hkBool
{
public:
    hkBool();
    hkBool(bool value);
    operator bool() const;
    hkBool & operator=(bool value);
    hkBool operator==(bool value) const;
    hkBool operator!=(bool value) const;

private:
    char m_bool;
};
#endif

template<bool N>
struct hkTraitBool
{
    typedef hkTraitBool<N> type;
};

template<typename T>
struct hkIsPodType : public hkTraitBool<false>
{
};

#ifndef __HAVOK_BASE_H__
template<>
struct hkIsPodType<char> : public hkTraitBool<true>
{
};
#endif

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

    inline operator ENUM() const
    {
        return static_cast<ENUM>(m_storage);
    }

    inline hkBool operator==(ENUM value) const
    {
        return m_storage == static_cast<STORAGE>(value);
    }


    inline hkBool operator!=(ENUM value) const
    {
        return m_storage != static_cast<STORAGE>(value);
    }


    inline void operator=(ENUM value)
    {
        m_storage = static_cast<STORAGE>(value);
    }

private:
    STORAGE m_storage;
};

template<typename T>
inline T * hkAddByteOffset(T * ptr, long offset)
{
    return reinterpret_cast<T *>(reinterpret_cast<char *>(ptr) + offset);
}

template<typename Enum, typename Storage>
class hkFlags
{
public:
    hkFlags() {}
    hkFlags(Storage value) : m_storage(value) {}

    Storage get() const { return m_storage; }
    void orWith(Storage mask) { m_storage |= mask; }
    void andWith(Storage mask) { m_storage &= mask; }
    Storage get(Storage mask) const;
    bool allAreSet(Storage mask) const;
    bool anyIsSet(Storage mask) const { return (m_storage & mask) != 0; }

private:
    Storage m_storage;
};

template<typename Enum, typename Storage>
inline Storage hkFlags<Enum, Storage>::get(Storage mask) const
{
    return m_storage & mask;
}

template<typename Enum, typename Storage>
inline bool hkFlags<Enum, Storage>::allAreSet(Storage mask) const
{
    return (m_storage & mask) == mask;
}

/* ---------- prototypes */

int hkGetByteOffsetInt(void const * base, void const * ptr);
long hkGetByteOffset(void const * base, void const * ptr);

/* ---------- globals */

/* ---------- public code */

#endif // __HKBASETYPES_H__

