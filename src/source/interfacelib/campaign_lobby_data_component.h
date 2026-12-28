#pragma once
#ifndef __CAMPAIGN_LOBBY_DATA_COMPONENT_H__
#define __CAMPAIGN_LOBBY_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\game_state.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_campaign_lobby_data_component :
    public c_cui_object_component
{
public:
    c_campaign_lobby_data_component(void);
    c_campaign_lobby_data_component(c_campaign_lobby_data_component const & other);

    bool is_coop(void) const;
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_first_signed_in_controller_index(void) const;
    long get_player_count(void) const;
    bool is_solo(void) const;
    bool is_saved_game_enumeration_active(void) const;
    bool get_saved_game_exists(void) const;
    bool is_start_ready(void) const;
    c_cui_string_id get_start_string(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool restore_saved_game_setup(e_controller_index controller_index);

    e_gui_game_mode m_initial_game_mode;
    long m_player_count;
    e_controller_index m_saved_game_owner_controller_index;
    s_player_identifier m_saved_game_owner_player_identifier;
    bool m_saved_game_exists;
    s_game_state_header m_saved_game_header;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMPAIGN_LOBBY_DATA_COMPONENT_H__

