/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define __FILE_HAVOK__ ".\\Constraint\\Atom\\hkpConstraintAtom.cpp"

#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpconstraintsolver/hkpSimpleConstraintUtil.h"
#include "havok/hkbase/hkContactPointClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static hkpBodyVelocity s_bodyVelocities[2];
static hkBool s_bodyVelocitiesInitialized = false;

/* ---------- public code */

void hkBridgeConstraintAtom_callData(hkpConstraintData * data, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    data->buildJacobian(in, out);
}

void hkpBridgeConstraintAtom::init(hkpConstraintData * data)
{
    m_constraintData = data;
    m_buildJacobianFunc = hkBridgeConstraintAtom_callData;
}

hkpSimpleContactConstraintAtom::hkpSimpleContactConstraintAtom(hkFinishLoadedObjectFlag flag)
    : hkpConstraintAtom(flag)
    , m_info(flag)
{
    if (flag.m_finishing)
    {
        m_contactPointPropertiesStriding = static_cast<unsigned char>(4 * (m_numUserDatasForBodyA + m_numUserDatasForBodyB) + 20);
    }
}

void hkpMassChangerModifierConstraintAtom::collisionResponseBeginCallback(
    hkContactPoint const & cp,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkVector4 factor;
    reinterpret_cast<__vector4 &>(factor) = reinterpret_cast<__vector4 const &>(m_factorA);
    hkpSimpleConstraintInfoInitInput * in = &inA;
    for (int i = 0; i < 2; ++i)
    {
        in->m_inertiaAndMassInv.mul4(factor);
        if (factor(0) == factor(1) && factor(1) == factor(2))
        {
            in->m_inertiaInv.mul(factor.getSimdAt(0));
        }
        else
        {
            hkRotation const & r = in->m_transform->getRotation();
            hkMatrix3 tmp;
            tmp.setMulInverseMul(r, in->m_inertiaInv);
            hkMatrix3 localInertia;
            localInertia.setMul(tmp, r);
            localInertia(0, 0) *= factor(0);
            localInertia(1, 1) *= factor(1);
            localInertia(2, 2) *= factor(2);
            tmp.setMulInverse(localInertia, r);
            in->m_inertiaInv.setMul(r, tmp);
        }
        factor = m_factorB;
        in = &inB;
    }
}

void hkpMassChangerModifierConstraintAtom::collisionResponseEndCallback(
    hkContactPoint const & cp,
    float impulseApplied,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
}

void hkpCenterOfMassChangerModifierConstraintAtom::collisionResponseBeginCallback(
    hkContactPoint const & cp,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkVector4 worldDispA;
    worldDispA._setRotatedDir(inA.m_transform->getRotation(), m_displacementA);
    hkVector4 worldDispB;
    worldDispB._setRotatedDir(inB.m_transform->getRotation(), m_displacementB);
    inA.m_massRelativePos.sub4(worldDispA);
    inB.m_massRelativePos.sub4(worldDispB);
    hkVector4 vA;
    vA.setCross(worldDispA, velA.m_angular);
    hkVector4 vB;
    vB.setCross(worldDispB, velB.m_angular);
    velA.m_linear.sub4(vA);
    velB.m_linear.sub4(vB);
}

void hkpCenterOfMassChangerModifierConstraintAtom::collisionResponseEndCallback(
    hkContactPoint const & cp,
    float impulseApplied,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkVector4 worldDispA;
    worldDispA._setRotatedDir(inA.m_transform->getRotation(), m_displacementA);
    hkVector4 worldDispB;
    worldDispB._setRotatedDir(inB.m_transform->getRotation(), m_displacementB);
    hkVector4 vA;
    vA.setCross(worldDispA, velA.m_angular);
    hkVector4 vB;
    vB.setCross(worldDispB, velB.m_angular);
    velA.m_linear.add4(vA);
    velB.m_linear.add4(vB);
}

