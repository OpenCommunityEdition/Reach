/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpVehicle\hkpVehicleDefaultAnalogDriverInput.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleDefaultAnalogDriverInput::hkpVehicleDefaultAnalogDriverInput()
{
    m_slopeChangePointX = 0.0f;
    m_initialSlope = 0.0f;
    m_deadZone = 0.0f;
    m_autoReverse = false;
}

hkpVehicleDriverInputStatus * hkpVehicleDriverInputAnalogStatus::clone() const
{
    hkpVehicleDriverInputAnalogStatus * copy = new hkpVehicleDriverInputAnalogStatus();
    *copy = *this;
    return copy;
}

float hkpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float deltaTime,
    hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInputAnalogStatus const * status,
    FilteredDriverInputOutput & output) const
{
    hkBool isReversing = vehicle->m_isReversing;
    float posY = (isReversing && m_autoReverse) ? -status->m_positionY : status->m_positionY;
    if (!m_autoReverse && isReversing)
    {
        return 1.0f;
    }
    if (posY > 0.0f)
    {
        return 0.0f;
    }
    {
        float accel = -1.0f * posY;
        return accel;
    }
}

float hkpVehicleDefaultAnalogDriverInput::calcBrakeInput(float deltaTime,
    hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInputAnalogStatus const * status,
    FilteredDriverInputOutput & output) const
{
    hkBool isReversing = vehicle->m_isReversing;
    float posY = (isReversing && m_autoReverse) ? -status->m_positionY : status->m_positionY;
    if (posY < 0.0f)
    {
        return 0.0f;
    }
    {
        float brake = posY;
        return brake;
    }
}

float hkpVehicleDefaultAnalogDriverInput::calcSteeringInput(float deltaTime,
    hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInputAnalogStatus const * status,
    FilteredDriverInputOutput & output) const
{
    float posX = status->m_positionX;
    float absX = hkMath::fabs(posX);
    if (absX < m_deadZone)
    {
        return 0.0f;
    }
    float sign = (posX > 0.0f) ? 1.0f : -1.0f;
    if (absX < m_slopeChangePointX)
    {
        float magnitude = (absX - m_deadZone) * m_initialSlope;
        {
            float steer = sign * magnitude;
            return steer;
        }
    }
    {
        float yAtSlopeChange = (m_slopeChangePointX - m_deadZone) * m_initialSlope;
        float secondSlope = (1.0f - yAtSlopeChange) / ((1.0f - m_deadZone) - (m_slopeChangePointX - m_deadZone));
        {
            float magnitude = yAtSlopeChange + secondSlope * (absX - m_slopeChangePointX);
            {
                float steer = sign * magnitude;
                return steer;
            }
        }
    }
}

hkBool hkpVehicleDefaultAnalogDriverInput::calcTryingToReverse(float deltaTime,
    hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInputAnalogStatus const * status,
    FilteredDriverInputOutput & output)
{
    if (!m_autoReverse)
    {
        return status->m_reverseButtonPressed;
    }

    hkVector4 v;
    // Copy the 128-bit vector quad directly while keeping hkVector4::m_quad as float[4].
    *reinterpret_cast<__vector4 *>(&v) = *reinterpret_cast<__vector4 const *>(&vehicle->getChassis()->getLinearVelocity());
    float speed = v.length3();

    hkBool reversing = vehicle->m_isReversing;
    hkBool isSlow(speed < (5.0f / 3.6f));
    hkBool brakeOn(status->m_positionY > 0.1f);

    if (brakeOn && (speed > 1.1920928955078125e-07f))
    {
        hkVector4 fwd;
        *reinterpret_cast<__vector4 *>(&fwd) = *reinterpret_cast<__vector4 const *>(&vehicle->m_data->m_chassisOrientation.getColumn(1));
        hkTransform chassisTransform(vehicle->getChassis()->getTransform());
        hkVector4 worldForward;
        worldForward._setRotatedDir(chassisTransform.getRotation(), fwd);
        v.normalize3();
        worldForward.normalize3();
        float val = v.dot3(worldForward);
        if (val < 1.1920928955078125e-07f)
        {
            return true;
        }
    }

    if (reversing)
    {
        if (isSlow)
        {
            return brakeOn;
        }
        else
        {
            return true;
        }
    }

    if (isSlow && brakeOn)
    {
        return true;
    }

    return false;
}

void hkpVehicleDefaultAnalogDriverInput::calcDriverInput(float deltaTime,
    hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInputStatus const * status,
    FilteredDriverInputOutput & output)
{
    hkpVehicleDriverInputAnalogStatus const * analogStatus = static_cast<hkpVehicleDriverInputAnalogStatus const *>(status);
    output.m_acceleratorPedalInput = calcAcceleratorInput(deltaTime, vehicle, analogStatus, output);
    output.m_brakePedalInput = calcBrakeInput(deltaTime, vehicle, analogStatus, output);
    output.m_steeringWheelInput = calcSteeringInput(deltaTime, vehicle, analogStatus, output);
    output.m_handbrakeOn = analogStatus->m_handbrakeButtonPressed;
    *reinterpret_cast<hkBool *>(&output.m_tryingToReverse) = calcTryingToReverse(deltaTime, vehicle, analogStatus, output);
}

hkpVehicleDriverInputAnalogStatus::hkpVehicleDriverInputAnalogStatus()
{
}

void * hkpVehicleDriverInputStatus::operator new(unsigned int nbytes)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
    hkpVehicleDriverInputStatus * obj = static_cast<hkpVehicleDriverInputStatus *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
    obj->m_memSizeAndFlags = static_cast<hkUint16>(nbytes);
    return obj;
}

