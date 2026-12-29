#pragma once
#ifndef __SCOREBOARD_LIST_DATA_COMPONENT_H__
#define __SCOREBOARD_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\simulation.h"
#include "omaha\text\static_wchar_string.h"
#include "interfacelib\list_item_selectable_list_data_base.h"

/* ---------- constants */

/* ---------- definitions */

class c_scoreboard_list_data_component :
    public c_list_item_selectable_list_data_base
{
public:
    enum e_scoreboard_mode
    {
        _scoreboard_mode_none = 0,
        _scoreboard_mode_game = 1,
        _scoreboard_mode_game_playback = 2,
        _scoreboard_mode_session = 3,
        _scoreboard_mode_post_game = 4,
        k_scoreboard_mode_count = 5
    };

    enum e_player_row_type
    {
        _player_row_type_player = 0,
        _player_row_type_team_bar = 1,
        k_player_row_type_count = 2
    };

    struct s_player_row
    {
        e_player_row_type player_row_type;
        long player_index;
        long session_order;
        s_player_configuration configuration;
        s_player_identifier identifier;
        c_static_wchar_string<48> name;
        c_static_wchar_string<48> service_tag;
        argb_color base_bitmap_tint_color;
        argb_color team_bitmap_tint_color;
        long unused_1e0;
        c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team;
        bool show_team;
        e_controller_index controller_index;
        e_user_interface_voice_state voice_state;
        float connectivity_rating;
        long place;
        long score;
        long round_score;
        long rating;
        bool show_score;
        bool is_dead;
        bool left_game;
        bool halting_synchronous_game;
    };

    c_scoreboard_list_data_component(void);

    void set_scoreboard_mode(c_enum<e_scoreboard_mode, unsigned char, 0, k_scoreboard_mode_count> mode);
    c_enum<e_scoreboard_mode, unsigned char, 0, k_scoreboard_mode_count> get_scoreboard_mode(void) const;
    long get_item_count(void) const;
    c_enum<e_synchronous_halt_type, unsigned char, 0, k_synchronous_halt_type_count> get_synchronous_game_halt_type(void) const;
    long get_synchronous_halt_seconds_til_give_up(void) const;
    c_enum<e_user_interface_show_busy_state, unsigned char, 0, 8> get_busy_state(void) const;

    c_enum<e_controller_index, short, k_no_controller, 255> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, 255> controller_index);
    long get_controller_rating(void) const;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> get_desired_team_index(void) const;
    void set_desired_team_index(c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team);

    virtual long get_element_selectable(long index) const;

    c_enum<e_player_row_type, unsigned char, 0, k_player_row_type_count> get_player_row_type(long index) const;
    s_player_configuration const * get_player_configuration(long index) const;
    bool get_emblem_info(long index, s_emblem_info * out_emblem_info) const;
    bool get_player_identifier(long index, s_player_identifier * out_identifier) const;
    wchar_t const * get_player_name(long index) const;
    wchar_t const * get_player_service_tag(long index) const;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> get_player_team(long index) const;
    void get_player_base_bitmap_tint_color(long index, argb_color * out_tint_color) const;
    void get_player_team_bitmap_tint_color(long index, argb_color * out_tint_color) const;
    void get_player_bitmap_tint_color(long index, argb_color * out_tint_color) const;
    bool get_player_show_team(long index) const;
    c_enum<e_controller_index, short, k_no_controller, 255> get_player_controller_index(long index) const;
    c_enum<e_user_interface_voice_state, char, 0, k_user_interface_voice_state_count> get_player_voice_state(long index) const;
    long get_player_ringspeak_bitmap_frame(long index) const;
    float get_player_connectivity_rating(long index) const;
    bool get_player_show_score(long index) const;
    long get_player_place(long index) const;
    long get_player_score(long index) const;
    long get_player_round_score(long index) const;
    long get_player_rating(long index) const;
    bool get_player_is_dead(long index) const;
    bool get_player_left_game(long index) const;
    bool get_player_halting_synchronous_game(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

    bool add_player_internal(
        c_cui_update_context * update_context,
        e_player_row_type row_type,
        long player_index,
        long session_order,
        s_player_configuration const * configuration,
        s_player_identifier const * identifier,
        wchar_t const * name,
        wchar_t const * service_tag,
        long player_color_index,
        e_multiplayer_team team,
        bool show_team,
        e_controller_index controller_index,
        e_user_interface_voice_state voice_state,
        float connectivity_rating,
        bool show_score,
        long place,
        long score,
        long round_score,
        long rating,
        bool is_dead,
        bool left_game,
        bool halting_synchronous_game);

    void update_scoreboard(c_cui_update_context * update_context);
    void update_scoreboard_game(c_cui_update_context * update_context);
    void update_scoreboard_session(c_cui_update_context * update_context);
    bool get_player_appearance(long index, s_player_appearance * appearance);

    static bool scoreboard_sort_proc_for_multiplayer(void const * a, void const * b, void const * context);
    static bool scoreboard_sort_proc_for_session(void const * a, void const * b, void const * context);

private:
    s_static_array<s_player_row, 24> m_player_rows;
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> m_desired_team_index;
    c_multiplayer_team_names m_team_names;
    long m_item_count;
    e_scoreboard_mode m_scoreboard_mode;
    e_controller_index m_driving_controller_index;
    e_synchronous_halt_type m_synchronous_game_halt_type;
    long m_synchronous_halt_seconds_til_give_up;
    e_user_interface_show_busy_state m_busy_state;
    long m_controller_rating;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCOREBOARD_LIST_DATA_COMPONENT_H__

