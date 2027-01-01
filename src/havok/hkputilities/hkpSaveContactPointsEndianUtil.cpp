#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkputilities/hkpSaveContactPointsEndianUtil.h"
#include "havok/hkbase/hkAlgorithm.h"

#define __FILE_HAVOK__ ".\\Dynamics\\SaveContactPoints\\hkpSaveContactPointsEndianUtil.cpp"

void hkpSaveContactPointsEndianUtil::swapEndianTypeInCollisionEntry(hkpProcessCollisionInput const * input, hkpSerializedAgentNnEntry & entry)
{
    hkBool isNnEntry = true;
    int numBytes;
    bool isTrackUsed = false;
    swapEndianTypeInEntry(input, reinterpret_cast<hkpAgentEntry *>(entry.m_nnEntryData), entry.m_trackInfo,
        isNnEntry, numBytes, isTrackUsed);
    entry.endianCheckUint32() = 0x103;
    int strideInBytes = entry.m_atom.getContactPointPropertiesStriding();
    int numPoints = entry.m_propertiesStream.getSize() / strideInBytes;
    for (int i = 0; i < numPoints; ++i)
    {
        hkpContactPointProperties * properties = reinterpret_cast<hkpContactPointPropertiesStream *>(
            hkAddByteOffset(entry.m_propertiesStream.begin(), i * strideInBytes))->asProperties();
        swapEndianType(properties);
        unsigned int * userData = reinterpret_cast<unsigned int *>(properties + 1);
        // The retail serializer uses body A's count for both halves.
        for (int j = 0; j < entry.m_atom.m_numUserDatasForBodyA + entry.m_atom.m_numUserDatasForBodyA; ++j)
            swapEndianType(userData[j]);
    }
}

