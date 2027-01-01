#pragma once
#ifndef __HKPTYREMARKSINFO_H__
#define __HKPTYREMARKSINFO_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkpVehicleData;
class hkpVehicleInstance;
class hkVector4;

struct hkpTyremarkPoint
{
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpTyremarkPoint) &&
            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkpTyremarkPoint)",
                "d:\\build\\20090926_024535\\Source\\Physics/Vehicle/TyreMarks/hkpTyremarksInfo.h", 27))
        {
            __debugbreak();
        }
        return storage;
    }

    hkpTyremarkPoint();
    explicit hkpTyremarkPoint(hkFinishLoadedObjectFlag)
    {
    }

    float getTyremarkStrength() const;

    __declspec(align(16)) float m_pointLeft[4];
    __declspec(align(16)) float m_pointRight[4];
};

class hkpTyremarksWheel : public hkReferencedObject
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpTyremarksWheel * object = static_cast<hkpTyremarksWheel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpTyremarksWheel();
    explicit hkpTyremarksWheel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_tyremarkPoints(flag)
    {
    }

    virtual ~hkpTyremarksWheel() {}
    void setNumPoints(int count);
    hkpTyremarkPoint const & getTyremarkPoint(int index) const;
    void addTyremarkPoint(hkpTyremarkPoint & point);

    int m_currentPosition;
    int m_numPoints;
    hkArray<hkpTyremarkPoint> m_tyremarkPoints;
};

class hkpTyremarksInfo : public hkReferencedObject
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpTyremarksInfo * object = static_cast<hkpTyremarksInfo *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpTyremarksInfo(hkpVehicleData const & data, int numPoints);
    explicit hkpTyremarksInfo(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_tyremarksWheel(flag)
    {
    }

    virtual ~hkpTyremarksInfo();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual void updateTyremarksInfo(float deltaTime, hkpVehicleInstance const * vehicle);
    virtual void getWheelTyremarksStrips(hkpVehicleInstance const * vehicle, int wheel, hkVector4 * strips) const;

    float m_minTyremarkEnergy;
    float m_maxTyremarkEnergy;
    hkArray<hkpTyremarksWheel *> m_tyremarksWheel;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTYREMARKSINFO_H__

