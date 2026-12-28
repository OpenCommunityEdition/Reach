#pragma once
#ifndef __ROSTER_PARTY_LIST_DATA_COMPONENT_H__
#define __ROSTER_PARTY_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\emblems.h"

/* ---------- constants */

/* ---------- definitions */

class c_roster_party_list_data_component :
    public c_cui_object_component
{
public:
    c_roster_party_list_data_component(void);
    c_roster_party_list_data_component(c_roster_party_list_data_component const & other);

    unsigned __int64 get_selected_player_xuid(void) const;
    void set_selected_player_xuid(unsigned __int64 selected_player_xuid);
    long get_player_count(void) const;
    wchar_t const * get_player_name(long player_index) const;
    bool get_player_emblem_info(long player_index, s_emblem_info * out_emblem_info) const;
    bool get_player_bitmap_tint_color(long player_index, argb_color * out_tint_color) const;
    bool get_player_text_tint_color(long player_index, argb_color * out_tint_color) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static bool compare_players_sort(void const * a, void const * b, void const * context);

    unsigned __int64 m_selected_player_xuid;
    long m_player_count;
    s_static_array<s_player_configuration, 16> m_players;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ROSTER_PARTY_LIST_DATA_COMPONENT_H__

