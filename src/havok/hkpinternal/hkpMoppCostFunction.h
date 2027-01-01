#pragma once
#ifndef __HKPMOPPCOSTFUNCTION_H__
#define __HKPMOPPCOSTFUNCTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

enum hkpMoppMeshType
{
    HK_MOPP_MESH_TYPE_DEFAULT = 0
};

class hkpMoppCostFunction : public hkReferencedObject
{
public:
    struct hkpMoppSplitCostParams
    {
        hkpMoppSplitCostParams(hkpMoppMeshType meshType = HK_MOPP_MESH_TYPE_DEFAULT);

        float m_weightPrimitiveSplits;
        float m_weightPlaneDistance;
        float m_weightNumUnbalanced;
        float m_weightUnbalancedPlane;
        float m_weightPrimitiveIdSpread;
        float m_relativeSplitCost;
    };

    hkpMoppCostFunction(hkpMoppSplitCostParams const & params);
    virtual ~hkpMoppCostFunction();
    static void operator delete(void * p);
    void updateParams(hkpMoppSplitCostParams const & params);

protected:
    hkpMoppSplitCostParams m_params;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCOSTFUNCTION_H__

