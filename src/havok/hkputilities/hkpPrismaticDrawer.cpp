/* ---------- headers */

#include "havok\hkputilities\hkpPrismaticDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpPrismaticConstraintData.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

void hkpPrismaticDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpPrismaticConstraintData const * constraintData = static_cast<hkpPrismaticConstraintData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform referenceTransform;
    hkTransform bodyATransform;
    updateCommonParameters(constraint, referenceTransform, bodyATransform);
    m_pivotB.setTransformedPos(referenceTransform, constraintData->m_atoms.m_transforms.m_transformB.getTranslation());
    m_pivotA.setTransformedPos(bodyATransform, constraintData->m_atoms.m_transforms.m_transformA.getTranslation());
    drawPivots(id, tag);
    drawBodyFrames(id, tag);

    hkVector4 shaftAxis;
    shaftAxis.setRotatedDir(m_bodyRotationB, constraintData->m_atoms.m_transforms.m_transformB.getColumn(0));
    hkVector4 perpB;
    perpB.setRotatedDir(m_bodyRotationB, constraintData->m_atoms.m_transforms.m_transformB.getColumn(1));

    displayHandler->displayLine(m_pivotA, m_pivotB, 0xffff0000, id, tag);

    {
        hkVector4 minPt;
        hkVector4 maxPt;
        if (constraintData->getMaxLinearLimit() != 3.40282e38f)
        {
            maxPt.setMul4(constraintData->getMaxLinearLimit(), shaftAxis);
            maxPt.add4(m_pivotB);
            minPt.setMul4(constraintData->getMinLinearLimit(), shaftAxis);
            minPt.add4(m_pivotB);
            displayHandler->displayLine(minPt, maxPt, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), id, tag);
        }
        else
        {
            maxPt.setMul4(getLineLengthForDraw(), shaftAxis);
            maxPt.add4(m_pivotB);
            minPt.setMul4(-getLineLengthForDraw(), shaftAxis);
            minPt.add4(m_pivotB);
            displayHandler->displayLine(minPt, maxPt, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), id, tag);
        }
    }

    {
        hkVector4 from;
        hkVector4 to;
        hkVector4 center;
        hkVector4 offset;
        float minLimit = constraintData->getMinLinearLimit();
        float maxLimit = constraintData->getMaxLinearLimit();

        offset.setMul4(minLimit, shaftAxis);
        center.setAdd4(m_pivotB, offset);
        offset.setMul4(0.5f * getLineLengthForDraw(), perpB);
        from.setAdd4(center, offset);
        offset.setMul4(-0.5f * getLineLengthForDraw(), perpB);
        to.setAdd4(center, offset);
        displayHandler->displayLine(from, to, 0xffffffff, id, tag);

        offset.setMul4(maxLimit, shaftAxis);
        center.setAdd4(m_pivotB, offset);
        offset.setMul4(0.5f * getLineLengthForDraw(), perpB);
        from.setAdd4(center, offset);
        offset.setMul4(-0.5f * getLineLengthForDraw(), perpB);
        to.setAdd4(center, offset);
        displayHandler->displayLine(from, to, 0xffffffff, id, tag);
    }
}

float hkpPrismaticConstraintData::getMaxLinearLimit() const
{
    return m_atoms.m_linLimit.m_max;
}

float hkpPrismaticConstraintData::getMinLinearLimit() const
{
    return m_atoms.m_linLimit.m_min;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpPrismaticDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int);
// public: float hkpPrismaticConstraintData::getMaxLinearLimit(void) const;
// public: float hkpPrismaticConstraintData::getMinLinearLimit(void) const;

//public: void hkpPrismaticDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int)
//{
//    mangled_ppc("?drawConstraint@hkpPrismaticDrawer@@QAAXPAVhkpConstraintInstance@@PAVhkDebugDisplayHandler@@HH@Z");
//};

//public: float hkpPrismaticConstraintData::getMaxLinearLimit(void) const
//{
//    mangled_ppc("?getMaxLinearLimit@hkpPrismaticConstraintData@@QBAMXZ");
//};

//public: float hkpPrismaticConstraintData::getMinLinearLimit(void) const
//{
//    mangled_ppc("?getMinLinearLimit@hkpPrismaticConstraintData@@QBAMXZ");
//};
