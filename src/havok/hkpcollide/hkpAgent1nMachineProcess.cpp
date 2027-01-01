#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpAgent1nMachineProcess.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkAgent1nMachine_initInputAtTime(hkpAgent3Input & input, hkAgentNmMachineBodyTemp & temp, hkpAgent3Input & output)
{
    hkSweptTransformUtil::lerp2(input.m_bodyA->getMotionState()->getSweptTransform(), input.m_input->m_stepInfo.m_startTime, temp.m_transformA);
    hkSweptTransformUtil::lerp2(input.m_bodyB->getMotionState()->getSweptTransform(), input.m_input->m_stepInfo.m_startTime, temp.m_transformB);
    output.m_bodyA = &temp.m_bodyA;
    output.m_bodyB = &temp.m_bodyB;
    output.m_contactMgr = input.m_contactMgr;
    output.m_input = input.m_input;
    temp.m_bodyA.setShape(input.m_bodyA->getShape(), input.m_bodyA->getShapeKey());
    new (&temp.m_bodyA) hkpCdBody(input.m_bodyA, &temp.m_transformA);
    new (&temp.m_bodyB) hkpCdBody(input.m_bodyB, &temp.m_transformB);
    output.m_aTb.setMulInverseMul(temp.m_transformA, temp.m_transformB);
}

void hkAgent1nMachine_flipInput(hkpAgent3ProcessInput & input, hkpAgent3ProcessInput & flipped)
{
    flipped.m_bodyA = input.m_bodyB;
    flipped.m_bodyB = input.m_bodyA;
    flipped.m_input = input.m_input;
    flipped.m_contactMgr = input.m_contactMgr;
    flipped.m_linearTimInfo.setNeg3(input.m_linearTimInfo);
    flipped.m_aTb.setInverse(input.m_aTb);
}

void extractChildShapes(hkpShapeKey key, hkpShapeContainer const * container, hkpShapeBuffer & buffer, hkpCdBody & body)
{
    hkpShape const * shape = container->getChildShape(key, buffer);
    body.setShape(shape, key);
}

void fixupPotentialContactPointers(unsigned char const * oldBase, void * newBase, int size, hkpProcessCollisionOutput::PotentialInfo * info)
{
    if (info)
    {
        for (hkpProcessCollisionOutput::PotentialInfo::ContactRef * contact = info->m_potentialContacts; contact < info->m_firstFreePotentialContact; ++contact)
        {
            long offset = hkGetByteOffset(oldBase, contact->m_agentEntry);
            if (offset >= 0 && offset < size)
            {
                contact->m_agentEntry = static_cast<hkpAgentEntry *>(hkAddByteOffset(newBase, offset));
                contact->m_agentData = hkAddByteOffset(newBase, hkGetByteOffset(oldBase, contact->m_agentData));
            }
        }
    }
}

void extractChildShapes(hkShapeKeyPairLocalNm const & keys, hkShapeKeyPairLocalNm & previous, hkpShapeContainer const * containerA,
    hkpShapeContainer const * containerB, hkpShapeBuffer & shapeBufferA, hkpShapeBuffer & shapeBufferB, hkpCdBody & bodyA, hkpCdBody & bodyB)
{
    {
        hkpShapeKey key = keys.m_keyB;
        if (previous.m_keyB != key)
        {
            previous.m_keyB = key;
            hkpShape const * shape = containerB->getChildShape(key, shapeBufferB);
            bodyB.setShape(shape, key);
        }
    }
    {
        hkpShapeKey key = keys.m_keyA;
        if (previous.m_keyA != key)
        {
            previous.m_keyA = key;
            hkpShape const * shape = containerA->getChildShape(key, shapeBufferA);
            bodyA.setShape(shape, key);
        }
    }
}

void hkContactPoint::flip()
{
    setFlipped(*this);
}

bool hkShapeKeyPairLocal1n::operator==(hkShapeKeyPair const & pair)
{
    return m_keyB == pair.m_keyB;
}

bool hkShapeKeyPairLocal1n::operator>(hkShapeKeyPair const & pair)
{
    return m_keyB > pair.m_keyB;
}

void hkShapeKeyPairLocal1n::operator=(hkShapeKeyPair const & pair)
{
    m_keyB = pair.m_keyB;
}

void hkShapeKeyPairLocal1n::writeTo(hkShapeKeyPair & pair)
{
    pair.m_keyA = HK_INVALID_SHAPE_KEY;
    pair.m_keyB = m_keyB;
}

hkAgentNmMachineBodyTemp::hkAgentNmMachineBodyTemp()
{
}

hkShapeKeyPairLocal1n::hkShapeKeyPairLocal1n()
{
}

bool hkShapeKeyPairLocalNm::operator==(hkShapeKeyPair const & pair)
{
    return m_keyB == pair.m_keyB && m_keyA == pair.m_keyA;
}

bool hkShapeKeyPairLocalNm::operator>(hkShapeKeyPair const & pair)
{
    return m_keyB > pair.m_keyB || (m_keyB == pair.m_keyB && m_keyA > pair.m_keyA);
}

void hkShapeKeyPairLocalNm::operator=(hkShapeKeyPair const & pair)
{
    m_keyA = pair.m_keyA;
    m_keyB = pair.m_keyB;
}

void hkShapeKeyPairLocalNm::writeTo(hkShapeKeyPair & pair)
{
    pair.m_keyB = m_keyB;
    pair.m_keyA = m_keyA;
}

hkShapeKeyPairLocalNm::hkShapeKeyPairLocalNm()
{
}

void hkpProcessCollisionOutput::PotentialInfo::reset()
{
    m_firstFreePotentialContact = m_potentialContacts;
    m_firstFreeRepresentativeContact = m_representativeContacts;
}

template<>
hkPadSpu<unsigned char>::operator unsigned char() const
{
    return val();
}

#include <ppcintrinsics.h>

namespace hkMath
{
    template<int size>
    void forcePrefetch(void const * address)
    {
        __dcbt(0, address);
        if (size > 128)
            __dcbt(128, address);
        if (size > 256)
            __dcbt(256, address);
        if (size > 384)
            __dcbt(384, address);
    }

