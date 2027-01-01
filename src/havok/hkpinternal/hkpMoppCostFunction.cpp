/* ---------- headers */

#include "havok/hkpinternal/hkpMoppCostFunction.h"

/* ---------- public code */

hkpMoppCostFunction::hkpMoppSplitCostParams::hkpMoppSplitCostParams(hkpMoppMeshType meshType)
{
    m_weightPrimitiveSplits = 1.0f;
    m_weightPlaneDistance = 1.0f;
    m_weightNumUnbalanced = 1.0f;
    m_weightUnbalancedPlane = 1.0f;
    m_weightPrimitiveIdSpread = 1.0f;
    m_relativeSplitCost = 0.5f;
}

void hkpMoppCostFunction::updateParams(hkpMoppSplitCostParams const & params)
{
    m_params = params;
}

hkpMoppCostFunction::hkpMoppCostFunction(hkpMoppSplitCostParams const & params)
{
    updateParams(params);
}
