#pragma once
#ifndef __HKVECTOR4_H__
#define __HKVECTOR4_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

__declspec(align(16)) class hkVector4
{
public:
    hkVector4(hkVector4 const & other);
    void setXYZ0(hkVector4 const & value);
    void setZero4();
    void operator=(hkVector4 const & other);

private:
    float m_quad[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVECTOR4_H__

