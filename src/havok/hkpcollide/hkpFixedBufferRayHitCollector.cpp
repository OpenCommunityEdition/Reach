/* ---------- headers */

#include "havok\hkpcollide\hkpFixedBufferRayHitCollector.h"

#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Query\\Collector\\RayCollector\\hkpFixedBufferRayHitCollector.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

hkpFixedBufferRayHitCallback g_FixedBufferRayHitCollectorAddRayHitCallbackFunc;

/* ---------- public code */

void hkpFixedBufferRayHitCollector::registerDefaultAddRayHitFunction()
{
    registerFixedBufferRayHitCollectorAddRayHitCallbackFunction(addRayHitImplementation);
}

void hkpFixedBufferRayHitCollector::addRayHitImplementation(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo, hkpFixedBufferRayHitCollector * collector)
{
    hkpWorldRayCastOutput * output;
    if (collector->m_numHits < collector->m_capacity)
    {
        output = collector->m_next;
        collector->m_numHits = collector->m_numHits + 1;
        collector->m_next = hkAddByteOffset(collector->m_next.val(), sizeof(hkpWorldRayCastOutput));
    }
    else
    {
#line 39
        HK_WARN_ONCE(0xaf531e14, "Collector buffer full. Replacing raycast outputs from now on.");

        hkpWorldRayCastOutput * current = hkAddByteOffset(collector->m_buffer.val(), sizeof(hkpWorldRayCastOutput));
        hkpWorldRayCastOutput * furthest = collector->m_buffer;
        for (int i = 1; i < collector->m_numHits; ++i)
        {
            if (current->m_hitFraction > furthest->m_hitFraction)
            {
                furthest = current;
            }
            current = hkAddByteOffset(current, sizeof(hkpWorldRayCastOutput));
        }

        if (hitInfo.m_hitFraction < furthest->m_hitFraction)
        {
            output = furthest;
        }
        else
        {
            return;
        }
    }

    output->m_hitFraction = hitInfo.m_hitFraction;
    output->m_normal = hitInfo.m_normal;
    output->m_extraInfo = hitInfo.m_extraInfo;
    if (collector->m_rootCollidable)
    {
        output->m_rootCollidable = collector->m_rootCollidable;
    }
    else
    {
        output->m_rootCollidable = cdBody.getRootCollidable();
    }

    int depth = 0;
    hkpCdBody const * body = &cdBody;
    while (body->getParent())
    {
        ++depth;
        body = body->getParent();
    }
    body = &cdBody;
    output->m_shapeKeys[depth] = -1;
    for (int i = depth - 1; i >= 0; --i)
    {
        output->m_shapeKeys[i] = body->m_shapeKey;
        body = body->getParent();
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// void (__cdecl *g_FixedBufferRayHitCollectorAddRayHitCallbackFunc)(class hkpCdBody const &, struct hkpShapeRayCastCollectorOutput const &, class hkpFixedBufferRayHitCollector *); // "?g_FixedBufferRayHitCollectorAddRayHitCallbackFunc@@3P6AXABVhkpCdBody@@ABUhkpShapeRayCastCollectorOutput@@PAVhkpFixedBufferRayHitCollector@@@ZA"

// public: static void hkpFixedBufferRayHitCollector::registerDefaultAddRayHitFunction(void);
// public: static void hkpFixedBufferRayHitCollector::addRayHitImplementation(class hkpCdBody const &, struct hkpShapeRayCastCollectorOutput const &, class hkpFixedBufferRayHitCollector *);
// public: struct hkpWorldRayCastOutput * hkPadSpu<struct hkpWorldRayCastOutput *>::val(void) const;
// public: struct hkpWorldRayCastOutput * hkPadSpu<struct hkpWorldRayCastOutput *>::operator struct hkpWorldRayCastOutput *(void) const;
// public: class hkpCollidable const * hkPadSpu<class hkpCollidable const *>::operator class hkpCollidable const *(void) const;
// public: class hkpCollidable const * hkPadSpu<class hkpCollidable const *>::val(void) const;
// struct hkpWorldRayCastOutput * hkAddByteOffset<struct hkpWorldRayCastOutput>(struct hkpWorldRayCastOutput *, long);

//public: static void hkpFixedBufferRayHitCollector::registerDefaultAddRayHitFunction(void)
//{
//    mangled_ppc("?registerDefaultAddRayHitFunction@hkpFixedBufferRayHitCollector@@SAXXZ");
//};

//public: static void hkpFixedBufferRayHitCollector::addRayHitImplementation(class hkpCdBody const &, struct hkpShapeRayCastCollectorOutput const &, class hkpFixedBufferRayHitCollector *)
//{
//    mangled_ppc("?addRayHitImplementation@hkpFixedBufferRayHitCollector@@SAXABVhkpCdBody@@ABUhkpShapeRayCastCollectorOutput@@PAV1@@Z");
//};

//public: struct hkpWorldRayCastOutput * hkPadSpu<struct hkpWorldRayCastOutput *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAUhkpWorldRayCastOutput@@@@QBAPAUhkpWorldRayCastOutput@@XZ");
//};

//public: struct hkpWorldRayCastOutput * hkPadSpu<struct hkpWorldRayCastOutput *>::operator struct hkpWorldRayCastOutput *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAUhkpWorldRayCastOutput@@@@QBAPAUhkpWorldRayCastOutput@@XZ");
//};

//public: class hkpCollidable const * hkPadSpu<class hkpCollidable const *>::operator class hkpCollidable const *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PBVhkpCollidable@@@@QBAPBVhkpCollidable@@XZ");
//};

//public: class hkpCollidable const * hkPadSpu<class hkpCollidable const *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PBVhkpCollidable@@@@QBAPBVhkpCollidable@@XZ");
//};

//struct hkpWorldRayCastOutput * hkAddByteOffset<struct hkpWorldRayCastOutput>(struct hkpWorldRayCastOutput *, long)
//{
//    mangled_ppc("??$hkAddByteOffset@UhkpWorldRayCastOutput@@@@YAPAUhkpWorldRayCastOutput@@PAU0@J@Z");
//};

