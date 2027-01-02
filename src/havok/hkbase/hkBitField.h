#pragma once
#ifndef __HKBITFIELD_H__
#define __HKBITFIELD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkBitField
{
public:
    static hkInternalClassMember const Members[];
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkBitField))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkBitField)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/BitField/hkBitField.h", 20))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkBitField));
        }
    }

    explicit hkBitField(hkFinishLoadedObjectFlag flag)
        : m_words(flag)
    {
    }

    hkArray<unsigned int> m_words;
    int m_numBits;

    int getNumWords() const { return m_words.getSize(); }
    unsigned int const * getWords() const { return m_words.begin(); }
    unsigned int getWord(int wordIndex) const
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/BitField/hkBitField.inl"
#line 16
        HK_ASSERT(0x38a87b3b, wordIndex >= 0 && wordIndex < getNumWords());
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
        return m_words[wordIndex];
    }

    int getSize() const;
    int get(int index) const;

    void setSize(int numBits, int fillValue);
    static int countBits(unsigned int const * words, int numWords);

private:
    void fillUnusedBits(int fillValue);
};


inline int hkBitField::getSize() const
{
    return m_numBits;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBITFIELD_H__