void hkpSoftContactModifierConstraintAtom::collisionResponseBeginCallback(
    hkContactPoint const & cp,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
#line 111
    HK_WARN_ONCE(0x12015a6e, "Using soft contacts (scaling of response force) in TOI events. This may cause a significant performance drop. This pair of bodies should not use continuous collision detection. Reduce the quality type of either of the bodies.");
#line 112
    HK_ASSERT2(0x172400f2, s_bodyVelocitiesInitialized == false, "hkSoftContactConstraintData uses static variables for processing of TOI collision. It assumed that TOI are always processed in series one after another. If that's changed this class has to be rewritten. ");
    s_bodyVelocities[0] = velA;
    s_bodyVelocities[1] = velB;
}

void hkpSoftContactModifierConstraintAtom::collisionResponseEndCallback(
    hkContactPoint const & cp,
    float impulseApplied,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    float tau = m_tau;
    hkpBodyVelocity & oldVelA = s_bodyVelocities[0];
    hkpBodyVelocity & oldVelB = s_bodyVelocities[1];
    velA.m_linear.setInterpolate4(oldVelA.m_linear, velA.m_linear, tau);
    velA.m_angular.setInterpolate4(oldVelA.m_angular, velA.m_angular, tau);
    velB.m_linear.setInterpolate4(oldVelB.m_linear, velB.m_linear, tau);
    velB.m_angular.setInterpolate4(oldVelB.m_angular, velB.m_angular, tau);
}

hkVector4 & hkpMovingSurfaceModifierConstraintAtom::getVelocity()
{
    return m_velocity;
}

void hkpMovingSurfaceModifierConstraintAtom::collisionResponseBeginCallback(
    hkContactPoint const & cp,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkVector4 velocity;
    reinterpret_cast<__vector4 &>(velocity) = reinterpret_cast<__vector4 const &>(getVelocity());
    hkSimdReal dot = velocity.dot3(cp.getNormal());
    hkVector4 normalVelocity;
    normalVelocity.setMul4(dot, velocity);
    velocity.sub4(normalVelocity);
    velB.m_linear.add4(velocity);
}

void hkpMovingSurfaceModifierConstraintAtom::collisionResponseEndCallback(
    hkContactPoint const & cp,
    float impulseApplied,
    hkpSimpleConstraintInfoInitInput & inA,
    hkpBodyVelocity & velA,
    hkpSimpleConstraintInfoInitInput & inB,
    hkpBodyVelocity & velB)
{
    hkVector4 velocity;
    reinterpret_cast<__vector4 &>(velocity) = reinterpret_cast<__vector4 const &>(getVelocity());
    hkSimdReal dot = velocity.dot3(cp.getNormal());
    hkVector4 normalVelocity;
    normalVelocity.setMul4(dot, velocity);
    velocity.sub4(normalVelocity);
    velB.m_linear.sub4(velocity);
}

int hkpSoftContactModifierConstraintAtom::getConstraintInfo(hkpConstraintInfo & info) const
{
    return 0;
}

int hkpMassChangerModifierConstraintAtom::getConstraintInfo(hkpConstraintInfo & info) const
{
    info.m_sizeOfSchemas += 80;
    return 0;
}

int hkpCenterOfMassChangerModifierConstraintAtom::getConstraintInfo(hkpConstraintInfo & info) const
{
    info.m_sizeOfSchemas += 208;
    return 0;
}

int hkpViscousSurfaceModifierConstraintAtom::getConstraintInfo(hkpConstraintInfo & info) const
{
    return 0;
}

int hkpMovingSurfaceModifierConstraintAtom::getConstraintInfo(hkpConstraintInfo & info) const
{
    info.m_sizeOfSchemas += 80;
    return 0;
}

