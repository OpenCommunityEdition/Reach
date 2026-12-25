#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_H__
#define __NETWORK_SESSION_PARAMETERS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\session\network_session_parameters_base.h"
#include "omaha\networking\session\network_session_parameters_game_variant.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_life_cycle_state;

enum e_session_game_start_error
{
    _session_game_start_error_none = 0,
    _session_game_start_error_19 = 19,
    _session_game_start_error_20 = 20,
    k_session_game_start_error_count = 73
};

enum e_session_game_start_warning
{
    k_session_game_start_warning_count = 3
};

enum e_session_game_start_status
{
    _session_game_start_status_7 = 7,
    k_session_game_start_status_count = 9
};

enum e_network_session_map_status
{
    _network_session_map_status_0 = 0,
    _network_session_map_status_1 = 1,
    _network_session_map_status_2 = 2,
    _network_session_map_status_3 = 3,
    _network_session_map_status_4 = 4,
    k_network_session_map_status_count = 5
};

enum e_network_session_matchmaking_hopper_flags
{
    _network_session_matchmaking_hopper_flag_6 = 6,
    k_network_session_matchmaking_hopper_flags_count = 9
};

enum e_network_game_countdown_delayed_reason
{
    _network_game_countdown_delayed_reason_none = 0,
    _network_game_countdown_delayed_reason_waiting_on_player = 1,
    k_network_game_countdown_delayed_reason_count = 3
};

enum e_network_game_start_mode
{
    _network_game_start_mode_none = 0,
    _network_game_start_mode_custom_game = 1,
    _network_game_start_mode_matchmaking = 2,
    _network_game_start_mode_film = 3,
    k_network_game_start_mode_count = 4
};

enum e_network_campaign_quit_reason
{
    k_network_campaign_quit_reason_count = 4
};

enum e_matchmaking_game_configuration_flags
{
    k_matchmaking_game_configuration_flags_count = 1
};

enum e_hopper_team_allegiance
{
    k_hopper_team_allegiance_count = 8
};

/* ---------- definitions */

struct s_network_session_parameter_speculative_migration;
class c_game_variant;
class c_map_variant;

struct s_network_session_parameter_map
{
    e_campaign_id campaign_id;
    e_map_id map_id;
    char scenario_path[128];
    unsigned char campaign_progression[112];
};

struct s_saved_film_reference
{
    unsigned char m_data[0x100];
};

struct s_saved_film_description
{
    s_saved_film_reference reference;
    unsigned char m_pad_100[0x10C];
    long campaign_id;
    long determinism_version;
    unsigned char m_pad_214[4];
    long field_218;
    long field_21C;
    long map_id;
};

struct s_network_session_parameter_game_start_status
{
    s_network_session_parameter_game_start_status(void);

    c_enum<e_session_game_start_status, char, 0, k_session_game_start_status_count> start_status;
    c_enum<e_session_game_start_warning, char, 0, k_session_game_start_warning_count> start_warning;
    unsigned char m_pad_02[2];
    c_flags<long, unsigned long, 16> player_warning_mask;
    c_enum<e_session_game_start_error, char, 0, k_session_game_start_error_count> start_error;
    unsigned char m_pad_09[3];
    c_flags<long, unsigned long, 16> player_error_mask;
    long map_load_progress;
};

struct s_network_session_matchmaking_hopper_team_data
{
    c_enum_no_init<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> model_override_type;
    c_enum_no_init<e_hopper_team_allegiance, unsigned char, 0, k_hopper_team_allegiance_count> allegiance;
};

struct s_network_session_matchmaking_hopper
{
    c_flags_no_init<e_network_session_matchmaking_hopper_flags, unsigned short, k_network_session_matchmaking_hopper_flags_count> flags;
    unsigned short identifier;
    unsigned char hopper_type;
    unsigned char m_pad_05[3];
    long field_08;
    float field_0C;
    float field_10;
    unsigned char m_pad_14[0x34];
    union
    {
    c_flags_no_init<long, long, 1> field_48;
        c_enum_no_init<e_posse_formation, e_posse_formation, _posse_formation_disabled, k_posse_formation_count> posse_formation;
    };
    long post_match_countdown_seconds;
    unsigned char m_pad_50[4];
    c_flags_no_init<e_multiplayer_team, unsigned long, 16> valid_teams;
    s_static_array<s_network_session_matchmaking_hopper_team_data, k_multiplayer_team_count> teams;
    c_enum_no_init<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> model_override_type;
    c_flags_no_init<long, unsigned char, 1> field_69;
    unsigned char m_pad_6A[2];
    long field_6C;
    long field_70;
};

struct s_network_session_parameter_matchmaking_game_configuration
{
    c_flags_no_init<e_matchmaking_game_configuration_flags, unsigned char, k_matchmaking_game_configuration_flags_count> flags;
    unsigned char m_pad_01[3];
    s_matchmaking_game_configuration_data game_configuration;
};

struct s_network_session_matchmaking_hopper_category
{
    unsigned short category_identifier;
    unsigned short category_image_index;
    utf8 name[32];
};

