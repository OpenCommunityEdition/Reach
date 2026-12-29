#pragma once
#ifndef __ONLINE_ARBITRATION_XENON_H__
#define __ONLINE_ARBITRATION_XENON_H__

/* ---------- headers */

#include "omaha\cseries\async_xoverlapped.h"

/* ---------- constants */

enum e_online_arbitration_registration_status
{
    _online_arbitration_registration_none = 0,
    _online_arbitration_registration_in_progress = 1,
    _online_arbitration_registration_complete_success = 2,
    _online_arbitration_registration_complete_failed = 3,
};

/* ---------- definitions */

struct s_arbitration_registrant
{
    unsigned __int64 machine_id;
    long trustworthiness;
    unsigned __int64 xuid;
};

struct s_arbitration_registration_result
{
    long registrant_count;
    s_arbitration_registrant registrants[16];
};

class c_arbitration_overlapped_task :
    public c_overlapped_task
{
public:
    c_arbitration_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void initialize(void * session_handle, unsigned __int64 session_nonce);
    unsigned char m_results_buffer[4096]; // 0x18

private:
    void * m_session_handle; // 0x1018
    unsigned __int64 m_session_nonce; // 0x1020
};

struct s_online_arbitration_globals
{
    bool initialized;
    c_arbitration_overlapped_task * arbitration_overlapped_task;
};

/* ---------- prototypes */

extern void online_arbitration_initialize(void);
extern void online_arbitration_dispose(void);

extern bool online_arbitration_initiate_registration(void * session_handle, unsigned __int64 session_nonce);
extern e_online_arbitration_registration_status online_arbitration_registration_get_status(void);
extern bool online_arbitration_registration_get_result(s_arbitration_registration_result * arbitration_result_out);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_ARBITRATION_XENON_H__