int hkpIgnoreModifierConstraintAtom::getConstraintInfo(hkpConstraintInfo & info) const
{
    hkpConstraintAtom const * leaf = this;
    int leafSize = 0;
    while (leaf->isModifierType())
    {
        leafSize = static_cast<hkpModifierConstraintAtom const *>(leaf)->m_childSize;
        leaf = static_cast<hkpModifierConstraintAtom const *>(leaf)->m_child;
#line 161
        HK_ASSERT2(0xad3423ab, leaf, "This function can only be called once the modifier is attached to a constraint.");
    }
#line 164
    HK_ASSERT2(0xad875533, leafSize, "Leaf atoms size is zero.");

    if (leaf->getType() != TYPE_CONTACT && leaf->getType() != TYPE_BRIDGE)
    {
        hkpConstraintData::ConstraintInfo cinfo;
        hkpConstraintData::getConstraintInfoUtil(leaf, leafSize, cinfo);
        info.m_numSolverElemTemps -= cinfo.m_numSolverElemTemps;
        info.m_numSolverResults -= cinfo.m_numSolverResults;
        info.m_sizeOfSchemas -= cinfo.m_sizeOfSchemas;
    }

    return 0;
}

int hkpModifierConstraintAtom::addModifierDataToConstraintInfo(hkpConstraintInfo & info, hkUint8 & usedFlags) const
{
    int callbackRequest = 0;
    hkpConstraintAtom const * atom = this;
    switch (atom->getType())
    {
    case TYPE_MODIFIER_VISCOUS_SURFACE:
    {
        hkpViscousSurfaceModifierConstraintAtom const * mod = static_cast<hkpViscousSurfaceModifierConstraintAtom const *>(atom);
        callbackRequest |= mod->getConstraintInfo(info);
        usedFlags |= 0x10;
        break;
    }
    case TYPE_MODIFIER_SOFT_CONTACT:
    {
        hkpSoftContactModifierConstraintAtom const * mod = static_cast<hkpSoftContactModifierConstraintAtom const *>(atom);
        callbackRequest |= mod->getConstraintInfo(info);
        usedFlags |= 0x8;
        break;
    }
    case TYPE_MODIFIER_MASS_CHANGER:
    {
        hkpMassChangerModifierConstraintAtom const * mod = static_cast<hkpMassChangerModifierConstraintAtom const *>(atom);
        callbackRequest |= mod->getConstraintInfo(info);
        usedFlags |= 0x1;
        break;
    }
    case TYPE_MODIFIER_MOVING_SURFACE:
    {
        hkpMovingSurfaceModifierConstraintAtom const * mod = static_cast<hkpMovingSurfaceModifierConstraintAtom const *>(atom);
        callbackRequest |= mod->getConstraintInfo(info);
        usedFlags |= 0x4;
        break;
    }
    case TYPE_MODIFIER_IGNORE:
    {
        hkpIgnoreModifierConstraintAtom const * mod = static_cast<hkpIgnoreModifierConstraintAtom const *>(atom);
        callbackRequest |= mod->getConstraintInfo(info);
        break;
    }
    case TYPE_MODIFIER_CENTER_OF_MASS_CHANGER:
    {
        hkpCenterOfMassChangerModifierConstraintAtom const * mod = static_cast<hkpCenterOfMassChangerModifierConstraintAtom const *>(atom);
        callbackRequest |= mod->getConstraintInfo(info);
        usedFlags |= 0x2;
        break;
    }
    default:
#line 237
        HK_ASSERT2(0xaf673682, 0, "Unknown constraint modifier type.");
        break;
    }
    return callbackRequest;
}

int hkpModifierConstraintAtom::addAllModifierDataToConstraintInfo(hkpModifierConstraintAtom * modifier, hkpConstraintInfo & info, unsigned char & usedFlags)
{
    int callbackRequest = 0;
    hkpConstraintAtom * atom = modifier;
    while (true)
    {
        if (!atom->isModifierType())
        {
            break;
        }
        hkpModifierConstraintAtom * mod = static_cast<hkpModifierConstraintAtom *>(atom);
        callbackRequest |= mod->addModifierDataToConstraintInfo(info, usedFlags);
        atom = mod->m_child;
    }
    return callbackRequest;
}
