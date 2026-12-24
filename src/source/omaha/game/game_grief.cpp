/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_grief.cpp"

#include "omaha\game\game_grief.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_player_select.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_screen_reference.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\console.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\main_game.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_debug.h"
#include "omaha\saved_games\saved_film.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include <math.h>
#include <new.h>
#include <string.h>

/* ---------- constants */

enum
{
    k_grief_nearby_enemy_maximum_count = 10,
    k_grief_status_line_count = 15,
    k_grief_probability_status_line_count = 16,
    k_grief_reprieve_timeout_ms = 10000,
    k_grief_incident_betrayal = 0x1E0003,
    k_grief_incident_betrayal_alt = 0x1E0004,
};

#define k_player_index_none NONE

/* ---------- definitions */

template<typename T>
inline T int_max(T const & a, T const & b)
{
    return a > b ? a : b;
}

struct s_game_grief_betrayal_penalty
{
    s_game_grief_betrayal_penalty(void);
    float calculate_penalty_modifier(s_griefer_configuration * configuration);
    void print(c_static_string<1024> * out_string, s_griefer_configuration * configuration);

    template<typename t_line>
    void appendf(t_line * lines, s_griefer_configuration * configuration);

    bool ranked_match;
    bool social_match;
    bool custom_game;
    bool matchmade_with_no_randoms;
    bool betrayal_points_enabled;
    bool betrayal_booting_disabled;
    float base_modifier;
    real_point3d betrayed_position;
    float search_radius;
    float enemy_ai_nearby_distances[k_grief_nearby_enemy_maximum_count];
    float enemy_player_nearby_distances[k_grief_nearby_enemy_maximum_count];
    bool falling_damage;
    bool ai_betrayed;
    bool self_damage;
    bool same_squad;
};

struct s_game_grief_globals
{
    s_game_grief_globals(void) :
        debug_penalty(),
        status_lines(),
        probability_status_lines()
    {
    }

    unsigned long last_betrayal_decay_time;
    unsigned long last_eject_decay_time;
    unsigned long last_update_time;
    long last_reprieve_time;
    c_opaque_data<c_cui_player_select_reference, 8, 4> boot_betrayer_ui_references[k_number_of_controllers];
    float betrayal_penalty;
    s_griefer_configuration debug_configuration;
    bool debug_custom_penalty;
    bool debug_betrayal_penalty;
    float debug_shield_damage;
    float debug_body_damage;
    float debug_custom_damage;
    s_game_grief_betrayal_penalty debug_penalty;
    long status_line_count;
    c_status_line status_lines[k_grief_status_line_count];
    c_status_line probability_status_lines[k_grief_probability_status_line_count];
};

/* ---------- prototypes */

static bool game_grief_group_session_has_no_randoms(void);
static bool player_get_squad_session_party_nonce(long player_index, unsigned __int64 * out_nonce);
static bool game_grief_players_in_same_squad_party(long player_a_index, long player_b_index);
static void game_grief_get_penalty_modifiers(long betraying_player_index, long betrayed_unit_index, e_damage_reporting_type damage_reporting_type, s_game_grief_betrayal_penalty * out_penalty);

/* ---------- globals */

bool g_render_debug_game_grief = false;
bool g_render_debug_players_probability_of_winning = false;
bool g_game_grief_force_matchmaking = false;
bool g_game_grief_force_matchmaking_ranked = false;
bool g_game_grief_force_matchmaking_social = false;

static s_game_grief_globals game_grief_globals;

/* ---------- public code */

void game_grief_initialize(void)
{
    memset(&game_grief_globals, 0, sizeof(s_game_grief_globals));
    status_lines_initialize(game_grief_globals.status_lines, &g_render_debug_game_grief, k_grief_status_line_count);
    status_lines_initialize(game_grief_globals.probability_status_lines, &g_render_debug_players_probability_of_winning, k_grief_probability_status_line_count);
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        new (game_grief_globals.boot_betrayer_ui_references[controller_index].get()) c_cui_player_select_reference();
    }
}

void game_grief_initialize_for_new_map(void)
{
    game_grief_globals.last_reprieve_time = 0;
    game_grief_globals.betrayal_penalty = 0.0f;
    for (e_controller_index controller_index = first_controller(); controller_index < k_number_of_controllers; controller_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(388, !game_grief_globals.boot_betrayer_ui_references[controller_index].get_const()->is_valid());
    }
}

void game_grief_dispose(void)
{
}

void game_grief_reset(void)
{
    game_grief_initialize();
    global_preferences_set_betrayal_penalty(0.0f);
    global_preferences_set_eviction_penalty(0.0f);
}

bool game_grief_should_log_player(long player_index)
{
    return c_saved_film_director::player_is_film_recorder(player_index);
}

bool game_grief_should_penalize_player(long player_index)
{
    return !game_is_playback() && player_mapping_get_input_user(player_index) != k_input_user_none;
}

