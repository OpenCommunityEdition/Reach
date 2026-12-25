#pragma once
#ifndef __CRC_H__
#define __CRC_H__

/* ---------- headers */

#include "foundation\baselib\memory\platform\platform_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern unsigned long crc_new(void);
extern unsigned long fast_checksum_new(void);
extern unsigned long crc_checksum_buffer(unsigned long crc, void const * buffer, long size);
extern unsigned long fast_checksum_buffer(unsigned long checksum, void const * buffer, long size);
extern unsigned long fast_checksum_3(unsigned long checksum, unsigned long a, unsigned long b, unsigned long c);

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
unsigned long fast_checksum(unsigned long initial_checksum, t_type const * data)
{
    unsigned long const * pointer = reinterpret_cast<unsigned long const *>(data);
    unsigned long c = 0xDEADBEEF + sizeof(t_type) + initial_checksum;
    unsigned long b = c;
    unsigned long a = b;

    prefetch(data);

    for (unsigned long block = 0; block < sizeof(t_type) / 12; ++block)
    {
        a += pointer[0];
        b += pointer[1];
        c += pointer[2];
        a -= c; a ^= ((c << 4) ^ (c >> 28)); c += b;
        b -= a; b ^= ((a << 6) ^ (a >> 26)); a += c;
        c -= b; c ^= ((b << 8) ^ (b >> 24)); b += a;
        a -= c; a ^= ((c << 16) ^ (c >> 16)); c += b;
        b -= a; b ^= ((a << 19) ^ (a >> 13)); a += c;
        c -= b; c ^= ((b << 4) ^ (b >> 28)); b += a;
        pointer += 3;
    }

    if (sizeof(t_type) % 12 != 0)
    {
        switch (sizeof(t_type) % 12)
        {
        case 12: a += pointer[0]; b += pointer[1]; c += pointer[2]; break;
        case 11: a += pointer[0]; b += pointer[1]; c += pointer[2] >> 8; break;
        case 10: a += pointer[0]; b += pointer[1]; c += pointer[2] >> 16; break;
        case 9:  a += pointer[0]; b += pointer[1]; c += pointer[2] >> 24; break;
        case 8:  a += pointer[0]; b += pointer[1]; break;
        case 7:  a += pointer[0]; b += pointer[1] >> 8; break;
        case 6:  a += pointer[0]; b += pointer[1] >> 16; break;
        case 5:  a += pointer[0]; b += pointer[1] >> 24; break;
        case 4:  a += pointer[0]; break;
        case 3:  a += pointer[0] >> 8; break;
        case 2:  a += pointer[0] >> 16; break;
        case 1:  a += pointer[0] >> 24; break;
        }

        c ^= b; c -= ((b << 14) ^ (b >> 18));
        a ^= c; a -= ((c << 11) ^ (c >> 21));
        b ^= a; b -= ((a << 25) ^ (a >> 7));
        c ^= b; c -= ((b << 16) ^ (b >> 16));
        a ^= c; a -= ((c << 4) ^ (c >> 28));
        b ^= a; b -= ((a << 14) ^ (a >> 18));
        c ^= b; c -= ((b << 24) ^ (b >> 8));
    }
    return c;
}

#endif // __CRC_H__
