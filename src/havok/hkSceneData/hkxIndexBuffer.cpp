/* ---------- headers */

#include "havok\hkSceneData\hkxIndexBuffer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

int hkxIndexBuffer::getNumTriangles() const
{
    int count = m_indices16.getSize() ? m_indices16.getSize() : m_indices32.getSize();
    switch (m_indexType)
    {
    case INDEX_TYPE_TRI_LIST:
        return count / 3;
    default:
        return 0;
    }
}

bool hkxIndexBuffer::getTriangleIndices(unsigned int triangle, unsigned int & a, unsigned int & b, unsigned int & c)
{
    if (m_indices16.getSize())
    {
        switch (m_indexType)
        {
        case INDEX_TYPE_TRI_LIST:
            if (triangle * 3 + 2 < m_indices16.getSize())
            {
                a = m_indices16[triangle * 3];
                b = m_indices16[triangle * 3 + 1];
                c = m_indices16[triangle * 3 + 2];
                return true;
            }
            break;
        case INDEX_TYPE_TRI_STRIP:
            if (triangle + 2 < m_indices16.getSize())
            {
                a = m_indices16[triangle];
                b = m_indices16[triangle + 1];
                c = m_indices16[triangle + 2];
                return true;
            }
        }
    }
    else if (m_indices32.getSize())
    {
        switch (m_indexType)
        {
        case INDEX_TYPE_TRI_LIST:
            // The original checks the 16-bit count here and falls through on failure.
            if (triangle * 3 + 2 < m_indices16.getSize())
            {
                a = m_indices32[triangle * 3];
                b = m_indices32[triangle * 3 + 1];
                c = m_indices32[triangle * 3 + 2];
                return true;
            }
        case INDEX_TYPE_TRI_STRIP:
            if (triangle + 2 < m_indices32.getSize())
            {
                a = m_indices32[triangle];
                b = m_indices32[triangle + 1];
                c = m_indices32[triangle + 2];
                return true;
            }
        }
    }
    a = -1;
    b = -1;
    c = -1;
    return false;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: int hkxIndexBuffer::getNumTriangles(void) const;
// public: bool hkxIndexBuffer::getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &);

//public: int hkxIndexBuffer::getNumTriangles(void) const
//{
//    mangled_ppc("?getNumTriangles@hkxIndexBuffer@@QBAHXZ");
//};

//public: bool hkxIndexBuffer::getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &)
//{
//    mangled_ppc("?getTriangleIndices@hkxIndexBuffer@@QAA_NIAAI00@Z");
//};

