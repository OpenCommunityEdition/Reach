#pragma once
#ifndef __SYSTEM_LINK_GAME_DATA_COMPONENT_H__
#define __SYSTEM_LINK_GAME_DATA_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_system_link_game_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_games = 25
    };

    struct s_squad_game_data
    {
        long available_squad_index;
        c_static_wchar_string<32> map_name;
        unsigned char m_pad_44[4];
        s_network_session_status_data status_data;
    };

    c_system_link_game_data_component(void);
    virtual ~c_system_link_game_data_component(void);

    long get_item_count(void) const;
    long get_item_available_squad_index(long index) const;
    long get_item_current_player_count(long index) const;
    bool get_item_enabled(long index) const;
    c_cui_string_id get_item_game(long index) const;
    wchar_t const * get_item_map(long index) const;
    long get_item_maximum_player_count(long index) const;
    c_cui_string_id get_item_mode(long index) const;
    long get_item_open_public_slot_count(long index) const;
    long get_item_open_private_slot_count(long index) const;
    long get_item_public_player_count(long index) const;
    c_cui_string_id get_item_privacy(long index) const;
    long get_item_private_player_count(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void cleanup_network_search(void);

    c_static_sized_dynamic_array<s_squad_game_data, k_maximum_games> m_games;
    bool m_start_search;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_LINK_GAME_DATA_COMPONENT_H__

