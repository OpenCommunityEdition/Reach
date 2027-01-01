/* ---------- headers */

#include "havok\hkputilities\hkpStiffSpringDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpStiffSpringConstraintData.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

void hkpStiffSpringDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpStiffSpringConstraintData const * constraintData = static_cast<hkpStiffSpringConstraintData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform referenceTransform;
    hkTransform bodyATransform;
    updateCommonParameters(constraint, referenceTransform, bodyATransform);
    m_pivotB.setTransformedPos(referenceTransform, constraintData->m_atoms.m_pivots.m_translationB);
    m_pivotA.setTransformedPos(bodyATransform, constraintData->m_atoms.m_pivots.m_translationA);
    drawPivots(id, tag);
    drawBodyFrames(id, tag);

    {
        float naturalLength = constraintData->getSpringLength();
        hkVector4 springEnd;
        springEnd.setSub4(m_pivotB, m_pivotA);
        springEnd.normalize3();
        springEnd.setMul4(naturalLength, springEnd);
        springEnd.add4(m_pivotA);

        displayHandler->displayLine(m_pivotA, springEnd, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), id, tag);
        displayHandler->displayLine(springEnd, m_pivotB, 0xffff0000, id, tag);
    }
}

float hkpStiffSpringConstraintData::getSpringLength() const
{
    return m_atoms.m_spring.m_length;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpStiffSpringDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int);
// public: float hkpStiffSpringConstraintData::getSpringLength(void) const;

//public: void hkpStiffSpringDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int)
//{
//    mangled_ppc("?drawConstraint@hkpStiffSpringDrawer@@QAAXPAVhkpConstraintInstance@@PAVhkDebugDisplayHandler@@HH@Z");
//};

//public: float hkpStiffSpringConstraintData::getSpringLength(void) const
//{
//    mangled_ppc("?getSpringLength@hkpStiffSpringConstraintData@@QBAMXZ");
//};