    template void forcePrefetch<512>(void const *);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\Machine\\1n\\hkpAgent1nMachineProcess.cpp"
extern "C" void hkAgent1nMachine_Process(hkpAgent1nTrack * track, hkpAgent3ProcessInput const & inputIn, hkpShapeContainer const * containerB,
    hkpShapeKey const * hits, hkpProcessCollisionOutput & output)
{
    hkMath::prefetch128(track->m_sectors.begin());
    hkpProcessCollisionOutput::PotentialInfo scratch;
    hkpProcessCollisionOutput::PotentialInfo * buffer = output.m_potentialContacts;
    if (!buffer && containerB->isWeldingEnabled())
    {
        scratch.reset();
        output.m_potentialContacts = &scratch;
    }
    else
    {
        output.m_potentialContacts = HK_NULL;
    }
    hkpAgent3ProcessInput input;
    hkString::memCpy16NonEmpty(&input, &inputIn, sizeof(input) / 16);
    hkpCollisionDispatcher * dispatcher = input.m_input->m_dispatcher;

    // Keep one motion state and child body per level of nested transform shapes.
    const int height = 4;
    hkMotionState data[height]; // Body B motion states
    hkpCdBody cdBodiesB[height];
    hkPadSpu<hkpCdBody const *> & modifiedBodyBPtr = input.m_bodyB;
    hkPadSpu<hkpCdBody const *> & modifiedBodyAPtr = input.m_bodyA;
    hkpCdBody childBodyB(inputIn.m_bodyB);
    modifiedBodyBPtr = &childBodyB;
    __declspec(align(16)) hkpShapeBuffer shapeBufferB;
#line 302
    HK_ASSERT2(0xad348372, modifiedBodyAPtr->getShape()->getType() != HK_SHAPE_TRANSFORM, "The bodyA cannot have a hkpTransformShape!");

    int numTim = 0;
    hkpAgent1nSector * readSector = track->m_sectors[0];
    hkMath::forcePrefetch<512>(readSector);
    hkpAgent1nSector * currentSector = input.m_input->m_spareAgentSector ? input.m_input->m_spareAgentSector : new hkpAgent1nSector;
    input.m_input->m_spareAgentSector = HK_NULL;
    int currentSectorIndex = 0;

    // Cache the two orientations of the bodies at the start of the step.
    bool initialized = false;
    void * readEnd;
    bool haveFlippedInput = false;
    hkpAgent3Input context;
    hkpAgent3Input initial; // Flipped input
    void * currentWrite;
    hkAgentNmMachineBodyTemp relative_transform;
    hkAgentNmMachineBodyTemp old_transform;

    bool inExtensionBuffer = false;
    int nextReadSectorIndex = 1;
    void * readData = readSector->getBegin();
    readEnd = readSector->getEnd();
    currentWrite = currentSector->getBegin();
    void * maximum = currentSector->getEndOfCapacity();
    int bytesUsedInCurrentSector = 0;
    __declspec(align(16)) hkUint8 extensionBuffer[hkAgent3::MAX_SIZE];
    enum { MAX_NUM_SECTORS = 1366 };

    // Merge the incoming keys with the existing agent stream in key order.
    for (;;)
    {
        hkShapeKeyPairLocal1n keys;
        modifiedBodyBPtr = &childBodyB;
        input.m_aTb = inputIn.m_aTb;
        if (!hits)
        {
            hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(readData);
            int size = entry->m_size;
            hkString::memCpy16NonEmpty(currentWrite, readData, size >> 4);
            readData = hkAddByteOffset(readData, size);
            keys = entry->m_shapeKeyPair;
        }
        else
        {
            hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(readData);
            keys.m_keyB = *hits;
            if (keys == entry->m_shapeKeyPair)
            {
                int size = entry->m_size;
                hkString::memCpy16NonEmpty(currentWrite, readData, size >> 4);
                readData = hkAddByteOffset(readData, size);
                ++hits;
            }
            else if (keys > entry->m_shapeKeyPair)
            {
                void * agentData = (entry->m_streamCommand & 6) == hkAgent3::STREAM_CALL_WITH_TIM ?
                    hkAddByteOffset(entry, sizeof(hkpAgent1nMachineTimEntry)) : hkAddByteOffset(entry, sizeof(hkpAgent1nMachineEntry));
                readData = hkAddByteOffset(readData, entry->m_size);
                dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, agentData, input.m_contactMgr, *output.m_constraintOwner.val(), dispatcher);
                goto advance;
            }
            else
            {
                if (input.m_input->m_filter->isCollisionEnabled(*input.m_input, *inputIn.m_bodyA, *inputIn.m_bodyB, *containerB, keys.m_keyB))
                {
                    if (hkMemoryStateIsOutOfMemory(18))
                    {
                        ++hits;
                        goto advance;
                    }
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    hkpShape const * shapeB = modifiedBodyBPtr->m_shape;
                    hkpShape const * shapeA = modifiedBodyAPtr->m_shape;
                    int state; // Flipped and unflipped stream commands differ by one.
                    hkPadSpu<hkUint8> transform(0);
                    modifiedBodyBPtr = hkAgentMachine_processTransformedShapes(modifiedBodyBPtr, cdBodiesB, data, height, transform);
                    shapeB = modifiedBodyBPtr->m_shape;
                    input.m_aTb.setMulInverseMul(modifiedBodyAPtr->getTransform(), modifiedBodyBPtr->getTransform());
                    hkpAgent1nMachineEntry * newEntry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    keys.writeTo(newEntry->m_shapeKeyPair);
                    newEntry->m_agentType = hkUint8(dispatcher->getAgent3Type(shapeA->getType(), shapeB->getType(), input.m_input->m_createPredictiveAgents));
                    newEntry->m_numContactPoints = 0;
                    hkpAgent3ProcessInput flippedInput;
                    hkpAgent3ProcessInput * createInput = &input;
                    state = 0;
                    if (dispatcher->getAgent3Symmetric(newEntry->m_agentType) == hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED)
                    {
                        state = 1;
                        createInput = &flippedInput;
                        hkAgent1nMachine_flipInput(input, flippedInput);
                    }
                    if (dispatcher->getAgent3SepNormalFunc(newEntry->m_agentType))
                    {
                        hkpAgent1nMachineTimEntry * agent = static_cast<hkpAgent1nMachineTimEntry *>(currentWrite);
                        agent->m_streamCommand = hkUint8(hkAgent3::STREAM_CALL_WITH_TIM + state) | transform;
                        agent->m_timeOfSeparatingNormal = -1.0f;
                        agent->m_separatingNormal.setZero4();
                        void * agentData = agent + 1;
                        void * end = dispatcher->getAgent3CreateFunc(agent->m_agentType)(*createInput, agent, agentData);
                        unsigned int size = hkGetByteOffset(agent, end);
                        agent->m_size = hkUint8(size);
#line 496
                        HK_ASSERT2(0xf0100404, size <= hkAgent3::MAX_SIZE, "Your agent's initial size is too big");
                    }
                    else
                    {
                        hkpAgent1nMachineEntry * agent = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                        agent->m_streamCommand = hkUint8(hkAgent3::STREAM_CALL + state) | transform;
                        void * agentData = agent + 1;
                        void * end = dispatcher->getAgent3CreateFunc(agent->m_agentType)(*createInput, agent, agentData);
                        unsigned int size = hkGetByteOffset(agent, end);
                        agent->m_size = hkUint8(size);
#line 508
                        HK_ASSERT2(0xf0100405, size <= hkAgent3::MAX_SIZE, "Your agent's initial size is too big");
                    }
                }
                else
                {
                    hkpAgent1nMachineEntry * agent = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    *reinterpret_cast<hkUint32 *>(agent) = 0;
                    keys.writeTo(agent->m_shapeKeyPair);
                    agent->m_size = sizeof(*agent);
                }
                ++hits;
            }
        }
        {
            bool transformed = false;
            int command = static_cast<hkpAgent1nMachineEntry *>(currentWrite)->m_streamCommand;
        dispatch:
            switch (command)
            {
            case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
                {
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    hkPadSpu<hkUint8> transformFlag(0);
                    modifiedBodyBPtr = hkAgentMachine_processTransformedShapes(modifiedBodyBPtr, cdBodiesB, data, height, transformFlag);
                    input.m_aTb.setMulInverseMul(modifiedBodyAPtr->getTransform(), modifiedBodyBPtr->getTransform());
                    command = hkUint8(command) & hkUint8(~hkAgent3::STREAM_TRANSFORM_FLAG);
                    transformed = true;
                    haveFlippedInput = false;
                    initialized = false;
                    goto dispatch;
                }
            case hkAgent3::STREAM_CALL_AGENT:
                {
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    void * agentData = entry + 1;
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    hkpCollisionAgent * agent = hkAgent3Bridge::getChildAgent(agentData);
                    agent->processCollision(*modifiedBodyAPtr, *modifiedBodyBPtr, *input.m_input, output);
                    currentWrite = hkAgent3Bridge::getAgentDataEnd(agentData);
                    break;
                }

            case hkAgent3::STREAM_CALL:
                {
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    void * agentData = entry + 1;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(input, entry, agentData, HK_NULL, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    break;
                }

            case hkAgent3::STREAM_CALL_FLIPPED:
                {
                    hkpAgent3ProcessInput flippedInput;
                    hkAgent1nMachine_flipInput(input, flippedInput);
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    float oldToi = output.m_toi.m_time;
                    void * agentData = entry + 1;
                    hkpProcessCdPoint * point = output.m_firstFreeContactPoint;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(flippedInput, entry, agentData, HK_NULL, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    while (point < output.m_firstFreeContactPoint)
                    {
                        point->m_contact.flip();
                        ++point;
                    }
                    if (oldToi != output.m_toi.m_time)
                        output.m_toi.flip();
                    break;
                }

            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
                {
                    hkpAgent3ProcessInput flippedInput;
                    hkAgent1nMachine_flipInput(input, flippedInput);
                    hkpAgent1nMachineTimEntry * entry = static_cast<hkpAgent1nMachineTimEntry *>(currentWrite);
                    float distAtT1;
                    if (entry->m_timeOfSeparatingNormal != flippedInput.m_input->m_stepInfo.m_startTime)
                    {
                        {
                            hkpCollisionQualityInfo * quality = flippedInput.m_input->m_collisionQualityInfo;
                            if (!quality->m_useContinuousPhysics.val())
                            {
                                entry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                                distAtT1 = 0.5f * quality->m_minSeparation;
                                entry->m_separatingNormal.setZero4();
                                entry->m_separatingNormal(3) = distAtT1;
                                goto processFlipped;
                            }
                            if (!haveFlippedInput)
                            {
                                haveFlippedInput = !transformed;
                                hkAgent1nMachine_initInputAtTime(flippedInput, old_transform, initial);
                                old_transform.m_bodyB.setShape(flippedInput.m_bodyB->getShape(), flippedInput.m_bodyB->m_shapeKey);
                            }
                            extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                            old_transform.m_bodyA.setShape(modifiedBodyBPtr->m_shape, modifiedBodyBPtr->m_shapeKey);
                            {
                                void * agentData = entry + 1;
                                dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(initial, entry, agentData, entry->m_separatingNormal);
                            }
                        }
                    }
                    entry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                    {
                        float tim = flippedInput.m_linearTimInfo.dot4xyz1(entry->m_separatingNormal);
                        distAtT1 = entry->m_separatingNormal(3) - tim;
                    }
                    if (distAtT1 >= flippedInput.m_input->getTolerance())
                    {
                        entry->m_separatingNormal(3) = distAtT1;
                        if (!entry->m_numContactPoints)
                        {
                            currentWrite = hkAddByteOffset(currentWrite, entry->m_size);
                        }
                        else
                        {
                            void * agentData = entry + 1;
                            currentWrite = dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, agentData, flippedInput.m_contactMgr, *output.m_constraintOwner.val());
                            entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                        }
                        ++numTim;
                        break;
                    }
                processFlipped:
                    flippedInput.m_distAtT1 = distAtT1;
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    hkpProcessCdPoint * point = output.m_firstFreeContactPoint;
                    float oldToi = output.m_toi.m_time;
                    void * agentData = entry + 1;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(flippedInput, entry, agentData, &entry->m_separatingNormal, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    while (point < output.m_firstFreeContactPoint)
                    {
                        point->m_contact.flip();
                        ++point;
                    }
                    if (oldToi != output.m_toi.m_time)
                        output.m_toi.flip();
                    break;
                }

            case hkAgent3::STREAM_CALL_WITH_TIM:
                {
                    hkpAgent1nMachineTimEntry * entry = static_cast<hkpAgent1nMachineTimEntry *>(currentWrite);
                    float distAtT1;
                    if (entry->m_timeOfSeparatingNormal != input.m_input->m_stepInfo.m_startTime)
                    {
                        if (entry->m_timeOfSeparatingNormal >= input.m_input->m_stepInfo.m_endTime)
                        {
                            float angularSpeed;
                            {
                                hkVector4 tim;
                                {
                                    float deltaTime = entry->m_timeOfSeparatingNormal - input.m_input->m_stepInfo.m_endTime;
                                    hkSweptTransformUtil::calcTimInfo(*input.m_bodyA->getMotionState(), *input.m_bodyB->getMotionState(), deltaTime, tim);
                                    float projected = tim.dot3(entry->m_separatingNormal);
                                    angularSpeed = tim(3);
                                    distAtT1 = entry->m_separatingNormal(3) + projected - angularSpeed;
                                }
                            }
                        }
                        else
                        {
                            hkpCollisionQualityInfo * quality = input.m_input->m_collisionQualityInfo;
                            if (!quality->m_useContinuousPhysics.val())
                            {
                                entry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                                distAtT1 = 0.1f * quality->m_minSeparation;
                                entry->m_separatingNormal.setZero4();
                                entry->m_separatingNormal(3) = distAtT1;
                                goto process;
                            }
                            if (!initialized)
                            {
                                initialized = !transformed;
                                hkAgent1nMachine_initInputAtTime(input, relative_transform, context);
                            }
                            extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                            relative_transform.m_bodyB.setShape(modifiedBodyBPtr->m_shape, modifiedBodyBPtr->m_shapeKey);
                            {
                                void * agentData = entry + 1;
                                dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(context, entry, agentData, entry->m_separatingNormal);
                            }
                        }
                    }
                    entry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                    {
                        float tim = input.m_linearTimInfo.dot4xyz1(entry->m_separatingNormal);
                        distAtT1 = entry->m_separatingNormal(3) - tim;
                    }
                    if (distAtT1 >= input.m_input->getTolerance())
                    {
                        entry->m_separatingNormal(3) = distAtT1;
                        if (!entry->m_numContactPoints)
                        {
                            currentWrite = hkAddByteOffset(currentWrite, entry->m_size);
                        }
                        else
                        {
                            void * agentData = entry + 1;
                            currentWrite = dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, agentData, input.m_contactMgr, *output.m_constraintOwner.val());
                            entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                        }
                        ++numTim;
                        break;
                    }
                process:
                    input.m_distAtT1 = distAtT1;
                    extractChildShapes(keys.m_keyB, containerB, shapeBufferB, childBodyB);
                    void * agentData = entry + 1;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(input, entry, agentData, &entry->m_separatingNormal, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    break;
                }

            case hkAgent3::STREAM_NULL:
                currentWrite = hkAddByteOffset(currentWrite, sizeof(hkpAgent1nMachineEntry));
                break;
            case hkAgent3::STREAM_END:
                currentWrite = hkAddByteOffset(currentWrite, sizeof(hkpAgent1nMachineEntry));
                break;
            default:
#line 847
                HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
            }
        }
    advance:
#line 854
        HK_ASSERT(0x2f958137, readData <= readEnd);
        if (readData == readEnd)
        {
            if (input.m_input->m_spareAgentSector)
                delete readSector;
            else
                input.m_input->m_spareAgentSector = readSector;
            if (nextReadSectorIndex < track->m_sectors.getSize())
            {
                readSector = track->m_sectors[nextReadSectorIndex];
                readData = readSector->getBegin();
                readEnd = readSector->getEnd();
                ++nextReadSectorIndex;
            }
            else
                break;
#line 914
            HK_ASSERT(0xf0346fde, nextReadSectorIndex <= MAX_NUM_SECTORS);
        }
        if (hkAddByteOffset(currentWrite, hkAgent3::MAX_SIZE) <= maximum)
            continue;

        // Stage the next entry if this sector cannot hold a maximum-sized agent.
        if (!inExtensionBuffer)
        {
            inExtensionBuffer = true;
            bytesUsedInCurrentSector = hkGetByteOffset(currentSector->getBegin(), currentWrite);
#line 930
            HK_ASSERT2(0xf0100405, bytesUsedInCurrentSector <= hkpAgent1nSector::NET_SECTOR_SIZE, "Overflow");
            currentWrite = extensionBuffer;
            maximum = hkAddByteOffset(extensionBuffer, sizeof(extensionBuffer));
            continue;
        }
        int bytesUsedInExtensionBuffer = hkGetByteOffset(extensionBuffer, currentWrite);
        {
            int remaining = currentSector->getCapacity() - bytesUsedInCurrentSector;
            if (bytesUsedInExtensionBuffer <= remaining)
            {
                void * destination = hkAddByteOffset(currentSector->getBegin(), bytesUsedInCurrentSector);
                hkString::memCpy16NonEmpty(destination, extensionBuffer, bytesUsedInExtensionBuffer >> 4);
                bytesUsedInCurrentSector += bytesUsedInExtensionBuffer;
                fixupPotentialContactPointers(extensionBuffer, destination, bytesUsedInExtensionBuffer, output.m_potentialContacts);
                if (bytesUsedInCurrentSector < currentSector->getCapacity())
                {
                    currentWrite = extensionBuffer;
                    continue;
                }
                inExtensionBuffer = false;
                currentWrite = HK_NULL;
                maximum = HK_NULL;
            }
        }
        currentSector->m_bytesAllocated = bytesUsedInCurrentSector;
        if (currentSectorIndex >= nextReadSectorIndex)
        {
            track->m_sectors.expandAt(nextReadSectorIndex, 1);
            ++nextReadSectorIndex;
        }
        track->m_sectors[currentSectorIndex] = currentSector;
#line 984
        HK_ASSERT(0xf0346fde, currentSectorIndex < MAX_NUM_SECTORS);
        ++currentSectorIndex;
        currentSector = input.m_input->m_spareAgentSector ? input.m_input->m_spareAgentSector : new hkpAgent1nSector;
        input.m_input->m_spareAgentSector = HK_NULL;
        currentWrite = currentSector->getBegin();
        maximum = currentSector->getEndOfCapacity();
        if (inExtensionBuffer)
        {
            hkString::memCpy16NonEmpty(currentWrite, extensionBuffer, bytesUsedInExtensionBuffer >> 4);
            fixupPotentialContactPointers(extensionBuffer, currentWrite, bytesUsedInExtensionBuffer, output.m_potentialContacts);
            currentWrite = hkAddByteOffset(currentWrite, bytesUsedInExtensionBuffer);
            inExtensionBuffer = false;
        }
    }
    if (!inExtensionBuffer)
        bytesUsedInCurrentSector = hkGetByteOffset(currentSector->getBegin(), currentWrite);
    else
    {
        hkpProcessCollisionOutput::PotentialInfo * pending;
        void * destination;
        {
            int bytesUsedInExtensionBuffer = hkGetByteOffset(extensionBuffer, currentWrite);
#line 1043
            HK_ASSERT(0xf034defe, bytesUsedInExtensionBuffer==16);
            destination = hkAddByteOffset(currentSector->getBegin(), bytesUsedInCurrentSector);
            hkString::memCpy16NonEmpty(destination, extensionBuffer, bytesUsedInExtensionBuffer >> 4);
            pending = output.m_potentialContacts;
            if (pending && pending->m_firstFreePotentialContact > pending->m_potentialContacts)
            {
                hkpProcessCollisionOutput::PotentialInfo::ContactRef * entry = pending->m_firstFreePotentialContact - 1;
                long offset = hkGetByteOffset(extensionBuffer, entry->m_agentEntry);
                if (offset >= 0 && offset < bytesUsedInExtensionBuffer)
                {
#line 1064
                    HK_ASSERT2(0xad000000, false, "We should never hit this ?");
                    entry->m_agentEntry = static_cast<hkpAgentEntry *>(hkAddByteOffset(destination, offset));
                    entry->m_agentData = hkAddByteOffset(destination, hkGetByteOffset(extensionBuffer, entry->m_agentData));
                }
            }
            bytesUsedInCurrentSector += bytesUsedInExtensionBuffer;
        }
    }
#line 1074
    HK_ASSERT(0x02d141c6, bytesUsedInCurrentSector <= hkpAgent1nSector::NET_SECTOR_SIZE);
    currentSector->m_bytesAllocated = bytesUsedInCurrentSector;
    track->m_sectors.setSize(currentSectorIndex + 1);
    track->m_sectors[currentSectorIndex] = currentSector;
#line 1084
    HK_ASSERT(0xf0346fde, currentSectorIndex <= MAX_NUM_SECTORS);
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::AddValueCommand * command = reinterpret_cast<hkMonitorStream::AddValueCommand *>(stream.getEnd());
            command->m_commandAndMonitor = "MinumTim";
            command->m_value = float(numTim);
            stream.setEnd(reinterpret_cast<char *>(command + 1));
        }
    }
#line 1102
    HK_ASSERT2(0xad983433, inputIn.m_bodyB == childBodyB.getParent(), "Wrong body in input.");
    input.m_bodyB = inputIn.m_bodyB;
    input.m_aTb = inputIn.m_aTb;
    if (output.m_potentialContacts && output.m_potentialContacts->m_firstFreePotentialContact > output.m_potentialContacts->m_potentialContacts)
        hkAgent1nMachine_Weld(input, containerB, output);
    output.m_potentialContacts = buffer;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent3/Machine/1n/hkpAgent1nMachineProcess.cpp"
extern "C" void hkAgentNmMachine_Process(hkpAgent1nTrack * track, hkpAgent3ProcessInput const & inputIn, hkpShapeContainer const * containerA,
    hkpShapeContainer const * containerB, hkShapeKeyPair const * hits, hkpProcessCollisionOutput & output)
{
    hkMath::prefetch128(track->m_sectors.begin());
    hkpAgent3ProcessInput input;
    hkString::memCpy16NonEmpty(&input, &inputIn, sizeof(input) / 16);
    __declspec(align(16)) hkpShapeBuffer shapeBufferA;
    hkShapeKeyPairLocalNm match;
    match.m_keyA = HK_INVALID_SHAPE_KEY;
    match.m_keyB = HK_INVALID_SHAPE_KEY;
    hkpCollisionDispatcher * dispatcher = input.m_input->m_dispatcher;

    // Keep one motion state and child body per level of nested transform shapes.
    const int height = 4;
    hkMotionState target_transform[height];
    hkMotionState motionStates[height];
    hkpCdBody cdBodiesB[height];
    hkpCdBody data[height]; // Body A child bodies
    hkPadSpu<hkpCdBody const *> & modifiedBodyBPtr = input.m_bodyB;
    hkPadSpu<hkpCdBody const *> & modifiedBodyAPtr = input.m_bodyA;
    hkpCdBody childBodyB(inputIn.m_bodyB);
    modifiedBodyBPtr = &childBodyB;
    __declspec(align(16)) hkpShapeBuffer shapeBufferB;
    hkpCdBody childBodyA(inputIn.m_bodyA);
    modifiedBodyAPtr = &childBodyA;

    int numTim = 0;
    hkpAgent1nSector * readSector = track->m_sectors[0];
    hkMath::forcePrefetch<512>(readSector);
    hkpAgent1nSector * currentSector = input.m_input->m_spareAgentSector ? input.m_input->m_spareAgentSector : new hkpAgent1nSector;
    input.m_input->m_spareAgentSector = HK_NULL;
    int currentSectorIndex = 0;

    // Cache the two orientations of the bodies at the start of the step.
    bool initialized = false;
    void * readEnd;
    bool haveFlippedInput = false;
    hkpAgent3Input context;
    hkpAgent3Input initial; // Flipped input
    void * currentWrite;
    hkAgentNmMachineBodyTemp relative_transform;
    hkAgentNmMachineBodyTemp old_transform;

    bool inExtensionBuffer = false;
    int nextReadSectorIndex = 1;
    void * readData = readSector->getBegin();
    readEnd = readSector->getEnd();
    currentWrite = currentSector->getBegin();
    void * maximum = currentSector->getEndOfCapacity();
    int bytesUsedInCurrentSector = 0;
    __declspec(align(16)) hkUint8 extensionBuffer[hkAgent3::MAX_SIZE];
    enum { MAX_NUM_SECTORS = 1366 };

    // Merge the incoming keys with the existing agent stream in key order.
    for (;;)
    {
        hkShapeKeyPairLocalNm keys;
        modifiedBodyBPtr = &childBodyB;
        modifiedBodyAPtr = &childBodyA;
        input.m_aTb = inputIn.m_aTb;
        if (!hits)
        {
            hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(readData);
            int size = entry->m_size;
            hkString::memCpy16NonEmpty(currentWrite, readData, size >> 4);
            readData = hkAddByteOffset(readData, size);
            keys = entry->m_shapeKeyPair;
        }
        else
        {
            hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(readData);
            keys = *hits;
            if (keys == entry->m_shapeKeyPair)
            {
                int size = entry->m_size;
                hkString::memCpy16NonEmpty(currentWrite, readData, size >> 4);
                readData = hkAddByteOffset(readData, size);
                ++hits;
            }
            else if (keys > entry->m_shapeKeyPair)
            {
                void * agentData = (entry->m_streamCommand & 6) == hkAgent3::STREAM_CALL_WITH_TIM ?
                    hkAddByteOffset(entry, sizeof(hkpAgent1nMachineTimEntry)) : hkAddByteOffset(entry, sizeof(hkpAgent1nMachineEntry));
                readData = hkAddByteOffset(readData, entry->m_size);
                dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, agentData, input.m_contactMgr, *output.m_constraintOwner.val(), dispatcher);
                goto advance;
            }
            else
            {
                if (input.m_input->m_filter->isCollisionEnabled(*input.m_input, *inputIn.m_bodyA, *inputIn.m_bodyB, *containerA, *containerB, keys.m_keyA, keys.m_keyB))
                {
                    if (hkMemoryStateIsOutOfMemory(18))
                    {
                        ++hits;
                        goto advance;
                    }
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    hkpShape const * shapeB = modifiedBodyBPtr->m_shape;
                    hkpShape const * shapeA = modifiedBodyAPtr->m_shape;
                    int state; // Flipped and unflipped stream commands differ by one.
                    hkPadSpu<hkUint8> transform(0);
                    modifiedBodyBPtr = hkAgentMachine_processTransformedShapes(modifiedBodyBPtr, cdBodiesB, target_transform, height, transform);
                    shapeB = modifiedBodyBPtr->m_shape;
                    modifiedBodyAPtr = hkAgentMachine_processTransformedShapes(modifiedBodyAPtr, data, motionStates, height, transform);
                    shapeA = modifiedBodyAPtr->m_shape;
                    input.m_aTb.setMulInverseMul(modifiedBodyAPtr->getTransform(), modifiedBodyBPtr->getTransform());
                    hkpAgent1nMachineEntry * newEntry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    keys.writeTo(newEntry->m_shapeKeyPair);
                    newEntry->m_agentType = hkUint8(dispatcher->getAgent3Type(shapeA->getType(), shapeB->getType(), input.m_input->m_createPredictiveAgents));
                    newEntry->m_numContactPoints = 0;
                    hkpAgent3ProcessInput flippedInput;
                    hkpAgent3ProcessInput * createInput = &input;
                    state = 0;
                    if (dispatcher->getAgent3Symmetric(newEntry->m_agentType) == hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED)
                    {
                        state = 1;
                        createInput = &flippedInput;
                        hkAgent1nMachine_flipInput(input, flippedInput);
                    }
                    if (dispatcher->getAgent3SepNormalFunc(newEntry->m_agentType))
                    {
                        hkpAgent1nMachineTimEntry * agent = static_cast<hkpAgent1nMachineTimEntry *>(currentWrite);
                        agent->m_streamCommand = hkUint8(hkAgent3::STREAM_CALL_WITH_TIM + state) | transform;
                        agent->m_timeOfSeparatingNormal = -1.0f;
                        agent->m_separatingNormal.setZero4();
                        void * agentData = agent + 1;
                        void * end = dispatcher->getAgent3CreateFunc(agent->m_agentType)(*createInput, agent, agentData);
                        unsigned int size = hkGetByteOffset(agent, end);
                        agent->m_size = hkUint8(size);
#line 496
                        HK_ASSERT2(0xf0100404, size <= hkAgent3::MAX_SIZE, "Your agent's initial size is too big");
                    }
                    else
                    {
                        hkpAgent1nMachineEntry * agent = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                        agent->m_streamCommand = hkUint8(hkAgent3::STREAM_CALL + state) | transform;
                        void * agentData = agent + 1;
                        void * end = dispatcher->getAgent3CreateFunc(agent->m_agentType)(*createInput, agent, agentData);
                        unsigned int size = hkGetByteOffset(agent, end);
                        agent->m_size = hkUint8(size);
#line 508
                        HK_ASSERT2(0xf0100405, size <= hkAgent3::MAX_SIZE, "Your agent's initial size is too big");
                    }
                }
                else
                {
                    hkpAgent1nMachineEntry * agent = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    *reinterpret_cast<hkUint32 *>(agent) = 0;
                    keys.writeTo(agent->m_shapeKeyPair);
                    agent->m_size = sizeof(*agent);
                }
                ++hits;
            }
        }
        {
            bool transformed = false;
            int command = static_cast<hkpAgent1nMachineEntry *>(currentWrite)->m_streamCommand;
        dispatch:
            switch (command)
            {
            case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
                {
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    hkPadSpu<hkUint8> transformFlag(0);
                    modifiedBodyBPtr = hkAgentMachine_processTransformedShapes(modifiedBodyBPtr, cdBodiesB, target_transform, height, transformFlag);
                    modifiedBodyAPtr = hkAgentMachine_processTransformedShapes(modifiedBodyAPtr, data, motionStates, height, transformFlag);
                    input.m_aTb.setMulInverseMul(modifiedBodyAPtr->getTransform(), modifiedBodyBPtr->getTransform());
                    command = hkUint8(command) & hkUint8(~hkAgent3::STREAM_TRANSFORM_FLAG);
                    transformed = true;
                    haveFlippedInput = false;
                    initialized = false;
                    goto dispatch;
                }
            case hkAgent3::STREAM_CALL_AGENT:
                {
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    void * agentData = entry + 1;
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    hkpCollisionAgent * agent = hkAgent3Bridge::getChildAgent(agentData);
                    agent->processCollision(*modifiedBodyAPtr, *modifiedBodyBPtr, *input.m_input, output);
                    currentWrite = hkAgent3Bridge::getAgentDataEnd(agentData);
                    break;
                }

            case hkAgent3::STREAM_CALL:
                {
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    void * agentData = entry + 1;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(input, entry, agentData, HK_NULL, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    break;
                }

            case hkAgent3::STREAM_CALL_FLIPPED:
                {
                    hkpAgent3ProcessInput flippedInput;
                    hkAgent1nMachine_flipInput(input, flippedInput);
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    float oldToi = output.m_toi.m_time;
                    void * agentData = entry + 1;
                    hkpProcessCdPoint * point = output.m_firstFreeContactPoint;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(flippedInput, entry, agentData, HK_NULL, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    while (point < output.m_firstFreeContactPoint)
                    {
                        point->m_contact.flip();
                        ++point;
                    }
                    if (oldToi != output.m_toi.m_time)
                        output.m_toi.flip();
                    break;
                }

            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
                {
                    hkpAgent3ProcessInput flippedInput;
                    hkAgent1nMachine_flipInput(input, flippedInput);
                    hkpAgent1nMachineTimEntry * entry = static_cast<hkpAgent1nMachineTimEntry *>(currentWrite);
                    float distAtT1;
                    if (entry->m_timeOfSeparatingNormal != flippedInput.m_input->m_stepInfo.m_startTime)
                    {
                        {
                            hkpCollisionQualityInfo * quality = flippedInput.m_input->m_collisionQualityInfo;
                            if (!quality->m_useContinuousPhysics.val())
                            {
                                entry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                                distAtT1 = 0.5f * quality->m_minSeparation;
                                entry->m_separatingNormal.setZero4();
                                entry->m_separatingNormal(3) = distAtT1;
                                goto processFlipped;
                            }
                            if (!haveFlippedInput)
                            {
                                haveFlippedInput = !transformed;
                                hkAgent1nMachine_initInputAtTime(flippedInput, old_transform, initial);
                                old_transform.m_bodyB.setShape(flippedInput.m_bodyB->getShape(), flippedInput.m_bodyB->m_shapeKey);
                            }
                            extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                            old_transform.m_bodyA.setShape(modifiedBodyBPtr->m_shape, modifiedBodyBPtr->m_shapeKey);
                            old_transform.m_bodyB.setShape(modifiedBodyAPtr->m_shape, modifiedBodyAPtr->m_shapeKey);
                            {
                                void * agentData = entry + 1;
                                dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(initial, entry, agentData, entry->m_separatingNormal);
                            }
                        }
                    }
                    entry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                    {
                        float tim = flippedInput.m_linearTimInfo.dot4xyz1(entry->m_separatingNormal);
                        distAtT1 = entry->m_separatingNormal(3) - tim;
                    }
                    if (distAtT1 >= flippedInput.m_input->getTolerance())
                    {
                        entry->m_separatingNormal(3) = distAtT1;
                        if (!entry->m_numContactPoints)
                        {
                            currentWrite = hkAddByteOffset(currentWrite, entry->m_size);
                        }
                        else
                        {
                            void * agentData = entry + 1;
                            currentWrite = dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, agentData, flippedInput.m_contactMgr, *output.m_constraintOwner.val());
                            entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                        }
                        ++numTim;
                        break;
                    }
                processFlipped:
                    flippedInput.m_distAtT1 = distAtT1;
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    hkpProcessCdPoint * point = output.m_firstFreeContactPoint;
                    float oldToi = output.m_toi.m_time;
                    void * agentData = entry + 1;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(flippedInput, entry, agentData, &entry->m_separatingNormal, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    while (point < output.m_firstFreeContactPoint)
                    {
                        point->m_contact.flip();
                        ++point;
                    }
                    if (oldToi != output.m_toi.m_time)
                        output.m_toi.flip();
                    break;
                }

            case hkAgent3::STREAM_CALL_WITH_TIM:
                {
                    hkpAgent1nMachineTimEntry * entry = static_cast<hkpAgent1nMachineTimEntry *>(currentWrite);
                    float distAtT1;
                    if (entry->m_timeOfSeparatingNormal != input.m_input->m_stepInfo.m_startTime)
                    {
                        if (entry->m_timeOfSeparatingNormal >= input.m_input->m_stepInfo.m_endTime)
                        {
                            float angularSpeed;
                            {
                                hkVector4 tim;
                                {
                                    float deltaTime = entry->m_timeOfSeparatingNormal - input.m_input->m_stepInfo.m_endTime;
                                    hkSweptTransformUtil::calcTimInfo(*input.m_bodyA->getMotionState(), *input.m_bodyB->getMotionState(), deltaTime, tim);
                                    float projected = tim.dot3(entry->m_separatingNormal);
                                    angularSpeed = tim(3);
                                    distAtT1 = entry->m_separatingNormal(3) + projected - angularSpeed;
                                }
                            }
                        }
                        else
                        {
                            hkpCollisionQualityInfo * quality = input.m_input->m_collisionQualityInfo;
                            if (!quality->m_useContinuousPhysics.val())
                            {
                                entry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                                distAtT1 = 0.1f * quality->m_minSeparation;
                                entry->m_separatingNormal.setZero4();
                                entry->m_separatingNormal(3) = distAtT1;
                                goto process;
                            }
                            if (!initialized)
                            {
                                initialized = !transformed;
                                hkAgent1nMachine_initInputAtTime(input, relative_transform, context);
                            }
                            extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                            relative_transform.m_bodyB.setShape(modifiedBodyBPtr->m_shape, modifiedBodyBPtr->m_shapeKey);
                            relative_transform.m_bodyA.setShape(modifiedBodyAPtr->m_shape, modifiedBodyAPtr->m_shapeKey);
                            {
                                void * agentData = entry + 1;
                                dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(context, entry, agentData, entry->m_separatingNormal);
                            }
                        }
                    }
                    entry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                    {
                        float tim = input.m_linearTimInfo.dot4xyz1(entry->m_separatingNormal);
                        distAtT1 = entry->m_separatingNormal(3) - tim;
                    }
                    if (distAtT1 >= input.m_input->getTolerance())
                    {
                        entry->m_separatingNormal(3) = distAtT1;
                        if (!entry->m_numContactPoints)
                        {
                            currentWrite = hkAddByteOffset(currentWrite, entry->m_size);
                        }
                        else
                        {
                            void * agentData = entry + 1;
                            currentWrite = dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, agentData, input.m_contactMgr, *output.m_constraintOwner.val());
                            entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                        }
                        ++numTim;
                        break;
                    }
                process:
                    input.m_distAtT1 = distAtT1;
                    extractChildShapes(keys, match, containerA, containerB, shapeBufferA, shapeBufferB, childBodyA, childBodyB);
                    void * agentData = entry + 1;
                    currentWrite = dispatcher->getAgent3ProcessFunc(entry->m_agentType)(input, entry, agentData, &entry->m_separatingNormal, output);
                    entry->m_size = hkUint8(hkGetByteOffset(entry, currentWrite));
                    break;
                }

            case hkAgent3::STREAM_NULL:
                currentWrite = hkAddByteOffset(currentWrite, sizeof(hkpAgent1nMachineEntry));
                break;
            case hkAgent3::STREAM_END:
                currentWrite = hkAddByteOffset(currentWrite, sizeof(hkpAgent1nMachineEntry));
                break;
            default:
#line 847
                HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
            }
        }
    advance:
#line 854
        HK_ASSERT(0x2f958137, readData <= readEnd);
        if (readData == readEnd)
        {
            if (input.m_input->m_spareAgentSector)
                delete readSector;
            else
                input.m_input->m_spareAgentSector = readSector;
            if (nextReadSectorIndex < track->m_sectors.getSize())
            {
                readSector = track->m_sectors[nextReadSectorIndex];
                readData = readSector->getBegin();
                readEnd = readSector->getEnd();
                ++nextReadSectorIndex;
            }
            else
                break;
#line 914
            HK_ASSERT(0xf0346fde, nextReadSectorIndex <= MAX_NUM_SECTORS);
        }
        if (hkAddByteOffset(currentWrite, hkAgent3::MAX_SIZE) <= maximum)
            continue;

        // Stage the next entry if this sector cannot hold a maximum-sized agent.
        if (!inExtensionBuffer)
        {
            inExtensionBuffer = true;
            bytesUsedInCurrentSector = hkGetByteOffset(currentSector->getBegin(), currentWrite);
#line 930
            HK_ASSERT2(0xf0100405, bytesUsedInCurrentSector <= hkpAgent1nSector::NET_SECTOR_SIZE, "Overflow");
            currentWrite = extensionBuffer;
            maximum = hkAddByteOffset(extensionBuffer, sizeof(extensionBuffer));
            continue;
        }
        int bytesUsedInExtensionBuffer = hkGetByteOffset(extensionBuffer, currentWrite);
        {
            int remaining = currentSector->getCapacity() - bytesUsedInCurrentSector;
            if (bytesUsedInExtensionBuffer <= remaining)
            {
                void * destination = hkAddByteOffset(currentSector->getBegin(), bytesUsedInCurrentSector);
                hkString::memCpy16NonEmpty(destination, extensionBuffer, bytesUsedInExtensionBuffer >> 4);
                bytesUsedInCurrentSector += bytesUsedInExtensionBuffer;
                if (bytesUsedInCurrentSector < currentSector->getCapacity())
                {
                    currentWrite = extensionBuffer;
                    continue;
                }
                inExtensionBuffer = false;
                currentWrite = HK_NULL;
                maximum = HK_NULL;
            }
        }
        currentSector->m_bytesAllocated = bytesUsedInCurrentSector;
        if (currentSectorIndex >= nextReadSectorIndex)
        {
            track->m_sectors.expandAt(nextReadSectorIndex, 1);
            ++nextReadSectorIndex;
        }
        track->m_sectors[currentSectorIndex] = currentSector;
#line 984
        HK_ASSERT(0xf0346fde, currentSectorIndex < MAX_NUM_SECTORS);
        ++currentSectorIndex;
        currentSector = input.m_input->m_spareAgentSector ? input.m_input->m_spareAgentSector : new hkpAgent1nSector;
        input.m_input->m_spareAgentSector = HK_NULL;
        currentWrite = currentSector->getBegin();
        maximum = currentSector->getEndOfCapacity();
        if (inExtensionBuffer)
        {
            hkString::memCpy16NonEmpty(currentWrite, extensionBuffer, bytesUsedInExtensionBuffer >> 4);
            currentWrite = hkAddByteOffset(currentWrite, bytesUsedInExtensionBuffer);
            inExtensionBuffer = false;
        }
    }
    if (!inExtensionBuffer)
        bytesUsedInCurrentSector = hkGetByteOffset(currentSector->getBegin(), currentWrite);
    else
    {
        void * destination;
        {
            int bytesUsedInExtensionBuffer = hkGetByteOffset(extensionBuffer, currentWrite);
#line 1043
            HK_ASSERT(0xf034defe, bytesUsedInExtensionBuffer==16);
            destination = hkAddByteOffset(currentSector->getBegin(), bytesUsedInCurrentSector);
            hkString::memCpy16NonEmpty(destination, extensionBuffer, bytesUsedInExtensionBuffer >> 4);
            bytesUsedInCurrentSector += bytesUsedInExtensionBuffer;
        }
    }
#line 1074
    HK_ASSERT(0x02d141c6, bytesUsedInCurrentSector <= hkpAgent1nSector::NET_SECTOR_SIZE);
    currentSector->m_bytesAllocated = bytesUsedInCurrentSector;
    track->m_sectors.setSize(currentSectorIndex + 1);
    track->m_sectors[currentSectorIndex] = currentSector;
#line 1084
    HK_ASSERT(0xf0346fde, currentSectorIndex <= MAX_NUM_SECTORS);
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::AddValueCommand * command = reinterpret_cast<hkMonitorStream::AddValueCommand *>(stream.getEnd());
            command->m_commandAndMonitor = "MinumTim";
            command->m_value = float(numTim);
            stream.setEnd(reinterpret_cast<char *>(command + 1));
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkAgent1nMachine_Process;
// void hkAgent1nMachine_initInputAtTime(struct hkpAgent3Input &, struct hkAgentNmMachineBodyTemp &, struct hkpAgent3Input &);
// void hkAgent1nMachine_flipInput(struct hkpAgent3ProcessInput &, struct hkpAgent3ProcessInput &);
// void extractChildShapes(unsigned int, class hkpShapeContainer const *, char (&)[512], class hkpCdBody &);
// void fixupPotentialContactPointers(unsigned char const *, void *, int, struct hkpProcessCollisionOutput::PotentialInfo *);
// hkAgentNmMachine_Process;
// void extractChildShapes(class hkShapeKeyPairLocalNm const &, class hkShapeKeyPairLocalNm &, class hkpShapeContainer const *, class hkpShapeContainer const *, char (&)[512], char (&)[512], class hkpCdBody &, class hkpCdBody &);
// public: void hkContactPoint::flip(void);
// public: bool hkShapeKeyPairLocal1n::operator==(class hkShapeKeyPair const &);
// public: bool hkShapeKeyPairLocal1n::operator>(class hkShapeKeyPair const &);
// public: void hkShapeKeyPairLocal1n::operator=(class hkShapeKeyPair const &);
// public: void hkShapeKeyPairLocal1n::writeTo(class hkShapeKeyPair &);
// public: hkAgentNmMachineBodyTemp::hkAgentNmMachineBodyTemp(void);
// public: hkShapeKeyPairLocal1n::hkShapeKeyPairLocal1n(void);
// public: bool hkShapeKeyPairLocalNm::operator==(class hkShapeKeyPair const &);
// public: bool hkShapeKeyPairLocalNm::operator>(class hkShapeKeyPair const &);
// public: void hkShapeKeyPairLocalNm::operator=(class hkShapeKeyPair const &);
// public: void hkShapeKeyPairLocalNm::writeTo(class hkShapeKeyPair &);
// public: hkShapeKeyPairLocalNm::hkShapeKeyPairLocalNm(void);
// public: void hkpProcessCollisionOutput::PotentialInfo::reset(void);
// public: unsigned char hkPadSpu<unsigned char>::operator unsigned char(void) const;
// public: unsigned char hkPadSpu<unsigned char>::val(void) const;
// void hkMath::forcePrefetch<512>(void const *);

//hkAgent1nMachine_Process
//{
//    mangled_ppc("hkAgent1nMachine_Process");
//};

//void hkAgent1nMachine_initInputAtTime(struct hkpAgent3Input &, struct hkAgentNmMachineBodyTemp &, struct hkpAgent3Input &)
//{
//    mangled_ppc("?hkAgent1nMachine_initInputAtTime@@YAXAAUhkpAgent3Input@@AAUhkAgentNmMachineBodyTemp@@0@Z");
//};

//void hkAgent1nMachine_flipInput(struct hkpAgent3ProcessInput &, struct hkpAgent3ProcessInput &)
//{
//    mangled_ppc("?hkAgent1nMachine_flipInput@@YAXAAUhkpAgent3ProcessInput@@0@Z");
//};

//void extractChildShapes(unsigned int, class hkpShapeContainer const *, char (&)[512], class hkpCdBody &)
//{
//    mangled_ppc("?extractChildShapes@@YAXIPBVhkpShapeContainer@@AAY0CAA@DAAVhkpCdBody@@@Z");
//};

//void fixupPotentialContactPointers(unsigned char const *, void *, int, struct hkpProcessCollisionOutput::PotentialInfo *)
//{
//    mangled_ppc("?fixupPotentialContactPointers@@YAXPBEPAXHPAUPotentialInfo@hkpProcessCollisionOutput@@@Z");
//};

//hkAgentNmMachine_Process
//{
//    mangled_ppc("hkAgentNmMachine_Process");
//};

//void extractChildShapes(class hkShapeKeyPairLocalNm const &, class hkShapeKeyPairLocalNm &, class hkpShapeContainer const *, class hkpShapeContainer const *, char (&)[512], char (&)[512], class hkpCdBody &, class hkpCdBody &)
//{
//    mangled_ppc("?extractChildShapes@@YAXABVhkShapeKeyPairLocalNm@@AAV1@PBVhkpShapeContainer@@2AAY0CAA@D3AAVhkpCdBody@@4@Z");
//};

//public: void hkContactPoint::flip(void)
//{
//    mangled_ppc("?flip@hkContactPoint@@QAAXXZ");
//};

//public: bool hkShapeKeyPairLocal1n::operator==(class hkShapeKeyPair const &)
//{
//    mangled_ppc("??8hkShapeKeyPairLocal1n@@QAA_NABVhkShapeKeyPair@@@Z");
//};

//public: bool hkShapeKeyPairLocal1n::operator>(class hkShapeKeyPair const &)
//{
//    mangled_ppc("??OhkShapeKeyPairLocal1n@@QAA_NABVhkShapeKeyPair@@@Z");
//};

//public: void hkShapeKeyPairLocal1n::operator=(class hkShapeKeyPair const &)
//{
//    mangled_ppc("??4hkShapeKeyPairLocal1n@@QAAXABVhkShapeKeyPair@@@Z");
//};

//public: void hkShapeKeyPairLocal1n::writeTo(class hkShapeKeyPair &)
//{
//    mangled_ppc("?writeTo@hkShapeKeyPairLocal1n@@QAAXAAVhkShapeKeyPair@@@Z");
//};

//public: hkAgentNmMachineBodyTemp::hkAgentNmMachineBodyTemp(void)
//{
//    mangled_ppc("??0hkAgentNmMachineBodyTemp@@QAA@XZ");
//};

//public: hkShapeKeyPairLocal1n::hkShapeKeyPairLocal1n(void)
//{
//    mangled_ppc("??0hkShapeKeyPairLocal1n@@QAA@XZ");
//};

//public: bool hkShapeKeyPairLocalNm::operator==(class hkShapeKeyPair const &)
//{
//    mangled_ppc("??8hkShapeKeyPairLocalNm@@QAA_NABVhkShapeKeyPair@@@Z");
//};

//public: bool hkShapeKeyPairLocalNm::operator>(class hkShapeKeyPair const &)
//{
//    mangled_ppc("??OhkShapeKeyPairLocalNm@@QAA_NABVhkShapeKeyPair@@@Z");
//};

//public: void hkShapeKeyPairLocalNm::operator=(class hkShapeKeyPair const &)
//{
//    mangled_ppc("??4hkShapeKeyPairLocalNm@@QAAXABVhkShapeKeyPair@@@Z");
//};

//public: void hkShapeKeyPairLocalNm::writeTo(class hkShapeKeyPair &)
//{
//    mangled_ppc("?writeTo@hkShapeKeyPairLocalNm@@QAAXAAVhkShapeKeyPair@@@Z");
//};

//public: hkShapeKeyPairLocalNm::hkShapeKeyPairLocalNm(void)
//{
//    mangled_ppc("??0hkShapeKeyPairLocalNm@@QAA@XZ");
//};

//public: void hkpProcessCollisionOutput::PotentialInfo::reset(void)
//{
//    mangled_ppc("?reset@PotentialInfo@hkpProcessCollisionOutput@@QAAXXZ");
//};

//public: unsigned char hkPadSpu<unsigned char>::operator unsigned char(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@E@@QBAEXZ");
//};

//public: unsigned char hkPadSpu<unsigned char>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@E@@QBAEXZ");
//};

//void hkMath::forcePrefetch<512>(void const *)
//{
//    mangled_ppc("??$forcePrefetch@$0CAA@@hkMath@@YAXPBX@Z");
//};

