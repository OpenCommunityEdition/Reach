#pragma once
#ifndef __HKMONITORSTREAMANALYZERCLASS_H__
#define __HKMONITORSTREAMANALYZERCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkStringPtr.h"

/* ---------- constants */

/* ---------- definitions */

struct hkMonitorStreamStringMap
{
    struct StringMap
    {
        static hkClass const & staticClass();
        StringMap();
        explicit StringMap(hkFinishLoadedObjectFlag flag);

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(StringMap) && hkSingleton<hkError>::getInstance().message(
                    hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkMonitorStreamStringMap::StringMap)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h", 27))
            {
                __debugbreak();
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(StringMap));
            }
        }

        unsigned __int64 m_id;
        hkStringPtr m_string;
    };

    static hkClass const & staticClass();
    hkMonitorStreamStringMap();
#ifdef HK_LIBRARY_BUILD
    ~hkMonitorStreamStringMap();
#endif
    explicit hkMonitorStreamStringMap(hkFinishLoadedObjectFlag flag);

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkMonitorStreamStringMap) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkMonitorStreamStringMap)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h", 19))
        {
            __debugbreak();
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkMonitorStreamStringMap));
        }
    }

    hkArray<StringMap> m_map;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0,
        ABSOLUTE_TIME_TIMER_1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    static hkClass const & staticClass();

    hkMonitorStreamFrameInfo();

    char const * m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, unsigned int> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

struct hkMonitorStreamColorTable : public hkReferencedObject
{
    struct ColorPair
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(ColorPair) && hkSingleton<hkError>::getInstance().message(
                    hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkMonitorStreamColorTable::ColorPair)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h", 135))
            {
                __debugbreak();
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ColorPair));
            }
        }

        ColorPair() : m_color(hkColor::WHITE) {}
        ColorPair(char const * name, hkColor::ExtendedColors color)
            : m_colorName(name), m_color(color)
        {
        }

        explicit ColorPair(hkFinishLoadedObjectFlag flag)
            : m_colorName(flag)
        {
        }

        hkStringPtr m_colorName;
        hkEnum<hkColor::ExtendedColors, unsigned int> m_color;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkMonitorStreamColorTable(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_colorPairs(flag)
    {
    }

    hkMonitorStreamColorTable()
    {
        m_defaultColor = 0xFFFFFFFF;
    }

    unsigned int findColor(char const * color);
    void addColor(char const * name, hkColor::ExtendedColors color);
    void setupDefaultColorTable();

    hkArray<ColorPair> m_colorPairs;
    unsigned int m_defaultColor;
};


/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClassEnum const * hkColorExtendedColorsEnum;
extern hkClassEnum const * hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
extern hkClass const hkMonitorStreamStringMapStringMapClass;
extern hkTypeInfo const hkMonitorStreamStringMapStringMapTypeInfo;
extern hkClass const hkMonitorStreamStringMapClass;
extern hkTypeInfo const hkMonitorStreamStringMapTypeInfo;
extern hkClass const hkMonitorStreamFrameInfoClass;
extern hkTypeInfo const hkMonitorStreamFrameInfoTypeInfo;
extern hkClass const hkMonitorStreamColorTableColorPairClass;
extern hkTypeInfo const hkMonitorStreamColorTableColorPairTypeInfo;
extern hkClass const hkMonitorStreamColorTableClass;
extern hkTypeInfo const hkMonitorStreamColorTableTypeInfo;

/* ---------- public code */

#endif // __HKMONITORSTREAMANALYZERCLASS_H__