hkpVehicleDriverInputStatus::hkpVehicleDriverInputStatus()
{
}

hkpVehicleDriverInput::hkpVehicleDriverInput()
{
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpVehicleDefaultAnalogDriverInput::hkpVehicleDefaultAnalogDriverInput(void);
// public: virtual class hkpVehicleDriverInputStatus * hkpVehicleDriverInputAnalogStatus::clone(void) const;
// public: virtual float hkpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &) const;
// public: virtual float hkpVehicleDefaultAnalogDriverInput::calcBrakeInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &) const;
// public: virtual float hkpVehicleDefaultAnalogDriverInput::calcSteeringInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &) const;
// public: virtual class hkBool hkpVehicleDefaultAnalogDriverInput::calcTryingToReverse(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &);
// public: virtual void hkpVehicleDefaultAnalogDriverInput::calcDriverInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &);
// public: hkpVehicleDriverInputAnalogStatus::hkpVehicleDriverInputAnalogStatus(void);
// public: class hkpVehicleDriverInputAnalogStatus & hkpVehicleDriverInputAnalogStatus::operator=(class hkpVehicleDriverInputAnalogStatus const &);
// public: class hkpVehicleDriverInputStatus & hkpVehicleDriverInputStatus::operator=(class hkpVehicleDriverInputStatus const &);
// public: static void * hkpVehicleDriverInputStatus::operator new(unsigned int);
// public: hkpVehicleDriverInputStatus::hkpVehicleDriverInputStatus(void);
// public: hkpVehicleDriverInput::hkpVehicleDriverInput(void);

//public: hkpVehicleDefaultAnalogDriverInput::hkpVehicleDefaultAnalogDriverInput(void)
//{
//    mangled_ppc("??0hkpVehicleDefaultAnalogDriverInput@@QAA@XZ");
//};

//public: virtual class hkpVehicleDriverInputStatus * hkpVehicleDriverInputAnalogStatus::clone(void) const
//{
//    mangled_ppc("?clone@hkpVehicleDriverInputAnalogStatus@@UBAPAVhkpVehicleDriverInputStatus@@XZ");
//};

//public: virtual float hkpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &) const
//{
//    mangled_ppc("?calcAcceleratorInput@hkpVehicleDefaultAnalogDriverInput@@UBAMMPBVhkpVehicleInstance@@PBVhkpVehicleDriverInputAnalogStatus@@AAUFilteredDriverInputOutput@hkpVehicleDriverInput@@@Z");
//};

//public: virtual float hkpVehicleDefaultAnalogDriverInput::calcBrakeInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &) const
//{
//    mangled_ppc("?calcBrakeInput@hkpVehicleDefaultAnalogDriverInput@@UBAMMPBVhkpVehicleInstance@@PBVhkpVehicleDriverInputAnalogStatus@@AAUFilteredDriverInputOutput@hkpVehicleDriverInput@@@Z");
//};

//public: virtual float hkpVehicleDefaultAnalogDriverInput::calcSteeringInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &) const
//{
//    mangled_ppc("?calcSteeringInput@hkpVehicleDefaultAnalogDriverInput@@UBAMMPBVhkpVehicleInstance@@PBVhkpVehicleDriverInputAnalogStatus@@AAUFilteredDriverInputOutput@hkpVehicleDriverInput@@@Z");
//};

//public: virtual class hkBool hkpVehicleDefaultAnalogDriverInput::calcTryingToReverse(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputAnalogStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &)
//{
//    mangled_ppc("?calcTryingToReverse@hkpVehicleDefaultAnalogDriverInput@@UAA?AVhkBool@@MPBVhkpVehicleInstance@@PBVhkpVehicleDriverInputAnalogStatus@@AAUFilteredDriverInputOutput@hkpVehicleDriverInput@@@Z");
//};

//public: virtual void hkpVehicleDefaultAnalogDriverInput::calcDriverInput(float, class hkpVehicleInstance const *, class hkpVehicleDriverInputStatus const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput &)
//{
//    mangled_ppc("?calcDriverInput@hkpVehicleDefaultAnalogDriverInput@@UAAXMPBVhkpVehicleInstance@@PBVhkpVehicleDriverInputStatus@@AAUFilteredDriverInputOutput@hkpVehicleDriverInput@@@Z");
//};

//public: hkpVehicleDriverInputAnalogStatus::hkpVehicleDriverInputAnalogStatus(void)
//{
//    mangled_ppc("??0hkpVehicleDriverInputAnalogStatus@@QAA@XZ");
//};

//public: class hkpVehicleDriverInputAnalogStatus & hkpVehicleDriverInputAnalogStatus::operator=(class hkpVehicleDriverInputAnalogStatus const &)
//{
//    mangled_ppc("??4hkpVehicleDriverInputAnalogStatus@@QAAAAV0@ABV0@@Z");
//};

//public: class hkpVehicleDriverInputStatus & hkpVehicleDriverInputStatus::operator=(class hkpVehicleDriverInputStatus const &)
//{
//    mangled_ppc("??4hkpVehicleDriverInputStatus@@QAAAAV0@ABV0@@Z");
//};

//public: static void * hkpVehicleDriverInputStatus::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpVehicleDriverInputStatus@@SAPAXI@Z");
//};

//public: hkpVehicleDriverInputStatus::hkpVehicleDriverInputStatus(void)
//{
//    mangled_ppc("??0hkpVehicleDriverInputStatus@@QAA@XZ");
//};

//public: hkpVehicleDriverInput::hkpVehicleDriverInput(void)
//{
//    mangled_ppc("??0hkpVehicleDriverInput@@QAA@XZ");
//};
