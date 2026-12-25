#pragma once
#ifndef __HASH_H__
#define __HASH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_hash
{
public:
    c_hash(void) : m_hash(0), m_polynomial_index(0) {}
    ~c_hash(void) {}
    unsigned long get_hash(void) const { return m_hash; }
    unsigned long add_byte(unsigned char byte);
    unsigned long add_data_range(void const * data, unsigned int size);

private:
    unsigned long m_hash;
    long m_polynomial_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HASH_H__
