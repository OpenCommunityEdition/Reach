#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpconstraintsolver\hkpSolverGetToiVelocities.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Solve\\hkpSolverGetToiVelocities.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" int hkSolveGetToiViolatingConstraintVelocity(hkpSolverInfo const & info, hkpJacobianSchema const * schemas,
    hkpVelocityAccumulator const * accumulators, int maxVelocities, hkReal * velocities)
{
    hkpJacobianSchema const * com;
    hkpVelocityAccumulator const * curA = HK_NULL;
    hkpVelocityAccumulator const * accB = HK_NULL;
    hkpVelocityAccumulator localA;
    hkpVelocityAccumulator localAccB;
    int numVelocities = 0;
    com = schemas;
#line 124
    HK_ASSERT2(0x449fe63e, hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_HEADER, "hkSolveGetToiViolatingConstraintVelocity: The input schema does not start with a SCHEMA_TYPE_HEADER");
    {
        hkpJacobianHeaderSchema const * header = reinterpret_cast<hkpJacobianHeaderSchema const *>(com);
        curA = header->getBodyA(accumulators);
        accB = header->getBodyB(accumulators);
        hkSolver::loadVelocityAccumulators(*curA, *accB);
        com = reinterpret_cast<hkpJacobianSchema const *>(header + 1);
    }

    hkp1Lin2AngJacobian scratch[2];
    hkp1Lin2AngJacobian const * jac = scratch;
    hkp1Lin2AngJacobian const * currJac = scratch;
    hkp1Lin2AngJacobian const * jacobian = jac;
    hkpJacobianSchema::SchemaType kind;
    while (true)
    {
        kind = hkpJacobianSchema::getType(com);
        switch (kind)
        {
        case hkpJacobianSchema::SCHEMA_TYPE_SHIFT_SOLVER_RESULTS:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_LIMITS:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_FRICTION:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_MOTOR:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_LIMITS:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_FRICTION:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_MOTOR:
        case hkpJacobianSchema::SCHEMA_TYPE_SET_MASS:
        case hkpJacobianSchema::SCHEMA_TYPE_ADD_VELOCITY:
            do
            {
                com = hkAddByteOffsetConst(com, hkpJacobianSchema::getSize(com));
            } while (hkpJacobianSchema::getType(com) == kind);
            break;
        case hkpJacobianSchema::SCHEMA_TYPE_SET_CENTER_OF_MASS:
        {
#line 162
            HK_ASSERT2(0xad811141, false, "SetCenterOfMass modifier is not supported in TOI-quality constraints.");
            hkpJacobianSetCenterOfMassSchema const * sSchema = reinterpret_cast<hkpJacobianSetCenterOfMassSchema const *>(com);
            localA = *curA;
            curA = &localA;
            localAccB = *accB;
            accB = &localAccB;
            hkVector4 deltaA, diffB, sumLinA, sumB;
            deltaA.setMul3(sSchema->m_transformA, curA->m_angularVel);
            diffB.setMul3(sSchema->m_transformB, accB->m_angularVel);
            sumLinA.setMul3(sSchema->m_transformA, curA->getSumAngularVel());
            sumB.setMul3(sSchema->m_transformB, accB->getSumAngularVel());
            localA.m_linearVel.add4(deltaA);
            localA.getSumLinearVel().add4(sumLinA);
            localAccB.m_linearVel.add4(diffB);
            localAccB.getSumLinearVel().add4(sumB);
            com = reinterpret_cast<hkpJacobianSchema const *>(sSchema + 1);
            break;
        }
        case hkpJacobianSchema::SCHEMA_TYPE_GOTO:
        {
            hkpJacobianGotoSchema const * jump = reinterpret_cast<hkpJacobianGotoSchema const *>(com);
            com = hkAddByteOffsetConst(com, jump->m_offset);
            break;
        }
        case hkpJacobianSchema::SCHEMA_TYPE_HEADER:
        case hkpJacobianSchema::SCHEMA_TYPE_END:
            return numVelocities;
        case hkpJacobianSchema::SCHEMA_TYPE_2D_FRICTION:
        case hkpJacobianSchema::SCHEMA_TYPE_3D_FRICTION:
        case hkpJacobianSchema::SCHEMA_TYPE_2D_ROLLING_FRICTION:
            com = hkAddByteOffsetConst(com, hkpJacobianSchema::getSize(com));
#line 213
            HK_ASSERT2(0xade4ead2, hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_GOTO || hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_HEADER || hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_END || hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_SET_MASS || hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_ADD_VELOCITY || hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_SET_CENTER_OF_MASS || hkpJacobianSchema::getType(com) == hkpJacobianSchema::SCHEMA_TYPE_2D_ROLLING_FRICTION, "Internal error: this schema should be at the end of the list for a given constraint.");
            return numVelocities;
        case hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT:
        case hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT_WITH_ACCESSOR:
        case hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT_WITH_LIMIT:
        case hkpJacobianSchema::SCHEMA_TYPE_SINGLE_CONTACT_WITH_LIMIT_AND_ACCESSOR:
        {
            if (numVelocities + 1 > maxVelocities)
                return numVelocities;
            ++numVelocities;
            hkp1Lin2AngJacobian const * contact = reinterpret_cast<hkp1Lin2AngJacobian const *>(com);
            jacobian = contact;
            hkReal velocity = hkSolver::calcVelocity(*curA, *accB, jacobian);
            *velocities++ = hkMath::min2(0.0f, velocity);
            com = reinterpret_cast<hkpJacobianSchema const *>(contact + 1);
            break;
        }
        case hkpJacobianSchema::SCHEMA_TYPE_PAIR_CONTACT:
        case hkpJacobianSchema::SCHEMA_TYPE_PAIR_CONTACT_WITH_ACCESSOR:
        {
            if (numVelocities + 2 > maxVelocities)
                return numVelocities;
            numVelocities += 2;
            hkpJacobianPairContactSchema const * contact = reinterpret_cast<hkpJacobianPairContactSchema const *>(com);
            currJac = contact->m_jacobian.m_linear;
            hkReal velocity = hkSolver::calcVelocity(*curA, *accB, currJac);
            *velocities++ = hkMath::min2(0.0f, velocity);
            velocity = hkSolver::calcVelocity(*curA, *accB, currJac + 1);
            *velocities++ = hkMath::min2(0.0f, velocity);
            com = reinterpret_cast<hkpJacobianSchema const *>(contact + 1);
            break;
        }
        case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_BILATERAL:
        case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_BILATERAL_WITH_IMPULSE_LIMIT:
        {
            if (numVelocities + 1 > maxVelocities)
                return numVelocities;
            ++numVelocities;
            hkp1Lin2AngJacobian const * bilateral = reinterpret_cast<hkp1Lin2AngJacobian const *>(com);
            jacobian = bilateral;
            *velocities++ = hkSolver::calcVelocity(*curA, *accB, jacobian);
            com = reinterpret_cast<hkpJacobianSchema const *>(bilateral + 1);
            break;
        }
        case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_BILATERAL_USER_TAU:
        {
            if (numVelocities + 1 > maxVelocities)
                return numVelocities;
            ++numVelocities;
            hkpJacobian1dBilateralUserTauSchema const * bilateral = reinterpret_cast<hkpJacobian1dBilateralUserTauSchema const *>(com);
            jacobian = &bilateral->m_jacobian;
            *velocities++ = hkSolver::calcVelocity(*curA, *accB, jacobian);
            com = reinterpret_cast<hkpJacobianSchema const *>(bilateral + 1);
            break;
        }
        default:
#line 273
            HK_ASSERT2(0x416da5e0, 0, "Internal Error, unknown JacobianSchema in getVelocity");
        }
    }
#line 276
    HK_ASSERT2(0x0ad6b6d6, 0, "Internal Error.");
    return -1;
}

hkReal hkSolver::calcVelocity(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const * jacobian)
{
    hkReal res;
    hkVector4 termA, termB, projLin;
    termA.setMul4(a.m_angularVel, jacobian->m_angular0);
    projLin.setSub4(a.m_linearVel, b.m_linearVel);
    termB.setMul4(b.m_angularVel, jacobian->m_angular1);
    projLin.mul4(jacobian->m_linear0);
    termA.add4(termB);
    termA.add4(projLin);
    res = termA.horizontalAdd3();
    return res;
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkSolveGetToiViolatingConstraintVelocity;
// float hkSolver::calcVelocity(class hkpVelocityAccumulator const &, class hkpVelocityAccumulator const &, class hkp1Lin2AngJacobian const *);
