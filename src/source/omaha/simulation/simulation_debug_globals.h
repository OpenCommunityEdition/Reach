#pragma once
#ifndef __SIMULATION_DEBUG_GLOBALS_H__
#define __SIMULATION_DEBUG_GLOBALS_H__

/* ---------- headers */

#include "omaha\cache\restricted_memory_regions.h"

/* ---------- constants */

enum e_network_rough_quality
{
    _network_rough_quality_none = 0,
    _network_rough_quality_good = 1,
    _network_rough_quality_moderate = 2,
    _network_rough_quality_bad = 3,
    k_network_rough_quality_count = 4,
    k_network_rough_quality_bits = 2
};

enum
{
    k_simulation_debug_globals_player_count = 16
};

enum e_simulation_debug_globals_update_flags
{
    _simulation_debug_globals_update_host_framerate_bit = 0,
    _simulation_debug_globals_update_player_basic_scoreboard_metrics_bit = 1,
    _simulation_debug_globals_update_player_network_metrics_bit = _simulation_debug_globals_update_player_basic_scoreboard_metrics_bit + k_simulation_debug_globals_player_count,
    k_simulation_debug_globals_update_flag_count = _simulation_debug_globals_update_player_network_metrics_bit + k_simulation_debug_globals_player_count
};

/* ---------- definitions */

struct s_net_quality_visualization_mode_configuration;

struct s_network_game_quality
{
    long latency; // 0x0
    e_network_rough_quality latency_quality; // 0x4
    e_network_rough_quality host_framerate; // 0x8
    e_network_rough_quality local_framerate; // 0xC
};

struct s_simulation_player_basic_scoreboard_metrics
{
    float network_quality; // 0x0
};

struct s_simulation_player_network_metrics
{
    bool is_host; // 0x0
    unsigned short host_transmission_rate; // 0x2
    unsigned short host_transmission_kbps; // 0x4
    unsigned short client_rtt_msec; // 0x6
    unsigned short client_rtt_deviation_msec; // 0x8
    unsigned short client_packet_rate; // 0xA
    unsigned short client_bandwidth_kbps; // 0xC
    unsigned short client_packet_loss; // 0xE
};

struct s_simulation_debug_globals
{
    long simulation_object_glue_index; // 0x0
    e_network_rough_quality host_framerate_quality; // 0x4
    bool simulation_started; // 0x8
    long last_network_metrics_update_time; // 0xC
    s_simulation_player_basic_scoreboard_metrics player_basic_scoreboard_metrics[k_simulation_debug_globals_player_count]; // 0x10
    s_simulation_player_network_metrics player_network_metrics[k_simulation_debug_globals_player_count]; // 0x50
};

/* ---------- prototypes */

extern void __tls_set_g_simulation_debug_globals_allocator(void * new_address);
extern void simulation_debug_globals_get_game_network_quality(s_network_game_quality * quality);
extern e_network_rough_quality get_local_framerate_quality(void);
extern e_network_rough_quality get_local_latency_quality(long * out_latency);
extern s_simulation_player_network_metrics const * simulation_debug_globals_get_player_network_metrics(long absolute_player_index);
extern s_simulation_player_basic_scoreboard_metrics const * simulation_debug_globals_get_player_basic_scoreboard_metrics(long absolute_player_index);
extern void simulation_debug_globals_set_host_framerate_quality(e_network_rough_quality framerate_quality);
extern void simulation_debug_globals_set_player_network_metrics(long absolute_player_index, s_simulation_player_network_metrics const * network_metrics);
extern void simulation_debug_globals_set_player_basic_scoreboard_metrics(long absolute_player_index, s_simulation_player_basic_scoreboard_metrics const * scoreboard_metrics);
extern void simulation_debug_globals_initialize(void);
extern void simulation_debug_globals_dispose(void);
extern void simulation_debug_globals_initialize_for_new_map(void);
extern void simulation_debug_globals_dispose_from_old_map(void);
extern void simulation_debug_globals_update(void);
extern void simulation_debug_globals_update_host_framerate_quality(void);
extern void simulation_debug_globals_update_network_metrics(void);
extern float simulation_rate_player_network_metrics(s_simulation_player_network_metrics const * network_metrics);
extern s_net_quality_visualization_mode_configuration const * get_quality_visualization_mode_configuration(void);
extern void simulation_debug_globals_set_simulation_object_glue_index(long simulation_object_glue_index);
extern long simulation_debug_globals_get_simulation_object_glue_index(void);
extern void simulation_debug_globals_detach_from_simulation(void);
extern void simulation_debug_globals_promote_to_simulation_authority(void);
extern void simulation_debug_globals_create_simulation_entity(void);

/* ---------- globals */

extern bool g_network_debug_globals_basic_scoreboard_metrics_enabled;
extern bool g_network_debug_globals_detailed_metrics_enabled;
extern bool g_network_interface_show_latency_and_framerate_metrics_on_chud;
extern bool g_network_interface_fake_latency_and_framerate_metrics_on_chud;
extern bool g_network_debug_globals_latency_and_framerate_metrics_enabled;
extern __declspec(thread) s_simulation_debug_globals * g_simulation_debug_globals;
extern t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_simulation_debug_globals_allocator> g_simulation_debug_globals_allocator;

/* ---------- public code */

#endif // __SIMULATION_DEBUG_GLOBALS_H__
