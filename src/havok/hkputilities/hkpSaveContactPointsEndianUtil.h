#pragma once
#ifndef __HKPSAVECONTACTPOINTSENDIANUTIL_H__
#define __HKPSAVECONTACTPOINTSENDIANUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"
#include "havok/hkpcollide/hkpBoxBoxManifold.h"
#include "havok/hkpcollide/hkpCapsuleTriangleAgent3.h"
#include "havok/hkpcollide/hkpPredGskAgent3.h"
#include "havok/hkpinternal/hkpGskManifoldUtil.h"
#include "havok/hkputilities/hkpSaveContactPointsUtil.h"

struct hkpAgent1nMachinePaddedEntry : hkpAgent1nMachineEntry {};
struct hkpAgentNnMachinePaddedEntry : hkpAgentNnEntry {};
struct hkpAgentNnMachineTimEntry : hkpAgentNnTimEntry {};

class hkpSaveContactPointsEndianUtil
{
public:
    static void swapEndianTypeInCollisionEntry(hkpProcessCollisionInput const * input, hkpSerializedAgentNnEntry & entry);
    static void swapEndianTypeInEntry(hkpProcessCollisionInput const * input, hkpAgentEntry * entry,
        hkpSerializedTrack1nInfo & track, hkBool isNnEntry, int & size, bool & trackUsed);
    static void swapEndianTypeIn1nTrack(hkpProcessCollisionInput const * input, hkpSerializedTrack1nInfo & track);
    static void reverseBytes(void * data, int size);
    static void swapEndianType(unsigned int & value);
    static void swapEndianType(unsigned short & value);
    static void swapEndianType(float & value);
    static void swapEndianType(hkVector4 & vector);
    static void swapEndianType(hkpContactPointProperties * properties);
    static void swapEndianType(hkpAgentNnMachinePaddedEntry * entry);
    static void swapEndianType(hkpAgentNnMachineTimEntry * entry);
    static void swapEndianType(hkpAgent1nMachinePaddedEntry * entry);
    static void swapEndianType(hkpAgent1nMachineTimEntry * entry);
    static void swapEndianType(hkpBoxBoxManifold * manifold);
    static void swapEndianType(hkpCapsuleTriangleCache3 * cache);
    static void swapEndianType(hkpGskCache * cache);
    static void swapEndianType(hkpGskManifold * manifold);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSAVECONTACTPOINTSENDIANUTIL_H__

