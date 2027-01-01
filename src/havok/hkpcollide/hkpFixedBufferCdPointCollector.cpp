/* ---------- headers */

#include "havok\hkpcollide\hkpFixedBufferCdPointCollector.h"

#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Query\\Collector\\PointCollector\\hkpFixedBufferCdPointCollector.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

hkpFixedBufferCdPointCallback g_FixedBufferCdPointCollectorAddCdPointCallbackFunc;

/* ---------- public code */

void hkpFixedBufferCdPointCollector::registerDefaultAddCdPointFunction()
{
    registerFixedBufferCdPointCollectorAddCdPointCallbackFunction(addCdPointImplementation);
}

void hkpFixedBufferCdPointCollector::addCdPointImplementation(hkpCdPoint const & point, hkpFixedBufferCdPointCollector * collector)
{
    if (collector->m_capacity == 0)
    {
        return;
    }

    hkpRootCdPoint * output;
    if (collector->m_numHits < collector->m_capacity)
    {
        output = collector->m_next;
        collector->m_numHits = collector->m_numHits + 1;
        collector->m_next = hkAddByteOffset(collector->m_next.val(), sizeof(hkpRootCdPoint));
    }
    else
    {
#line 53
        HK_WARN_ONCE(0xaf531e14, "Collector buffer full. Replacing points from now on.");

        hkpRootCdPoint * currentPoint = hkAddByteOffset(collector->m_buffer.val(), sizeof(hkpRootCdPoint));
        hkpRootCdPoint * furthestPoint = collector->m_buffer;
        for (int i = 1; i < collector->m_numHits; ++i)
        {
            if (currentPoint->m_contact.getDistance() > furthestPoint->m_contact.getDistance())
            {
                furthestPoint = currentPoint;
            }
            currentPoint = hkAddByteOffset(currentPoint, sizeof(hkpRootCdPoint));
        }

        if (point.m_contact.getDistance() < furthestPoint->m_contact.getDistance())
        {
            output = furthestPoint;
        }
        else
        {
            return;
        }
    }

    output->m_contact = point.m_contact;
    output->m_rootCollidableA = point.m_cdBodyA.getRootCollidable();
    output->m_rootCollidableB = point.m_cdBodyB.getRootCollidable();
    output->m_shapeKeyA = point.m_cdBodyA.getShapeKey();
    output->m_shapeKeyB = point.m_cdBodyB.getShapeKey();

    if (point.m_contact.getDistance() < collector->m_earlyOutDistance)
    {
        collector->m_earlyOutDistance = point.m_contact.getDistance();
    }
}

void registerFixedBufferCdPointCollectorAddCdPointCallbackFunction(hkpFixedBufferCdPointCallback callback)
{
    g_FixedBufferCdPointCollectorAddCdPointCallbackFunc = callback;
}


/* ---------- private code */

/* ---------- reverse engineering */

// void (__cdecl *g_FixedBufferCdPointCollectorAddCdPointCallbackFunc)(struct hkpCdPoint const &, class hkpFixedBufferCdPointCollector *); // "?g_FixedBufferCdPointCollectorAddCdPointCallbackFunc@@3P6AXABUhkpCdPoint@@PAVhkpFixedBufferCdPointCollector@@@ZA"

// public: static void hkpFixedBufferCdPointCollector::registerDefaultAddCdPointFunction(void);
// public: static void hkpFixedBufferCdPointCollector::addCdPointImplementation(struct hkpCdPoint const &, class hkpFixedBufferCdPointCollector *);
// void registerFixedBufferCdPointCollectorAddCdPointCallbackFunction(void (*)(struct hkpCdPoint const &, class hkpFixedBufferCdPointCollector *));
// public: struct hkpRootCdPoint * hkPadSpu<struct hkpRootCdPoint *>::val(void) const;
// public: struct hkpRootCdPoint * hkPadSpu<struct hkpRootCdPoint *>::operator struct hkpRootCdPoint *(void) const;
// struct hkpRootCdPoint * hkAddByteOffset<struct hkpRootCdPoint>(struct hkpRootCdPoint *, long);

//public: static void hkpFixedBufferCdPointCollector::registerDefaultAddCdPointFunction(void)
//{
//    mangled_ppc("?registerDefaultAddCdPointFunction@hkpFixedBufferCdPointCollector@@SAXXZ");
//};

//public: static void hkpFixedBufferCdPointCollector::addCdPointImplementation(struct hkpCdPoint const &, class hkpFixedBufferCdPointCollector *)
//{
//    mangled_ppc("?addCdPointImplementation@hkpFixedBufferCdPointCollector@@SAXABUhkpCdPoint@@PAV1@@Z");
//};

//void registerFixedBufferCdPointCollectorAddCdPointCallbackFunction(void (*)(struct hkpCdPoint const &, class hkpFixedBufferCdPointCollector *))
//{
//    mangled_ppc("?registerFixedBufferCdPointCollectorAddCdPointCallbackFunction@@YAXP6AXABUhkpCdPoint@@PAVhkpFixedBufferCdPointCollector@@@Z@Z");
//};

//public: struct hkpRootCdPoint * hkPadSpu<struct hkpRootCdPoint *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAUhkpRootCdPoint@@@@QBAPAUhkpRootCdPoint@@XZ");
//};

//public: struct hkpRootCdPoint * hkPadSpu<struct hkpRootCdPoint *>::operator struct hkpRootCdPoint *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAUhkpRootCdPoint@@@@QBAPAUhkpRootCdPoint@@XZ");
//};

//struct hkpRootCdPoint * hkAddByteOffset<struct hkpRootCdPoint>(struct hkpRootCdPoint *, long)
//{
//    mangled_ppc("??$hkAddByteOffset@UhkpRootCdPoint@@@@YAPAUhkpRootCdPoint@@PAU0@J@Z");
//};

