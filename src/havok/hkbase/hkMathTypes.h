#pragma once
#ifndef __HKMATHTYPES_H__
#define __HKMATHTYPES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

__declspec(align(16)) class hkSimdReal
{
public:
    struct __vector4 & getQuad();
    hkSimdReal();
    hkSimdReal(struct __vector4 const & value);
    void set(float const & value);
    struct __vector4 const & getQuad() const;
    static hkSimdReal create(float value);
    hkSimdReal(float const & value);
    operator float() const;

private:
    float m_real[4];
};

hkSimdReal const operator-(hkSimdReal value);
hkSimdReal const operator-(hkSimdReal a, hkSimdReal b);
hkSimdReal const operator+(hkSimdReal a, hkSimdReal b);
hkSimdReal const operator*(hkSimdReal a, hkSimdReal b);
hkSimdReal const operator/(hkSimdReal a, hkSimdReal b);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATHTYPES_H__

