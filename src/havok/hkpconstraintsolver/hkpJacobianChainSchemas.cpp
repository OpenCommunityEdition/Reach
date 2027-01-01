/* ---------- headers */

#include "havok\hkpconstraintsolver\hkpJacobianChainSchemas.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" hkp1Lin2AngJacobian * hkJacobianStiffSpringChainSchema_getJacobians(hkpJacobianSchema * schema)
{
    return hkpJacobianStiffSpringChainSchema::getJacobians(schema);
}

extern "C" hkp1Lin2AngJacobian * hkJacobianBallSocketChainSchema_getJacobians(hkpJacobianSchema * schema)
{
    return hkpJacobianBallSocketChainSchema::getJacobians(schema);
}

extern "C" hkp1Lin2AngJacobian * hkJacobianPoweredChainSchema_getLinearJacobians(hkpJacobianSchema * schema)
{
    return hkpJacobianPoweredChainSchema::getLinearJacobians(schema);
}

extern "C" hkp2AngJacobian * hkJacobianPoweredChainSchema_getAngularJacobians(hkpJacobianSchema * schema, int numConstraints)
{
    return hkpJacobianPoweredChainSchema::getAngularJacobians(schema, numConstraints);
}

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobianStiffSpringChainSchema.h"
hkp1Lin2AngJacobian * hkpJacobianStiffSpringChainSchema::getJacobians(hkpJacobianSchema * schema)
{
#line 39
    HK_ASSERT2(0xad7bc98f, 0 == (hkUlong(reinterpret_cast<hkpJacobianStiffSpringChainSchema*>(schema)+1) & 0xf), "Stiff-spring schema base block size not a multiple of 16.");
    return reinterpret_cast<hkp1Lin2AngJacobian *>(reinterpret_cast<hkpJacobianStiffSpringChainSchema *>(schema) + 1);
}
#undef __FILE_HAVOK__

#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Physics/ConstraintSolver/Jacobian/hkpJacobianBallSocketChainSchema.h"
hkp1Lin2AngJacobian * hkpJacobianBallSocketChainSchema::getJacobians(hkpJacobianSchema * schema)
{
#line 39
    HK_ASSERT2(0xad7bc98d, 0 == (hkUlong(reinterpret_cast<hkpJacobianBallSocketChainSchema*>(schema)+1) & 0xf), "Ball-socket schema base block size not a multiple of 16.");
    return reinterpret_cast<hkp1Lin2AngJacobian *>(reinterpret_cast<hkpJacobianBallSocketChainSchema *>(schema) + 1);
}
#undef __FILE_HAVOK__

/* ---------- private code */

/* ---------- reverse engineering */

// hkJacobianStiffSpringChainSchema_getJacobians;
// hkJacobianBallSocketChainSchema_getJacobians;
// hkJacobianPoweredChainSchema_getLinearJacobians;
// hkJacobianPoweredChainSchema_getAngularJacobians;
// public: static class hkp1Lin2AngJacobian * hkpJacobianStiffSpringChainSchema::getJacobians(class hkpJacobianSchema *);
// public: static class hkp1Lin2AngJacobian * hkpJacobianBallSocketChainSchema::getJacobians(class hkpJacobianSchema *);

//hkJacobianStiffSpringChainSchema_getJacobians
//{
//    mangled_ppc("hkJacobianStiffSpringChainSchema_getJacobians");
//};

//hkJacobianBallSocketChainSchema_getJacobians
//{
//    mangled_ppc("hkJacobianBallSocketChainSchema_getJacobians");
//};

//hkJacobianPoweredChainSchema_getLinearJacobians
//{
//    mangled_ppc("hkJacobianPoweredChainSchema_getLinearJacobians");
//};

//hkJacobianPoweredChainSchema_getAngularJacobians
//{
//    mangled_ppc("hkJacobianPoweredChainSchema_getAngularJacobians");
//};

//public: static class hkp1Lin2AngJacobian * hkpJacobianStiffSpringChainSchema::getJacobians(class hkpJacobianSchema *)
//{
//    mangled_ppc("?getJacobians@hkpJacobianStiffSpringChainSchema@@SAPAVhkp1Lin2AngJacobian@@PAVhkpJacobianSchema@@@Z");
//};

//public: static class hkp1Lin2AngJacobian * hkpJacobianBallSocketChainSchema::getJacobians(class hkpJacobianSchema *)
//{
//    mangled_ppc("?getJacobians@hkpJacobianBallSocketChainSchema@@SAPAVhkp1Lin2AngJacobian@@PAVhkpJacobianSchema@@@Z");
//};

