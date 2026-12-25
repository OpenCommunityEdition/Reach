#pragma once
#ifndef __LOGIC_MATCHMAKING_DESIRABILITY_H__
#define __LOGIC_MATCHMAKING_DESIRABILITY_H__

/* ---------- headers */

#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

/* ---------- definitions */

struct s_matchmaking_gather_party_properties
{
    long m_unknown_00[2]; // 0x0
    s_matchmaking_session_properties session_properties; // 0x8
}; // 0x1DC

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_DESIRABILITY_H__

