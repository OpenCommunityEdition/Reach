#pragma once
#ifndef __ROSTER_PLAYER_OPTIONS_COMPONENT_H__
#define __ROSTER_PLAYER_OPTIONS_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

/* ---------- definitions */

class c_roster_player_options_component :
    public c_cui_object_component
{
public:
    enum e_option
    {
        _option_join_game = 0,
        _option_join_active_roster_player = 1,
        _option_view_service_record = 2,
        _option_show_gamercard = 3,
        _option_show_player_review = 4,
        _option_send_friend_request = 5,
        _option_promote_to_party_leader = 6,
        _option_boot_player = 7,
        _option_send_game_invite = 8,
        _option_send_message = 9,
        _option_mute_player = 10,
        _option_unmute_player = 11,
        k_option_count = 12
    };

    struct s_item
    {
        s_item(long name, bool enabled);

        long name;
        bool enabled;
    };

    typedef c_flags<e_option, unsigned short, k_option_count> t_option_flags;

    c_roster_player_options_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    long get_item_count(void) const;
    c_cui_string_id get_item_name(long index) const;
    bool is_item_enabled(long index) const;
    s_player_identifier get_player_identifier(void) const;
    void set_player_identifier(s_player_identifier const & player_identifier);
    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);
    bool is_player_from_active_roster(void) const;
    void set_player_from_active_roster(bool from_active_roster);
    bool is_player_joinable(void) const;
    long get_player_system_link_available_squad_index(void) const;
    long get_network_active_roster_absolute_player_index(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static unsigned int const k_max_item_count = k_option_count;

    void update_items(void);
    void add_item(bool visible, long name, bool enabled);
    void get_option_masks(e_controller_index controller_index, t_option_flags * out_visible_mask, t_option_flags * out_enabled_mask);
    void update_player_joinable(void);

    e_controller_index m_driving_controller_index;
    s_player_identifier m_player_identifier;
    s_player_configuration m_player_configuration;
    c_cui_static_vector<s_item, k_max_item_count> m_items;
    bool m_player_from_active_roster;
    long m_player_system_link_available_squad_index;
    long m_network_active_roster_absolute_player_index;
    bool m_player_joinable;
    bool m_player_in_game;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ROSTER_PLAYER_OPTIONS_COMPONENT_H__