bool game_grief_is_matchmade_game(void)
{
    return g_game_grief_force_matchmaking || game_options_get()->matchmaking_enabled || game_is_ui_shell();
}

bool game_grief_is_ranked_matchmaking(void)
{
    bool ranked = false;
    if (g_game_grief_force_matchmaking_ranked)
    {
        ranked = true;
    }
    else if (g_game_grief_force_matchmaking_social)
    {
        ranked = false;
    }
    else if (game_options_get()->matchmaking_options.flags.test(_game_matchmaking_options_flag_1))
    {
        ranked = true;
    }
    return ranked;
}

void game_grief_force_social_matchmaking(void)
{
    g_game_grief_force_matchmaking = true;
    g_game_grief_force_matchmaking_social = true;
    g_game_grief_force_matchmaking_ranked = false;
}

void game_grief_force_ranked_matchmaking(void)
{
    g_game_grief_force_matchmaking = true;
    g_game_grief_force_matchmaking_social = false;
    g_game_grief_force_matchmaking_ranked = true;
}

void game_grief_set_ranked_matchmaking_multiplier(float multiplier)
{
    get_network_configuration().griefer.ranked_matchmaking_multiplier = multiplier;
}

void game_grief_set_social_matchmaking_multiplier(float multiplier)
{
    get_network_configuration().griefer.ranked_matchmaking_multiplier = multiplier;
}

void game_grief_set_custom_game_multiplier(float multiplier)
{
    get_network_configuration().griefer.ranked_matchmaking_multiplier = multiplier;
}

void game_grief_set_objects_in_sphere_radius(float radius)
{
    get_network_configuration().griefer.objects_in_sphere_radius = radius;
}

void game_grief_set_ai_multiplier(float multiplier)
{
    get_network_configuration().griefer.ai_multiplier = multiplier;
}

void game_grief_set_enemy_ai_nearby_multiplier(float multiplier)
{
    get_network_configuration().griefer.enemy_ai_nearby_multiplier = multiplier;
}

void game_grief_set_enemy_player_nearby_multiplier(float multiplier)
{
    get_network_configuration().griefer.enemy_player_nearby_multiplier = multiplier;
}

void game_grief_set_same_squad_multiplier(float multiplier)
{
    get_network_configuration().griefer.same_squad_multiplier = multiplier;
}

void game_grief_set_shield_damage_base_penalty(float penalty)
{
    get_network_configuration().griefer.shield_damage_base_penalty = penalty;
}

void game_grief_set_body_damage_base_penalty(float penalty)
{
    get_network_configuration().griefer.body_damage_base_penalty = penalty;
}

void game_grief_set_betrayal_base_penalty(float penalty)
{
    get_network_configuration().griefer.betrayal_base_penalty = penalty;
}

void game_grief_set_betrayal_boot_cutoff(float cutoff)
{
    get_network_configuration().griefer.betrayal_boot_cutoff = cutoff;
}

void game_grief_set_ejection_cutoff(float cutoff)
{
    get_network_configuration().griefer.ejection_cutoff = cutoff;
}

void game_grief_set_betrayal_decay_seconds(float seconds)
{
    get_network_configuration().griefer.betrayal_decay_seconds = seconds;
}

void game_grief_set_eject_decay_seconds(float seconds)
{
    get_network_configuration().griefer.eject_decay_seconds = seconds;
}

float game_grief_get_betrayal_penalty(void)
{
    float penalty = 0.0f;
    if (game_grief_is_matchmade_game())
    {
        penalty = global_preferences_get_betrayal_penalty();
    }
    else
    {
        penalty = game_grief_globals.betrayal_penalty;
    }
    return penalty;
}

void game_grief_set_betrayal_penalty(float penalty)
{
    if (game_grief_is_matchmade_game())
    {
        global_preferences_set_betrayal_penalty(penalty);
    }
    else
    {
        game_grief_globals.betrayal_penalty = penalty;
    }
}

bool game_grief_betrayal_penalty_past_griefer_threshold(float penalty)
{
    return penalty > get_network_configuration().griefer.betrayal_boot_cutoff;
}

void game_grief_update_global_preferences_betrayal_penalty(float penalty)
{
    game_grief_set_betrayal_penalty(penalty);
    bool is_griefer = game_grief_betrayal_penalty_past_griefer_threshold(penalty);
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        user_interface_controller_set_griefer(controller_index, is_griefer);
        user_interface_controller_update_network_properties(controller_index);
    }
}

void game_grief_update_global_prefernces_eviction_penalty(float penalty)
{
    global_preferences_set_eviction_penalty(penalty);
    generate_event(_event_status, "ejection count decremented!");
}

void game_grief_dispose_from_old_map(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        game_grief_globals.boot_betrayer_ui_references[controller_index].get()->destroy();
    }
}