void hkpSaveContactPointsEndianUtil::swapEndianTypeInEntry(hkpProcessCollisionInput const * input, hkpAgentEntry * entry,
    hkpSerializedTrack1nInfo & track, hkBool isNnEntry, int & size, bool & trackUsed)
{
    using namespace hkAgent3;
    typedef hkpSerializedAgentNnEntry Agent;

    trackUsed = false;
    int command = entry->m_streamCommand;
    void * data;
    switch (command)
    {
    case STREAM_CALL_AGENT:
    case STREAM_CALL_AGENT | STREAM_TRANSFORM_FLAG:
#line 207
        HK_ASSERT2(0xad7654dd, false, "Agent2 technology not supported by hkpSaveContactPointsUtil. Unregister agent2 agents, to save contact points between hkRigidBodies.");
    case STREAM_CALL_WITH_TIM_FLIPPED:
    case STREAM_CALL_WITH_TIM_FLIPPED | STREAM_TRANSFORM_FLAG:
#line 212
        HK_ASSERT2(0xad7644dd, !isNnEntry, "Internal error. NnEntry cannot be flipped.");
    case STREAM_CALL_WITH_TIM:
    case STREAM_CALL_WITH_TIM | STREAM_TRANSFORM_FLAG:
        if (isNnEntry)
        {
            data = hkAddByteOffset(entry, sizeof(hkpAgentNnMachineTimEntry));
            swapEndianType(static_cast<hkpAgentNnMachineTimEntry *>(entry));
        }
        else
        {
            data = hkAddByteOffset(entry, sizeof(hkpAgent1nMachineTimEntry));
            swapEndianType(static_cast<hkpAgent1nMachineTimEntry *>(entry));
        }
        goto processAgent;
    case STREAM_CALL_FLIPPED:
    case STREAM_CALL_FLIPPED | STREAM_TRANSFORM_FLAG:
#line 234
        HK_ASSERT2(0xad7644dd, !isNnEntry, "Internal error. NnEntry cannot be flipped.");
    case STREAM_CALL:
    case STREAM_CALL | STREAM_TRANSFORM_FLAG:
        if (isNnEntry)
        {
            data = hkAddByteOffset(entry, sizeof(hkpAgentNnMachinePaddedEntry));
            swapEndianType(static_cast<hkpAgentNnMachinePaddedEntry *>(entry));
        }
        else
        {
            data = hkAddByteOffset(entry, sizeof(hkpAgent1nMachinePaddedEntry));
            swapEndianType(static_cast<hkpAgent1nMachinePaddedEntry *>(entry));
        }
    processAgent:
        {
            hkpSaveContactPointsUtil::Agent3ProcessFunc agent3Func = input->m_dispatcher->getAgent3ProcessFunc(entry->m_agentType);
            Agent::SerializedAgentType type = hkpSaveContactPointsUtil::getSerializedAgentType(agent3Func);
            size = entry->m_size;
            switch (type)
            {
            case Agent::BOX_BOX_AGENT3:
                swapEndianType(static_cast<hkpBoxBoxManifold *>(data));
                break;
            case Agent::CAPSULE_TRIANGLE_AGENT3:
                swapEndianType(static_cast<hkpCapsuleTriangleCache3 *>(data));
                break;
            case Agent::PRED_GSK_AGENT3:
            case Agent::PRED_GSK_CYLINDER_AGENT3:
                {
                    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
                    hkpGskManifold * manifold = reinterpret_cast<hkpGskManifold *>(cache + 1);
                    swapEndianType(cache);
                    swapEndianType(manifold);
                    break;
                }
            case Agent::CONVEX_LIST_AGENT3:
                if (hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE))
                {
                    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
                    hkpGskManifold * manifold = reinterpret_cast<hkpGskManifold *>(cache + 1);
                    swapEndianType(cache);
                    swapEndianType(manifold);
                }
                else
                {
                    swapEndianTypeIn1nTrack(input, track);
                    trackUsed = true;
                }
                break;
            case Agent::LIST_AGENT3:
            case Agent::BV_TREE_AGENT3:
            case Agent::COLLECTION_COLLECTION_AGENT3:
            case Agent::COLLECTION_AGENT3:
                swapEndianTypeIn1nTrack(input, track);
                trackUsed = true;
                break;
            default:
#line 306
                HK_ASSERT2(0xad54baa1, false, "Unsupported agent3 type. Unregister some agent3 agents.");
            }
        }
        break;
    case STREAM_NULL:
    case STREAM_END:
#line 316
        HK_ASSERT2(0xad7644dd, !isNnEntry, "Internal error. Stream null & stream end commands not supported for NnEntries.");
        size = sizeof(hkpAgent1nMachinePaddedEntry);
    }
}

void hkpSaveContactPointsEndianUtil::swapEndianTypeIn1nTrack(hkpProcessCollisionInput const * input, hkpSerializedTrack1nInfo & track)
{
    int subTrackIndex;
    hkpSerializedSubTrack1nInfo * serializedSubTrack;
    if (track.m_subTracks.getSize())
    {
        subTrackIndex = 0;
        serializedSubTrack = track.m_subTracks[0];
    }
    else
    {
        subTrackIndex = -1;
        serializedSubTrack = HK_NULL;
    }
    bool trackUsed = false;
    for (int i = 0; i < track.m_sectors.getSize(); ++i)
    {
        hkpAgent1nSector * currentSector = track.m_sectors[i];
        void * data = currentSector->getBegin();
        void * endOfSector = currentSector->getEnd();
        while (data < endOfSector)
        {
            hkpAgentEntry * entry = static_cast<hkpAgentEntry *>(data);
            hkBool isNnEntry = false;
            int bytes = 0;
            if (serializedSubTrack && (serializedSubTrack->m_sectorIndex != i ||
                serializedSubTrack->m_offsetInSector < hkGetByteOffset(currentSector->getBegin(), data)))
            {
#line 365
                HK_ASSERT2(0xad87555d, trackUsed, "Track has not been used.");
                trackUsed = false;
                if (subTrackIndex + 1 < track.m_subTracks.getSize())
                {
                    ++subTrackIndex;
                    serializedSubTrack = track.m_subTracks[subTrackIndex];
                }
                else
                    serializedSubTrack = HK_NULL;
            }
#line 377
            HK_ASSERT2(0xad87555d, !trackUsed, "Track already used.");
            swapEndianTypeInEntry(input, entry, *serializedSubTrack, isNnEntry, bytes, trackUsed);
            data = hkAddByteOffset(data, bytes);
        }
    }
#line 386
    HK_ASSERT2(0xad87555d, trackUsed || !serializedSubTrack, "Not all subTracks have their endianness swapped.");
}

