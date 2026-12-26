#pragma once
#ifndef __MEGALOGAMENGINE_OBJECT_DATA_H__
#define __MEGALOGAMENGINE_OBJECT_DATA_H__

/* ---------- headers */

#include "blamlib\megalogamengine_player_filter.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_metadata.h"
#include "blamlib\megalogamengine_boundary_state.h"
#include "blamlib\megalogamengine_navpoint_state.h"
#include "blamlib\megalogamengine_progress_bar_state.h"

/* ---------- constants */

enum e_weapon_pickup_priority
{
    _weapon_pickup_priority_0 = 0,
    _weapon_pickup_priority_1 = 1,
    _weapon_pickup_priority_2 = 2,
    k_weapon_pickup_priority_count
};

/* ---------- definitions */

struct s_custom_game_engine_definition;

struct s_megalo_object_datum
{
    void initialize(s_custom_game_engine_definition const * definition);

    short identifier; // 0x0
    c_flags_no_init<unsigned char, unsigned char, 8> m_carrier_flags; // 0x2
    c_enum<e_weapon_pickup_priority, unsigned char, _weapon_pickup_priority_0, k_weapon_pickup_priority_count> m_pickup_priority; // 0x3
    s_megalogamengine_navpoint_state m_navpoint; // 0x4
    c_player_filter m_pickup_filter; // 0x1C
    c_player_filter m_carrier_filter; // 0x24
    s_megalo_object_boundary_state m_boundary; // 0x2C
    long m_object_index; // 0x38
    s_variable_values<s_object_variable_traits> m_variables; // 0x3C
    s_progress_bar_state m_progress_bar; // 0x78
};

class c_megalo_object_iterator :
    public c_data_iterator<s_megalo_object_datum>
{
public:
    void begin(void);
    bool next(void);
};

/* ---------- prototypes */

extern void megalo_object_data_initialize_for_new_map(void);
extern void megalo_object_data_dispose_from_old_map(void);
extern s_megalo_object_datum * megalo_object_datum_get(long object_index, bool create);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_OBJECT_DATA_H__