void game_grief_update(void)
{
    if (!game_is_playback())
    {
        unsigned long current_time = system_milliseconds();
        s_game_grief_globals * data = &game_grief_globals;
        float betrayal_penalty = game_grief_get_betrayal_penalty();
        float eviction_penalty = global_preferences_get_eviction_penalty();

        if (betrayal_penalty > 0.0f)
        {
            long decay_delta = int_max<long>(0, (long)(current_time - data->last_betrayal_decay_time));
            if ((float)decay_delta > get_network_configuration().griefer.betrayal_decay_seconds * 1000.0f)
            {
                data->last_betrayal_decay_time = current_time;
                betrayal_penalty = betrayal_penalty - 1.0f > 0.0f ? betrayal_penalty - 1.0f : 0.0f;
                game_grief_update_global_preferences_betrayal_penalty(betrayal_penalty);
                generate_event(_event_message, "game:grief:betrayal decay triggered. game penalty: %f", game_grief_get_betrayal_penalty());
                if (!game_grief_is_matchmade_game())
                {
                    float box_penalty = global_preferences_get_betrayal_penalty();
                    float updated_box_penalty = box_penalty - 1.0f > 0.0f ? box_penalty - 1.0f : 0.0f;
                    global_preferences_set_betrayal_penalty(updated_box_penalty);
                    generate_event(_event_message, "game:grief:betrayal: decay triggered. box penalty: %f", global_preferences_get_betrayal_penalty());
                }
            }
        }

        if (eviction_penalty > 0.0f)
        {
            long elapsed_msec = (long)(current_time - data->last_eject_decay_time);
            if ((float)elapsed_msec > get_network_configuration().griefer.eject_decay_seconds * 1000.0f)
            {
                eviction_penalty = eviction_penalty - 1.0f > 0.0f ? eviction_penalty - 1.0f : 0.0f;
                data->last_eject_decay_time = current_time;
                game_grief_update_global_prefernces_eviction_penalty(eviction_penalty);
                generate_event(_event_message, "game:grief:eviction: decay triggered. eviction penalty: %f", global_preferences_get_eviction_penalty());
            }
        }

        if (game_grief_globals.last_reprieve_time > 0)
        {
            long elapsed_msec = (long)(current_time - game_grief_globals.last_reprieve_time);
            if (elapsed_msec >= k_grief_reprieve_timeout_ms)
            {
                game_grief_globals.last_reprieve_time = 0;
                generate_event(_event_message, "game:grief:forgiveness: timeout expired.");
            }
        }

        data->last_update_time = current_time;
    }
}

void game_grief_render_debug(void)
{
    game_grief_globals.status_line_count = 0;
    status_lines_clear_text(game_grief_globals.status_lines, k_grief_status_line_count);
    if (g_render_debug_game_grief)
    {
        game_grief_globals.status_lines[game_grief_globals.status_line_count++].printf("Game Grief Information   ");
        float total = 1.0f;
        if (game_grief_globals.debug_betrayal_penalty)
        {
            game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("betrayal base: %f   ", game_grief_globals.debug_configuration.betrayal_base_penalty);
            total = game_grief_globals.debug_configuration.betrayal_base_penalty;
        }
        else if (game_grief_globals.debug_custom_penalty)
        {
            game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("megalo base: %f   ", game_grief_globals.debug_custom_damage);
            total = game_grief_globals.debug_custom_damage;
        }
        else
        {
            game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("shield damage: %f   body damage: %f   ", game_grief_globals.debug_shield_damage, game_grief_globals.debug_body_damage);
            game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("shield modifier: %f   body modifier: %f   ", game_grief_globals.debug_configuration.shield_damage_base_penalty, game_grief_globals.debug_configuration.body_damage_base_penalty);
            total = game_grief_globals.debug_shield_damage * game_grief_globals.debug_configuration.shield_damage_base_penalty;
            total += game_grief_globals.debug_body_damage * game_grief_globals.debug_configuration.body_damage_base_penalty;
        }

        game_grief_globals.debug_penalty.appendf(game_grief_globals.status_lines, &game_grief_globals.debug_configuration);
        total *= game_grief_globals.debug_penalty.calculate_penalty_modifier(&game_grief_globals.debug_configuration);
        game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("Total: %f", total);
        game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("Current Penalty: %f", game_grief_get_betrayal_penalty());
        if (!game_grief_is_matchmade_game())
        {
            game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("Current Matchmaking Penalty: %f", global_preferences_get_betrayal_penalty());
        }
        game_grief_globals.status_lines[game_grief_globals.status_line_count++].appendf("Current Ejection: %f", global_preferences_get_eviction_penalty());
        render_debug_sphere(true, &game_grief_globals.debug_penalty.betrayed_position, game_grief_globals.debug_penalty.search_radius, global_real_argb_red);
    }

    status_lines_clear_text(game_grief_globals.probability_status_lines, k_grief_probability_status_line_count);
    if (g_render_debug_players_probability_of_winning)
    {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            game_grief_globals.probability_status_lines[iterator.get_absolute_index()].appendf(
                "player %d: %f",
                iterator.get_absolute_index(),
                game_engine_calculate_player_probability_of_winning(iterator.get_index()));
        }
    }
}

