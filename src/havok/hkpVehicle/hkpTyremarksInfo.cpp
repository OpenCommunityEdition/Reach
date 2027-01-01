/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok/hkpVehicle/hkpTyremarksInfo.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkbase/hkStatisticsCollector.h"

/* ---------- public code */

hkpTyremarksWheel::hkpTyremarksWheel()
{
    m_numPoints = 0;
    m_currentPosition = 0;
    m_tyremarkPoints.clear();
}

void hkpTyremarksWheel::setNumPoints(int num_points)
{
    if (num_points <= 0 && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
        0x6203f15d, "num_points > 0", ".\\TyreMarks\\hkpTyremarksInfo.cpp", 24))
    {
        __debugbreak();
    }
    m_numPoints = num_points;
    m_currentPosition = 0;
    for (int i = 0; i < m_numPoints; ++i)
    {
        hkpTyremarkPoint point;
        m_tyremarkPoints.pushBack(point);
    }
}

hkpTyremarkPoint::hkpTyremarkPoint()
{
    m_pointLeft.setZero4();
    m_pointRight.setZero4();
}

void hkpTyremarksInfo::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    for (int i = 0; i < m_tyremarksWheel.getSize(); ++i)
    {
        hkpTyremarksWheel const * wheel = m_tyremarksWheel[i];
        collector->addArray("Points", wheel->m_tyremarkPoints);
    }
}

hkpTyremarkPoint const & hkpTyremarksWheel::getTyremarkPoint(int index) const
{
    int position = (m_currentPosition + index) % m_numPoints;
    return m_tyremarkPoints[position];
}

float hkpTyremarkPoint::getTyremarkStrength() const
{
    return m_pointRight(3);
}

void hkpTyremarksWheel::addTyremarkPoint(hkpTyremarkPoint & point)
{
    int last = (m_currentPosition + m_numPoints - 1) % m_numPoints;
    float strength = m_tyremarkPoints[last].getTyremarkStrength();
    if (point.getTyremarkStrength() == 0.0f && strength == 0.0f)
        return;
    m_tyremarkPoints[m_currentPosition] = point;
    m_currentPosition = (m_currentPosition + 1) % m_numPoints;
}

hkpTyremarksInfo::hkpTyremarksInfo(hkpVehicleData const & data, int numPoints)
{
    m_minTyremarkEnergy = 0.0f;
    m_maxTyremarkEnergy = 0.0f;
    m_tyremarksWheel.setSize(data.m_numWheels);
    for (int i = 0; i < m_tyremarksWheel.getSize(); ++i)
    {
        hkpTyremarksWheel * wheel = new hkpTyremarksWheel;
        wheel->setNumPoints(numPoints);
        m_tyremarksWheel[i] = wheel;
    }
}

hkpTyremarksInfo::~hkpTyremarksInfo()
{
    for (int i = 0; i < m_tyremarksWheel.getSize(); ++i)
        m_tyremarksWheel[i]->removeReference();
}

void hkpTyremarksInfo::updateTyremarksInfo(float deltaTime, hkpVehicleInstance const * vehicle)
{
    hkTransform const & chassisTransform = vehicle->getChassis()->getTransform();
    hkVector4 displacement;
    displacement.setMul4(deltaTime, vehicle->getChassis()->getLinearVelocity());
    hkVector4 const & chassisRight = vehicle->m_data->m_chassisOrientation.getColumn(2);
    hkVector4 rightWs;
    rightWs.setRotatedDir(chassisTransform.getRotation(), chassisRight);
    int i;
    for (i = 0; i < vehicle->m_data->m_numWheels; ++i)
    {
        hkpVehicleInstance::WheelInfo const & info = vehicle->m_wheelsInfo[i];
        float markEnergy = info.m_skidEnergyDensity;
        markEnergy -= m_minTyremarkEnergy;
        if (markEnergy > 0.0f)
        {
            markEnergy *= 255.0f / (m_maxTyremarkEnergy - m_minTyremarkEnergy);
            if (markEnergy > 255.0f)
                markEnergy = 255.0f;
        }
        else
        {
            markEnergy = 0.0f;
        }

        float stripWidth = vehicle->m_data->m_wheelParams[i].m_width;
        hkVector4 const & positionWs = info.m_contactPoint.getPosition();
        hkVector4 const & normalWs = info.m_contactPoint.getNormal();
        hkVector4 offsetWs;
        offsetWs.setMul4(0.05f, normalWs);
        hkVector4 elevatedPoint;
        elevatedPoint.setAdd4(positionWs, offsetWs);
        hkVector4 leftVector;
        leftVector.setMul4(-0.5f * stripWidth, rightWs);
        hkVector4 leftPoint;
        leftPoint.setAdd4(elevatedPoint, leftVector);
        hkVector4 rightOffset;
        rightOffset.setMul4(0.5f * stripWidth, rightWs);
        hkVector4 rightPoint;
        rightPoint.setAdd4(elevatedPoint, rightOffset);

        leftPoint.add4(displacement);
        rightPoint(0) += displacement(0);
        rightPoint(3) += displacement(3);
        hkpTyremarkPoint point;
        point.m_pointLeft = leftPoint;
        point.m_pointLeft(3) = markEnergy;
        point.m_pointRight = rightPoint;
        point.m_pointRight(1) = rightPoint.getSimdAt(1) + displacement.getSimdAt(1);
        point.m_pointRight(2) = rightPoint.getSimdAt(2) + displacement.getSimdAt(2);
        point.m_pointRight(3) = markEnergy;
        m_tyremarksWheel[i]->addTyremarkPoint(point);
    }
}

void hkpTyremarksInfo::getWheelTyremarksStrips(hkpVehicleInstance const * vehicle, int wheel, hkVector4 * strips) const
{
    hkpTyremarksWheel const * wheelMarks = m_tyremarksWheel[wheel];
    int count = wheelMarks->m_numPoints;
    for (int i = 0; i < count; ++i)
    {
        hkpTyremarkPoint const & point = wheelMarks->getTyremarkPoint(i);
        strips[2 * i] = point.m_pointLeft;
        strips[2 * i + 1] = point.m_pointRight;
    }
}

void * hkpTyremarksWheel::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkpTyremarksWheel * wheel = static_cast<hkpTyremarksWheel *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    wheel->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return wheel;
}