struct s_network_session_matchmaking_hopper_list_entry
{
    unsigned short identifier;
    unsigned short category_identifier;
    unsigned char m_pad_04[4];
    long field_08;
    unsigned char field_0C;
    unsigned char field_0D;
    unsigned char field_0E;
    unsigned char field_0F;
    bool field_10 : 8;
    bool field_11 : 8;
    utf8 name[34];
};

struct s_network_session_matchmaking_hopper_list
{
    e_network_file_load_status hopper_load_status;
    unsigned char m_pad_04[0x08];
    c_flags_no_init<unsigned char, unsigned short, 16> visible_category_mask;
    unsigned char m_pad_0E[0x02];
    long category_count;
    s_network_session_matchmaking_hopper_category hopper_categories[16];
    long count;
    s_network_session_matchmaking_hopper_list_entry entries[16];
};

struct s_network_session_parameter_matchmaking_rematch_team_data
{
    long host_peer_index;
    bool session_description_valid;
    s_transport_session_description session_description;
};

struct s_network_session_parameter_matchmaking_rematch_data
{
    c_flags<long, unsigned long, 16> valid_teams;
    s_static_array<s_network_session_parameter_matchmaking_rematch_team_data, 16> teams;
};

struct s_network_session_parameter_countdown_timer
{
    long countdown_timer;
    e_network_game_countdown_delayed_reason countdown_delayed_reason;
    long countdown_delayed_timer;
    s_player_identifier countdown_delayed_culprit;
    bool countdown_running;
};

struct s_network_session_parameter_request_campaign_quit
{
    e_network_campaign_quit_reason reason;
    long peer_index;
};

class c_network_session_parameter_session_size :
    public c_network_session_parameter_base
{
public:
    bool set_max_player_count(long maximum_player_count);
    unsigned char m_pad_70[0x80 - sizeof(c_network_session_parameter_base)];
};

class c_network_session_parameter_life_cycle :
    public c_network_session_parameter_base
{
public:
    bool set_state(e_life_cycle_state state);
    bool set_mode(e_life_cycle_mode mode);
    bool increment_state_token(void);
    unsigned char m_pad_70[0x100 - sizeof(c_network_session_parameter_base)];
};

class c_network_session_parameter_ui_game_mode :
    public c_generic_network_session_parameter_data<e_gui_game_mode>
{
public:
    e_gui_game_mode const * get(void) const;
    bool set(e_gui_game_mode mode);
    bool request_change(e_gui_game_mode mode);

private:
    virtual bool handle_change_request_payload(void const * payload);
    void clear_session_parameters_for_ui_mode_transition(void);
};

struct s_network_session_parameter_initial_participants
{
    bool initial_participants_exist;
    union
    {
        game_machine_options initial_machines;
        struct
        {
            unsigned long machine_valid_mask;
            s_machine_identifier machine_identifiers[16];
            bool local_machine_exists;
            s_machine_identifier local_machine_identifier;
            unsigned char pad_6B;
        };
    };
    game_player_options initial_players[k_maximum_players];
};

class c_network_session_parameter_initial_participants :
    public c_generic_network_session_parameter_data<s_network_session_parameter_initial_participants>
{
public:
    bool get(game_machine_options const ** machine_options, game_player_options const ** player_options) const;
    bool set(game_machine_options const * machine_options, game_player_options const * player_options);
};

class c_network_session_parameter_map_variant :
    public c_network_session_parameter_base
{
public:
    c_map_variant const * get(void) const;
    bool set(c_map_variant const * variant);
    unsigned char m_pad_70[0x29444 - sizeof(c_network_session_parameter_base)];
};

class c_network_session_parameter_countdown_timer :
    public c_generic_network_session_parameter_data<s_network_session_parameter_countdown_timer>
{
public:
    long get_countdown_timer(void) const;
    e_network_game_countdown_delayed_reason get_countdown_delayed_reason(void) const;
    s_player_identifier const * get_countdown_delayed_culprit(void) const;
    bool set(bool countdown_running, long countdown_timer, e_network_game_countdown_delayed_reason countdown_delayed_reason, s_player_identifier const * culprit);
    bool request_change(bool countdown_running, long countdown_timer, e_network_game_countdown_delayed_reason countdown_delayed_reason, s_player_identifier const * culprit);

private:
    virtual bool handle_change_payload(void const * payload);
    virtual bool handle_change_request_payload(void const * payload);
    bool set_internal(bool countdown_running, long countdown_timer, long countdown_delayed_timer, e_network_game_countdown_delayed_reason countdown_delayed_reason, s_player_identifier const * culprit);
};

enum e_parameter_change_request_source
{
    _parameter_change_request_source_peer = 0,
    _parameter_change_request_source_leader = 1,
    k_parameter_change_request_source_count
};

struct s_network_message_parameters_update;
struct s_network_message_parameters_request;

