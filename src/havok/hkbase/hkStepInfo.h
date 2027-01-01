#pragma once

#include "havok/hkbase/hkMemoryRouter.h"

__declspec(align(16))
class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};
