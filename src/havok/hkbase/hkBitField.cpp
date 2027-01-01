/* ---------- headers */

#include "havok\hkbase\hkBitField.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Container\\BitField\\hkBitField.cpp"

void hkBitField::setSize(int numBits, int fillValue)
{
#line 14
    HK_ASSERT(0xa59289bc, fillValue >= 0 && fillValue <= 1);
    if (getSize() > 0 && getSize() < numBits)
        fillUnusedBits(fillValue);
    unsigned int fill = fillValue ? ~0u : 0u;
    m_words.setSize((numBits + 31) >> 5, fill);
    m_numBits = numBits;
}

void hkBitField::fillUnusedBits(int fillValue)
{
#line 27
    HK_ASSERT(0xf25ad34b, getSize() > 0);
    // Count the words preceding the final word.
    int used = (getSize() - 1) >> 5;
    unsigned int & word = m_words[used];
    int index = getSize() - (used << 5);
    if (index < 32)
    {
        unsigned int mask = ~0u;
        mask <<= index;
        if (fillValue == 0)
        {
            mask = ~mask;
            word &= mask;
        }
        else
        {
            word |= mask;
        }
    }
}

int hkBitField::countBits(unsigned int const * words, int numWords)
{
    int count = 0;
    for (int i = 0; i < numWords; ++i)
    {
        unsigned int value = words[i];
        value = ((value >> 1) & 0x55555555) + (value & 0x55555555);
        value = ((value >> 2) & 0x33333333) + (value & 0x33333333);
        value = ((value >> 4) & 0x0f0f0f0f) + (value & 0x0f0f0f0f);
        value = ((value >> 8) & 0x000f000f) + (value & 0x000f000f);
        value = (value >> 16) + (value & 0xff);
        count += value;
    }
    return count;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkBitField::setSize(int, int);
// private: void hkBitField::fillUnusedBits(int);
// public: static int hkBitField::countBits(unsigned int const *, int);

//public: void hkBitField::setSize(int, int)
//{
//    mangled_ppc("?setSize@hkBitField@@QAAXHH@Z");
//};

//private: void hkBitField::fillUnusedBits(int)
//{
//    mangled_ppc("?fillUnusedBits@hkBitField@@AAAXH@Z");
//};

//public: static int hkBitField::countBits(unsigned int const *, int)
//{
//    mangled_ppc("?countBits@hkBitField@@SAHPBIH@Z");
//};