bool game_grief_group_session_has_no_randoms(void)
{
    bool no_randoms_found = false;
    c_network_session * squad_session;
    c_network_session * group_session;
    if (network_session_interface_get_squad_session(&squad_session) &&
        network_session_interface_get_group_session(&group_session))
    {
        no_randoms_found = squad_session->get_player_count() == group_session->get_player_count();
    }
    return no_randoms_found;
}

bool player_get_squad_session_party_nonce(long player_index, unsigned __int64 * out_nonce)
{
    player_datum * player = (player_datum *)datum_get(player_data, player_index);
    c_network_session * squad_session;
    if (network_session_interface_get_squad_session(&squad_session))
    {
        for (long index = squad_session->get_session_membership()->get_first_player();
             index != NONE;
             index = squad_session->get_session_membership()->get_next_player(index))
        {
            s_network_session_player const * net_player = squad_session->get_session_membership()->get_player(index);
            if (player->player_identifier.is_equal(&net_player->player_identifier))
            {
                s_network_session_peer const * squad_peer = squad_session->get_session_membership()->get_peer(net_player->peer_index);
                *out_nonce = squad_peer->join_nonce;
                return true;
            }
        }
    }
    return false;
}

bool game_grief_players_in_same_squad_party(long player_a_index, long player_b_index)
{
    bool result = false;
    unsigned __int64 nonce_a;
    unsigned __int64 nonce_b;
    if (player_get_squad_session_party_nonce(player_a_index, &nonce_a) &&
        player_get_squad_session_party_nonce(player_b_index, &nonce_b))
    {
        result = transport_secure_nonce_compare(nonce_a, nonce_b);
    }
    return result;
}

void game_grief_get_penalty_modifiers(long betraying_player_index, long betrayed_unit_index, e_damage_reporting_type damage_reporting_type, s_game_grief_betrayal_penalty * out_penalty)
{
    s_griefer_configuration * config = &get_network_configuration().griefer;
    if (!game_grief_is_matchmade_game())
    {
        out_penalty->custom_game = true;
    }
    else if (game_grief_group_session_has_no_randoms())
    {
        out_penalty->matchmade_with_no_randoms = true;
    }
    else if (game_grief_is_ranked_matchmaking())
    {
        out_penalty->ranked_match = true;
    }
    else
    {
        out_penalty->social_match = true;
    }

    if (current_game_variant() != NULL)
    {
        if (game_engine_get_betrayal_points() > 0)
        {
            out_penalty->betrayal_points_enabled = true;
        }
        if (!current_game_variant()->get_active_variant()->get_social_options()->get_betrayal_booting_enabled())
        {
            out_penalty->betrayal_booting_disabled = true;
        }
    }

    long betraying_unit_index = player_get_unit_index_even_if_dead(betraying_player_index);
    object_datum * betraying_unit = betraying_unit_index != NONE
        ? (object_datum *)object_try_and_get_and_verify_type(betraying_unit_index, _object_type_mask_unit)
        : NULL;
    object_datum * victim_object = (object_datum *)object_try_and_get_and_verify_type(betrayed_unit_index, 0xFFFFFFFF);
    long object_count;
    long object_indices[k_grief_nearby_enemy_maximum_count];
    if (victim_object != NULL)
    {
        long target_player_index = unit_get_current_or_last_weak_player_index(betrayed_unit_index);
        object_count = objects_in_sphere_attached(
            betrayed_unit_index,
            1,
            1,
            (s_location const *)victim_object->object.location,
            &victim_object->object.position,
            config->objects_in_sphere_radius,
            object_indices,
            k_grief_nearby_enemy_maximum_count);
        out_penalty->search_radius = config->objects_in_sphere_radius;
        out_penalty->betrayed_position = victim_object->object.position;

        for (long i = 0; i < object_count; i++)
        {
            object_datum * nearby_unit = (object_datum *)object_get_and_verify_type(object_indices[i], _object_type_mask_biped);
            if (betraying_unit != NULL && game_team_is_enemy(*(c_game_team const *)nearby_unit->unit.team, *(c_game_team const *)betraying_unit->unit.team))
            {
                if (nearby_unit->unit.m_unknown_1BC != NONE)
                {
                    out_penalty->enemy_ai_nearby_distances[i] = 1.0f;
                }
                else if (nearby_unit->unit.m_unknown_1CC != NONE)
                {
                    out_penalty->enemy_player_nearby_distances[i] = 1.0f;
                }
            }
        }

        if (((1 << object_get_type(betrayed_unit_index)) & _object_type_mask_unit) != 0)
        {
            object_datum * betrayed_unit = victim_object;
            if (betrayed_unit->unit.m_unknown_1BC != NONE)
            {
                out_penalty->ai_betrayed = true;
            }
            if (target_player_index != NONE)
            {
                if (target_player_index == betraying_player_index)
                {
                    if (damage_reporting_type == _damage_reporting_type_falling)
                    {
                        out_penalty->falling_damage = true;
                    }
                    else
                    {
                        out_penalty->self_damage = true;
                    }
                }
                if (game_grief_players_in_same_squad_party(betraying_player_index, target_player_index))
                {
                    out_penalty->same_squad = true;
                }
            }
        }
    }
}

