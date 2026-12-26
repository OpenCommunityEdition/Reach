#pragma once
#ifndef __GAME_LASER_DESIGNATION_H__
#define __GAME_LASER_DESIGNATION_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_maximum_lasing_data = 20,
    k_maximum_units_locked_on_laser = 16
};

enum e_output_user_index;

/* ---------- definitions */

struct s_lasing_datum
{
    long identifier; // 0x0
    long unit_index; // 0x4
    long object_index; // 0x8
    vector3d object_offset; // 0xC
    real_point3d point; // 0x18
    long fade_out_time; // 0x24
    long locked_on_unit_indices[k_maximum_units_locked_on_laser]; // 0x28
};

class c_lasing_iterator :
    public c_data_iterator<s_lasing_datum>
{
public:
    void begin(void);
    bool next(void);
};

/* ---------- prototypes */

extern void __tls_set_g_lasing_data_allocator(void * new_address);
extern void laser_designation_initialize(void);
extern void laser_designation_dispose(void);
extern void laser_designation_initialize_for_new_map(void);
extern void laser_designation_dispose_from_old_map(void);
extern void laser_designation_enable_laser(long unit_index, bool enable);
extern void laser_designation_notify_locked_on(long unit_index, long weapon_owner_unit_index);
extern void laser_designation_biped_update(long biped_index);
extern void laser_designation_state_request(long unit_index, bool enable);
extern bool handle_laser_designation_objective_selection(long unit_index, bool enable);
extern bool laser_designation_biped_is_laser_equipped(long biped_index);
extern void laser_designation_pre_object_update(void);
extern void laser_designation_post_object_update(void);
extern void laser_designation_handle_deleted_object(long object_index);
extern void laser_designation_info_add(long unit_index);
extern void laser_designation_info_delete(long unit_index);
extern void laser_designation_submit_navpoints(e_output_user_index user_index);
extern bool laser_designation_is_laser_on(long unit_index);
extern bool laser_designation_is_lasing_button_pressed(long unit_index);
extern float laser_designation_get_laser_radius(void);
extern bool laser_designation_get_laser_point(long unit_index, real_point3d * position);
extern bool laser_designation_get_laser_object(long unit_index, long * out_object_index);
extern void hs_laser_designation_allow_object_to_be_lased(long object_index, bool allow);
extern bool hs_laser_designation_is_object_being_lased(long object_index);
extern long laser_designation_info_get_index(long unit_index);

/* ---------- globals */

extern bool g_objective_allow_laser_designation_selection_of_objectives;
extern bool g_laser_designation_requires_equipment;
extern float g_laser_designation_laser_point_fade_out_seconds;
extern bool g_laser_designation_control_enable;
extern bool g_laser_designation_control_as_toggle;
extern bool g_laser_designation_allow_firing_at_own_laser;
extern __declspec(thread) s_data_array * g_lasing_data;

#define lasing_get(lasing_index) DATUM_GET(g_lasing_data, s_lasing_datum, lasing_index)

/* ---------- public code */

#endif // __GAME_LASER_DESIGNATION_H__

