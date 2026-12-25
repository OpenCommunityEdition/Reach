#ifndef __SIMULATION_VIEW_TELEMETRY_H__
#define __SIMULATION_VIEW_TELEMETRY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_simulation_view_telemetry_provider
{
public:
    bool entity_is_active(long entity_index) const;
    void packet_send_begin(void);
    void packet_send_end(void);
    void const * get_telemetry_for_for_view(void);
};

struct s_simulation_view_telemetry_data
{
    c_simulation_view_telemetry_provider const * telemetry_provider;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_VIEW_TELEMETRY_H__