bool c_game_engine_social_options::get_betrayal_booting_enabled(void) const
{
    return m_flags.test(_game_engine_social_options_betrayal_booting_enabled_bit);
}

float game_grief_calculate_penalty_modifier(long betraying_player_index, long betrayed_unit_index, e_damage_reporting_type damage_reporting_type)
{
    s_griefer_configuration * griefer_config = &get_network_configuration().griefer;
    s_game_grief_betrayal_penalty penalty;
    game_grief_get_penalty_modifiers(betraying_player_index, betrayed_unit_index, damage_reporting_type, &penalty);
    if (game_grief_should_log_player(betraying_player_index))
    {
        game_grief_globals.debug_configuration = *griefer_config;
        game_grief_globals.debug_penalty = penalty;
    }
    return penalty.calculate_penalty_modifier(griefer_config);
}

s_game_grief_betrayal_penalty::s_game_grief_betrayal_penalty(void)
{
    memset(this, 0, sizeof(s_game_grief_betrayal_penalty));
    base_modifier = 1.0f;
    for (long i = 0; i < k_grief_nearby_enemy_maximum_count; i++)
    {
        enemy_ai_nearby_distances[i] = -1.0f;
        enemy_player_nearby_distances[i] = -1.0f;
    }
}

float s_game_grief_betrayal_penalty::calculate_penalty_modifier(s_griefer_configuration * configuration)
{
    float result = 1.0f;
    if (betrayal_booting_disabled || betrayal_points_enabled)
    {
        result = 0.0f;
    }
    else
    {
        if (ranked_match)
        {
            result *= configuration->ranked_matchmaking_multiplier;
        }
        if (social_match)
        {
            result *= configuration->social_matchmaking_multiplier;
        }
        if (custom_game || matchmade_with_no_randoms)
        {
            result *= configuration->custom_game_multiplier;
        }

        for (long i = 0; i < k_grief_nearby_enemy_maximum_count; i++)
        {
            if (enemy_ai_nearby_distances[i] > -k_real_epsilon &&
                !realcmp(configuration->enemy_ai_nearby_multiplier, 1.0f))
            {
                result *= configuration->enemy_ai_nearby_multiplier * enemy_ai_nearby_distances[i];
            }
            if (enemy_player_nearby_distances[i] > -k_real_epsilon &&
                !realcmp(configuration->enemy_player_nearby_multiplier, 1.0f))
            {
                result *= configuration->enemy_player_nearby_multiplier * enemy_player_nearby_distances[i];
            }
        }

        if (falling_damage)
        {
            result *= configuration->falling_damage_multiplier;
        }
        if (ai_betrayed)
        {
            result *= configuration->ai_multiplier;
        }
        if (self_damage)
        {
            result *= configuration->self_damage_multiplier;
        }
        if (same_squad)
        {
            result *= configuration->same_squad_multiplier;
        }
    }
    return result;
}

void game_grief_handle_incident(long incident_type, long betraying_player_index, long betrayed_player_index, s_damage_reporting_info const & damage_reporting_info)
{
    if ((incident_type == k_grief_incident_betrayal_alt || incident_type == k_grief_incident_betrayal) &&
        betraying_player_index != NONE &&
        betrayed_player_index != NONE)
    {
        game_grief_record_betrayal(betraying_player_index, betrayed_player_index, damage_reporting_info.type);
    }
}

