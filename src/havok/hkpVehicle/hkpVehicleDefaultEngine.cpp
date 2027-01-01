/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleDefaultEngine.h"

#include "havok\hkbase\hkError.h"
#define __FILE_HAVOK__ ".\\Engine\\Default\\hkpVehicleDefaultEngine.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleEngine::hkpVehicleEngine()
{
}

hkpVehicleDefaultEngine::hkpVehicleDefaultEngine()
{
    m_minRPM = 1000.f;
    m_optRPM = 4000.f;
    m_maxRPM = 6000.f;
    m_maxTorque = 800.f;
    m_torqueFactorAtMinRPM = 1.f;
    m_torqueFactorAtMaxRPM = 1.f;
    m_resistanceFactorAtMinRPM = 0.f;
    m_resistanceFactorAtOptRPM = 0.f;
    m_resistanceFactorAtMaxRPM = 0.f;
    m_clutchSlipRPM = 2000.f;
}

void hkpVehicleDefaultEngine::calcEngineInfo(float deltaTime, hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInput::FilteredDriverInputOutput const & filteredInput,
    hkpVehicleTransmission::TransmissionOutput const & transmissionInfo, EngineOutput & engineInfo)
{
#line 36
    HK_ASSERT2(0x4e9c6766, transmissionInfo.m_transmissionRPM >= 0.f, "The RPM passed to hkpVehicleDefaultEngine::calcEngineInfo from the transmission is negative.");

    engineInfo.m_rpm = transmissionInfo.m_transmissionRPM;
    float accelerator = filteredInput.m_acceleratorPedalInput;
    float torque;
    float resistance;
    if (engineInfo.m_rpm < m_minRPM)
    {
        float maxClutchSlipRPM = m_clutchSlipRPM;
        float clutchSlipRPM = accelerator * maxClutchSlipRPM;
        float halfIdleRPM = 0.5f * m_minRPM;
        if (engineInfo.m_rpm < halfIdleRPM)
        {
            engineInfo.m_rpm = m_minRPM + clutchSlipRPM;
        }
        else
        {
            engineInfo.m_rpm = m_minRPM + clutchSlipRPM * (engineInfo.m_rpm - halfIdleRPM) / (m_minRPM - halfIdleRPM);
        }
    }

    {
        float deltaRPM = engineInfo.m_rpm - m_optRPM;
        if (deltaRPM < 0.f)
        {
            float invRPMRange = 1.f / (m_minRPM - m_optRPM);
            float resistanceCurve = (m_resistanceFactorAtMinRPM - m_resistanceFactorAtOptRPM) * invRPMRange;
            float torqueFactor = (m_torqueFactorAtMinRPM - 1.f) * invRPMRange * invRPMRange;
            resistance = m_maxTorque * (deltaRPM * resistanceCurve + m_resistanceFactorAtOptRPM);
            torque = m_maxTorque * (deltaRPM * deltaRPM * torqueFactor + 1.f);

            float inputRPM = transmissionInfo.m_transmissionRPM;
            if (inputRPM < m_minRPM)
            {
                resistance *= inputRPM / m_minRPM;
            }
        }
        else if (engineInfo.m_rpm < m_maxRPM)
        {
            float invRPMRange = 1.f / (m_maxRPM - m_optRPM);
            float resistanceCurve = (m_resistanceFactorAtMaxRPM - m_resistanceFactorAtOptRPM) * invRPMRange;
            float torqueCurve = (m_torqueFactorAtMaxRPM - 1.f) * invRPMRange * invRPMRange;
            resistance = m_maxTorque * (deltaRPM * resistanceCurve + m_resistanceFactorAtOptRPM);
            torque = m_maxTorque * (deltaRPM * deltaRPM * torqueCurve + 1.f);
        }
        else
        {
            engineInfo.m_rpm = m_maxRPM;
            torque = 0.f;
            resistance = m_resistanceFactorAtMaxRPM * m_maxTorque;
        }
    }
    engineInfo.m_torque = torque * accelerator - resistance;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpVehicleDefaultEngine::hkpVehicleDefaultEngine(void);
// public: virtual void hkpVehicleDefaultEngine::calcEngineInfo(float, class hkpVehicleInstance const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput const &, struct hkpVehicleTransmission::TransmissionOutput const &, struct hkpVehicleEngine::EngineOutput &);
// protected: hkpVehicleEngine::hkpVehicleEngine(void);

//public: hkpVehicleDefaultEngine::hkpVehicleDefaultEngine(void)
//{
//    mangled_ppc("??0hkpVehicleDefaultEngine@@QAA@XZ");
//};

//public: virtual void hkpVehicleDefaultEngine::calcEngineInfo(float, class hkpVehicleInstance const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput const &, struct hkpVehicleTransmission::TransmissionOutput const &, struct hkpVehicleEngine::EngineOutput &)
//{
//    mangled_ppc("?calcEngineInfo@hkpVehicleDefaultEngine@@UAAXMPBVhkpVehicleInstance@@ABUFilteredDriverInputOutput@hkpVehicleDriverInput@@ABUTransmissionOutput@hkpVehicleTransmission@@AAUEngineOutput@hkpVehicleEngine@@@Z");
//};

//protected: hkpVehicleEngine::hkpVehicleEngine(void)
//{
//    mangled_ppc("??0hkpVehicleEngine@@IAA@XZ");
//};