class c_network_session_parameters
{
public:
    bool initial_update_received(void) const;
    void set_initial_update_received(void);
    void update(void);
    t_network_session_parameter_mask get_valid_parameter_mask(void) const;
    bool parameter_valid(e_network_session_parameter_type type) const;
    bool parameters_transmitted_to_peers(t_network_session_parameter_mask parameter_mask) const;
    bool handle_update(s_network_message_parameters_update const * message);
    bool handle_change_request(e_parameter_change_request_source source, s_network_message_parameters_request const * message, long peer_index);
    void reset_peer_state(long peer_index);
    void clear_parameter(e_network_session_parameter_type type);
    void clear_parameters_with_mask(t_network_session_parameter_mask parameter_mask);

    c_network_session_parameter_session_size m_session_size; // 0x00000
    c_network_session_parameter_life_cycle m_life_cycle; // 0x00080
    c_network_session_parameter_ui_game_mode m_ui_game_mode; // 0x00180
    c_generic_network_session_parameter<s_network_session_parameter_map> m_map; // 0x001F8
    c_network_session_parameter_initial_participants m_initial_participants; // 0x00458
    c_generic_network_session_parameter<unsigned __int64> m_game_instance; // 0x026A8
    c_generic_network_session_parameter<long> m_random_seed; // 0x02728
    c_generic_network_session_parameter<e_language> m_language; // 0x027A0
    c_generic_network_session_parameter<long> m_determinism_version; // 0x02818
    c_generic_network_session_parameter<e_network_game_simulation_protocol> m_simulation_protocol; // 0x02890
    c_generic_network_session_parameter<e_campaign_difficulty_level> m_campaign_difficulty; // 0x02908
    c_generic_network_session_parameter<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> > m_campaign_active_skulls; // 0x02980
    c_generic_network_session_parameter<e_campaign_metagame_scoring> m_campaign_metagame_scoring; // 0x029F8
    c_generic_network_session_parameter<short> m_campaign_insertion_point; // 0x02A70
    c_generic_network_session_parameter<e_network_game_start_mode> m_start_mode; // 0x02AE4
    c_network_session_parameter_game_variant m_game_variant; // 0x02B5C
    c_network_session_parameter_map_variant m_map_variant; // 0x2BC48
    c_generic_network_session_parameter<s_saved_film_description> m_saved_film_description; // 0x5508C
    c_generic_network_session_parameter<s_network_session_parameter_game_start_status> m_game_start_status; // 0x55544
    c_network_session_parameter_countdown_timer m_countdown_timer; // 0x555DC
    unsigned char m_pad_5567C[0x57FC8 - 0x555DC - sizeof(c_network_session_parameter_countdown_timer)];
    c_generic_network_session_parameter<unsigned __int64> m_matchmaking_arbitration_nonce; // 0x57FC8
    c_generic_network_session_parameter<bool> m_parameter_58048; // 0x58048
    c_generic_network_session_parameter<s_network_session_matchmaking_hopper_list> m_matchmaking_hopper_list; // 0x580BC
    unsigned char m_pad_58C5C[0x59350 - 0x580BC - sizeof(c_generic_network_session_parameter<s_network_session_matchmaking_hopper_list>)];
    c_generic_network_session_parameter<s_network_session_matchmaking_hopper> m_matchmaking_hopper; // 0x59350
    c_generic_network_session_parameter<bool> m_end_game; // 0x594A8
    unsigned char m_pad_5951C[0x59590 - 0x594A8 - sizeof(c_generic_network_session_parameter<bool>)];
    c_generic_network_session_parameter<t_matchmaking_preference_flags> m_matchmaking_search_preference; // 0x59590
    c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress> m_matchmaking_progress; // 0x59604
    c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress_search_criteria> m_matchmaking_progress_search_criteria; // 0x596E4
    unsigned char m_pad_5977C[0x597F4 - 0x596E4 - sizeof(c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress_search_criteria>)];
    c_generic_network_session_parameter<s_network_session_parameter_matchmaking_rematch_data> m_matchmaking_rematch_data; // 0x597F4
    unsigned char m_pad_5A0EC[0x5BA28 - 0x597F4 - sizeof(c_generic_network_session_parameter<s_network_session_parameter_matchmaking_rematch_data>)];
    c_generic_network_session_parameter<s_network_session_parameter_matchmaking_game_configuration> m_matchmaking_game_configuration; // 0x5BA28
    c_generic_network_session_parameter<s_network_session_parameter_request_campaign_quit> m_request_campaign_quit; // 0x5BAC8
    unsigned char m_pad_5BB48[0x5BD38 - 0x5BAC8 - sizeof(c_generic_network_session_parameter<s_network_session_parameter_request_campaign_quit>)];
    c_network_session_parameter_quality m_quality; // 0x5BD38
    unsigned char m_pad_5BDA8[0x67408 - 0x0AF18 - 0x5BD38 - sizeof(c_network_session_parameter_quality)];
};

/* ---------- prototypes */

extern void network_session_parameters_register_parameter_type_collection(class c_network_session_parameter_type_collection * session_parameter_types);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_H__