void game_grief_record_betrayal(long betraying_player_index, long betrayed_unit_index, e_damage_reporting_type damage_reporting_type)
{
    float total_penalty = game_grief_get_betrayal_penalty();
    float modifier = game_grief_calculate_penalty_modifier(betraying_player_index, betrayed_unit_index, damage_reporting_type);
    total_penalty += get_network_configuration().griefer.betrayal_base_penalty * modifier;

    game_results_griefing_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index), _game_results_player_griefing_statistic_betrayals, 1.0f);
    game_results_griefing_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index), _game_results_player_griefing_statistic_betrayal_penalty, get_network_configuration().griefer.betrayal_base_penalty * modifier);

    if (game_grief_should_penalize_player(betraying_player_index))
    {
        game_grief_globals.last_betrayal_decay_time = system_milliseconds();
        game_grief_update_global_preferences_betrayal_penalty(total_penalty);
    }

    if (game_grief_should_log_player(betraying_player_index))
    {
        game_grief_globals.debug_betrayal_penalty = true;
        game_grief_globals.debug_custom_penalty = false;
        s_game_grief_betrayal_penalty penalty;
        game_grief_get_penalty_modifiers(betraying_player_index, betrayed_unit_index, damage_reporting_type, &penalty);
        c_static_string<1024> debug_string;
        penalty.print(&debug_string, &get_network_configuration().griefer);
        generate_event(_event_message, "game:grief:");
        generate_event(
            _event_message,
            "game:grief:(betrayal: base penalty: %f %s) total penalty: %f",
            get_network_configuration().griefer.betrayal_base_penalty,
            debug_string.get_string(),
            get_network_configuration().griefer.betrayal_base_penalty * modifier);
        generate_event(_event_message, "game:grief:game penalty: %f", game_grief_get_betrayal_penalty());
        if (!game_grief_is_matchmade_game())
        {
            generate_event(_event_message, "game:grief:box penalty: %f", global_preferences_get_betrayal_penalty());
        }
    }
    generate_event(
        _event_status,
        "absolute player %d betrayed (penalty %f, %s)!",
        DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index),
        total_penalty,
        game_grief_betrayal_penalty_past_griefer_threshold(total_penalty) ? "GRIEFER" : "not yet griefer");
}

void s_game_grief_betrayal_penalty::print(c_static_string<1024> * out_string, s_griefer_configuration * configuration)
{
    out_string->print("[");
    if (betrayal_booting_disabled)
    {
        out_string->append_print("betrayal booting disabled: 0.0f   ");
    }
    if (betrayal_points_enabled)
    {
        out_string->append_print("betrayal points enabled: 0.0f   ");
    }
    if (ranked_match)
    {
        out_string->append_print("ranked match: %f   ", configuration->ranked_matchmaking_multiplier);
    }
    if (social_match)
    {
        out_string->append_print("social match: %f   ", configuration->social_matchmaking_multiplier);
    }
    if (custom_game)
    {
        out_string->append_print("custom game: %f   ", configuration->custom_game_multiplier);
    }
    if (matchmade_with_no_randoms)
    {
        out_string->append_print("matchmade game with no randoms: %f   ", configuration->custom_game_multiplier);
    }
    for (long i = 0; i < k_grief_nearby_enemy_maximum_count; i++)
    {
        if (enemy_ai_nearby_distances[i] > -k_real_epsilon)
        {
            out_string->append_print("enemy ai nearby: %f   ", configuration->enemy_ai_nearby_multiplier);
        }
        if (enemy_player_nearby_distances[i] > -k_real_epsilon)
        {
            out_string->append_print("enemy player nearby: %f   ", configuration->enemy_player_nearby_multiplier);
        }
    }
    if (falling_damage)
    {
        out_string->append_print("Falling damage: %f   ", configuration->falling_damage_multiplier);
    }
    if (ai_betrayed)
    {
        out_string->append_print("AI was betrayed: %f   ", configuration->ai_multiplier);
    }
    if (self_damage)
    {
        out_string->append_print("Self Damage: %f   ", configuration->self_damage_multiplier);
    }
    if (same_squad)
    {
        out_string->append_print("Same squad: %f   ", configuration->same_squad_multiplier);
    }
    out_string->append_print("] *Modifier Total: %f*   ", calculate_penalty_modifier(configuration));
}

