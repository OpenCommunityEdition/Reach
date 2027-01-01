#pragma once

/* ---------- definitions */

#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticGetPenetrations(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input,
    hkpCdBodyPairCollector & collector)
{
    hkpSymmetricAgentFlipBodyCollector flipped(collector);
    Agent::staticGetPenetrations(bodyB, bodyA, input, flipped);
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticGetClosestPoints(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input,
    hkpCdPointCollector & collector)
{
    hkpSymmetricAgentFlipCollector flipped(collector);
    Agent::staticGetClosestPoints(bodyB, bodyA, input, flipped);
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticLinearCast(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpLinearCastCollisionInput & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkpSymmetricAgentFlipCastCollector flipped(input.m_path, collector);
    if (startCollector)
    {
        hkpSymmetricAgentFlipCastCollector flippedStart(input.m_path, *startCollector);
        Agent::staticLinearCast(bodyB, bodyA, flippedInput, flipped, &flippedStart);
    }
    else
    {
        Agent::staticLinearCast(bodyB, bodyA, flippedInput, flipped, HK_NULL);
    }
}

