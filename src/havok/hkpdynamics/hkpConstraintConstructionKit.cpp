/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
// Provides hkArrayInline and the hkVector4 POD trait.
#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkpdynamics/hkpGenericConstraintData.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"

#include "havok\hkpdynamics\hkpConstraintConstructionKit.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\ConstraintKit\\hkpConstraintConstructionKit.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpConstraintConstructionKit::begin(hkpGenericConstraintData * constraint)
{
#line 18
    HK_ASSERT2(0x54566fc5, hkpGenericConstraintDataScheme::e_numCommands <= 0xFF, "constraint construction kit: too many opcodes");
    m_scheme = constraint->getScheme();
    m_constraint = constraint;
    m_stiffnessReference = 0;
    m_dampingReference = 0;
    m_linearDofSpecifiedA[0] = false;
    m_linearDofSpecifiedA[1] = false;
    m_linearDofSpecifiedA[2] = false;
    m_linearDofSpecifiedB[0] = false;
    m_linearDofSpecifiedB[1] = false;
    m_linearDofSpecifiedB[2] = false;
    m_pivotSpecifiedA = false;
    m_pivotSpecifiedB = false;
    m_angularBasisSpecifiedA = false;
    m_angularBasisSpecifiedB = false;
}

int hkpConstraintConstructionKit::setLinearDofA(hkVector4 const & direction, int axis)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setLinearDofA);
    m_scheme->m_commands.pushBack(axis);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(direction);
    m_linearDofSpecifiedA[axis] = true;
    return index;
}

int hkpConstraintConstructionKit::setLinearDofB(hkVector4 const & direction, int axis)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setLinearDofB);
    m_scheme->m_commands.pushBack(axis);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(direction);
    m_linearDofSpecifiedB[axis] = true;
    return index;
}

int hkpConstraintConstructionKit::setLinearDofWorld(hkVector4 const & direction, int axis)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setLinearDofWorld);
    m_scheme->m_commands.pushBack(axis);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(direction);
    m_linearDofSpecifiedA[axis] = true;
    m_linearDofSpecifiedB[axis] = true;
    return index;
}

void hkpConstraintConstructionKit::constrainLinearDof(int axis)
{
#line 72
    HK_ASSERT2(0x1583f683, (m_pivotSpecifiedA ), "Cannot constrain Linear DOF: Pivot not yet specified in A space");
#line 73
    HK_ASSERT2(0x2404229b, (m_pivotSpecifiedB ), "Cannot constrain Linear DOF: Pivot not yet specified in B space");
#line 74
    HK_ASSERT2(0x6bf36a59, ((m_linearDofSpecifiedB[axis] ) || (m_linearDofSpecifiedA[axis] )), "Cannot constrain Linear DOF: Axis not yet specified");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_constrainLinearDof);
    m_scheme->m_commands.pushBack(axis);
    m_scheme->m_solverInfo.add(48, 1, 1);
}

void hkpConstraintConstructionKit::constrainAllLinearDof()
{
#line 82
    HK_ASSERT2(0x57a68a69, (m_pivotSpecifiedA ), "Cannot constrain All Linear DOF: Pivot not yet specified in A space");
#line 83
    HK_ASSERT2(0x6311d307, (m_pivotSpecifiedB ), "Cannot constrain All Linear DOF: Pivot not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_constrainAllLinearDof);
    m_scheme->m_solverInfo.add(48, 1, 1);
    m_scheme->m_solverInfo.add(48, 1, 1);
    m_scheme->m_solverInfo.add(48, 1, 1);
}

void hkpConstraintConstructionKit::constrainToAngularDof(int axis)
{
#line 130
    HK_ASSERT2(0x530d4b4d, (m_angularBasisSpecifiedA ), "Cannot constrain Angular DOF: Basis not yet specified in A space");
#line 131
    HK_ASSERT2(0x21a81142, (m_angularBasisSpecifiedB ), "Cannot constrain Angular DOF: Basis not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_constrainToAngularDof);
    m_scheme->m_commands.pushBack(axis);
    m_scheme->m_solverInfo.add(48, 1, 1);
    m_scheme->m_solverInfo.add(48, 1, 1);
}

void hkpConstraintConstructionKit::constrainAllAngularDof()
{
#line 141
    HK_ASSERT2(0x66d851d1, (m_angularBasisSpecifiedA ), "Cannot constrain Angular DOF: Basis not yet specified in A space");
#line 142
    HK_ASSERT2(0x34708bb6, (m_angularBasisSpecifiedB ), "Cannot constrain Angular DOF: Basis not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_constrainAllAngularDof);
    m_scheme->m_solverInfo.add(48, 1, 1);
    m_scheme->m_solverInfo.add(48, 1, 1);
    m_scheme->m_solverInfo.add(48, 1, 1);
}

int hkpConstraintConstructionKit::setAngularBasisA(hkMatrix3 const & basis)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularBasisA);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(basis.getColumn(0));
    m_scheme->m_data.pushBack(basis.getColumn(1));
    m_scheme->m_data.pushBack(basis.getColumn(2));
    m_angularBasisSpecifiedA = true;
    return index;
}

void hkpConstraintConstructionKit::setAngularBasisABodyFrame()
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularBasisABodyFrame);
    m_angularBasisSpecifiedA = true;
}