void game_grief_player_damaged_unit(long betraying_player_index, long betrayed_unit_index, s_damage_reporting_info const & damage_reporting_info, bool is_betrayal_damage, float shield_damage, float body_damage)
{
    assert_tag_debug_untracked_jul_11_2011(1150, betraying_player_index!=k_player_index_none);
    assert_tag_debug_untracked_jul_11_2011(1151, betrayed_unit_index!=NONE);

    object_datum * victim_unit = (object_datum *)object_get_and_verify_type(betrayed_unit_index, _object_type_mask_unit);
    if (!incident_get_paused() &&
        is_betrayal_damage &&
        (victim_unit->unit.m_unknown_1BC != NONE || victim_unit->unit.m_unknown_1CC != NONE))
    {
        float betrayal_penalty = game_grief_get_betrayal_penalty();
        float modifier = game_grief_calculate_penalty_modifier(betraying_player_index, betrayed_unit_index, damage_reporting_info.type);
        betrayal_penalty += get_network_configuration().griefer.shield_damage_base_penalty * shield_damage * modifier;
        betrayal_penalty += get_network_configuration().griefer.body_damage_base_penalty * body_damage * modifier;

        game_results_griefing_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index), _game_results_player_griefing_statistic_shield_damage, shield_damage);
        game_results_griefing_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index), _game_results_player_griefing_statistic_body_damage, body_damage);
        game_results_griefing_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index), _game_results_player_griefing_statistic_shield_damage_penalty, get_network_configuration().griefer.shield_damage_base_penalty * shield_damage * modifier);
        game_results_griefing_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(betraying_player_index), _game_results_player_griefing_statistic_body_damage_penalty, get_network_configuration().griefer.body_damage_base_penalty * body_damage * modifier);

        if (game_grief_should_penalize_player(betraying_player_index))
        {
            game_grief_globals.last_betrayal_decay_time = system_milliseconds();
            game_grief_update_global_preferences_betrayal_penalty(betrayal_penalty);
        }

        if (game_grief_should_log_player(betraying_player_index))
        {
            game_grief_globals.debug_betrayal_penalty = false;
            game_grief_globals.debug_custom_penalty = false;
            game_grief_globals.debug_body_damage = body_damage;
            game_grief_globals.debug_shield_damage = shield_damage;
            s_game_grief_betrayal_penalty penalty;
            game_grief_get_penalty_modifiers(betraying_player_index, betrayed_unit_index, damage_reporting_info.type, &penalty);
            c_static_string<1024> debug_string;
            penalty.print(&debug_string, &get_network_configuration().griefer);
            generate_event(_event_message, "game:grief:");
            if (shield_damage > 0.0f)
            {
                generate_event(
                    _event_message,
                    "game:grief:(shield damage: damage: %f base penalty: %f %s) total penalty: %f",
                    shield_damage,
                    get_network_configuration().griefer.shield_damage_base_penalty,
                    debug_string.get_string(),
                    get_network_configuration().griefer.shield_damage_base_penalty * shield_damage * modifier);
            }
            if (body_damage > 0.0f)
            {
                generate_event(
                    _event_message,
                    "game:grief:(body damage:   damage: %f base penalty: %f %s) total penalty: %f",
                    body_damage,
                    get_network_configuration().griefer.body_damage_base_penalty,
                    debug_string.get_string(),
                    get_network_configuration().griefer.body_damage_base_penalty * body_damage * modifier);
            }
            generate_event(_event_message, "game:grief:game penalty: %f", game_grief_get_betrayal_penalty());
            if (!game_grief_is_matchmade_game())
            {
                generate_event(_event_message, "game:grief:box penalty: %f", global_preferences_get_betrayal_penalty());
            }
        }
    }
}

void game_grief_record_custom_penalty(long betraying_player_index, float base_penalty)
{
    if (!incident_get_paused())
    {
        float total_penalty = game_grief_get_betrayal_penalty();
        float modifier = game_grief_calculate_penalty_modifier(betraying_player_index, NONE, (e_damage_reporting_type)1);
        total_penalty += base_penalty * modifier;

        if (game_grief_should_penalize_player(betraying_player_index))
        {
            game_grief_globals.last_betrayal_decay_time = system_milliseconds();
            game_grief_update_global_preferences_betrayal_penalty(total_penalty);
        }

        if (game_grief_should_log_player(betraying_player_index))
        {
            game_grief_globals.debug_custom_penalty = true;
            game_grief_globals.debug_betrayal_penalty = false;
            game_grief_globals.debug_custom_damage = base_penalty;
            s_game_grief_betrayal_penalty penalty;
            game_grief_get_penalty_modifiers(betraying_player_index, NONE, (e_damage_reporting_type)1, &penalty);
            c_static_string<1024> debug_string;
            penalty.print(&debug_string, &get_network_configuration().griefer);
            generate_event(_event_message, "game:grief:");
            generate_event(
                _event_message,
                "game:grief:(custom: base penalty: %f %s) total penalty: %f",
                base_penalty,
                debug_string.get_string(),
                base_penalty * modifier);
            generate_event(_event_message, "game:grief:game penalty: %f", game_grief_get_betrayal_penalty());
            if (!game_grief_is_matchmade_game())
            {
                generate_event(_event_message, "game:grief:box penalty: %f", global_preferences_get_betrayal_penalty());
            }
        }
    }
}

void game_grief_record_ejection(long ejected_player_index)
{
    if (!game_is_playback())
    {
        s_game_grief_globals * grief_globals = &game_grief_globals;
        float eviction_penalty = global_preferences_get_eviction_penalty();
        grief_globals->last_eject_decay_time = system_milliseconds();
        eviction_penalty += 1.0f;
        global_preferences_set_eviction_penalty(eviction_penalty);
        generate_event(_event_message, "game:grief:eviction: eviction penalty: %f", global_preferences_get_eviction_penalty());
    }
}

void game_grief_record_reprieve(void)
{
    if (!game_is_playback())
    {
        game_grief_globals.last_reprieve_time = system_milliseconds();
        generate_event(_event_message, "game:grief:forgiveness: forgiveness recorded");
    }
}

