#pragma once
#ifndef __NETWORK_GLOBALS_H__
#define __NETWORK_GLOBALS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_network_globals
{
    unsigned char m_pad_00[17];
    bool m_print_replication_requests; // 0x11
    unsigned char m_pad_12[19 - 18];
    bool m_use_experimental_packets; // 0x13
    unsigned char m_pad_14[58 - 20];
    bool m_matchmaking_force_no_joining; // 0x3A
    unsigned char m_pad_3B[62 - 59];
    bool m_matchmaking_allow_early_start; // 0x3E
    bool m_matchmaking_force_disband; // 0x3F
    unsigned char m_pad_40[76 - 64];
    long m_online_nat_type_override; // 0x4C
    unsigned char m_pad_50[92 - 80];
    long m_matchmaking_hopper_id_adjustment; // 0x5C
    bool m_security_challenges_never_timeout;
    bool m_matchmaking_skip_host_migration; // 0x61
    bool m_skip_host_delegation; // 0x62
    unsigned char m_pad_63[366 - 99];
    bool m_bandwidth_tracking_minimum_duration_disabled;
    unsigned char m_pad_16F[372 - 367];
    long m_matchmaking_jackpot_override; // 0x174
    unsigned char m_pad_178[379 - 376];
    bool m_send_logging_enabled;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_network_globals network_globals;
extern char g_network_status_filter_name[256];

/* ---------- public code */

#endif // __NETWORK_GLOBALS_H__
