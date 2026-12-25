#pragma once
#ifndef __NETWORK_ARBITRATION_H__
#define __NETWORK_ARBITRATION_H__

/* ---------- headers */

#include "omaha\networking\online\online_arbitration_xenon.h"

/* ---------- constants */

enum e_network_arbitration_status
{
    _network_arbitration_status_none = 0,
    _network_arbitration_status_registration_in_progress = 1,
    _network_arbitration_status_registered = 2,
    _network_arbitration_status_registration_failed = 3,
    k_network_arbitration_status_count = 4,
};

/* ---------- definitions */

struct s_network_arbitration_globals
{
    bool initialized;
    long arbitration_managed_session_index;
    e_network_arbitration_status arbitration_status;
    s_arbitration_registration_result registration_result;
};

/* ---------- prototypes */

extern bool network_arbitration_initialize(void);
extern void network_arbitration_destory(void);
extern void network_arbitration_update(void);
extern e_network_arbitration_status network_arbitration_get_status(void);
extern bool network_arbitration_initiate(long managed_session_index, unsigned __int64 nonce);
extern bool network_arbitration_get_results(long managed_session_index, s_arbitration_registration_result * registration_result);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_ARBITRATION_H__
