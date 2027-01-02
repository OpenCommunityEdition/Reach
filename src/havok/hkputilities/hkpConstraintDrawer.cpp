/* ---------- headers */

#include "havok\hkputilities\hkpConstraintDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkpdynamics/hkpRigidBody.h"

hkpConstraintDrawer::hkpConstraintDrawer()
{
    m_numArcSegments = 24;
    m_pivotSize = 0.25f;
    m_arcRadius = 0.75f;
    m_lineLength = 1.0f;
    m_arrowSize = 1.0f;
    m_coneSize = 0.5f;
    m_planeSize = 0.25f;
    m_scale = 1.0f;
}

void hkpConstraintDrawer::drawPivots(int id, int tag)
{
    m_primitiveDrawer.displayOrientedPoint(m_pivotA, m_bodyRotationA, getPivotSizeForDraw(), 0xffff0000, id, tag);
    m_primitiveDrawer.displayOrientedPoint(m_pivotB, m_bodyRotationB, getPivotSizeForDraw(), 0xffffffff, id, tag);
}

void hkpConstraintDrawer::drawBodyFrames(int id, int tag)
{
    int yellow = hkColor::rgbFromFloats(1.0f, 1.0f, 0.0f, 1.0f);
    int orange = hkColor::rgbFromFloats(1.0f, 0.5f, 0.0f, 1.0f);
    int purple = hkColor::rgbFromFloats(1.0f, 0.0f, 1.0f, 1.0f);

    hkVector4 Ax = m_bodyRotationA.getColumn(0);
    hkVector4 Ay = m_bodyRotationA.getColumn(1);
    hkVector4 Az = m_bodyRotationA.getColumn(2);
    hkVector4 Bx = m_bodyRotationB.getColumn(0);
    hkVector4 By = m_bodyRotationB.getColumn(1);
    hkVector4 Bz = m_bodyRotationB.getColumn(2);

    m_primitiveDrawer.displayArrow(m_bodyPositionA, Ax, Ay, 0xffff0000, getArrowSizeForDraw() * 0.2f, id, tag);
    m_primitiveDrawer.displayArrow(m_bodyPositionA, Ay, Az, 0xff008000, getArrowSizeForDraw() * 0.2f, id, tag);
    m_primitiveDrawer.displayArrow(m_bodyPositionA, Az, Ax, 0xff0000ff, getArrowSizeForDraw() * 0.2f, id, tag);
    m_primitiveDrawer.displayArrow(m_bodyPositionB, Bx, By, yellow, getArrowSizeForDraw() * 0.2f, id, tag);
    m_primitiveDrawer.displayArrow(m_bodyPositionB, By, Bz, orange, getArrowSizeForDraw() * 0.2f, id, tag);
    m_primitiveDrawer.displayArrow(m_bodyPositionB, Bz, Bx, purple, getArrowSizeForDraw() * 0.2f, id, tag);
}

void hkpConstraintDrawer::setLineLength(float length)
{
    m_lineLength = length;
}

void hkpConstraintDrawer::setArcRadius(float radius)
{
    m_arcRadius = radius;
}

void hkpConstraintDrawer::setNumArcSegments(int numSegments)
{
    m_numArcSegments = numSegments;
}

void hkpConstraintDrawer::setPivotSize(float size)
{
    m_pivotSize = size;
}

void hkpConstraintDrawer::setArrowSize(float size)
{
    m_arrowSize = size;
}

void hkpConstraintDrawer::setScale(float scale)
{
    m_scale = scale;
}

void hkpConstraintDrawer::updateCommonParameters(hkpConstraintInstance const * constraint, hkTransform & transformB, hkTransform & transformA)
{
    hkpRigidBody const * bodyB = static_cast<hkpRigidBody const *>(constraint->getEntityB());
    hkpRigidBody const * bodyA = static_cast<hkpRigidBody const *>(constraint->getEntityA());
    transformB = bodyB->getTransform();
    transformA = bodyA->getTransform();
    m_bodyRotationB = transformB.getRotation();
    m_bodyRotationA = transformA.getRotation();
    m_bodyPositionB = transformB.getTranslation();
    m_bodyPositionA = transformA.getTranslation();
}

float hkpConstraintDrawer::getPivotSizeForDraw()
{
    return m_scale * m_pivotSize;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpConstraintDrawer::hkpConstraintDrawer(void);
// protected: void hkpConstraintDrawer::drawPivots(int, int);
// protected: void hkpConstraintDrawer::drawBodyFrames(int, int);
// public: void hkpConstraintDrawer::setLineLength(float);
// public: void hkpConstraintDrawer::setArcRadius(float);
// public: void hkpConstraintDrawer::setNumArcSegments(int);
// public: void hkpConstraintDrawer::setPivotSize(float);
// public: void hkpConstraintDrawer::setArrowSize(float);
// public: void hkpConstraintDrawer::setScale(float);
// protected: void hkpConstraintDrawer::updateCommonParameters(class hkpConstraintInstance const *, class hkTransform &, class hkTransform &);
// protected: float hkpConstraintDrawer::getPivotSizeForDraw(void);

//public: hkpConstraintDrawer::hkpConstraintDrawer(void)
//{
//    mangled_ppc("??0hkpConstraintDrawer@@QAA@XZ");
//};

//protected: void hkpConstraintDrawer::drawPivots(int, int)
//{
//    mangled_ppc("?drawPivots@hkpConstraintDrawer@@IAAXHH@Z");
//};

//protected: void hkpConstraintDrawer::drawBodyFrames(int, int)
//{
//    mangled_ppc("?drawBodyFrames@hkpConstraintDrawer@@IAAXHH@Z");
//};

//public: void hkpConstraintDrawer::setLineLength(float)
//{
//    mangled_ppc("?setLineLength@hkpConstraintDrawer@@QAAXM@Z");
//};

//public: void hkpConstraintDrawer::setArcRadius(float)
//{
//    mangled_ppc("?setArcRadius@hkpConstraintDrawer@@QAAXM@Z");
//};

//public: void hkpConstraintDrawer::setNumArcSegments(int)
//{
//    mangled_ppc("?setNumArcSegments@hkpConstraintDrawer@@QAAXH@Z");
//};

//public: void hkpConstraintDrawer::setPivotSize(float)
//{
//    mangled_ppc("?setPivotSize@hkpConstraintDrawer@@QAAXM@Z");
//};

//public: void hkpConstraintDrawer::setArrowSize(float)
//{
//    mangled_ppc("?setArrowSize@hkpConstraintDrawer@@QAAXM@Z");
//};

//public: void hkpConstraintDrawer::setScale(float)
//{
//    mangled_ppc("?setScale@hkpConstraintDrawer@@QAAXM@Z");
//};

//protected: void hkpConstraintDrawer::updateCommonParameters(class hkpConstraintInstance const *, class hkTransform &, class hkTransform &)
//{
//    mangled_ppc("?updateCommonParameters@hkpConstraintDrawer@@IAAXPBVhkpConstraintInstance@@AAVhkTransform@@1@Z");
//};

//protected: float hkpConstraintDrawer::getPivotSizeForDraw(void)
//{
//    mangled_ppc("?getPivotSizeForDraw@hkpConstraintDrawer@@IAAMXZ");
//};