int hkpConstraintConstructionKit::setPivotA(hkVector4 const & pivot)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setPivotA);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(pivot);
    m_pivotSpecifiedA = true;
    return index;
}

int hkpConstraintConstructionKit::setAngularBasisB(hkMatrix3 const & basis)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularBasisB);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(basis.getColumn(0));
    m_scheme->m_data.pushBack(basis.getColumn(1));
    m_scheme->m_data.pushBack(basis.getColumn(2));
    m_angularBasisSpecifiedB = true;
    return index;
}

void hkpConstraintConstructionKit::setAngularBasisBBodyFrame()
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularBasisBBodyFrame);
    m_angularBasisSpecifiedB = true;
}

int hkpConstraintConstructionKit::setPivotB(hkVector4 const & pivot)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setPivotB);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(pivot);
    m_pivotSpecifiedB = true;
    return index;
}

int hkpConstraintConstructionKit::setPivotsHelper(hkpRigidBody * bodyA, hkpRigidBody * bodyB, hkVector4 const & pivot)
{
    hkVector4 pivotA;
    hkVector4 pivotB;
    pivotA.setTransformedInversePos(bodyA->getTransform(), pivot);
    pivotB.setTransformedInversePos(bodyB->getTransform(), pivot);
    int index = setPivotA(pivotA);
    setPivotB(pivotB);
    m_pivotSpecifiedA = true;
    m_pivotSpecifiedB = true;
    return index;
}

int hkpConstraintConstructionKit::setLinearLimit(int axis, float minimum, float maximum)
{
#line 189
    HK_ASSERT2(0x55ac42ef, (m_pivotSpecifiedA ), "Cannot set limits for Linear DOF: Pivot not yet specified in A space");
#line 190
    HK_ASSERT2(0x330b7c7e, (m_pivotSpecifiedB ), "Cannot set limits for Linear DOF: Pivot not yet specified in B space");
#line 191
    HK_ASSERT2(0x6533be94, ((m_linearDofSpecifiedB[axis] ) || (m_linearDofSpecifiedA[axis] )), "Cannot constrain Linear DOF: Axis not yet specified");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setLinearLimit);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    hkVector4 data;
    data.set(minimum, maximum, 0.0f, 0.0f);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_solverInfo.add(64, 1, 1);
    return index;
}

