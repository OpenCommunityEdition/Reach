#pragma once

#include "havok/hkbase/hkMemoryRouter.h"

__declspec(align(16))
class hkStepInfo
{
public:
    hkStepInfo();
    hkStepInfo(float startTime, float endTime)
    {
        set(startTime, endTime);
    }
    void set(float startTime, float endTime)
    {
        m_startTime = startTime;
        m_endTime = endTime;
        m_deltaTime = endTime - startTime;
        m_invDeltaTime = (m_deltaTime == 0.0f) ? 0.0f : (1.0f / m_deltaTime);
    }

    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};
