#pragma once
#ifndef __FIXED_POINT_MATH_H__
#define __FIXED_POINT_MATH_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_short_fixed_fractional_bits = 8,
    k_short_fixed_one = 1 << k_short_fixed_fractional_bits
};

/* ---------- definitions */

template<long k_fractional_bits>
class t_short_fixed
{
public:
    static short const k_fixed_one;
    static short const k_fixed_half;

    t_short_fixed(void);
    t_short_fixed(long raw_input);
    t_short_fixed(t_short_fixed const & source);
    ~t_short_fixed(void);

    t_short_fixed & operator=(t_short_fixed const & source);
    t_short_fixed & operator=(int raw_input);
    bool operator==(t_short_fixed const & rhs) const;
    bool operator==(int rhs) const
    {
        return raw_bits == rhs;
    }
    bool operator!=(t_short_fixed const & rhs) const;
    bool operator>(t_short_fixed const & rhs) const;
    bool operator>(int rhs) const;
    bool operator<(t_short_fixed const & rhs) const;
    bool operator<(int rhs) const;
    t_short_fixed & operator-=(t_short_fixed const & rhs);

    void import_real(float source);
    float export_real(void) const;

    short raw_bits;
};

typedef t_short_fixed<13> c_short_fixed_unit;
typedef t_short_fixed<8> c_short_fixed;

/* ---------- prototypes */

/* ---------- globals */

template<long k_fractional_bits>
short const t_short_fixed<k_fractional_bits>::k_fixed_one = 1 << k_fractional_bits;

template<long k_fractional_bits>
short const t_short_fixed<k_fractional_bits>::k_fixed_half = 1 << (k_fractional_bits - 1);

/* ---------- public code */

inline short real_to_short_fixed(float f)
{
    short result = static_cast<short>(f * static_cast<float>(k_short_fixed_one));
    return result;
}

inline float short_fixed_to_real(short f)
{
    float result = static_cast<float>(f) / static_cast<float>(k_short_fixed_one);
    return result;
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits>::t_short_fixed(void)
{
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits>::t_short_fixed(long raw_input)
{
    raw_bits = static_cast<short>(raw_input);
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits>::t_short_fixed(t_short_fixed const & source)
{
    raw_bits = source.raw_bits;
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits>::~t_short_fixed(void)
{
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits> & t_short_fixed<k_fractional_bits>::operator=(t_short_fixed const & source)
{
    raw_bits = source.raw_bits;
    return *this;
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits> & t_short_fixed<k_fractional_bits>::operator=(int raw_input)
{
    raw_bits = static_cast<short>(raw_input);
    return *this;
}

template<long k_fractional_bits>
bool t_short_fixed<k_fractional_bits>::operator==(t_short_fixed const & rhs) const
{
    return raw_bits == rhs.raw_bits;
}

template<long k_fractional_bits>
bool t_short_fixed<k_fractional_bits>::operator!=(t_short_fixed const & rhs) const
{
    return raw_bits != rhs.raw_bits;
}

template<long k_fractional_bits>
bool t_short_fixed<k_fractional_bits>::operator>(t_short_fixed const & rhs) const
{
    return raw_bits > rhs.raw_bits;
}

template<long k_fractional_bits>
bool t_short_fixed<k_fractional_bits>::operator<(t_short_fixed const & rhs) const
{
    return raw_bits < rhs.raw_bits;
}

template<long k_fractional_bits>
bool t_short_fixed<k_fractional_bits>::operator<(int rhs) const
{
    return raw_bits < rhs;
}

template<long k_fractional_bits>
bool t_short_fixed<k_fractional_bits>::operator>(int rhs) const
{
    return raw_bits > rhs;
}

template<long k_fractional_bits>
t_short_fixed<k_fractional_bits> & t_short_fixed<k_fractional_bits>::operator-=(t_short_fixed const & rhs)
{
    raw_bits -= rhs.raw_bits;
    return *this;
}

template<long k_fractional_bits>
void t_short_fixed<k_fractional_bits>::import_real(float source)
{
    static float const s_real_one = static_cast<float>(k_fixed_one);
    raw_bits = static_cast<short>(source * s_real_one);
}

template<long k_fractional_bits>
float t_short_fixed<k_fractional_bits>::export_real(void) const
{
    static float const s_inv_real_one = 1.0f / static_cast<float>(k_fixed_one);
    return static_cast<float>(raw_bits) * s_inv_real_one;
}

#endif // __FIXED_POINT_MATH_H__