int hkpConstraintConstructionKit::setAngularLimit(int axis, float minimum, float maximum)
{
#line 203
    HK_ASSERT2(0x1396cee8, (m_angularBasisSpecifiedA ), "Cannot set limits for Angular DOF: Basis not yet specified in A space");
#line 204
    HK_ASSERT2(0x7c1a15e6, (m_angularBasisSpecifiedB ), "Cannot set limits for Angular DOF: Basis not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularLimit);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    hkVector4 data;
    data.set(minimum, maximum, 0.0f, 0.0f);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_solverInfo.add(48, 1, 1);
    return index;
}

int hkpConstraintConstructionKit::setConeLimit(int axis, float angle)
{
#line 218
    HK_ASSERT2(0x6ff88eba, (m_angularBasisSpecifiedA ), "Cannot set limits for Angular DOF: Basis not yet specified in A space");
#line 219
    HK_ASSERT2(0x3f73c278, (m_angularBasisSpecifiedB ), "Cannot set limits for Angular DOF: Basis not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setConeLimit);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    hkVector4 data;
    data.set(hkMath::cos(angle), 100.0f, 0.0f, 0.0f);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_solverInfo.add(48, 1, 1);
    return index;
}

int hkpConstraintConstructionKit::setTwistLimit(int axis, int twistAxis, float minimum, float maximum)
{
#line 234
    HK_ASSERT2(0x7d13f7fc, (m_angularBasisSpecifiedA ), "Cannot set limits for Angular DOF: Basis not yet specified in A space");
#line 235
    HK_ASSERT2(0x2adc9420, (m_angularBasisSpecifiedB ), "Cannot set limits for Angular DOF: Basis not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setTwistLimit);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(twistAxis));
    hkVector4 data;
    data.set(hkMath::sin(minimum), hkMath::sin(maximum), 0.0f, 0.0f);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_solverInfo.add(48, 1, 1);
    return index;
}

int hkpConstraintConstructionKit::setAngularFriction(int axis, float maxForce)
{
#line 290
    HK_ASSERT2(0x1fa2673c, (m_angularBasisSpecifiedA ), "Cannot set friction for Angular DOF: Basis not yet specified in A space");
#line 291
    HK_ASSERT2(0x526a3b98, (m_angularBasisSpecifiedB ), "Cannot set friction for Angular DOF: Basis not yet specified in B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularFriction);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    hkVector4 data;
    data.set(maxForce, 0.0f, 0.0f, 0.0f);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_solverInfo.add(48, 1, 2);
    return index;
}

int hkpConstraintConstructionKit::setLinearFriction(int axis, float maxForce)
{
#line 303
    HK_ASSERT2(0x3e9305ff, (m_pivotSpecifiedA ), "Cannot set friction for Linear DOF: Pivot not yet specified in A space");
#line 304
    HK_ASSERT2(0x32b39556, (m_pivotSpecifiedB ), "Cannot set friction for Linear DOF: Pivot not yet specified in B space");
#line 305
    HK_ASSERT2(0x2e60e5f2, (m_linearDofSpecifiedA[axis] || m_linearDofSpecifiedB[axis] ), "Cannot set limits for Linear DOF: Axis not yet specified in neither A or B space");
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setLinearFriction);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    hkVector4 data;
    data.set(maxForce, 0.0f, 0.0f, 0.0f);
    int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_solverInfo.add(64, 1, 2);
    return index;
}

int hkpConstraintConstructionKit::setStrength(float strength)
{
    ++m_stiffnessReference;
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setStrength);
    hkVector4 value;
    value.set(strength, 0.0f, 0.0f, 0.0f);
    int parameterIndex = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(value);
    return parameterIndex;
}

int hkpConstraintConstructionKit::setAngularMotor(int axis, hkpConstraintMotor * motor)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setAngularMotor);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    int index = m_scheme->m_data.getSize();
    hkVector4 data;
    data.set(static_cast<float>(m_scheme->m_motors.getSize()), 0.0f, 0.0f, 0.0f);
#line 257
    HK_ASSERT2(0x647f8842, motor, "can't add a null motor with constraint kit");
    motor->addReference();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_motors.pushBack(motor);
    m_scheme->m_solverInfo.add(64, 1, 3);
    return index;
}

int hkpConstraintConstructionKit::setLinearMotor(int axis, hkpConstraintMotor * motor)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_setLinearMotor);
    m_scheme->m_commands.pushBack(static_cast<hkUint8>(axis));
    int index = m_scheme->m_data.getSize();
    hkVector4 data;
    data.set(static_cast<float>(m_scheme->m_motors.getSize()), 0.0f, 0.0f, 0.0f);
#line 276
    HK_ASSERT2(0x6838c050, motor, "can't add a null motor with constraint kit");
    motor->addReference();
    m_scheme->m_data.pushBack(data);
    m_scheme->m_motors.pushBack(motor);
    m_scheme->m_solverInfo.add(80, 1, 3);
    return index;
}

void hkpConstraintConstructionKit::restoreStrength()
{
    --m_stiffnessReference;
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_restoreStrength);
}

void hkpConstraintConstructionKit::addConstraintModifierCallback(hkpConstraintModifier * modifier, int userData)
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_addConstraintModifierCallback);
    m_scheme->m_modifiers.pushBack(modifier);
    m_scheme->m_commands.pushBack(userData);
}

void hkpConstraintConstructionKit::end()
{
    m_scheme->m_commands.pushBack(hkpGenericConstraintDataScheme::e_end);
#line 351
    HK_ASSERT(0x61bd39b8, m_stiffnessReference == 0);
    HK_ASSERT(0x38259980, m_dampingReference == 0);
}

