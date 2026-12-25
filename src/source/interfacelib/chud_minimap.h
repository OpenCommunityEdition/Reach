#pragma once
#ifndef __CHUD_MINIMAP_H__
#define __CHUD_MINIMAP_H__

/* ---------- headers */

#include "omaha\game\game_engine_interface_state.h"
#include "omaha\game\players.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_minimap_pings = 10,
};

enum e_minimap_ping_cause
{
    _minimap_ping_cause_spotted_player = 4,
    _minimap_ping_cause_spotting_player = 5,
};

static real const k_maximum_state_timer_msec = k_real_max / 2.0f;

/* ---------- definitions */

struct s_minimap_ping
{
    bool active;
    real time; // 0x4
    real_point3d position; // 0x8
    e_minimap_ping_cause cause; // 0x14
    long identifier; // 0x18
};

class c_chud_minimap
{
public:
    c_chud_minimap(void);

    void initialize(e_output_user_index output_user_index);
    void reset(void);
    void activate(real duration);
    void toggle_activation(void);
    bool is_active(void);
    void update(real dt);
    void add_ping(real_point3d const * point, e_minimap_ping_cause cause, long identifier);
    void kill_matching_pings(e_minimap_ping_cause cause, long identifier);
    void ping_spotted_players(c_flags<long, unsigned long, k_network_maximum_players_per_session> spotted_players, long player_index);

private:
    real get_ping_duration(e_minimap_ping_cause cause);
    void update_ping(long ping_index, real dt);

    e_output_user_index m_output_user_index;
    bool m_objective_status_valid; // 0x4
    s_objective_status m_objective_status; // 0x8
    s_minimap_ping m_pings[k_maximum_minimap_pings]; // 0xC
    real m_activation_timer; // 0x124
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_MINIMAP_H__

