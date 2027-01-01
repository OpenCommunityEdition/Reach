/* ---------- headers */

#include "havok\hkbase\hkMatrix6.h"

#include "havok/hkbase/hkError.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Math\\Matrix\\hkMatrix6.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" void hkMatrix6Add(hkMatrix6 & result, hkMatrix6 const & other)
{
    result.add(other);
}

extern "C" void hkMatrix6Sub(hkMatrix6 & result, hkMatrix6 const & other)
{
    result.sub(other);
}

extern "C" void hkMatrix6SetMul(hkMatrix6 & result, hkMatrix6 const & a, hkMatrix6 const & b)
{
    result.setMul(a, b);
}

extern "C" void hkMatrix6SetMulV(hkVector8 & result, hkMatrix6 const & matrix, hkVector8 const & vector)
{
    result._setMul6(matrix, vector);
}

extern "C" void hkMatrix6SetTranspose(hkMatrix6 & result, hkMatrix6 const & matrix)
{
    result.setTranspose(matrix);
}

extern "C" void hkMatrix6SetInvert(hkMatrix6 & result, hkMatrix6 const & matrix)
{
    result.setInvert(matrix);
}

void hkMatrix6::setInvert(hkMatrix6 const & matrix)
{
    hkMatrix6 & out = *this;
    hkMatrix6 in(matrix);
    out.setIdentity();

    // Reduce the input to the identity by applying the same column operations to both matrices.
    for (int row2 = 0; row2 < 2; ++row2)
    {
        for (int row3 = 0; row3 < 3; ++row3)
        {
#line 57
            HK_ASSERT2(0xad7899dd, in.m_m[row2][row2](row3,row3) != 0, "Cannot inverse this matrix. Zero on the diagonal.");
            float inv = 1.0f / in.m_m[row2][row2](row3, row3);
            in.m_m[0][row2].getColumn(row3).mul4(inv);
            in.m_m[1][row2].getColumn(row3).mul4(inv);
            out.m_m[0][row2].getColumn(row3).mul4(inv);
            out.m_m[1][row2].getColumn(row3).mul4(inv);

            for (int col2 = 0; col2 < 2; ++col2)
            {
                for (int col3 = 0; col3 < 3; ++col3)
                {
                    if (col2 != row2 || col3 != row3)
                    {
                        float factor = -in.m_m[row2][col2](row3, col3);
                        in.m_m[0][col2].getColumn(col3).addMul4(factor, in.m_m[0][row2].getColumn(row3));
                        in.m_m[1][col2].getColumn(col3).addMul4(factor, in.m_m[1][row2].getColumn(row3));
                        out.m_m[0][col2].getColumn(col3).addMul4(factor, out.m_m[0][row2].getColumn(row3));
                        out.m_m[1][col2].getColumn(col3).addMul4(factor, out.m_m[1][row2].getColumn(row3));
                    }
                }
            }
        }
    }
}

void hkMatrix6::add(hkMatrix6 const & other)
{
    m_m[0][0]._add(other.m_m[0][0]);
    m_m[0][1]._add(other.m_m[0][1]);
    m_m[1][0]._add(other.m_m[1][0]);
    m_m[1][1]._add(other.m_m[1][1]);
}

void hkMatrix6::sub(hkMatrix6 const & other)
{
    m_m[0][0]._sub(other.m_m[0][0]);
    m_m[0][1]._sub(other.m_m[0][1]);
    m_m[1][0]._sub(other.m_m[1][0]);
    m_m[1][1]._sub(other.m_m[1][1]);
}

void hkMatrix6::setMul(hkMatrix6 const & a, hkMatrix6 const & b)
{
    hkMatrix3 tmp;
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            tmp._setMul(a.m_m[i][0], b.m_m[0][j]);
            m_m[i][j]._setMul(a.m_m[i][1], b.m_m[1][j]);
            m_m[i][j]._add(tmp);
        }
    }
}

void hkMatrix6::setTranspose(hkMatrix6 const & other)
{
    m_m[0][0].setTranspose(other.m_m[0][0]);
    m_m[0][1].setTranspose(other.m_m[1][0]);
    m_m[1][0].setTranspose(other.m_m[0][1]);
    m_m[1][1].setTranspose(other.m_m[1][1]);
}

void hkMatrix3::_add(hkMatrix3 const & other)
{
    getColumn(0).add4(other.getColumn(0));
    getColumn(1).add4(other.getColumn(1));
    getColumn(2).add4(other.getColumn(2));
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkMatrix6Add;
// hkMatrix6Sub;
// hkMatrix6SetMul;
// hkMatrix6SetMulV;
// hkMatrix6SetTranspose;
// hkMatrix6SetInvert;
// public: void hkMatrix6::setInvert(class hkMatrix6const &);
// public: void hkMatrix6::add(class hkMatrix6const &);
// public: void hkMatrix6::sub(class hkMatrix6const &);
// public: void hkMatrix6::setMul(class hkMatrix6const &, class hkMatrix6const &);
// public: void hkMatrix6::setTranspose(class hkMatrix6const &);
// public: void hkMatrix3::_add(class hkMatrix3const &);

//hkMatrix6Add
//{
//    mangled_ppc("hkMatrix6Add");
//};

//hkMatrix6Sub
//{
//    mangled_ppc("hkMatrix6Sub");
//};

//hkMatrix6SetMul
//{
//    mangled_ppc("hkMatrix6SetMul");
//};

//hkMatrix6SetMulV
//{
//    mangled_ppc("hkMatrix6SetMulV");
//};

//hkMatrix6SetTranspose
//{
//    mangled_ppc("hkMatrix6SetTranspose");
//};

//hkMatrix6SetInvert
//{
//    mangled_ppc("hkMatrix6SetInvert");
//};

//public: void hkMatrix6::setInvert(class hkMatrix6const &)
//{
//    mangled_ppc("?setInvert@hkMatrix6@@QAAXABV1@@Z");
//};

//public: void hkMatrix6::add(class hkMatrix6const &)
//{
//    mangled_ppc("?add@hkMatrix6@@QAAXABV1@@Z");
//};

//public: void hkMatrix6::sub(class hkMatrix6const &)
//{
//    mangled_ppc("?sub@hkMatrix6@@QAAXABV1@@Z");
//};

//public: void hkMatrix6::setMul(class hkMatrix6const &, class hkMatrix6const &)
//{
//    mangled_ppc("?setMul@hkMatrix6@@QAAXABV1@0@Z");
//};

//public: void hkMatrix6::setTranspose(class hkMatrix6const &)
//{
//    mangled_ppc("?setTranspose@hkMatrix6@@QAAXABV1@@Z");
//};

//public: void hkMatrix3::_add(class hkMatrix3const &)
//{
//    mangled_ppc("?_add@hkMatrix3@@QAAXABV1@@Z");
//};

