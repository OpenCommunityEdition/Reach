#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

/* ---------- headers */

#include "havok\hkputilities\hkpConstraintChainDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpdynamics/hkpConstraintChainInstance.h"
#include "havok/hkpdynamics/hkpBallSocketChainData.h"
#include "havok/hkpdynamics/hkpStiffSpringChainData.h"
#include "havok/hkpdynamics/hkpPoweredChainData.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

#define __FILE_HAVOK__ ".\\VisualDebugger\\Viewer\\Dynamics\\Constraint\\Drawer\\hkpConstraintChainDrawer.cpp"

void hkpConstraintChainDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpConstraintChainInstance * chainInstance = static_cast<hkpConstraintChainInstance *>(constraint);
    hkpConstraintChainData * data = chainInstance->getData();
    m_primitiveDrawer.setDisplayHandler(displayHandler);
    int numConstraints = chainInstance->m_chainedEntities.getSize() - 1;
    for (int i = 0; i < numConstraints; ++i)
    {
        hkTransform bodyBTransform, bodyATransform;
        hkpRigidBody * entityB = static_cast<hkpRigidBody *>(chainInstance->m_chainedEntities[i + 1]);
        hkpRigidBody * entityA = static_cast<hkpRigidBody *>(chainInstance->m_chainedEntities[i]);
        bodyBTransform = entityB->getTransform();
        bodyATransform = entityA->getTransform();
        m_bodyRotationB = bodyBTransform.getRotation();
        m_bodyRotationA = bodyATransform.getRotation();
        m_bodyPositionB = bodyBTransform.getTranslation();
        m_bodyPositionA = bodyATransform.getTranslation();

        hkVector4 pivotInB, pivotA;
        switch (data->getType())
        {
        case 100:
            pivotInB = static_cast<hkpStiffSpringChainData *>(data)->m_infos[i].m_pivotInB;
            pivotA = static_cast<hkpStiffSpringChainData *>(data)->m_infos[i].m_pivotInA;
            break;
        case 101:
            pivotInB = static_cast<hkpBallSocketChainData *>(data)->m_infos[i].m_pivotInB;
            pivotA = static_cast<hkpBallSocketChainData *>(data)->m_infos[i].m_pivotInA;
            break;
        case 102:
            pivotInB = static_cast<hkpPoweredChainData *>(data)->m_infos[i].m_pivotInB;
            pivotA = static_cast<hkpPoweredChainData *>(data)->m_infos[i].m_pivotInA;
            break;
        default:
#line 68
            HK_ASSERT2(0xad6777dd, false, "Chain type not supproted by the drawer.");
            break;
        }
        m_pivotB.setTransformedPos(bodyBTransform, pivotInB);
        m_pivotA.setTransformedPos(bodyATransform, pivotA);
        drawPivots(id, tag);
        drawBodyFrames(id, tag);
        displayHandler->displayLine(m_pivotA, m_pivotB, 0xffff0000, id, tag);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpConstraintChainDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int);
// public: struct hkpBallSocketChainData::ConstraintInfo & hkArrayBase<struct hkpBallSocketChainData::ConstraintInfo>::operator[](int);
// public: struct hkpStiffSpringChainData::ConstraintInfo & hkArrayBase<struct hkpStiffSpringChainData::ConstraintInfo>::operator[](int);

//public: void hkpConstraintChainDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int)
//{
//    mangled_ppc("?drawConstraint@hkpConstraintChainDrawer@@QAAXPAVhkpConstraintInstance@@PAVhkDebugDisplayHandler@@HH@Z");
//};

//public: struct hkpBallSocketChainData::ConstraintInfo & hkArrayBase<struct hkpBallSocketChainData::ConstraintInfo>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UConstraintInfo@hkpBallSocketChainData@@@@QAAAAUConstraintInfo@hkpBallSocketChainData@@H@Z");
//};

//public: struct hkpStiffSpringChainData::ConstraintInfo & hkArrayBase<struct hkpStiffSpringChainData::ConstraintInfo>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UConstraintInfo@hkpStiffSpringChainData@@@@QAAAAUConstraintInfo@hkpStiffSpringChainData@@H@Z");
//};

