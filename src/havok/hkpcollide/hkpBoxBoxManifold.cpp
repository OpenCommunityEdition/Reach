/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpBoxBoxManifold.h"

#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\BoxBox\\hkpBoxBoxManifold.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpBoxBoxManifold::hkpBoxBoxManifold()
{
    m_numPoints = 0;
    m_numFaceVertexPoints = 0;
    m_isComplete = false;
}

int hkpBoxBoxManifold::addPoint(hkpCdBody const &, hkpCdBody const &, hkpFeatureContactPoint & point)
{
    int numPoints = m_numPoints;
    if (numPoints > MAX_POINTS)
    {
        return -1;
    }

    if (findInManifold(point))
    {
#line 40
        HK_ASSERT(0x72283b85, 0);
        return -1;
    }

    int index = m_numPoints;
    if (index < MAX_POINTS)
    {
        m_contactPoints[index] = point;
        ++m_numPoints;
    }
    else
    {
#line 57
        HK_ASSERT(0x1eca4c57, 0);
        return -1;
    }
    return index;
}

void hkpBoxBoxManifold::removePoint(int index)
{
    m_isComplete = false;
    m_contactPoints[index] = m_contactPoints[m_numPoints - 1];
    --m_numPoints;
}

hkBool hkpBoxBoxManifold::findInManifold(hkpFeatureContactPoint const & point)
{
    for (int i = m_numPoints - 1; i >= 0; --i)
    {
        if (m_contactPoints[i].m_featureA == point.m_featureA &&
            m_contactPoints[i].m_featureB == point.m_featureB)
        {
            return true;
        }
    }
    return false;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpBoxBoxManifold::hkpBoxBoxManifold(void);
// public: int hkpBoxBoxManifold::addPoint(class hkpCdBody const &, class hkpCdBody const &, class hkpFeatureContactPoint &);
// public: void hkpBoxBoxManifold::removePoint(int);
// public: hkpFeatureContactPoint::hkpFeatureContactPoint(void);
// public: class hkBool hkpBoxBoxManifold::findInManifold(class hkpFeatureContactPoint const &);

//public: hkpBoxBoxManifold::hkpBoxBoxManifold(void)
//{
//    mangled_ppc("??0hkpBoxBoxManifold@@QAA@XZ");
//};

//public: int hkpBoxBoxManifold::addPoint(class hkpCdBody const &, class hkpCdBody const &, class hkpFeatureContactPoint &)
//{
//    mangled_ppc("?addPoint@hkpBoxBoxManifold@@QAAHABVhkpCdBody@@0AAVhkpFeatureContactPoint@@@Z");
//};

//public: void hkpBoxBoxManifold::removePoint(int)
//{
//    mangled_ppc("?removePoint@hkpBoxBoxManifold@@QAAXH@Z");
//};

//public: hkpFeatureContactPoint::hkpFeatureContactPoint(void)
//{
//    mangled_ppc("??0hkpFeatureContactPoint@@QAA@XZ");
//};

//public: class hkBool hkpBoxBoxManifold::findInManifold(class hkpFeatureContactPoint const &)
//{
//    mangled_ppc("?findInManifold@hkpBoxBoxManifold@@QAA?AVhkBool@@ABVhkpFeatureContactPoint@@@Z");
//};

