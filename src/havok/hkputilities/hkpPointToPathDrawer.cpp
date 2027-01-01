/* ---------- headers */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpdynamics/hkpParametricCurve.h"
#include "havok/hkpdynamics/hkpPointToPathConstraintData.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkputilities/hkpPointToPathDrawer.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpPointToPathDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpPointToPathConstraintData const * constraintData = static_cast<hkpPointToPathConstraintData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform bodyBTransform;
    hkTransform bodyATransform;
    updateCommonParameters(constraint, bodyBTransform, bodyATransform);

    m_pivotB = bodyBTransform.getTranslation();
    constraintData->calcPivot(constraint->getRigidBodyA()->getTransform(), m_pivotA);

    drawBodyFrames(id, tag);
    drawPivots(id, tag);

    if (constraintData->getPath() != 0)
    {
        hkTransform pathToWorld;
        pathToWorld.setMul(bodyBTransform, constraintData->getConstraintToLocalTransform(1));

        hkpParametricCurve * path = constraintData->getPath();
        if (path != 0)
        {
            hkArray<hkVector4> pathPoints;
            path->getPointsToDraw(pathPoints);
            int numPoints = pathPoints.getSize();

            hkVector4 p1;
            hkVector4 p2;
            hkVector4 tmp;
            for (int i = 1; i < numPoints; i++)
            {
                tmp = pathPoints[i];
                p1.setTransformedPos(pathToWorld, tmp);
                tmp = pathPoints[i - 1];
                p2.setTransformedPos(pathToWorld, tmp);
                displayHandler->displayLine(p1, p2, hkColor::rgbFromFloats(0.0f, 0.25f, 1.0f, 1.0f), id, tag);
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */
