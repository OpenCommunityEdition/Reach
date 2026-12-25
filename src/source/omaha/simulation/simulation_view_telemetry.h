#ifndef __SIMULATION_VIEW_TELEMETRY_H__
#define __SIMULATION_VIEW_TELEMETRY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\math\real_math.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_view_telemetry.h"

/* ---------- constants */

/* ---------- definitions */

class c_simulation_view;
class c_simulation_view_telemetry_provider;

struct s_simulation_view_player_telemetry_data
{
    long absolute_player_index; // 0x0
    long controlled_entity_index; // 0x4
    real_point3d position; // 0x8
    vector3d desired_aiming_vector; // 0x14
    char desired_zoom_level; // 0x20
}; // 0x24

struct s_simulation_view_telemetry_data
{
    c_simulation_view_telemetry_provider const * telemetry_provider; // 0x0
    bool joining; // 0x4
    unsigned long player_acknowledged_mask; // 0x8
    long number_of_players; // 0xC
    s_simulation_view_player_telemetry_data players[k_number_of_input_users]; // 0x10
}; // 0xA0

class c_simulation_view_telemetry_provider
{
public:
    void initialize(c_simulation_view * view)
    {
        assert_tag_debug_untracked_jul_11_2011(78, view);
        m_view = view;
    }

    void calculate_control_relevance(long control_index, void const * telemetry_data, float * relevance, long * transmission_period);
    bool entity_is_marked_for_deletion(long entity_index) const;
    bool telemetry_of_client(void) const;
    long get_machine_index(void) const;
    bool entity_is_active(long entity_index) const;
    void packet_send_begin(void);
    void packet_send_end(void);
    void const * get_telemetry_for_for_view(void);

private:
    c_simulation_view * m_view; // 0x0
    s_simulation_view_telemetry_data m_telemetry_data; // 0x4
}; // 0xA4

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_VIEW_TELEMETRY_H__

