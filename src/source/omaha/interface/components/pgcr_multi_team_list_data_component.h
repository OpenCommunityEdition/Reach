#pragma once
#ifndef __PGCR_MULTI_TEAM_LIST_DATA_COMPONENT_H__
#define __PGCR_MULTI_TEAM_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_pgcr_multi_team_list_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_team_count = 16,
    };

    c_pgcr_multi_team_list_data_component(void);
    c_pgcr_multi_team_list_data_component(c_pgcr_multi_team_list_data_component const & other);

    long get_item_count(void) const;
    wchar_t const * get_team_name(long element_index) const;
    long get_team_place(long element_index) const;
    long get_team_score(long element_index) const;
    long get_map_id(void) const;
    wchar_t const * get_map_variant_name(void) const;
    wchar_t const * get_game_variant_name(void) const;
    long get_game_variant_icon_index(void) const;
    void get_team_text_tint_color(long element_index, argb_color * out_tint_color) const;
    void get_team_bitmap_tint_color(long element_index, argb_color * out_tint_color) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(long team_index);

    s_static_array<long, k_maximum_team_count> m_team_indices;
    s_static_array<argb_color, k_maximum_team_count> m_team_text_tint_colors;
    s_static_array<argb_color, k_maximum_team_count> m_team_bitmap_tint_colors;
    c_multiplayer_team_names m_team_names;
    long m_item_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_MULTI_TEAM_LIST_DATA_COMPONENT_H__

