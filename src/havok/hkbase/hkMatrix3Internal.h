#pragma once
#ifndef __HKMATRIX3INTERNAL_H__
#define __HKMATRIX3INTERNAL_H__

#ifdef HK_MATRIX3_INTERNAL

struct SchurMatrix
{
    float c;
    float s;
    int p;
    int q;
};

#endif // HK_MATRIX3_INTERNAL

#endif // __HKMATRIX3INTERNAL_H__
