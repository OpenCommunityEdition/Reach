#pragma once
#ifndef __BREAKABLE_SURFACES_H__
#define __BREAKABLE_SURFACES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_breakable_surface_group_handle
{
public:
    c_breakable_surface_group_handle(void)
    {
        memset(this, 0, sizeof(*this));
    }

    ~c_breakable_surface_group_handle(void)
    {
    }

    void set(long structure_bsp_index, long group_index);
    long get_bsp_index(void) const;
    long get_group_index(void) const;

    long get_raw_handle(void) const
    {
        return m_raw_handle;
    }

private:
    long m_raw_handle;
};

/* ---------- prototypes */

extern void breakable_surfaces_load_from_game_state(long game_state_proc_flags);
extern void breakable_surfaces_save_to_game_state(long game_state_proc_flags);
extern void breakable_surfaces_handle_tag_reload(void);

struct s_breakable_surface_set;
struct s_breakable_surface_set
{
    long broken_event_index;
    bool support_dirty;
    c_big_flags_typed_no_init<long, 256> extant_flags;
    s_static_array<char, 16> impact_decal_indices;
};
extern s_breakable_surface_set * breakable_surface_get_first_set(long structure_bsp_index, long surface_index);
extern long breakable_surface_get_surface_set_count(long structure_bsp_index, long surface_index);
extern long breakable_surface_get_group_count(long structure_bsp_index);
extern long breakable_surface_group_get_simulation_object_glue_index(long structure_bsp_index, long group_index);
extern void breakable_surface_group_set_simulation_object_glue_index(long structure_bsp_index, long group_index, long simulation_object_glue_index);

/* ---------- globals */

/* ---------- public code */

#endif // __BREAKABLE_SURFACES_H__