void hkpConstraintConstructionKit::computeConstraintInfo(hkArray<int> const & commands, hkpConstraintInfo & info)
{
    int const * command = commands.begin();
    int const * end = commands.end();
    while (command < end)
    {
        switch (*command)
        {
        case hkpGenericConstraintDataScheme::e_setLinearDofA:
        case hkpGenericConstraintDataScheme::e_setLinearDofB:
        case hkpGenericConstraintDataScheme::e_setLinearDofWorld:
            ++command;
            break;
        case hkpGenericConstraintDataScheme::e_constrainLinearDof:
            ++command;
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_constrainAllLinearDof:
            info.add(48, 1, 1);
            info.add(48, 1, 1);
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularBasisA:
        case hkpGenericConstraintDataScheme::e_setAngularBasisB:
        case hkpGenericConstraintDataScheme::e_setAngularBasisABodyFrame:
        case hkpGenericConstraintDataScheme::e_setAngularBasisBBodyFrame:
            break;
        case hkpGenericConstraintDataScheme::e_constrainToAngularDof:
            ++command;
            info.add(48, 1, 1);
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_constrainAllAngularDof:
            info.add(48, 1, 1);
            info.add(48, 1, 1);
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_setPivotA:
        case hkpGenericConstraintDataScheme::e_setPivotB:
            break;
        case hkpGenericConstraintDataScheme::e_setLinearLimit:
            ++command;
            info.add(64, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularLimit:
            ++command;
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_setConeLimit:
            ++command;
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_setTwistLimit:
            ++command;
            ++command;
            info.add(48, 1, 1);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularMotor:
            ++command;
            info.add(64, 1, 3);
            break;
        case hkpGenericConstraintDataScheme::e_setLinearMotor:
            ++command;
            info.add(80, 1, 3);
            break;
        case hkpGenericConstraintDataScheme::e_setAngularFriction:
            ++command;
            info.add(48, 1, 2);
            break;
        case hkpGenericConstraintDataScheme::e_setLinearFriction:
            ++command;
            info.add(64, 1, 2);
            break;
        case hkpGenericConstraintDataScheme::e_setStrength:
        case hkpGenericConstraintDataScheme::e_restoreStrength:
            break;
        case hkpGenericConstraintDataScheme::e_addConstraintModifierCallback:
            ++command;
            break;
        case hkpGenericConstraintDataScheme::e_end:
            return;
        default:
#line 504
            HK_ASSERT2(0x1b6cd4a1, 0, "generic constraint: unknown opcode");
        }
        ++command;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpConstraintConstructionKit::begin(class hkpGenericConstraintData *);
// public: int hkpConstraintConstructionKit::setLinearDofA(class hkVector4const &, int);
// public: int hkpConstraintConstructionKit::setLinearDofB(class hkVector4const &, int);
// public: int hkpConstraintConstructionKit::setLinearDofWorld(class hkVector4const &, int);
// public: void hkpConstraintConstructionKit::constrainLinearDof(int);
// public: void hkpConstraintConstructionKit::constrainAllLinearDof(void);
// public: int hkpConstraintConstructionKit::setAngularBasisA(class hkMatrix3const &);
// public: int hkpConstraintConstructionKit::setAngularBasisB(class hkMatrix3const &);
// public: void hkpConstraintConstructionKit::setAngularBasisABodyFrame(void);
// public: void hkpConstraintConstructionKit::setAngularBasisBBodyFrame(void);
// public: void hkpConstraintConstructionKit::constrainToAngularDof(int);
// public: void hkpConstraintConstructionKit::constrainAllAngularDof(void);
// public: int hkpConstraintConstructionKit::setPivotA(class hkVector4const &);
// public: int hkpConstraintConstructionKit::setPivotB(class hkVector4const &);
// public: int hkpConstraintConstructionKit::setPivotsHelper(class hkpRigidBody *, class hkpRigidBody *, class hkVector4const &);
// public: int hkpConstraintConstructionKit::setLinearLimit(int, float, float);
// public: int hkpConstraintConstructionKit::setAngularLimit(int, float, float);
// public: int hkpConstraintConstructionKit::setConeLimit(int, float);
// public: int hkpConstraintConstructionKit::setTwistLimit(int, int, float, float);
// public: int hkpConstraintConstructionKit::setAngularMotor(int, class hkpConstraintMotor *);
// public: int hkpConstraintConstructionKit::setLinearMotor(int, class hkpConstraintMotor *);
// public: int hkpConstraintConstructionKit::setAngularFriction(int, float);
// public: int hkpConstraintConstructionKit::setLinearFriction(int, float);
// public: int hkpConstraintConstructionKit::setStrength(float);
// public: void hkpConstraintConstructionKit::restoreStrength(void);
// public: void hkpConstraintConstructionKit::addConstraintModifierCallback(class hkpConstraintModifier *, int);
// public: void hkpConstraintConstructionKit::end(void);
// public: static void hkpConstraintConstructionKit::computeConstraintInfo(class hkArray<int, struct hkContainerHeapAllocator> const &, struct hkpConstraintInfo &);
// public: void hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::pushBack(class hkpConstraintModifier *const &);
// public: int const * hkArrayBase<int>::begin(void) const;
// public: int const * hkArrayBase<int>::end(void) const;
// public: void hkArrayBase<class hkpConstraintModifier *>::_pushBack(class hkMemoryAllocator &, class hkpConstraintModifier *const &);
// public: static void hkArrayUtil::constructWithCopy<class hkpConstraintModifier *>(class hkpConstraintModifier **, int, class hkpConstraintModifier *const &, struct hkTraitBool<1>);

//public: void hkpConstraintConstructionKit::begin(class hkpGenericConstraintData *)
//{
//    mangled_ppc("?begin@hkpConstraintConstructionKit@@QAAXPAVhkpGenericConstraintData@@@Z");
//};

//public: int hkpConstraintConstructionKit::setLinearDofA(class hkVector4const &, int)
//{
//    mangled_ppc("?setLinearDofA@hkpConstraintConstructionKit@@QAAHABVhkVector4@@H@Z");
//};

//public: int hkpConstraintConstructionKit::setLinearDofB(class hkVector4const &, int)
//{
//    mangled_ppc("?setLinearDofB@hkpConstraintConstructionKit@@QAAHABVhkVector4@@H@Z");
//};

//public: int hkpConstraintConstructionKit::setLinearDofWorld(class hkVector4const &, int)
//{
//    mangled_ppc("?setLinearDofWorld@hkpConstraintConstructionKit@@QAAHABVhkVector4@@H@Z");
//};

//public: void hkpConstraintConstructionKit::constrainLinearDof(int)
//{
//    mangled_ppc("?constrainLinearDof@hkpConstraintConstructionKit@@QAAXH@Z");
//};

//public: void hkpConstraintConstructionKit::constrainAllLinearDof(void)
//{
//    mangled_ppc("?constrainAllLinearDof@hkpConstraintConstructionKit@@QAAXXZ");
//};

//public: int hkpConstraintConstructionKit::setAngularBasisA(class hkMatrix3const &)
//{
//    mangled_ppc("?setAngularBasisA@hkpConstraintConstructionKit@@QAAHABVhkMatrix3@@@Z");
//};

//public: int hkpConstraintConstructionKit::setAngularBasisB(class hkMatrix3const &)
//{
//    mangled_ppc("?setAngularBasisB@hkpConstraintConstructionKit@@QAAHABVhkMatrix3@@@Z");
//};

//public: void hkpConstraintConstructionKit::setAngularBasisABodyFrame(void)
//{
//    mangled_ppc("?setAngularBasisABodyFrame@hkpConstraintConstructionKit@@QAAXXZ");
//};

//public: void hkpConstraintConstructionKit::setAngularBasisBBodyFrame(void)
//{
//    mangled_ppc("?setAngularBasisBBodyFrame@hkpConstraintConstructionKit@@QAAXXZ");
//};

//public: void hkpConstraintConstructionKit::constrainToAngularDof(int)
//{
//    mangled_ppc("?constrainToAngularDof@hkpConstraintConstructionKit@@QAAXH@Z");
//};

//public: void hkpConstraintConstructionKit::constrainAllAngularDof(void)
//{
//    mangled_ppc("?constrainAllAngularDof@hkpConstraintConstructionKit@@QAAXXZ");
//};

//public: int hkpConstraintConstructionKit::setPivotA(class hkVector4const &)
//{
//    mangled_ppc("?setPivotA@hkpConstraintConstructionKit@@QAAHABVhkVector4@@@Z");
//};

//public: int hkpConstraintConstructionKit::setPivotB(class hkVector4const &)
//{
//    mangled_ppc("?setPivotB@hkpConstraintConstructionKit@@QAAHABVhkVector4@@@Z");
//};

//public: int hkpConstraintConstructionKit::setPivotsHelper(class hkpRigidBody *, class hkpRigidBody *, class hkVector4const &)
//{
//    mangled_ppc("?setPivotsHelper@hkpConstraintConstructionKit@@QAAHPAVhkpRigidBody@@0ABVhkVector4@@@Z");
//};

//public: int hkpConstraintConstructionKit::setLinearLimit(int, float, float)
//{
//    mangled_ppc("?setLinearLimit@hkpConstraintConstructionKit@@QAAHHMM@Z");
//};

//public: int hkpConstraintConstructionKit::setAngularLimit(int, float, float)
//{
//    mangled_ppc("?setAngularLimit@hkpConstraintConstructionKit@@QAAHHMM@Z");
//};

//public: int hkpConstraintConstructionKit::setConeLimit(int, float)
//{
//    mangled_ppc("?setConeLimit@hkpConstraintConstructionKit@@QAAHHM@Z");
//};

//public: int hkpConstraintConstructionKit::setTwistLimit(int, int, float, float)
//{
//    mangled_ppc("?setTwistLimit@hkpConstraintConstructionKit@@QAAHHHMM@Z");
//};

//public: int hkpConstraintConstructionKit::setAngularMotor(int, class hkpConstraintMotor *)
//{
//    mangled_ppc("?setAngularMotor@hkpConstraintConstructionKit@@QAAHHPAVhkpConstraintMotor@@@Z");
//};

//public: int hkpConstraintConstructionKit::setLinearMotor(int, class hkpConstraintMotor *)
//{
//    mangled_ppc("?setLinearMotor@hkpConstraintConstructionKit@@QAAHHPAVhkpConstraintMotor@@@Z");
//};

//public: int hkpConstraintConstructionKit::setAngularFriction(int, float)
//{
//    mangled_ppc("?setAngularFriction@hkpConstraintConstructionKit@@QAAHHM@Z");
//};

//public: int hkpConstraintConstructionKit::setLinearFriction(int, float)
//{
//    mangled_ppc("?setLinearFriction@hkpConstraintConstructionKit@@QAAHHM@Z");
//};

//public: int hkpConstraintConstructionKit::setStrength(float)
//{
//    mangled_ppc("?setStrength@hkpConstraintConstructionKit@@QAAHM@Z");
//};

//public: void hkpConstraintConstructionKit::restoreStrength(void)
//{
//    mangled_ppc("?restoreStrength@hkpConstraintConstructionKit@@QAAXXZ");
//};

//public: void hkpConstraintConstructionKit::addConstraintModifierCallback(class hkpConstraintModifier *, int)
//{
//    mangled_ppc("?addConstraintModifierCallback@hkpConstraintConstructionKit@@QAAXPAVhkpConstraintModifier@@H@Z");
//};

//public: void hkpConstraintConstructionKit::end(void)
//{
//    mangled_ppc("?end@hkpConstraintConstructionKit@@QAAXXZ");
//};

//public: static void hkpConstraintConstructionKit::computeConstraintInfo(class hkArray<int, struct hkContainerHeapAllocator> const &, struct hkpConstraintInfo &)
//{
//    mangled_ppc("?computeConstraintInfo@hkpConstraintConstructionKit@@SAXABV?$hkArray@HUhkContainerHeapAllocator@@@@AAUhkpConstraintInfo@@@Z");
//};

//public: void hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::pushBack(class hkpConstraintModifier *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAVhkpConstraintModifier@@UhkContainerHeapAllocator@@@@QAAXABQAVhkpConstraintModifier@@@Z");
//};

//public: int const * hkArrayBase<int>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@H@@QBAPBHXZ");
//};

//public: int const * hkArrayBase<int>::end(void) const
//{
//    mangled_ppc("?end@?$hkArrayBase@H@@QBAPBHXZ");
//};

//public: void hkArrayBase<class hkpConstraintModifier *>::_pushBack(class hkMemoryAllocator &, class hkpConstraintModifier *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAVhkpConstraintModifier@@@@QAAXAAVhkMemoryAllocator@@ABQAVhkpConstraintModifier@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<class hkpConstraintModifier *>(class hkpConstraintModifier **, int, class hkpConstraintModifier *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAVhkpConstraintModifier@@@hkArrayUtil@@SAXPAPAVhkpConstraintModifier@@HABQAV1@U?$hkTraitBool@$00@@@Z");
//};