template<typename T>
void hkAlgorithm::swap(T & a, T & b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

void hkpSaveContactPointsEndianUtil::reverseBytes(void * data, int size)
{
    unsigned char * start = static_cast<unsigned char *>(data);
    unsigned char * end = static_cast<unsigned char *>(hkAddByteOffset(data, size - 1));
    for (int i = 0; i < size / 2; ++i)
        hkAlgorithm::swap(*start++, *end--);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(unsigned int & value)
{
    reverseBytes(&value, sizeof(value));
}

void hkpSaveContactPointsEndianUtil::swapEndianType(unsigned short & value)
{
    reverseBytes(&value, sizeof(value));
}

void hkpSaveContactPointsEndianUtil::swapEndianType(float & value)
{
    reverseBytes(&value, sizeof(value));
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkVector4 & vector)
{
    for (int i = 0; i < 4; ++i)
        swapEndianType(vector(i));
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpContactPointProperties * properties)
{
    swapEndianType(properties->m_internalData);
    swapEndianType(properties->m_impulseApplied);
    swapEndianType(properties->m_internalSolverData);
    swapEndianType(properties->m_userData);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpAgentNnMachinePaddedEntry *)
{
    // Retail leaves padded Nn headers unchanged.
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpAgentNnMachineTimEntry * entry)
{
    swapEndianType(entry->m_timeOfSeparatingNormal);
    swapEndianType(entry->m_separatingNormal);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpAgent1nMachinePaddedEntry * entry)
{
    swapEndianType(entry->m_shapeKeyPair.m_keyA);
    swapEndianType(entry->m_shapeKeyPair.m_keyB);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpAgent1nMachineTimEntry * entry)
{
    swapEndianType(entry->m_shapeKeyPair.m_keyA);
    swapEndianType(entry->m_shapeKeyPair.m_keyB);
    swapEndianType(entry->m_timeOfSeparatingNormal);
    swapEndianType(entry->m_separatingNormal);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpBoxBoxManifold * manifold)
{
    for (int i = 0; i < manifold->m_numPoints; ++i)
        swapEndianType(manifold->m_contactPoints[i].m_contactPointId);
    swapEndianType(manifold->m_normal);
    swapEndianType(manifold->m_packedNormal);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpCapsuleTriangleCache3 * cache)
{
    for (int i = 0; i < 3; ++i)
    {
        swapEndianType(cache->m_contactPointIds[i]);
        swapEndianType(cache->m_cache.m_invEdgeLength[i]);
    }
    swapEndianType(cache->m_cache.m_invNormalLength);
    swapEndianType(cache->m_cache.m_normalLength);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpGskCache * cache)
{
    for (int i = 0; i < 4; ++i)
        swapEndianType(cache->m_vertices[i]);
}

void hkpSaveContactPointsEndianUtil::swapEndianType(hkpGskManifold * manifold)
{
    for (int i = 0; i < manifold->m_numContactPoints; ++i)
        swapEndianType(manifold->m_contactPoints[i].m_id);
    int numVertexIds = manifold->m_numVertsA + manifold->m_numVertsB;
    unsigned short * data = manifold->getVertexIds();
    for (int j = 0; j < numVertexIds; ++j)
        swapEndianType(data[j]);
}

unsigned short * hkpGskManifold::getVertexIds()
{
    return reinterpret_cast<unsigned short *>(m_contactPoints + m_numContactPoints);
}
