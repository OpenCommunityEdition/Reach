/* ---------- headers */

#include "havok\hkbase\hkSubString.h"

#include "havok\hkbase\hkOStream.h"
#include "havok\hkbase\hkString.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkBool hkSubString::operator==(hkSubString const & other) const
{
    if (m_start == other.m_start)
        return m_end == other.m_end;

    int const numChars = m_end - m_start;
    if (numChars != other.m_end - other.m_start)
        return false;

    char const * left = m_start;
    char const * right = other.m_start;
    for (int i = 0; i < numChars; ++i)
    {
        if (left[i] != right[i])
            return false;
    }
    return true;
}

hkBool hkSubString::operator==(char const * other) const
{
    char const * p;
    for (p = m_start; p < m_end && *other; ++p, ++other)
    {
        if (*p != *other)
            return false;
    }
    return p == m_end && !*other;
}

int hkSubString::getInt() const
{
    int const maxLength = 20;
    if (m_end - m_start > maxLength)
        return 0;

    char buf[maxLength + 1];
    hkString::strNcpy(buf, m_start, m_end - m_start);
    buf[m_end - m_start] = 0;
    return hkString::atoi(buf, 10);
}

hkOstream & operator<<(hkOstream & stream, hkSubString const & text)
{
    stream.write(text.m_start, text.length());
    return stream;
}

unsigned int hkSubString::calcHash() const
{
    char const * p = m_start;
    char const * const end = m_end;
    unsigned int h = 0;
    for (; p < end; ++p)
        h = h * 31 + *p;
    return h;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: class hkBool hkSubString::operator==(struct hkSubString const &) const;
// public: class hkBool hkSubString::operator==(char const *) const;
// public: int hkSubString::getInt(void) const;
// class hkOstream & operator<<(class hkOstream &, struct hkSubString const &);
// public: unsigned int hkSubString::calcHash(void) const;

//public: class hkBool hkSubString::operator==(struct hkSubString const &) const
//{
//    mangled_ppc("??8hkSubString@@QBA?AVhkBool@@ABU0@@Z");
//};

//public: class hkBool hkSubString::operator==(char const *) const
//{
//    mangled_ppc("??8hkSubString@@QBA?AVhkBool@@PBD@Z");
//};

//public: int hkSubString::getInt(void) const
//{
//    mangled_ppc("?getInt@hkSubString@@QBAHXZ");
//};

//class hkOstream & operator<<(class hkOstream &, struct hkSubString const &)
//{
//    mangled_ppc("??6@YAAAVhkOstream@@AAV0@ABUhkSubString@@@Z");
//};

//public: unsigned int hkSubString::calcHash(void) const
//{
//    mangled_ppc("?calcHash@hkSubString@@QBAIXZ");
//};