bool game_grief_can_eject(long player_index)
{
    bool result = false;
    if (!game_is_playback())
    {
        bool enabled = true;
        if (current_game_variant() != NULL)
        {
            enabled = current_game_variant()->get_active_variant()->get_social_options()->get_betrayal_booting_enabled();
        }
        if (enabled)
        {
            float eviction_penalty = global_preferences_get_eviction_penalty();
            if (eviction_penalty < get_network_configuration().griefer.ejection_cutoff &&
                game_grief_globals.last_reprieve_time <= 0)
            {
                result = true;
            }
            else
            {
                result = false;
            }
        }
    }
    return result;
}

void game_grief_create_ui_for_local_user(e_controller_index betrayed_controller_index, s_player_identifier const * betrayer_player_identifier, s_player_configuration const * betrayer_player_configuration)
{
    assert_tag_debug_untracked_jul_11_2011(1354, betrayer_player_identifier);
    assert_tag_debug_untracked_jul_11_2011(1355, betrayer_player_configuration);
    if (!game_is_playback())
    {
        assert_tag_debug_untracked_jul_11_2011(1359, VALID_CONTROLLER(betrayed_controller_index));
        e_window_index window_index = user_interface_get_window_for_controller(betrayed_controller_index);
        c_cui_screen_parameters screen_parameters(window_index, betrayed_controller_index);
        c_cui_player_select_parameters player_select_parameters(*betrayer_player_identifier, betrayer_player_configuration);
        screen_parameters.m_unknown_14 = 1;
        game_grief_globals.boot_betrayer_ui_references[betrayed_controller_index].get()->create_by_name(
            cui_screen_manager_get(),
            0x000200C3,
            &screen_parameters,
            &player_select_parameters);
    }
}

void game_grief_dismiss_ui_for_local_user(e_controller_index betrayed_controller_index)
{
    if (!game_is_playback())
    {
        assert_tag_debug_untracked_jul_11_2011(1377, VALID_CONTROLLER(betrayed_controller_index));
        game_grief_globals.boot_betrayer_ui_references[betrayed_controller_index].get()->destroy();
    }
}

bool game_grief_get_ui_active_for_local_user(e_controller_index controller_index)
{
    bool result = false;
    if (!game_is_playback())
    {
        assert_tag_debug_untracked_jul_11_2011(1392, VALID_CONTROLLER(controller_index));
        result = game_grief_globals.boot_betrayer_ui_references[controller_index].get_const()->is_valid();
    }
    return result;
}

template<typename t_line>
void s_game_grief_betrayal_penalty::appendf(t_line * lines, s_griefer_configuration * configuration)
{
    if (betrayal_booting_disabled)
    {
        lines[game_grief_globals.status_line_count++].appendf("betrayal booting disabled: 0.0f   ");
    }
    if (betrayal_points_enabled)
    {
        lines[game_grief_globals.status_line_count++].appendf("betrayal points enabled: 0.0f   ");
    }
    if (ranked_match)
    {
        lines[game_grief_globals.status_line_count++].appendf("ranked match: %f   ", configuration->ranked_matchmaking_multiplier);
    }
    if (social_match)
    {
        lines[game_grief_globals.status_line_count++].appendf("social match: %f   ", configuration->social_matchmaking_multiplier);
    }
    if (custom_game)
    {
        lines[game_grief_globals.status_line_count++].appendf("custom game: %f   ", configuration->custom_game_multiplier);
    }
    if (matchmade_with_no_randoms)
    {
        lines[game_grief_globals.status_line_count++].appendf("matchmade game with no randoms: %f   ", configuration->custom_game_multiplier);
    }
    for (long i = 0; i < k_grief_nearby_enemy_maximum_count; i++)
    {
        if (enemy_ai_nearby_distances[i] > -k_real_epsilon)
        {
            lines[game_grief_globals.status_line_count++].appendf("enemy ai nearby: %f   ", configuration->enemy_ai_nearby_multiplier);
        }
        if (enemy_player_nearby_distances[i] > -k_real_epsilon)
        {
            lines[game_grief_globals.status_line_count++].appendf("enemy player nearby: %f   ", configuration->enemy_player_nearby_multiplier);
        }
    }
    if (falling_damage)
    {
        lines[game_grief_globals.status_line_count++].appendf("Falling damage: %f   ", configuration->falling_damage_multiplier);
    }
    if (ai_betrayed)
    {
        lines[game_grief_globals.status_line_count++].appendf("AI was betrayed: %f   ", configuration->ai_multiplier);
    }
    if (self_damage)
    {
        lines[game_grief_globals.status_line_count++].appendf("Self Damage: %f   ", configuration->self_damage_multiplier);
    }
    if (same_squad)
    {
        lines[game_grief_globals.status_line_count++].appendf("Same squad: %f   ", configuration->same_squad_multiplier);
    }
    lines[game_grief_globals.status_line_count++].appendf("Modifier Total: %f   ", calculate_penalty_modifier(configuration));
}
