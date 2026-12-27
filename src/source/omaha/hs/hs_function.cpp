/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\sound\game_sound.h"
#include "omaha\camera\camera.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\units\vehicles.h"

/* ---------- definitions */

struct hs_function_definition
{
    short return_type;
    short flags;
    char const * name;
};

struct hs_stack_frame
{
    long expression_index;
};

struct hs_syntax_node
{
    unsigned char header[20];
    short line_number;
};

struct ai_index_actor_iterator
{
    long actor_index;
    unsigned char state[64];
};

struct actor_datum;

struct hs_thread_command_script_view
{
    unsigned char header[12];
    long sleep_until;
    unsigned char middle[16];
    unsigned char type;
    unsigned char flags;
    unsigned short alignment;
    long ai_index;
};

struct hs_unit_weapon_view
{
    unsigned char header[834];
    char active_weapon_index;
};

enum e_button_presets { k_e_button_presets_first = 0 };
enum e_campaign_difficulty_level { k_e_campaign_difficulty_level_first = 0 };
enum e_game_skulls { k_e_game_skulls_first = 0 };
enum e_joystick_presets { k_e_joystick_presets_first = 0 };
enum e_subtitle_setting { k_e_subtitle_setting_first = 0 };
enum e_voice_output_setting { k_e_voice_output_setting_first = 0 };

class c_gui_error_manager
{
public:
    bool post_error(long error_name, enum e_controller_index controller_index, bool is_toast);
    bool post_toast(long error_name);
    void resolve_error(long error_name, enum e_controller_index controller_index);
    void clear_error(long error_name, enum e_controller_index controller_index);
};

class c_surface_tiling
{
public:
    enum e_configuration { k_configuration_default = 0 };
    static enum e_configuration g_configuration;
    static enum e_configuration get_current_configuration(void);
};

#define HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index) \
    do { \
        hs_thread * thread = hs_thread_get(thread_index); \
        if ((thread->flags & (1 << 4)) != 0) \
        { \
            hs_function_definition const * function = hs_function_get(function_index); \
            short line_number = NONE; \
            if (hs_thread_stack(thread)->expression_index != NONE) \
            { \
                hs_syntax_node * node = hs_syntax_get(hs_thread_stack(thread)->expression_index); \
                line_number = node->line_number; \
            } \
            generate_event(_event_warning, "hs: %s: %s   (line #: %i)", hs_thread_format(thread_index), function->name, line_number); \
            generate_event(_event_warning, "%s: %s   (line #: %i)", hs_thread_format(thread_index), function->name, line_number); \
        } \
    } while (0)

#define HS_CS_BEGIN(function_index, thread_index, initialize) \
    long * actual_parameters = NULL; \
    actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize); \
    if (actual_parameters) \
    { \
        hs_thread_command_script_view * thread = reinterpret_cast<hs_thread_command_script_view *>(hs_thread_get(thread_index)); \
        long ai_index = NONE; \
        long param_index = 0; \
        if (thread->type == _hs_thread_type_runtime_internal_evaluate) \
        { \
            ai_index = thread->ai_index; \
        } \
        else if (actual_parameters != NULL) \
        { \
            ai_index = actual_parameters[0]; \
            param_index = 1; \
        } \
        else \
        { \
            generate_event(_event_error, "hs: You are attempting to call a cs function outside of a command script, but not specifying parameters that could not be implied"); \
        } \
        ai_index_actor_iterator iterator; \
        ai_index_actor_iterator_new(ai_index, &iterator); \
        while (ai_index_actor_iterator_next(&iterator)) \
        { \
            long actor_index = iterator.actor_index; \
            long cs_index = cs_index_from_thread(actor_index, thread_index, true); \
            if (cs_index != NONE) \
            {

#define HS_CS_BEGIN_ZERO(function_index, thread_index, initialize) \
    long * actual_parameters = NULL; \
    if (0) \
    { \
        actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize); \
    } \
    { \
        hs_thread_command_script_view * thread = reinterpret_cast<hs_thread_command_script_view *>(hs_thread_get(thread_index)); \
        long ai_index = NONE; \
        long param_index = 0; \
        if (thread->type == _hs_thread_type_runtime_internal_evaluate) \
        { \
            ai_index = thread->ai_index; \
        } \
        else if (actual_parameters != NULL) \
        { \
            ai_index = actual_parameters[0]; \
            param_index = 1; \
        } \
        else \
        { \
            generate_event(_event_error, "hs: You are attempting to call a cs function outside of a command script, but not specifying parameters that could not be implied"); \
        } \
        ai_index_actor_iterator iterator; \
        ai_index_actor_iterator_new(ai_index, &iterator); \
        while (ai_index_actor_iterator_next(&iterator)) \
        { \
            long actor_index = iterator.actor_index; \
            long cs_index = cs_index_from_thread(actor_index, thread_index, true); \
            if (cs_index != NONE) \
            {

#define HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize) \
    long * actual_parameters = NULL; \
    actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize); \
    if (actual_parameters) \
    { \
        hs_thread_command_script_view * thread = reinterpret_cast<hs_thread_command_script_view *>(hs_thread_get(thread_index)); \
        long ai_index = NONE; \
        long param_index = 0; \
        bool blocking = false; \
        if (thread->type == _hs_thread_type_runtime_internal_evaluate) \
        { \
            ai_index = thread->ai_index; \
            blocking = true; \
        } \
        else if (actual_parameters != NULL) \
        { \
            ai_index = actual_parameters[0]; \
            blocking = *reinterpret_cast<bool *>(&actual_parameters[1]); \
            param_index = 2; \
        } \
        else \
        { \
            generate_event(_event_error, "hs: You are attempting to call a cs function outside of a command script, but not specifying parameters that could not be implied"); \
        } \
        ai_index_actor_iterator iterator; \
        ai_index_actor_iterator_new(ai_index, &iterator); \
        while (ai_index_actor_iterator_next(&iterator)) \
        { \
            long actor_index = iterator.actor_index; \
            long cs_index = cs_index_from_thread(actor_index, thread_index, true); \
            if (cs_index != NONE) \
            {

#define HS_CS_END_BLOCKING(thread_index) \
                if (blocking) \
                { \
                    thread->sleep_until = -3; \
                    thread->ai_index = ai_index; \
                } \
            } \
        } \
        hs_return(thread_index, 0); \
    }

#define HS_CS_END(thread_index) \
            } \
        } \
        hs_return(thread_index, 0); \
    }

/* ---------- prototypes */

extern long * hs_macro_function_evaluate(short function_index, long thread_index, bool initialize);
extern void hs_return(long thread_index, long value);
extern hs_function_definition const * hs_function_get(short function_index);
extern hs_stack_frame * hs_thread_stack(hs_thread * thread);
extern hs_syntax_node * hs_syntax_get(long expression_index);
extern char const * hs_thread_format(long thread_index);
extern void ai_index_actor_iterator_new(long ai_index, ai_index_actor_iterator * iterator);
extern actor_datum * ai_index_actor_iterator_next(ai_index_actor_iterator * iterator);
extern long cs_index_from_thread(long actor_index, long thread_index, bool require_valid);
extern unsigned long * get_random_seed_address(void);
extern short _random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, short min_value, short max_value);
extern float _real_random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, float min_value, float max_value);
extern void * object_get_and_verify_type_const(long object_index, unsigned long type_mask);
extern long unit_inventory_get_weapon(long unit_index, short weapon_index);
extern void hs_object_definition_predict_all(long definition_index);
extern c_gui_error_manager * user_interface_error_manager_get(void);

extern bool add_runtime_point_to_set(char const *, char const *, float, float, float, float);
extern bool add_runtime_point_to_set_from_camera(char const *, char const *, float, float);
extern bool add_spawn_point_to_squad_from_camera(char const *, char const *, long, float);
extern bool add_spawn_point_to_squad_from_pointref(char const *, char const *, long, long);
extern void ai_attach_cs(long, short);
extern bool ai_cast(long, long, bool, short, long);
extern bool ai_cast(long, long, bool, short, long, long);
extern bool ai_cast(long, long, bool, short, long, long, long);
extern bool ai_cast(long, long, bool, short, long, long, long, long);
extern bool ai_cast(long, long, bool, short, long, long, long, long, long);
extern bool ai_cast(long, long, bool, short, long, long, long, long, long, long);
extern bool ai_cast(long, long, bool, short, long, long, long, long, long, long, long);
extern void ai_clear_lod(long);
extern void ai_cue_place_by_name(long);
extern void ai_cue_remove_by_name(long);
extern void ai_dialogue_log_dump(char const *);
extern void ai_dialogue_log_reset(void);
extern short ai_enter_squad_vehicles(long);
extern short ai_fighting_count(long);
extern void ai_force_full_lod(long);
extern void ai_force_low_lod(long);
extern void ai_globals_actor_dialogue_effect_enable(long, bool);
extern void ai_globals_actor_dialogue_enable(long, bool);
extern void ai_globals_dialogue_enable(bool);
extern void ai_globals_dialogue_updating_enable(bool);
extern bool ai_globals_get_ai_active(void);
extern void ai_globals_grenades_enabled(bool);
extern void ai_globals_infection_suppress(long);
extern void ai_globals_num_full_detail_actors(void);
extern void ai_globals_player_dialogue_enable(bool);
extern void ai_globals_set_ai_active(bool);
extern void ai_globals_set_fast_and_dumb(bool);
extern void ai_globals_set_full_detail_actors(short);
extern void ai_magically_see(long, long);
extern void ai_magically_see_object(long, long);
extern void ai_place_wave2(long, long, long);
extern void ai_place_wave(long, long);
extern void ai_place_wave_in_limbo2(long, long, long);
extern void ai_place_wave_in_limbo(long, long);
extern short ai_play_line(long, long);
extern short ai_play_line_at_player(long, long);
extern short ai_play_line_on_object(long, long);
extern short ai_play_line_on_object_for_team(long, long, short);
extern short ai_play_line_on_point_set2(long, long, short, long);
extern short ai_play_line_on_point_set(long, long, short);
extern long ai_player_get_vehicle_squad(long);
extern short ai_profile_change_render_spray(void);
extern void ai_queue_cs(long, short);
extern void ai_render_evaluations_shading(long);
extern void ai_render_evaluations_shading_all(void);
extern void ai_render_evaluations_shading_none(void);
extern void ai_scripting_abort_activity(long);
extern long ai_scripting_add_cell_to_runtime_squad(char const *, char const *);
extern long ai_scripting_ai_index_from_spawn_formation(long, long);
extern void ai_scripting_allegiance(enum e_campaign_team, enum e_campaign_team);
extern void ai_scripting_allegiance_break(enum e_campaign_team, enum e_campaign_team);
extern bool ai_scripting_allegiance_broken(enum e_campaign_team, enum e_campaign_team);
extern void ai_scripting_allegiance_remove(enum e_campaign_team, enum e_campaign_team);
extern void ai_scripting_allow_dormant(long, bool);
extern void ai_scripting_berserk(long, bool);
extern long ai_scripting_body_count(long);
extern void ai_scripting_braindead(long, bool);
extern void ai_scripting_braindead_by_unit(long, bool);
extern void ai_scripting_break_on_vocalization(long);
extern void ai_scripting_bring_forward(long, float);
extern void ai_scripting_cannot_die(long, bool);
extern bool ai_scripting_carrying_player(long);
extern bool ai_scripting_clear_runtime_pointsets(char const *);
extern bool ai_scripting_clear_runtime_squads(void);
extern short ai_scripting_combat_status(long);
extern bool ai_scripting_create_runtime_squad(char const *);
extern void ai_scripting_deselect(void);
extern void ai_scripting_disposable(long, bool);
extern void ai_scripting_disregard_orphans(long);
extern void ai_scripting_dont_do_avoidance(long, bool);
extern void ai_scripting_drop_ai(char const *, char const *);
extern void ai_scripting_dump_behavior_tree(bool);
extern void ai_scripting_enable_object_grenade_attack(long, bool);
extern void ai_scripting_enable_object_vehicle_targeting(long, bool);
extern void ai_scripting_engineer_explode(long);
extern void ai_scripting_erase(long);
extern void ai_scripting_erase_all(void);
extern void ai_scripting_erase_inactive(long, short);
extern void ai_scripting_exit_limbo(long);
extern void ai_scripting_exit_vehicle2(long);
extern void ai_scripting_exit_vehicle(long, long);
extern void ai_scripting_fire_dialogue_event(long, char const *, long);
extern bool ai_scripting_flock_create(long);
extern bool ai_scripting_flock_definition_set(long, long);
extern bool ai_scripting_flock_delete(long);
extern void ai_scripting_flock_destination_copy_position(long, long, long);
extern void ai_scripting_flock_destination_set_enabled(long, long, bool);
extern void ai_scripting_flock_destination_set_position(long, long, long);
extern bool ai_scripting_flock_destroy(long);
extern void ai_scripting_flock_set_targeting_group(long, short);
extern void ai_scripting_flock_unperch(long);
extern void ai_scripting_flood_disperse(long, long);
extern void ai_scripting_force_active(long, bool);
extern void ai_scripting_force_active_by_unit(long, bool);
extern char const * ai_scripting_get_current_map_name(void);
extern long ai_scripting_get_object(long);
extern long ai_scripting_get_runtime_squad_cell_count(char const *);
extern long ai_scripting_get_squad(long);
extern long ai_scripting_get_turret_ai(long, short);
extern long ai_scripting_get_unit(long);
extern void ai_scripting_grunt_kamikaze(long);
extern void ai_scripting_ignore(long, bool);
extern long ai_scripting_in_vehicle_count(long);
extern bool ai_scripting_is_attacking(long);
extern void ai_scripting_kill(long);
extern void ai_scripting_kill_no_statistics(long);
extern void ai_scripting_kill_silent(long);
extern bool ai_scripting_leadership(long);
extern bool ai_scripting_leadership_all(long);
extern long ai_scripting_living_count(long);
extern float ai_scripting_living_fraction(long);
extern void ai_scripting_migrate(long, long);
extern void ai_scripting_migrate_forever(long, long);
extern void ai_scripting_migrate_infantry(long, long);
extern long ai_scripting_nearest_point(long, long);
extern long ai_scripting_nonswarm_count(long);
extern void ai_scripting_objective_patrol_disallow(long, bool);
extern bool ai_scripting_pathfinding_generate_all(void);
extern void ai_scripting_place2(long, short);
extern void ai_scripting_place(long);
extern void ai_scripting_place_in_limbo2(long, short);
extern void ai_scripting_place_in_limbo(long);
extern void ai_scripting_place_in_vehicle(long, long);
extern void ai_scripting_play_vocalization(long);
extern void ai_scripting_play_vocalization_on_team(long, enum e_campaign_team);
extern bool ai_scripting_player_any_needs_vehicle(void);
extern bool ai_scripting_player_in_vehicle(long);
extern bool ai_scripting_player_needs_vehicle(long);
extern void ai_scripting_playfight(long, bool);
extern long ai_scripting_point_count(long);
extern long ai_scripting_point_set_get_point(long, short);
extern void ai_scripting_prefer_target(long, bool);
extern void ai_scripting_prefer_target_ai(long, long, bool);
extern void ai_scripting_prefer_target_team(long, enum e_campaign_team);
extern long ai_scripting_random_point(long, float, float, float);
extern void ai_scripting_reconnect(void);
extern void ai_scripting_render_paths_all(void);
extern void ai_scripting_renew(long);
extern void ai_scripting_reset_objective(long);
extern void ai_scripting_resurrect(long);
extern void ai_scripting_select_squad(long);
extern void ai_scripting_selected_actor_jump(float, float);
extern void ai_scripting_set_active_camo(long, bool);
extern void ai_scripting_set_activity(long, long);
extern void ai_scripting_set_blind(long, bool);
extern void ai_scripting_set_clump_index(long, short);
extern void ai_scripting_set_clump_perception_range(float);
extern void ai_scripting_set_clump_targeting_group(short);
extern void ai_scripting_set_combat_status(long, short);
extern void ai_scripting_set_deaf(long, bool);
extern void ai_scripting_set_fireteam_absorber(long, bool);
extern void ai_scripting_set_highlight(long, bool);
extern void ai_scripting_set_object_ownership(long, enum e_campaign_team);
extern void ai_scripting_set_object_targeting_bias(long, float);
extern void ai_scripting_set_object_targeting_ranges(long, float, float);
extern bool ai_scripting_set_spawn_point_vehicle(long, char const *);
extern bool ai_scripting_set_spawn_point_weapons(long, char const *, char const *);
extern void ai_scripting_set_stuck_velocity_threshold(long, float);
extern void ai_scripting_set_targeting_group2(long, short, bool);
extern void ai_scripting_set_targeting_group(long, short);
extern bool ai_scripting_set_task2(long, long);
extern bool ai_scripting_set_task(long, long, long);
extern bool ai_scripting_set_task_condition(long, bool);
extern void ai_scripting_set_team(long, enum e_campaign_team);
extern void ai_scripting_set_weapon_up(long, bool);
extern void ai_scripting_squad_enumerate_immigrants(long, bool);
extern long ai_scripting_squad_group_get_squad(long, short);
extern short ai_scripting_squad_group_get_squad_count(long);
extern float ai_scripting_strength(long);
extern void ai_scripting_stuck_flying_enable_kill(long, bool);
extern void ai_scripting_suppress_combat(long, bool);
extern void ai_scripting_survival_cleanup(long, bool, bool);
extern long ai_scripting_swarm_count(long);
extern short ai_scripting_task_status(long);
extern void ai_scripting_teleport(long, long);
extern void ai_scripting_teleport_to_spawn_point_if_outside_bsp(long);
extern short ai_scripting_vehicle_count(long);
extern void ai_scripting_verify_tags(void);
extern bool ai_scripting_vitality_pinned(long);
extern bool ai_scripting_wall_lean(long);
extern short ai_spawn_count(long);
extern void ai_stack_cs(long, short);
extern short ai_task_count(long);
extern void ai_vehicle_enter2(long, long);
extern void ai_vehicle_enter(long, long, long);
extern void ai_vehicle_enter_immediate2(long, long);
extern void ai_vehicle_enter_immediate(long, long, long);
extern void ai_vehicle_flip(long);
extern long ai_vehicle_get(long);
extern long ai_vehicle_get_from_spawn_point(long);
extern long ai_vehicle_get_from_squad(long, short);
extern short ai_vehicle_get_squad_count(long);
extern bool ai_vehicle_overturned(long);
extern bool ai_vehicle_reserve(long, bool);
extern bool ai_vehicle_reserve_seat(long, long, bool);
extern void airstrike_enable(bool);
extern void airstrike_set_launches_remaining(long);
extern bool airstrike_weapons_exist(void);
extern void animation_cache_flush(void);
extern void animation_cache_stats_reset(void);
extern bool animation_manager_add_preferred_animation(long, long);
extern void animation_manager_clear_preferred_animations(void);
extern void animation_statistics_dump(void);
extern void assert_handler_force_debugger_always_present(bool);
extern void assert_handler_force_debugger_not_present(bool);
extern void async_setup_set_thread_work_delay(long, long);
extern void async_test_hang(float, long, long);
extern void attract_mode_set_countdown_length(long);
extern void attract_mode_start(void);
extern void autosave_queue_free_up_space(void);
extern void bandwidth_profiler_enable(bool);
extern void bandwidth_profiler_set_context(bool);
extern void bink_playback_stop(void);
extern long bink_playback_time_left_hs_ticks(void);
extern void biped_force_ground_fitting_on(long, bool);
extern void biped_scripting_ragdoll(long);
extern void breakable_surfaces_enable(bool);
extern void breakable_surfaces_reset(void);
extern void bug_now_on_next_kill(char const *);
extern void camera_render_main_camera_to_texture_camera(bool);
extern void campaign_metagame_award_points(long, long);
extern void campaign_metagame_award_skull(long, enum e_game_skulls);
extern bool campaign_metagame_enabled(void);
extern long campaign_metagame_get_player_score(long);
extern void campaign_metagame_time_pause(bool);
extern void challenge_advance_for_controller_by_indices_hs(enum e_controller_index, long, long, bool);
extern void challenge_advance_for_controller_hs(enum e_controller_index, long, bool);
extern void challenge_complete_for_controller_by_indices_hs(enum e_controller_index, long, long, bool);
extern void challenge_complete_for_controller_hs(enum e_controller_index, long, bool);
extern void challenges_activate_challenge_hs(long, long, long);
extern void challenges_clear_hs(void);
extern void challenges_enable_lsp_synchronization_hs(bool);
extern void challenges_list_active_challenges_for_controller_hs(enum e_controller_index);
extern void cheat_active_camouflage(bool);
extern void cheat_active_camouflage_by_player(long, bool);
extern void cheat_all_powerups(void);
extern void cheat_all_vehicles(void);
extern void cheat_all_weapons(void);
extern void cheat_drop_tag_name(char const *);
extern void cheat_drop_tag_name_with_permutation_hs(char const *, char const *);
extern void cheat_drop_tag_name_with_variant_hs(char const *, char const *);
extern void cheat_drop_tag_safe_hs(long);
extern void cheat_teleport_to_camera(void);
extern void cheat_update_dropped_tag_permutation_hs(char const *, char const *);
extern void cheats_load(void);
extern void chud_messaging_post_medal(long, long);
extern void chud_scripting_bonus_round_set_timer(float);
extern void chud_scripting_bonus_round_show_timer(bool);
extern void chud_scripting_bonus_round_start_timer(bool);
extern void chud_scripting_class_fade_chapter_title(long, float, long);
extern void chud_scripting_class_fade_cinematics(long, float, long);
extern void chud_scripting_class_fade_crosshair(long, float, long);
extern void chud_scripting_class_fade_grenades(long, float, long);
extern void chud_scripting_class_fade_messages(long, float, long);
extern void chud_scripting_class_fade_motion_sensor(long, float, long);
extern void chud_scripting_class_fade_shield(long, float, long);
extern void chud_scripting_class_fade_weapon_stats(long, float, long);
extern void chud_scripting_clear_hs_variable(long, long);
extern void chud_scripting_cutscene_flag_set_vertical_offset(short, float);
extern float chud_scripting_get_hs_variable(long, long);
extern void chud_scripting_object_set_vertical_offset(long, float);
extern void chud_scripting_post_message(long, long);
extern void chud_scripting_post_message(char const *);
extern void chud_scripting_set_countdown_hs_variable(long, long, float);
extern void chud_scripting_set_countup_hs_variable(long, long, float);
extern void chud_scripting_set_fade(float, float);
extern void chud_scripting_set_static_hs_variable(long, long, float);
extern void chud_scripting_show(bool);
extern void chud_scripting_show_cinematics(bool);
extern void chud_scripting_show_crosshair(bool);
extern void chud_scripting_show_grenades(bool);
extern void chud_scripting_show_messages(bool);
extern void chud_scripting_show_motion_sensor(bool);
extern void chud_scripting_show_screen_chapter_title(long);
extern void chud_scripting_show_screen_objective(long);
extern void chud_scripting_show_screen_training(long, long);
extern void chud_scripting_show_shield(bool);
extern void chud_scripting_show_weapon_stats(bool);
extern void chud_scripting_track_cutscene_flag(short, bool);
extern void chud_scripting_track_cutscene_flag_for_player(long, short, bool);
extern void chud_scripting_track_cutscene_flag_for_player_with_priority(long, short, long);
extern void chud_scripting_track_cutscene_flag_for_player_with_priority(long, short, long, long);
extern void chud_scripting_track_cutscene_flag_with_priority(short, long);
extern void chud_scripting_track_cutscene_flag_with_priority(short, long, long);
extern void chud_scripting_track_object(long, bool);
extern void chud_scripting_track_object_for_player(long, long, bool);
extern void chud_scripting_track_object_for_player_with_priority(long, long, long);
extern void chud_scripting_track_object_for_player_with_priority(long, long, long, long);
extern void chud_scripting_track_object_with_priority(long, long);
extern void chud_scripting_track_object_with_priority(long, long, long);
extern void chud_show_arbiter_ai_navpoint(bool);
extern void chud_texture_cam_set(bool);
extern void cinematic_camera_set_easing_in(float, float, float, float, float, float);
extern void cinematic_camera_set_easing_out(float);
extern bool cinematic_can_be_skipped(void);
extern void cinematic_clips_destroy(void);
extern void cinematic_clips_initialize_for_shot(long);
extern void cinematic_create_and_attach_players_weapon(long, long, long);
extern void cinematic_destroy(void);
extern void cinematic_fade_in(float, float, float, long);
extern long cinematic_fade_in_to_cinematic(long);
extern long cinematic_fade_in_to_game(long);
extern void cinematic_fade_out(float, float, float, long);
extern long cinematic_fade_out_from_cinematic(long);
extern long cinematic_fade_out_from_game(long);
extern long cinematic_get_early_exit(void);
extern void cinematic_get_shot(void);
extern bool cinematic_in_progress(void);
extern void cinematic_light_object(long, long, long, short);
extern void cinematic_light_object_off(long);
extern void cinematic_lighting_rebuild_all(void);
extern void cinematic_lighting_update_ambient_light(char const *, float, float, float, float);
extern void cinematic_lighting_update_analytical_light(char const *, float, float, float, float, float, float);
extern void cinematic_lighting_update_dynamic_light_direction(char const *, long, float, float, float);
extern void cinematic_lighting_update_scales(char const *, float, float, float, float);
extern void cinematic_lighting_update_vmf_light(char const *, float, float, float, float, float, float, float);
extern void cinematic_lights_destroy(void);
extern void cinematic_lights_destroy_shot(void);
extern void cinematic_lights_initialize_for_shot(long);
extern void cinematic_move_attached_objects(long, long, long, long);
extern void cinematic_object_create_cinematic_anchor(long);
extern void cinematic_object_create_from_cinematic_scene(long);
extern void cinematic_object_destroy(long);
extern void cinematic_objects_destroy_all(void);
extern void cinematic_outro_start(void);
extern void cinematic_print(char const *);
extern void cinematic_reset(void);
extern void cinematic_run_hs_script_by_name(long);
extern void cinematic_scripting_clean_up(long);
extern void cinematic_scripting_create_and_animate_cinematic_object(long, long, long, long, bool);
extern void cinematic_scripting_create_and_animate_cinematic_object_no_animation(long, long, long, bool);
extern void cinematic_scripting_create_and_animate_object(long, long, long, long, bool);
extern void cinematic_scripting_create_and_animate_object_no_animation(long, long, long, bool);
extern void cinematic_scripting_create_cinematic_object(long, long);
extern void cinematic_scripting_create_object(long, long);
extern void cinematic_scripting_create_scene(long);
extern void cinematic_scripting_destroy_object(long, long);
extern void cinematic_scripting_destroy_objects(long);
extern void cinematic_scripting_destroy_scene(long);
extern void cinematic_scripting_fade_out(float, float, float, short);
extern long cinematic_scripting_get_object(long, long);
extern long cinematic_scripting_get_object_by_name(long);
extern long cinematic_scripting_get_unit_by_name(long);
extern long cinematic_scripting_get_weapon_by_name(long);
extern bool cinematic_scripting_object_coop_flags_valid(long, long);
extern void cinematic_scripting_set_user_input_constraints(long, long, long);
extern void cinematic_scripting_start_animation(long, long, long);
extern void cinematic_scripting_start_dialogue(long, long, long, long);
extern void cinematic_scripting_start_effect(long, long, long, long);
extern void cinematic_scripting_start_music(long, long, long);
extern void cinematic_scripting_start_screen_effect(long, long, long);
extern void cinematic_scripting_stop_music(long, long, long);
extern void cinematic_scripting_stop_screen_effect(long, long, long);
extern void cinematic_scripting_suppress_bsp_object_creation(bool);
extern void cinematic_set(long);
extern void cinematic_set_active_camera(long);
extern void cinematic_set_chud_objective(short);
extern void cinematic_set_chud_objective(long, short);
extern void cinematic_set_debug_mode(bool);
extern void cinematic_set_early_exit(long);
extern void cinematic_set_shot(long, long);
extern void cinematic_set_title(short);
extern void cinematic_set_title_delayed(short, float);
extern void cinematic_show_letterbox(bool);
extern void cinematic_show_letterbox_immediate(bool);
extern void cinematic_skip_start(void);
extern void cinematic_skip_stop(void);
extern void cinematic_start(void);
extern void cinematic_stop(void);
extern long cinematic_tag_reference_get_animation(long, long, long);
extern long cinematic_tag_reference_get_bink(long);
extern long cinematic_tag_reference_get_cinematic(long);
extern long cinematic_tag_reference_get_dialogue(long, long, long, long);
extern long cinematic_tag_reference_get_effect(long, long, long, long);
extern long cinematic_tag_reference_get_music(long, long, long, long);
extern long cinematic_tag_reference_get_music_looping(long, long, long, long);
extern long cinematic_tag_reference_get_scene(long);
extern long cinematic_transition_fade_in_to_cinematic(long);
extern long cinematic_transition_fade_in_to_game(long);
extern long cinematic_transition_fade_out_from_cinematic(long);
extern long cinematic_transition_fade_out_from_game(long);
extern void closed_caption_enable(bool);
extern void closed_caption_test_add_line(bool);
extern void collision_debug_console_print_lightmap_debug(void);
extern void collision_log_enable(bool);
extern void content_test_set_active(long);
extern void content_test_set_active_test_pass(char const *, long);
extern void controller_activate_as_unsigned_in_user(enum e_controller_index, bool);
extern void controller_display_storage_device_selection(enum e_controller_index);
extern void controller_grant_achievement_by_name(enum e_controller_index, long);
extern void controller_set_waypoint_flags(enum e_controller_index, long, bool);
extern void cookie_purchase_item_buy_hs(enum e_controller_index, long, long, long);
extern void cookie_purchase_item_set_player_appearance_hs(enum e_controller_index, long, long, long);
extern void create_and_upload_bug_files(char const *);
extern void create_and_upload_bug_files_auto_name(bool);
extern void create_and_upload_bug_files_no_minidump(char const *);
extern bool create_runtime_point_set(char const *);
extern void create_secure_test_file(void);
extern void cs_abort_on_alert2(long, long, bool);
extern void cs_abort_on_alert(long, bool);
extern void cs_abort_on_combat_status2(long, long, short);
extern void cs_abort_on_combat_status(long, short);
extern void cs_abort_on_damage2(long, long, bool);
extern void cs_abort_on_damage(long, bool);
extern void cs_abort_on_vehicle_exit2(long, long, bool);
extern void cs_abort_on_vehicle_exit(long, bool);
extern void cs_action(long, long, bool, long, short);
extern void cs_action_at_object(long, long, bool, long, short);
extern void cs_action_at_player(long, long, bool, short);
extern void cs_aim(long, long, bool, long);
extern void cs_aim_object(long, long, bool, long);
extern void cs_aim_player(long, long, bool);
extern void cs_approach(long, long, bool, long, float, float, float);
extern void cs_approach_player(long, long, bool, float, float, float);
extern void cs_approach_stop(long, long);
extern void cs_boost(long, long, bool);
extern bool cs_command_script_attached(long, long);
extern bool cs_command_script_running(long, long);
extern void cs_crouch2(long, long, bool, float);
extern void cs_crouch(long, long, bool);
extern void cs_deploy_turret(long, long, bool, long);
extern void cs_die(long, long, bool, short);
extern void cs_enable_dialogue(long, long, bool);
extern void cs_enable_looking(long, long, bool);
extern void cs_enable_moving(long, long, bool);
extern void cs_enable_pathfinding_failsafe(long, long, bool);
extern void cs_enable_targeting(long, long, bool);
extern void cs_face(long, long, bool, long);
extern void cs_face_object(long, long, bool, long);
extern void cs_face_player(long, long, bool);
extern void cs_fly_by2(long, long, bool, long, float);
extern void cs_fly_by(long, long, bool, long);
extern void cs_fly_to2(long, long, bool, long, float);
extern void cs_fly_to(long, long, bool, long);
extern void cs_fly_to_and_face2(long, long, bool, long, long, float);
extern void cs_fly_to_and_face(long, long, bool, long, long);
extern void cs_flying_attach_to_spline(long, long, bool, long);
extern void cs_force_combat_status(long, long, short);
extern void cs_go_by2(long, long, bool, long, long, float);
extern void cs_go_by(long, long, bool, long, long);
extern void cs_go_to2(long, long, bool, long, float);
extern void cs_go_to(long, long, bool, long);
extern void cs_go_to_and_face(long, long, bool, long, long);
extern void cs_go_to_and_posture(long, long, bool, long, long);
extern void cs_go_to_nearest(long, long, bool, long);
extern void cs_go_to_vehicle2(long, long, bool, long, long);
extern void cs_go_to_vehicle(long, long, bool, long);
extern void cs_grenade(long, long, bool, long, short);
extern void cs_ignore_obstacles(long, long, bool);
extern void cs_jump(long, long, bool, float, float);
extern void cs_jump_to_point(long, long, bool, float, float);
extern void cs_look(long, long, bool, long);
extern void cs_look_object(long, long, bool, long);
extern void cs_look_player(long, long, bool);
extern void cs_lower_weapon(long, long, bool);
extern void cs_melee_direction(long, long, bool, long);
extern void cs_move_in_direction(long, long, bool, float, float, float);
extern void cs_move_towards2(long, long, bool, long, bool);
extern void cs_move_towards(long, long, bool, long);
extern void cs_move_towards_point(long, long, bool, long, float);
extern bool cs_moving(long, long);
extern short cs_number_queued(long);
extern void cs_pause(long, long, bool, float);
extern void cs_play_line(long, long, bool, long);
extern void cs_play_sound2(long, long, bool, long, float);
extern void cs_play_sound3(long, long, bool, long, float, float);
extern void cs_play_sound(long, long, bool, long);
extern void cs_player_melee(long, long, bool, long);
extern void cs_posture_exit(long, long);
extern void cs_posture_set(long, long, long, bool);
extern void cs_push_stance(long, long, long);
extern long cs_role(long, short);
extern void cs_set_pathfinding_radius(long, long, float);
extern void cs_set_style(long, long, long);
extern void cs_shoot_at_point(long, long, bool, long);
extern void cs_shoot_at_target2(long, long, bool, long);
extern void cs_shoot_at_target(long, long, bool);
extern void cs_shoot_secondary_trigger(long, long, bool);
extern void cs_smash_direction(long, long, bool, long);
extern void cs_start_custom_animation2(long, long, bool, long, long, bool, long);
extern void cs_start_custom_animation(long, long, bool, long, long, bool);
extern void cs_start_custom_animation_death2(long, long, bool, long, long, bool, long);
extern void cs_start_custom_animation_death(long, long, bool, long, long, bool);
extern void cs_start_looping_custom_animation2(long, long, long, long, bool, long);
extern void cs_start_looping_custom_animation(long, long, long, long, bool);
extern void cs_stop_custom_animation(long, long);
extern void cs_stop_sound(long, long, long);
extern void cs_stow(long, long, bool);
extern void cs_suppress_activity_termination(long, long, bool);
extern void cs_suppress_dialogue_global(long, long, bool);
extern void cs_swarm_from(long, long, bool, long, float);
extern void cs_swarm_to(long, long, bool, long, float);
extern void cs_teleport(long, long, long, long);
extern void cs_turn_sharpness(long, long, bool, float);
extern void cs_use_equipment(long, long, bool, float);
extern void cs_vehicle_speed(long, long, float);
extern void cs_vehicle_speed_instantaneous(long, long, float);
extern void cs_vocalize(long, long, bool, short);
extern void cs_walk(long, long, bool);
extern void cubemap_dynamic_generate(void);
extern void cui_debug_add_binding_watch(char const *);
extern void cui_debug_add_global_binding_watch(char const *);
extern void cui_debug_add_global_property_watch(char const *);
extern void cui_debug_add_property_watch(char const *);
extern void cui_debug_clear(void);
extern void cui_debug_clear_binding_watches(void);
extern void cui_debug_clear_global(void);
extern void cui_debug_clear_global_binding_watches(void);
extern void cui_debug_clear_global_property_watches(void);
extern void cui_debug_clear_property_watches(void);
extern void cui_debug_remove_binding_watch(char const *);
extern void cui_debug_remove_global_binding_watch(char const *);
extern void cui_debug_remove_global_property_watch(char const *);
extern void cui_debug_remove_property_watch(char const *);
extern void cui_load_dialog_hs(long);
extern void cui_load_screen_hs(long);
extern void cui_load_set_screen_name_override_prefix(char const *);
extern void cui_load_themed_screen_hs(long, long);
extern void d3d_resource_tracker_output_allocated_resource_counts(void);
extern void damage_control_get(char const *);
extern void damage_control_set(char const *, bool);
extern void data_mine_enable(bool);
extern void data_mine_flush(void);
extern void data_mine_insert_text_and_camera_position(char const *);
extern void data_mine_set_display_mission_segment(bool);
extern void data_mine_set_header_flag(long, bool);
extern void data_mine_upload(void);
extern void data_mine_usability_open_debug_menu(void);
extern void data_mine_usability_set_mission_segment(char const *);
extern void data_mine_usability_set_user_experience_setting_and_close_debug_menu(char const *);
extern void debug_button_action_mapping_set_hs(long, long);
extern void debug_dump_memory(void);
extern void debug_dump_memory_by_file(void);
extern void debug_dump_memory_for_file(char const *);
extern void debug_enable_text_bounds(bool);
extern void debug_game_mode_flags_force_campaign(void);
extern void debug_game_mode_flags_force_coop(void);
extern void debug_game_mode_flags_force_custom_games(void);
extern void debug_game_mode_flags_force_four_player_coop(void);
extern void debug_game_mode_flags_force_matchmaking(void);
extern void debug_game_mode_flags_force_multiplayer(void);
extern void debug_game_mode_flags_force_solo(void);
extern void debug_game_mode_flags_force_survival(void);
extern void debug_lock_all_models(enum e_controller_index);
extern void debug_lock_all_single_player_levels(enum e_controller_index);
extern void debug_lock_all_skulls(enum e_controller_index);
extern void debug_multiplayer_object_boundary_geometry(bool);
extern void debug_objects_set_unit_seat_filter(char const *);
extern void debug_rain_toggle(void);
extern void debug_render_title_safe_bounds(bool);
extern void debug_set_background_emblem_color(enum e_controller_index, short);
extern void debug_set_button_preset(enum e_controller_index, enum e_button_presets);
extern void debug_set_controller_auto_center_look(enum e_controller_index, bool);
extern void debug_set_controller_clench_protection(enum e_controller_index, bool);
extern void debug_set_controller_crouch_lock(enum e_controller_index, bool);
extern void debug_set_controller_flight_stick_aircraft_controls(enum e_controller_index, bool);
extern void debug_set_controller_look_inverted(enum e_controller_index, bool);
extern void debug_set_controller_southpaw(enum e_controller_index, bool);
extern void debug_set_controller_vibration_enabled(enum e_controller_index, bool);
extern void debug_set_custom_button(enum e_controller_index, long, long);
extern void debug_set_emblem_info(enum e_controller_index, short, short);
extern void debug_set_generic_bonus(enum e_controller_index, short);
extern void debug_set_initial_bonus(enum e_controller_index, bool);
extern void debug_set_joystick_preset(enum e_controller_index, enum e_joystick_presets);
extern void debug_set_look_sensitivity(enum e_controller_index, short);
extern void debug_set_loyalty_bonus(enum e_controller_index, short);
extern void debug_set_nag_message_data(short, long, long, long, long);
extern void debug_set_new_user_experience(enum e_controller_index, bool);
extern void debug_set_player_model_choice(enum e_controller_index, enum e_player_model_choice);
extern void debug_set_primary_change_color(enum e_controller_index, short);
extern void debug_set_primary_emblem_color(enum e_controller_index, short);
extern void debug_set_secondary_change_color(enum e_controller_index, short);
extern void debug_set_secondary_emblem_color(enum e_controller_index, short);
extern void debug_set_single_player_level_completed(enum e_controller_index, long, bool, enum e_campaign_difficulty_level, bool);
extern void debug_set_single_player_level_unlocked(enum e_controller_index, short, bool);
extern void debug_set_subtitle_setting(enum e_controller_index, enum e_subtitle_setting);
extern void debug_set_tertiary_change_color(enum e_controller_index, short);
extern void debug_set_voice_output_setting(enum e_controller_index, enum e_voice_output_setting);
extern void debug_sound_classes_enable(char const *, unsigned char);
extern void debug_structure_cluster(long, long);
extern void debug_unlock_all_models(enum e_controller_index);
extern void debug_unlock_all_single_player_levels(enum e_controller_index);
extern void debug_unlock_all_skulls(enum e_controller_index);
extern void decorators_split(long, float);
extern void determinism_debug_manager_enable_game_state_checksum(bool);
extern void determinism_debug_manager_enable_log_file_comparision_on_oos(bool);
extern void determinism_debug_manager_enable_logging(bool);
extern void determinism_debug_manager_enable_trace(bool);
extern void determinism_debug_manager_set_consumer_sample_level(char const *, long);
extern void determinism_debug_manager_set_trace_flags(long);
extern void determinism_log_compare_log_files(char const *, char const *);
extern void device_animate_overlay(long, float, float, float, float);
extern void device_animate_position(long, float, float, float, float, bool);
extern void device_closes_automatically_set(long, bool);
extern float device_get_position(long);
extern float device_get_power(long);
extern void device_group_change_only_once_more_set(long, bool);
extern float device_group_get_value(long);
extern void device_group_set_actual_value(long, float);
extern bool device_group_set_desired_value(long, long, float);
extern void device_ignore_player_set(long, bool);
extern void device_one_sided_set(long, bool);
extern void device_operates_automatically_set(long, bool);
extern void device_set_actual_position(long, float);
extern bool device_set_desired_position(long, float);
extern void device_set_never_appears_locked(long, bool);
extern bool device_set_overlay_track(long, long);
extern bool device_set_position_track(long, long, float);
extern void device_set_position_transition_time(long, float);
extern void device_set_power(long, float);
extern void director_debug_camera(bool);
extern void director_load_camera(void);
extern void director_load_camera_named(char const *);
extern void director_load_camera_simple_name(char const *);
extern void director_load_camera_text(char const *);
extern void director_print_camera_transform(long);
extern void director_print_deterministic_camera_transform(long);
extern void director_save_camera(void);
extern void director_save_camera_named(char const *);
extern void director_save_camera_simple_name(char const *);
extern void director_script_camera(bool);
extern void disable_character_ground_adhesion_forces(float);
extern void dump_cinematics_script(void);
extern void dump_light_state(void);
extern void dump_loaded_tags(void);
extern void dump_tag_memory_usage_stats(void);
extern void editor_add_output_window_category(char const *);
extern void editor_flags_clear(void);
extern void editor_list_output_window_categories(void);
extern void editor_remove_output_window_category(char const *);
extern void editor_save_progress(void);
extern void editor_scripted_flag_new_at_camera(char const *, char const *);
extern void editor_scripted_flag_new_at_look_at_point(char const *, char const *);
extern void editor_set_default_flag_description(char const *);
extern void editor_set_default_flag_name(char const *);
extern void editor_set_flag_filter_string(char const *);
extern void error_report_hide_all(void);
extern void error_report_hide_substring(char const *);
extern void error_report_list(void);
extern void error_report_show_all(void);
extern void error_report_show_substring(char const *);
extern void events_disable_suppression(bool);
extern void events_dump_categories(char const *);
extern void events_enable(bool);
extern void events_set_datamine_level_by_name(char const *, enum e_event_level);
extern void events_set_datamine_level_global(enum e_event_level);
extern void events_set_debug_level_by_name(char const *, enum e_event_level);
extern void events_set_debug_level_global(enum e_event_level);
extern void events_set_debugger_break_level_by_name(char const *, enum e_event_level);
extern void events_set_force_output_level_by_name(char const *, enum e_event_level);
extern void events_set_halt_level_by_name(char const *, enum e_event_level);
extern void events_set_log_level_by_name(char const *, enum e_event_level);
extern void events_set_log_level_global(enum e_event_level);
extern void events_set_output_level_by_name(char const *, enum e_event_level);
extern void events_set_output_level_global(enum e_event_level);
extern void events_snapshot(void);
extern void events_spam_suppression_enable(bool);
extern void events_suppress_output(bool);
extern void events_suppression_enable(bool);
extern void exit_experience_set_test_parameters_hs(long, char const *, long, long, long, long, long);
extern void fire_team_scripting_add_player_squad(long, long);
extern bool fire_team_scripting_is_ai_in_fireteam(long);
extern void fire_team_scripting_remove_player_squad(long, long);
extern void fire_team_scripting_set_fallback_squad(long, long);
extern void fire_team_scripting_set_max(long, short);
extern void fire_team_scripting_set_max_squad_absorb_distance(long, float);
extern void fire_team_scripting_set_no_max(long);
extern bool first_person_custom_animation_running_on_unit(long);
extern void first_person_end_custom_animation_on_unit(long);
extern bool first_person_setup_custom_animation_on_unit(long, long, long, bool);
extern bool flock_start(long);
extern bool flock_stop(long);
extern void font_cache_bitmap_save_to_targa(char const *);
extern void font_cache_flush(void);
extern void font_initialize_emergency(void);
extern void game_achievements_enable(bool);
extern void game_achievements_validation_disable(bool);
extern bool game_all_quiet(void);
extern void game_allegiance_set_object_team(long, enum e_campaign_team);
extern bool game_arcani_get_unlockability(void);
extern void game_arcani_unlock_stylus(long);
extern void game_can_use_flashlights_set(bool);
extern long game_coop_player_count(void);
extern void game_currency_issue_award_to_team_hs(long, long);
extern enum e_campaign_difficulty_level game_difficulty_level_get(void);
extern enum e_campaign_difficulty_level game_difficulty_level_get_ignore_easy(void);
extern long game_engine_active_player_count_by_team(enum e_multiplayer_team);
extern void game_engine_ai_scripting_allegiance(enum e_campaign_team, enum e_multiplayer_team);
extern void game_engine_candy_monitor_debug_dump_state_to_disk(void);
extern void game_engine_debug_respawn_zone_influencers(bool);
extern void game_engine_debug_spawn_influencers(bool);
extern void game_engine_debug_spawn_influencers_dead_teammates(bool);
extern void game_engine_debug_spawn_influencers_enemies(bool);
extern void game_engine_debug_spawn_influencers_equipment(bool);
extern void game_engine_debug_spawn_influencers_natural_weight(bool);
extern void game_engine_debug_spawn_influencers_nominal_weight(bool);
extern void game_engine_debug_spawn_influencers_projectiles(bool);
extern void game_engine_debug_spawn_influencers_proximity_forbid(bool);
extern void game_engine_debug_spawn_influencers_random_weight_component(bool);
extern void game_engine_debug_spawn_influencers_set_target_player(char const *);
extern void game_engine_debug_spawn_influencers_teammates(bool);
extern void game_engine_debug_spawn_influencers_use_historic_spawn_state(long);
extern void game_engine_debug_spawn_influencers_vehicles(bool);
extern void game_engine_debug_spawn_influencers_weapons(bool);
extern void game_engine_dump_variant_settings(char const *);
extern void game_engine_end_round_hs(long);
extern void game_engine_end_round_hs(enum e_multiplayer_team);
extern void game_engine_end_round_hs(void);
extern void game_engine_fade_in_for_player(long);
extern void game_engine_fade_out_for_player(long);
extern void game_engine_finish_game(void);
extern void game_engine_game_won(enum e_multiplayer_team);
extern void game_engine_garbage_collect(void);
extern long game_engine_get_game_object_list(void);
extern long game_engine_get_number_of_rounds(void);
extern long game_engine_get_round(void);
extern bool game_engine_in_round(void);
extern void game_engine_mp_team_allegiance(enum e_multiplayer_team, enum e_multiplayer_team);
extern long game_engine_player_count_by_team(enum e_multiplayer_team);
extern long game_engine_players_by_team(enum e_multiplayer_team);
extern void game_engine_respawn_override_timers(enum e_multiplayer_team);
extern void game_engine_test_flavor_event(long);
extern void game_engine_test_general_event(long);
extern void game_engine_toggle_initial_spawn_point_cycling(bool);
extern void game_engine_toggle_respawn_point_cycling(bool);
extern void game_grief_force_ranked_matchmaking(void);
extern void game_grief_force_social_matchmaking(void);
extern void game_grief_record_custom_penalty(long, float);
extern void game_grief_reset(void);
extern void game_grief_set_ai_multiplier(float);
extern void game_grief_set_betrayal_base_penalty(float);
extern void game_grief_set_betrayal_boot_cutoff(float);
extern void game_grief_set_betrayal_decay_seconds(float);
extern void game_grief_set_body_damage_base_penalty(float);
extern void game_grief_set_custom_game_multiplier(float);
extern void game_grief_set_eject_decay_seconds(float);
extern void game_grief_set_ejection_cutoff(float);
extern void game_grief_set_enemy_ai_nearby_multiplier(float);
extern void game_grief_set_enemy_player_nearby_multiplier(float);
extern void game_grief_set_objects_in_sphere_radius(float);
extern void game_grief_set_ranked_matchmaking_multiplier(float);
extern void game_grief_set_same_squad_multiplier(float);
extern void game_grief_set_shield_damage_base_penalty(float);
extern void game_grief_set_social_matchmaking_multiplier(float);
extern bool game_in_editor(void);
extern short game_insertion_point_get(void);
extern void game_insertion_point_lock(short);
extern void game_insertion_point_set(short);
extern void game_insertion_point_unlock(short);
extern bool game_is_cooperative(void);
extern bool game_is_playtest(void);
extern bool game_is_survival(void);
extern void game_load_variant_and_reset_map(char const *);
extern void game_lost(bool);
extern void game_options_print_game_id(void);
extern void game_pvs_reset(void);
extern void game_pvs_scripted_clear(void);
extern void game_pvs_scripted_set_camera_point(short);
extern void game_pvs_scripted_set_object(long);
extern void game_react_to_level_completion(void);
extern void game_results_set_automation_player_standing(char const *, long);
extern bool game_safe_to_save(void);
extern bool game_safe_to_speak(void);
extern void game_save_cancel(void);
extern void game_save_cinematic_skip(void);
extern void game_save_immediate(void);
extern void game_save_no_timeout(void);
extern void game_save_safe(void);
extern bool game_saving(void);
extern void game_set_random_holiday(void);
extern void game_skull_enable(enum e_game_skulls, bool);
extern void game_sound_disable_acoustic_palette(long);
extern void game_sound_enable_acoustic_palette(long);
extern void game_sound_stress_test_message_queue(void);
extern void game_state_force_immediate_save_on_core_load(bool);
extern bool game_state_reverted(void);
extern void game_state_set_test_options(char const *);
extern void game_state_toggle_periodic_uploading_to_debug_server(bool);
extern long game_time_get(void);
extern void game_time_set_rate_scale(float, float, float);
extern void game_won(void);
extern void garbage_collect_now(void);
extern void garbage_collect_unsafe(void);
extern void generate_rsa_2048_key_pair(void);
extern void geometry_cache_flush(void);
extern float get_performance_throttle(char const *, long);
extern void global_physics_velocity_frame_set(float, float, float);
extern void global_preferences_clear(void);
extern void havok_debug_start(void);
extern void havok_debug_stop(void);
extern void havok_dump_world(char const *, bool);
extern void havok_dump_world_close_movie(void);
extern void havok_profile_range(long, long);
extern void havok_profile_start(void);
extern void havok_profile_stop(void);
extern void havok_reset_allocated_state(void);
extern void hs_bitmap_predict(long);
extern void hs_breakpoint(char const *);
extern void hs_damage_new(long, short);
extern void hs_damage_object(long, long, float);
extern void hs_damage_object_effect(long, long);
extern void hs_damage_object_effect_list(long, long);
extern void hs_damage_object_list(long, long, float);
extern void hs_damage_players(long);
extern void hs_debug_variable(char const *, bool);
extern void hs_debug_variable_all(bool);
extern void hs_director_cycle_debug_camera(long);
extern void hs_director_set_camera_mode(long, long);
extern void hs_director_set_camera_target(long, long);
extern void hs_director_setup_flying_camera_at_scenario_point(long, long);
extern void hs_director_setup_orbiting_camera_at_target_relative_point(long, long, float, float, float);
extern void hs_disable_cinematic_lightmap_shadow(void);
extern void hs_doc(void);
extern void hs_dummy_function(void);
extern void hs_effect_new(long, short);
extern void hs_effect_new_at_ai_point(long, long);
extern void hs_effect_new_at_point_set_point(long, long, long);
extern void hs_effect_new_from_object_marker(long, long, long);
extern void hs_effect_new_from_object_marker_loop(long, long, long);
extern void hs_effect_new_on_ground(long, long);
extern void hs_effect_new_random2(long, long, float, float);
extern void hs_effect_new_random(long, long);
extern void hs_effect_stop_from_object_marker(long, long, long);
extern long hs_elite_player_in_game_get(long);
extern void hs_enable_cinematic_lightmap_shadow(void);
extern void hs_enable_debug_globals(bool);
extern void hs_enable_debug_scripting(bool);
extern void hs_evaluate(short);
extern void hs_find_matching_commands(char const *);
extern void hs_help(char const *);
extern long hs_human_player_in_game_get(long);
extern void hs_interpolator_dump(long);
extern void hs_interpolator_dump_all(void);
extern void hs_interpolator_start(long);
extern void hs_interpolator_stop(long);
extern void hs_interpolator_stop_all(void);
extern void hs_laser_designation_allow_object_to_be_lased(long, bool);
extern bool hs_laser_designation_is_object_being_lased(long);
extern long hs_local_players(void);
extern void hs_log_print(char const *);
extern void hs_looper_clear(void);
extern void hs_looper_setup(char const *);
extern void hs_make_interactive_scripts_deterministic(bool);
extern void hs_map_info(void);
extern bool hs_not(bool);
extern float hs_object_buckling_magnitude_get(long);
extern void hs_object_create(short);
extern void hs_object_create_anew(short);
extern void hs_object_create_clone(short);
extern void hs_object_create_folder(long);
extern void hs_object_create_folder_anew(long);
extern void hs_object_create_if_necessary(short);
extern void hs_object_create_variant(short, long);
extern void hs_object_definition_predict_all(long);
extern void hs_object_definition_predict_low(long);
extern void hs_object_destroy(long);
extern void hs_object_destroy_all(void);
extern void hs_object_destroy_all_type_mask(long);
extern void hs_object_destroy_folder(long);
extern void hs_object_hide(long, bool);
extern long hs_object_list_get_element(long, short);
extern void hs_object_set_facing(long, short);
extern void hs_object_set_model_state_property(long, long, bool);
extern void hs_object_set_permutation(long, long, long);
extern void hs_object_set_region_state(long, long, long);
extern void hs_object_set_shadowless(long, bool);
extern void hs_object_set_shield_normalized(long, float);
extern void hs_object_set_shield_stun(long, float);
extern void hs_object_set_shield_stun_infinite(long);
extern void hs_object_set_variant(long, long);
extern void hs_object_teleport(long, short);
extern void hs_object_teleport_ai(long, long);
extern bool hs_objects_can_see_flag(long, short, float);
extern bool hs_objects_can_see_object(long, long, float);
extern void hs_objects_delete_by_definition(long);
extern float hs_objects_distance_to_flag(long, short);
extern float hs_objects_distance_to_object(long, long);
extern float hs_objects_distance_to_point(long, long);
extern void hs_objects_predict_high(long);
extern void hs_objects_predict_low(long);
extern void hs_objects_predict_old(long);
extern float hs_pin(float, float, float);
extern long hs_player_get(long);
extern long hs_player_in_game_get(long);
extern long hs_players(void);
extern long hs_players_elite(void);
extern long hs_players_human(void);
extern void hs_position_predict(float, float, float);
extern void hs_print(char const *);
extern void hs_recompile(void);
extern void hs_reset_scripts(void);
extern void hs_saved_game_files_delete_saved_game_state_test(enum e_controller_index);
extern bool hs_script_finished(long);
extern bool hs_script_started(long);
extern void hs_scripting_debug_thread(long, bool);
extern long hs_scripting_get_executing_thread_index(void);
extern void hs_scripting_kill_all_threads(void);
extern void hs_scripting_kill_running_thread(long);
extern void hs_scripting_show_thread(char const *, bool);
extern void hs_shader_predict(long);
extern bool hs_simulation_profiler_database_enable_downstream_processing(bool);
extern void hs_subtitle(long, float);
extern char hs_survival_get_bonus_lives_awarded(void);
extern short hs_survival_get_bonus_lives_on_elite_player_death(void);
extern short hs_survival_get_bonus_target(void);
extern short hs_survival_get_elite_life_count(void);
extern bool hs_survival_get_enable_ammo_crates(void);
extern bool hs_survival_get_enable_scenario_hazards(void);
extern bool hs_survival_get_enable_weapon_drops(void);
extern short hs_survival_get_generator_count(void);
extern bool hs_survival_get_generator_defend_all(void);
extern bool hs_survival_get_generator_random_spawn(void);
extern short hs_survival_get_max_lives(void);
extern long hs_survival_get_respawn_time_seconds(enum e_multiplayer_team);
extern unsigned char hs_survival_get_set_count(void);
extern short hs_survival_get_shared_team_life_count(void);
extern bool hs_survival_get_team_respawns_on_wave(enum e_campaign_team);
extern short hs_survival_get_time_limit(void);
extern void hs_tag_load_force_programmer_only(char const *);
extern void hs_tag_unload_force_programmer_only(char const *);
extern void hs_teleport_players_not_in_trigger_volume(short, short);
extern bool hs_trigger_volume_test_objects_all(short, long);
extern bool hs_trigger_volume_test_objects_any(short, long);
extern long hs_user_interface_controller_get_last_level_played(short);
extern void input_disable_claw_button_combos(bool);
extern void input_feedback_suppress(bool);
extern void inspect_lightmap_memories(void);
extern void inspect_lightmap_status(void);
extern void levels_add_campaign_map_from_scripting(long, char const *);
extern void levels_add_fake_campaign_map_from_scripting(char const *);
extern void levels_add_fake_multiplayer_map_from_scripting(char const *);
extern bool lights_enable(bool);
extern void location_manager_start(void);
extern void location_manager_stop(void);
extern void location_names_print_hs(void);
extern void main_activate_cinematic_zone(long);
extern void main_activate_cinematic_zone_for_debugging(long);
extern void main_activate_cinematic_zone_from_tag(long);
extern void main_activate_designer_zone(long);
extern void main_crash(char const *);
extern void main_deactivate_cinematic_zone(long);
extern void main_deactivate_cinematic_zone_from_tag(long);
extern void main_deactivate_designer_zone(long);
extern void main_game_launch_legacy(char const *);
extern void main_game_launch_set_active_skulls(long);
extern void main_game_launch_set_campaign(void);
extern void main_game_launch_set_coop_player_count(long);
extern void main_game_launch_set_difficulty(enum e_campaign_difficulty_level);
extern void main_game_launch_set_initial_zone_set(char const *);
extern void main_game_launch_set_multiplayer_engine(char const *);
extern void main_game_launch_set_multiplayer_splitscreen_count(long);
extern void main_game_launch_set_player_count(long);
extern void main_game_launch_set_survival(void);
extern void main_game_launch_set_tick_rate(long);
extern void main_game_load_from_core(void);
extern void main_game_load_from_core_name(char const *);
extern void main_halt_and_display_errors(char const *);
extern void main_load_core(void);
extern void main_load_core_name(char const *);
extern void main_menu_launch_force(void);
extern void main_prepare_for_switch_zone_set(long);
extern void main_print_version(void);
extern void main_reset_map_debug(void);
extern void main_reset_map_random_debug(void);
extern void main_revert_map_scripting(void);
extern void main_save_and_exit_campaign(void);
extern void main_save_core(void);
extern void main_save_core_name(char const *);
extern void main_save_map(void);
extern void main_set_block_detection_threshold(long);
extern void main_status_print(void);
extern void main_switch_scenario_and_zone_set(char const *, char const *);
extern void main_switch_zone_set(long);
extern void main_synchronous_networking_request_vblank_slip(void);
extern void megalogamengine_load_binary_game_engine_from_file(char const *);
extern bool mover_scripting_set_program(long, short);
extern void movie_record(short, float, short, short);
extern void movie_record_distributed(short, long, short, long, long);
extern void multiplayer_game_hopper_display_games_for_current_hopper(void);
extern void multiplayer_game_hopper_display_hoppers(void);
extern void multiplayer_game_hopper_set_game_for_current_hopper(long);
extern void multiplayer_game_hopper_set_voting_system(long);
extern void multiplayer_object_type_list_dump_bitvector_for_scenario(void);
extern bool multiplayer_object_type_list_verify_mapinfo_for_scenario(void);
extern void net_disconnect_and_reconnect_all_channels(void);
extern void net_log_channel_message_queue_state(long, bool);
extern void net_simulation_set_stream_bandwidth_hs(long);
extern void network_bandwidth_quality_set_connection_badness_history(bool, short);
extern void network_bandwidth_quality_set_group_bridging_badness_history(bool, short);
extern void network_bandwidth_quality_set_group_client_badness_history(bool, short);
extern void network_bandwidth_quality_set_group_host_badness_history(bool, short);
extern void network_bandwidth_quality_set_group_speculative_migration_badness_history(bool, short);
extern void network_bandwidth_quality_set_squad_bridging_badness_history(bool, short);
extern void network_bandwidth_quality_set_squad_client_badness_history(bool, short);
extern void network_bandwidth_quality_set_squad_host_badness_history(bool, short);
extern void network_bandwidth_quality_set_squad_speculative_migration_badness_history(bool, short);
extern void network_bandwidth_quality_statistics_clear(void);
extern void network_bandwidth_quality_statistics_dump(void);
extern void network_banhammer_display_repeated_play_list(void);
extern void network_banhammer_display_strings(void);
extern void network_banhammer_dump_network_statistics(void);
extern void network_banhammer_load_machine_file_from_file(char const *);
extern void network_banhammer_set_controller_ban_flags(enum e_controller_index, char const *, long, bool);
extern void network_banhammer_set_controller_cheat_flags(enum e_controller_index, char const *, bool);
extern void network_banhammer_set_machine_locality_override(float, float, float, bool);
extern void network_build_game_variant(bool, char const *);
extern void network_build_map_variant(bool, char const *);
extern void network_build_network_configuration(void);
extern void network_force_group_host_by_machine_name(char const *);
extern void network_force_host_by_machine_name(char const *);
extern void network_force_posse_host_by_machine_name(char const *);
extern void network_force_squad_host_by_machine_name(char const *);
extern void network_leaderboard_set_user_game_stats(long, long, long, long, long);
extern void network_leaderboard_set_user_stats(long, float, float, long, long, long);
extern void network_life_cycle_abort_matchmaking(void);
extern void network_life_cycle_display_state_strings(void);
extern void network_life_cycle_pause(char const *, bool);
extern void network_load_and_use_packed_game_variant_file(char const *);
extern void network_load_and_use_packed_map_variant_file(char const *);
extern void network_lsp_leaderboard_force_set_season(long);
extern void network_lsp_leaderboard_set_stats(enum e_controller_index, long, long);
extern void network_lsp_leaderboard_suppress_popup(bool);
extern void network_lsp_leaderboard_test_screen(enum e_controller_index, long, long, long);
extern void network_lsp_leaderboard_write_blfs_to_file(bool);
extern void network_lsp_presence_write_blfs_to_file(bool);
extern void network_session_interface_enable_join_friend_loop(long);
extern void network_session_interface_join_friend(char const *);
extern void network_session_interface_join_sessionid(char const *);
extern void network_session_interface_join_squad_to_friend(char const *);
extern void network_session_interface_join_squad_to_sessionid(char const *);
extern void network_session_security_disable_challenges(bool);
extern void network_session_security_set_challenge_failure_on_timeout(bool);
extern void network_session_security_set_challenge_force_fail(bool);
extern void network_session_security_set_challenge_response(char const *, bool, long);
extern void network_set_block_detection_threshold(long);
extern void network_set_machine_name_ascii(char const *);
extern bool network_squad_session_set_campaign_insertion_point(short);
extern bool network_squad_session_set_maximum_player_count(long);
extern void network_status_filter(char const *);
extern void network_storage_cache_clear(void);
extern void network_storage_files_display_file_names(void);
extern void network_storage_files_force_download(char const *);
extern void network_storage_run_locally(bool);
extern void network_storage_set_storage_subdirectory(char const *);
extern void network_storage_set_storage_user(char const *);
extern void network_team_picker_unit_test(void);
extern void network_test_channels_delete(void);
extern void network_test_delegate_host(long);
extern void network_test_delegate_leadership(long);
extern void network_test_leaderboard_clear_global_unarbitrated(long);
extern void network_test_leaderboard_clear_global_unarbitrated_all_users(char const *);
extern void network_test_leaderboard_clear_hopper(long);
extern void network_test_leaderboard_clear_hopper_all_users(char const *);
extern void network_test_leaderboard_refresh(void);
extern void network_test_ping(void);
extern void network_test_reset_objects(void);
extern void network_test_set_campaign_difficulty(short);
extern void network_test_set_game_variant(long);
extern void network_test_set_map_name(char const *);
extern void network_test_set_player_color(long);
extern void network_verify_packed_game_variant_file(char const *);
extern void network_verify_packed_map_variant_file(char const *);
extern void network_webstats_disable(bool);
extern void network_webstats_log_uploads(bool);
extern void network_webstats_set_upstream_quota(long);
extern void network_webstats_test_submit(char const *);
extern void network_webstats_test_submit_random_realistic(void);
extern void networking_session_clear_group_session_parameter(long);
extern void networking_session_clear_squad_session_parameter(long);
extern void networking_session_disconnect_group(void);
extern void networking_session_disconnect_squad(void);
extern void object_animation_capture_set_file_name(char const *);
extern void object_animation_capture_set_origin_name(long);
extern void object_animation_capture_start_recording(void);
extern void object_animation_capture_stop_recording(void);
extern long object_at_marker(long, long);
extern void object_can_take_damage(long);
extern void object_cannot_take_damage(long);
extern void object_cinematic_collision(long, bool);
extern void object_cinematic_lod(long, bool);
extern void object_cinematic_visibility(long, bool);
extern void object_damage_damage_section_hs(long, long, float);
extern void object_disable_damage_section_by_name(long, long);
extern void object_enable_damage_section_by_name(long, long, float);
extern long object_get_ai(long);
extern float object_get_recent_body_damage(long);
extern float object_get_recent_shield_damage(long);
extern long object_list_children_by_definition(long, long);
extern short object_list_count(long);
extern short object_list_count_not_dead(long);
extern long object_list_from_ai_reference(long);
extern bool object_model_target_destroyed(long, long);
extern short object_model_targets_destroyed(long, long);
extern void object_recycling_clear_history(void);
extern void object_recycling_system_add_volume(long, long, long);
extern void object_recycling_system_add_volume_by_type(long, long, long, long);
extern void object_scripting_cannot_die(long, bool);
extern void object_scripting_cannot_die_except_for_kill_volumes(long, bool);
extern void object_scripting_clear_all_cinematic_function_variables(long);
extern void object_scripting_clear_cinematic_function_variable(long, long);
extern void object_scripting_copy_player_appearance(long, long);
extern void object_scripting_dynamic_simulation_disable(long, bool);
extern bool object_scripting_get_at_rest(long);
extern short object_scripting_get_bsp_index(long);
extern float object_scripting_get_health(long);
extern long object_scripting_get_parent(long);
extern float object_scripting_get_shield(long);
extern void object_scripting_ignores_emp(long, bool);
extern bool object_scripting_is_object_reserved(long);
extern void object_scripting_mark_object(long, bool);
extern bool object_scripting_running_sync_action(long, long);
extern void object_scripting_set_cinematic_function_variable(long, long, float, float);
extern void object_scripting_set_deleted_when_deactivated(long);
extern void object_scripting_set_function_variable(long, long, float, float);
extern void object_scripting_set_phantom_power(long, bool);
extern void object_scripting_set_physics(long, bool);
extern void object_scripting_set_shield_effect(long, float, float);
extern void object_scripting_set_velocity2(long, float, float, float);
extern void object_scripting_set_velocity(long, float);
extern bool object_scripting_vitality_pinned(long);
extern void object_scripting_wake_physics(long);
extern void object_set_always_active(long, bool);
extern void object_set_custom_animation_speed(long, float);
extern void object_set_custom_animations_hold_on_last_frame(bool);
extern void object_set_custom_animations_prevent_lipsync_head_movement(bool);
extern void object_set_friendly_damage_immunity(long, bool);
extern void object_set_invalid_for_recycling(long, bool);
extern void object_set_melee_attack_inhibited(long, bool);
extern void object_set_ranged_attack_inhibited(long, bool);
extern void object_snapshot(long, char const *);
extern void object_thumbnail(char const *, char const *, char const *);
extern void objects_dump_memory(void);
extern void objects_enable_warthog_chaingun_light(bool);
extern void objects_scripting_attach(long, long, long, long);
extern void objects_scripting_detach(long, long);
extern void objects_scripting_set_scale(long, float, short);
extern void observer_block_for_one_frame(void);
extern void online_files_test_throttle_bandwidth(long);
extern void online_files_test_upload(char const *);
extern void online_lsp_disable_server(long, bool);
extern void online_lsp_disable_service(char const *, bool);
extern void online_lsp_display_services_and_servers(void);
extern void online_lsp_force_server(char const *, long, bool);
extern void online_marketplace_refresh(void);
extern void online_url_use_hopper_directory(char const *);
extern void overlapped_task_display_task_descriptions(void);
extern void overlapped_task_inject_error(char const *, bool);
extern void overlapped_task_pause(char const *, bool);
extern void overlapped_task_toggle_debug_rendering(bool);
extern void performance_scripting_activate(long);
extern void performance_scripting_begin(long);
extern void performance_scripting_cast(long, long);
extern void performance_scripting_fake_task_transition_event(long, long);
extern void performance_scripting_folder_activate(long);
extern void performance_scripting_folder_deactivate(long);
extern long performance_scripting_get_actor_by_participant_index(long, short);
extern long performance_scripting_get_actor_by_role_name(long, long);
extern long performance_scripting_get_actor_by_role_name_from_performance(long, long);
extern bool performance_scripting_get_is_blocked(long);
extern short performance_scripting_get_last_played_line_index(long);
extern short performance_scripting_get_line_count(long);
extern short performance_scripting_get_participant_count(long);
extern short performance_scripting_get_role_count(long);
extern void performance_scripting_kill_by_ai(long);
extern void performance_scripting_kill_by_name(long);
extern long performance_scripting_new(long, bool);
extern void performance_scripting_play_line_by_id(long, short);
extern void performance_scripting_play_line_by_name(long, long);
extern bool performance_scripting_setup_and_begin(long, long, float);
extern void performance_scripting_test_by_name(long);
extern void physical_memory_dump(void);
extern void physics_constants_reset(void);
extern void physics_constants_set_gravity_halo_relative(float);
extern void platform_sound_set_debug_sound_environment_parameter(long, float);
extern void platform_sound_set_global_doppler_factor(float);
extern void platform_sound_set_global_mixbin_headroom(long, long);
extern void platform_sound_set_sound_environment_source_parameter(long, float);
extern void play_bink_movie(char const *);
extern void play_bink_movie_from_tag(long);
extern void play_credits_movie_skippable_to_main_menu(void);
extern void play_credits_movie_unskippable(void);
extern bool player0_looking_down(void);
extern bool player0_looking_up(void);
extern bool player_active_camouflage_on(void);
extern void player_appearance_force_model_area(long, long);
extern void player_appearance_force_model_area_disable(long);
extern bool player_control_action_test_accept(long);
extern bool player_control_action_test_accept(void);
extern bool player_control_action_test_action(long);
extern bool player_control_action_test_action(void);
extern bool player_control_action_test_back(long);
extern bool player_control_action_test_back(void);
extern bool player_control_action_test_cancel(long);
extern bool player_control_action_test_cancel(void);
extern bool player_control_action_test_cinematic_skip(long);
extern bool player_control_action_test_cinematic_skip(void);
extern bool player_control_action_test_context_primary(long);
extern bool player_control_action_test_context_primary(void);
extern bool player_control_action_test_dpad_down(long);
extern bool player_control_action_test_dpad_down(void);
extern bool player_control_action_test_dpad_left(long);
extern bool player_control_action_test_dpad_left(void);
extern bool player_control_action_test_dpad_right(long);
extern bool player_control_action_test_dpad_right(void);
extern bool player_control_action_test_dpad_up(long);
extern bool player_control_action_test_dpad_up(void);
extern bool player_control_action_test_equipment(long);
extern bool player_control_action_test_equipment(void);
extern bool player_control_action_test_grenade_trigger(long);
extern bool player_control_action_test_grenade_trigger(void);
extern bool player_control_action_test_jump(long);
extern bool player_control_action_test_jump(void);
extern bool player_control_action_test_look_relative_all_directions(long);
extern bool player_control_action_test_look_relative_all_directions(void);
extern bool player_control_action_test_look_relative_down(long);
extern bool player_control_action_test_look_relative_down(void);
extern bool player_control_action_test_look_relative_left(long);
extern bool player_control_action_test_look_relative_left(void);
extern bool player_control_action_test_look_relative_right(long);
extern bool player_control_action_test_look_relative_right(void);
extern bool player_control_action_test_look_relative_up(long);
extern bool player_control_action_test_look_relative_up(void);
extern bool player_control_action_test_lookstick_backward(void);
extern bool player_control_action_test_lookstick_forward(void);
extern bool player_control_action_test_melee(long);
extern bool player_control_action_test_melee(void);
extern bool player_control_action_test_move_relative_all_directions(long);
extern bool player_control_action_test_move_relative_all_directions(void);
extern bool player_control_action_test_primary_trigger(long);
extern bool player_control_action_test_primary_trigger(void);
extern void player_control_action_test_reset(long);
extern void player_control_action_test_reset(void);
extern bool player_control_action_test_rotate_grenades(long);
extern bool player_control_action_test_rotate_grenades(void);
extern bool player_control_action_test_rotate_weapons(long);
extern bool player_control_action_test_rotate_weapons(void);
extern bool player_control_action_test_start(long);
extern bool player_control_action_test_start(void);
extern bool player_control_action_test_vehicle_trick_primary(long);
extern bool player_control_action_test_vehicle_trick_primary(void);
extern bool player_control_action_test_vehicle_trick_secondary(long);
extern bool player_control_action_test_vehicle_trick_secondary(void);
extern bool player_control_action_test_vision_trigger(long);
extern bool player_control_action_test_vision_trigger(void);
extern void player_control_fade_in_all_input(float);
extern void player_control_fade_out_all_input(float);
extern void player_control_lock_accept_button_until_pressed(long);
extern void player_control_lock_cancel_button_until_pressed(long);
extern void player_control_scale_all_input(float, float);
extern void player_control_unzoom_all(void);
extern bool player_get_female_voice(long);
extern void player_grant_achievement_by_name(long, long);
extern void player_input_enable(bool);
extern void player_input_mostly_inhibit(bool);
extern void player_invert_look(long);
extern bool player_is_active_and_in_game_hs(long);
extern bool player_night_vision_on(void);
extern void player_override_desired_mode(long);
extern void player_override_team(long, enum e_campaign_team);
extern void player_profile_clear_to_default_values_hs(enum e_controller_index);
extern bool player_rewards_add_cookies_to_controller_hs(enum e_controller_index, long);
extern bool player_rewards_add_cookies_to_player_hs(long, long);
extern bool player_rewards_commendation_progress_increment_for_controller(enum e_controller_index, long);
extern bool player_rewards_commendation_progress_increment_for_player(long, long);
extern bool player_rewards_commendation_set_progress_for_controller_hs(enum e_controller_index, long, long);
extern void player_rewards_dump_current_reward_state_hs(void);
extern void player_rewards_flush(void);
extern void player_rewards_force_unlock_all_purchasable_items_hs(void);
extern long player_rewards_get_controller_grade_hs(enum e_controller_index);
extern long player_rewards_get_controller_sub_grade_hs(enum e_controller_index);
extern long player_rewards_get_cookie_total(enum e_controller_index);
extern void player_rewards_reinitialize_reward_state_from_storage_hs(enum e_controller_index);
extern void player_rewards_reset_reward_state_hs(enum e_controller_index);
extern void player_rewards_set_purchase_state_hs(enum e_controller_index, long, long);
extern void player_rewards_sync_with_lsp_hs(void);
extern void player_rewards_write_to_profile_hs(void);
extern void player_scripting_set_stance(long);
extern void player_set_campaign_profile(short, long);
extern void player_set_global_campaign_profile(short);
extern void player_set_loadout_palette_to_default(long);
extern void player_set_loadout_palette_to_elite_default(long);
extern void player_set_pitch(long, float, long);
extern void player_set_respawn_vehicle(long, long);
extern void player_training_activate_crouch(void);
extern void player_training_activate_equipment(void);
extern void player_training_activate_jump(void);
extern void player_training_activate_night_vision(void);
extern void player_training_activate_stealth(void);
extern void player_training_enable_scripted(bool);
extern void player_training_reset(enum e_controller_index);
extern void player_training_set_scripted_training_text(long);
extern void player_training_show_scripted_training_text(bool);
extern void player_weapon_pickup_inhibit(bool);
extern void players_set_safe_to_respawn(bool);
extern void players_set_safe_to_respawn_for_player(bool, long);
extern void precache_animation_by_name(long, long);
extern void predict_bink_movie(char const *);
extern void predict_bink_movie_from_tag(long);
extern void profiler_auto_core_save(bool);
extern void profiler_dump_recent_history(void);
extern void profiler_enable(bool);
extern void profiler_export_telnet_pulse_stats(void);
extern void profiler_sections_activate(char const *);
extern void profiler_sections_deactivate(char const *);
extern bool rasterizer_game_state_get_motion_blur_enabled(void);
extern void rasterizer_game_state_set_antialias_blur_enable(bool);
extern void rasterizer_game_state_set_atmosphere_fog_enable(bool);
extern void rasterizer_game_state_set_cinematic_motion_blur_enable(bool);
extern void rasterizer_game_state_set_motion_blur_enable(bool);
extern void rasterizer_game_state_set_patchy_fog_enable(bool);
extern void rasterizer_game_state_set_planar_fog_enable(bool);
extern void rasterizer_game_state_set_ssao_enable(bool);
extern void rasterizer_game_state_set_weather_enable(bool);
extern void read_map_variant_from_file_and_make_current(char const *);
extern void real_math_enable_floating_point_exceptions(bool);
extern long recorded_animation_get_time_left_for_scripting(long);
extern void recorded_animation_kill(long);
extern bool recorded_animation_play(long, short);
extern bool recorded_animation_play_and_delete(long, short);
extern bool recorded_animation_play_and_hover(long, short);
extern void remote_camera_force_update(void);
extern void render_animate_depth_of_field(float, float, float, float);
extern void render_animate_depth_of_field_blur(float, float);
extern void render_animate_exposure(float, float);
extern void render_animate_exposure_fade_in(float, float);
extern void render_animate_exposure_fade_out(float);
extern void render_animate_exposure_full(float, float, float, float, float);
extern void render_autoexposure_instant(long);
extern void render_debug_auto_graph_deactivate_all(void);
extern void render_debug_auto_graph_display_tracked_available_series(void);
extern void render_debug_auto_graph_filter_tracked_available_series(char const *);
extern void render_debug_auto_graph_toggle_activation(char const *);
extern void render_debug_auto_graph_toggle_hidden(void);
extern void render_debug_auto_graph_track_available_series(bool);
extern void render_debug_calculate_object_resource_usage(void);
extern void render_debug_cheap_particles(bool);
extern void render_debug_colorbars(long);
extern void render_debug_query_bsp_resource_usage(long, bool);
extern void render_debug_query_object_bitmap_usage(char const *);
extern void render_debug_rain_fog(bool);
extern void render_debug_rain_occlusion(bool);
extern void render_debug_structure_all_cluster_errors(bool);
extern void render_debug_structure_all_fog_planes(bool);
extern void render_debug_structure_cluster_fog(long);
extern void render_debug_structure_fog_plane(long);
extern void render_debug_structure_fog_plane_infinite_extent(long);
extern void render_debug_structure_fog_zone(long);
extern void render_debug_structure_fog_zone_floodfill(long);
extern void render_debug_structure_lightmaps_prefer_pervertex(void);
extern void render_debug_structure_lightmaps_preference_reset(void);
extern void render_debug_structure_lightmaps_sample_visualization_disable(void);
extern void render_debug_structure_lightmaps_sample_visualization_enable(void);
extern void render_debug_structure_line_opacity(float, float, float, float);
extern void render_debug_structure_non_occluded_fog_planes(bool);
extern void render_debug_structure_opacity(float, float, float, float);
extern void render_debug_structure_text_opacity(float, float, float, float);
extern void render_debug_text_using_simple_font(bool);
extern void render_debug_texture_camera(bool);
extern void render_debug_video_mode(void);
extern void render_debug_wrinkle_weights_a(float, float, float, float);
extern void render_debug_wrinkle_weights_b(float, float, float, float);
extern void render_debug_wrinkle_weights_from_console(bool);
extern void render_enable_autoexposure(bool);
extern void render_enable_depth_of_field(bool);
extern void render_exposure_set_environment_darken(float);
extern void render_hud_camera_attach_to_object_hs(long, long, long);
extern void render_hud_camera_clear_objects_hs(long);
extern void render_hud_camera_from_player_view_hs(long);
extern void render_hud_camera_highlight_object_hs(long, long, float, float, float, float);
extern void render_hud_camera_off_hs(long);
extern void render_hud_camera_on_hs(long);
extern void render_hud_camera_set_position_hs(long, float, float, float);
extern void render_hud_camera_set_target_hs(long, float, float, float);
extern void render_hud_camera_spin_around_hs(long, long);
extern void render_hud_camera_structure_hs(long, bool);
extern void render_hud_camera_target_object_hs(long, long, long);
extern void render_hud_camera_window_hs(long, float, float, float, float);
extern void render_light_set_cinematic_shadow(bool, long, long, float);
extern void render_model_marker_name_filter(char const *);
extern void render_postprocess_reset_color_tweaking(void);
extern void render_set_depth_of_field(float);
extern void render_texture_camera_attach_to_object(long, long);
extern void render_texture_camera_bink(void);
extern void render_texture_camera_enable_dynamic_lights(bool);
extern void render_texture_camera_off(void);
extern void render_texture_camera_on(void);
extern void render_texture_camera_position_world_offset(float, float, float);
extern void render_texture_camera_render_mode(long);
extern void render_texture_camera_set_aspect_ratio(float);
extern void render_texture_camera_set_fov(float);
extern void render_texture_camera_set_fov_frame_target(float);
extern void render_texture_camera_set_object_marker(long, long, float);
extern void render_texture_camera_set_position(float, float, float);
extern void render_texture_camera_set_resolution(long, long);
extern void render_texture_camera_set_target(float, float, float);
extern void render_texture_camera_target_object(long, long);
extern bool runtime_platform_on_target_platform(void);
extern void sandbox_load_label_strings_from_megalo_engine(char const *);
extern bool saved_film_manager_set_playback_game_speed(float);
extern bool scenario_active_zone_is_tag_available(long);
extern long scenario_budget_resource_get_looping_sound_reference(long);
extern long scenario_budget_resource_get_model_animation_graph_reference(long);
extern long scenario_budget_resource_get_sound_reference(long);
extern void scenario_content_status_force_clear(void);
extern void scenario_content_status_force_content(void);
extern void scenario_content_status_force_local(void);
extern void scenario_content_status_reload(void);
extern void scenario_display_zone_size_estimates(bool);
extern void scenario_dump_designer_zone_resources(long);
extern void scenario_dump_zone_size_estimates(void);
extern void scenario_kill_trigger_volume_disable(long);
extern void scenario_kill_trigger_volume_enable(long);
extern void scenario_print_current_zone_set(void);
extern void scenario_print_zone_sets(void);
extern void scenario_soft_ceiling_enable(long, bool);
extern long scenario_trigger_volume_return_objects(long);
extern long scenario_trigger_volume_return_objects_by_campaign_metagame_type(long, long);
extern long scenario_trigger_volume_return_objects_by_type(long, long);
extern bool scenario_trigger_volume_test_object(long, long);
extern bool scenario_trigger_volume_test_players(long);
extern bool scenario_trigger_volume_test_players_all(long);
extern void scenario_zone_debugger_synchronize(void);
extern void scenario_zone_resource_dump_active_zone_set(void);
extern void scenario_zone_resource_dump_active_zone_set_attachment(void);
extern long scenario_zone_set_index_get(void);
extern long scenario_zone_set_index_get_if_fully_activated(void);
extern short scenery_animation_get_ticks_remaining_for_scripting(long);
extern void scenery_animation_start(long, long, long);
extern void scenery_animation_start_at_frame(long, long, long, short);
extern void scenery_animation_start_at_frame_loop(long, long, long, short);
extern void scenery_animation_start_idle(long);
extern void scenery_animation_start_loop(long, long, long);
extern void scenery_animation_start_relative(long, long, long, long);
extern void scenery_animation_start_relative_at_frame(long, long, long, long, short);
extern void scenery_animation_start_relative_loop(long, long, long, long);
extern void screenshot_cubemap(char const *);
extern void screenshot_debug(void);
extern void screenshot_multiple(short, char const *);
extern void screenshot_multiple_raw(short, char const *);
extern void screenshot_simple(char const *);
extern void screenshot_single(char const *);
extern void screenshot_single_webmap(char const *);
extern void screenshot_size(short, short, char const *);
extern void scripted_camera_pan(short, short, short, short, float, short, float);
extern void scripted_camera_predict_resources_at_frame(long, long, long, short, long);
extern void scripted_camera_predict_resources_at_point(short);
extern void scripted_camera_set(short, short, long);
extern void scripted_camera_set_absolute(short, short);
extern void scripted_camera_set_animation(long, long);
extern void scripted_camera_set_animation_relative(long, long, long, short);
extern void scripted_camera_set_animation_relative_with_speed(long, long, long, short, float);
extern void scripted_camera_set_animation_relative_with_speed_loop(long, long, long, short, float, bool);
extern void scripted_camera_set_animation_relative_with_speed_loop_offset(long, long, long, short, float, bool, float);
extern void scripted_camera_set_animation_with_speed(long, long, float);
extern void scripted_camera_set_cinematic(void);
extern void scripted_camera_set_cinematic_scene(long, long, short);
extern void scripted_camera_set_field_of_view(float, short);
extern void scripted_camera_set_first_person(long);
extern void scripted_camera_set_pan(short, short);
extern short scripted_camera_time_in_hs_ticks(void);
extern void scripted_foley_predict(long);
extern void scripted_game_sound_start_global_effect(long, float);
extern void scripted_game_sound_start_timed_global_effect(long, float, float);
extern void scripted_game_sound_stop_global_effect(long);
extern void scripted_looping_sound_activate_layer(long, long);
extern void scripted_looping_sound_deactivate_layer(long, long);
extern void scripted_looping_sound_resume(long, long, float);
extern void scripted_looping_sound_set_alternate(long, bool);
extern void scripted_looping_sound_set_scale(long, float);
extern void scripted_looping_sound_start(long, long, float);
extern void scripted_looping_sound_start_editor(long, long, float);
extern void scripted_looping_sound_start_with_effect(long, long, float, long);
extern void scripted_looping_sound_stop(long);
extern void scripted_looping_sound_stop_immediately(long);
extern void scripted_object_function_set(long, float);
extern bool scripted_player_control_set_camera_control(bool);
extern void scripted_player_effect_set_rotation(float, float, float);
extern void scripted_player_effect_set_rotation_for_player(long, float, float, float);
extern void scripted_player_effect_set_rumble(float, float);
extern void scripted_player_effect_set_rumble_for_player(long, float, float);
extern void scripted_player_effect_set_translation(float, float, float);
extern void scripted_player_effect_set_translation_for_player(long, float, float, float);
extern void scripted_player_effect_start(float, float);
extern void scripted_player_effect_start_for_player(long, float, float);
extern void scripted_player_effect_stop(float);
extern void scripted_player_effect_stop_for_player(long, float);
extern long scripted_sound_language_time_explicit_hs_ticks(long);
extern void scripted_sound_mark_as_outro(long);
extern void scripted_sound_new(long, long, float);
extern void scripted_sound_new_3d(long, float, float);
extern void scripted_sound_new_3d_editor(long, float, float);
extern void scripted_sound_new_cutscene(long, long, float, float, float);
extern void scripted_sound_new_editor(long, long, float);
extern void scripted_sound_new_naked(long, long, long);
extern void scripted_sound_new_with_effect(long, long, float, long);
extern void scripted_sound_new_with_effect_editor(long, long, float, long);
extern void scripted_sound_new_with_subtitle(long, long, float, long, long);
extern void scripted_sound_predict(long);
extern void scripted_sound_preload_dialogue_sounds(char const *);
extern void scripted_sound_stop(long);
extern long scripted_sound_time_explicit_hs_ticks(long, long);
extern long scripted_sound_time_legacy_do_not_use(long);
extern void scripted_sound_trigger(long, long, float, long);
extern void scripted_time_code_reset(void);
extern void scripted_time_code_show(bool);
extern void scripted_time_code_start(bool);
extern void scripting_game_sound_enable_ambience_details(bool);
extern void scripting_game_sound_set_global_environment(float, float, float, float, long, float);
extern void scripting_game_sound_suppress_ambience_update_on_revert(void);
extern void scripting_grant_achievement_to_all_players_by_name(long);
extern void scripting_looping_sound_spam(void);
extern void scripting_sound_class_enable_ducker(char const *, bool);
extern void scripting_sound_class_set_gain(char const *, float, short);
extern void scripting_sound_class_set_gain_db(char const *, float, short);
extern void security_run_unit_tests(void);
extern bool set_cell_spawn_count(char const *, long, long);
extern void set_current_language_from_display_name_slow(char const *);
extern void set_debug_frame_element_bounds(bool);
extern void set_debug_instanced_geometry_names_filter(char const *);
extern void set_debug_temporary_user_controllers_always_attached(bool);
extern void set_performance_throttle(char const *, long, float);
extern bool set_spawn_point_variants(long, long, long);
extern bool set_squad_team_index(char const *, short);
extern void simulation_fatal_error(void);
extern void simulation_priority_display_set_color_by_final_priority(void);
extern void simulation_priority_display_set_color_by_relevance(void);
extern void simulation_priority_display_set_color_by_update_period(void);
extern void simulation_priority_display_set_enabled(bool);
extern void simulation_priority_display_set_machine_filter(void);
extern void simulation_priority_display_set_object_names(bool);
extern void simulation_priority_display_set_priority_scope_second_best(void);
extern void simulation_priority_display_set_priority_scope_second_worst(void);
extern void simulation_priority_display_set_priority_scope_tick(void);
extern void simulation_profiler_graph_display_enable_for_high_level_use(void);
extern void sound_cache_flush(void);
extern void sound_classes_debug_sound_start(char const *, bool);
extern void sound_classes_show_in_channel_debug(char const *, bool);
extern void sound_manager_debug_sound_channel_log_start(void);
extern void sound_manager_debug_sound_channel_log_start_named(char const *);
extern void sound_manager_debug_sound_channel_log_stop(void);
extern void sound_manager_debug_sound_channel_set_fadeout_time(float);
extern void sound_xaudio_xenon_voice_set_headset_boost(float);
extern void squad_patrol_enable_by_name(long, bool);
extern void status_line_dump(void);
extern void status_lines_disable(char const *);
extern void status_lines_enable(char const *);
extern void stream_manager_load_core(char const *);
extern void stream_manager_save_cores(long);
extern void string_id_print_name(long);
extern void structure_instance_snapshot(long);
extern void submit_incident(long);
extern void submit_incident_for_campaign_team(long, enum e_campaign_team);
extern void submit_incident_with_cause_player(long, long);
extern void submit_incident_with_cause_player_and_effect_player(long, long, long);
extern void submit_incident_with_cause_player_and_effect_team(long, long, enum e_multiplayer_team);
extern void submit_incident_with_cause_team(long, enum e_multiplayer_team);
extern void submit_incident_with_cause_team_and_effect_player(long, enum e_multiplayer_team, long);
extern void submit_incident_with_cause_team_and_effect_team(long, enum e_multiplayer_team, enum e_multiplayer_team);
extern bool survival_current_wave_is_bonus(void);
extern bool survival_current_wave_is_boss(void);
extern bool survival_current_wave_is_initial(void);
extern bool survival_current_wave_is_last_in_set(void);
extern void survival_mode_award_hero_medal(void);
extern void survival_mode_begin_new_set(void);
extern void survival_mode_begin_new_wave(void);
extern bool survival_mode_current_wave_uses_dropship(void);
extern void survival_mode_end_set(void);
extern void survival_mode_end_wave(void);
extern float survival_mode_get_bonus_multiplier(void);
extern short survival_mode_get_current_wave_time_limit(void);
extern long survival_mode_get_lives(enum e_campaign_team);
extern short survival_mode_get_round_index(void);
extern short survival_mode_get_rounds_per_set(void);
extern short survival_mode_get_set_index(void);
extern float survival_mode_get_set_multiplier(void);
extern short survival_mode_get_wave_index(void);
extern long survival_mode_get_wave_squad_type(void);
extern short survival_mode_get_waves_per_round(void);
extern void survival_mode_incident_new(long);
extern void survival_mode_increment_elite_score(long);
extern void survival_mode_increment_human_score(long);
extern long survival_mode_player_count_by_team(enum e_campaign_team);
extern void survival_mode_respawn_dead_players(void);
extern void survival_mode_set_bonus_multiplier(float);
extern void survival_mode_set_elite_license_plate(long, long, long, long, long);
extern void survival_mode_set_lives(enum e_campaign_team, long);
extern void survival_mode_set_set_multiplier(float);
extern void survival_mode_set_spartan_license_plate(long, long, long, long, long);
extern void survival_mode_sudden_death(bool);
extern long survival_players_by_team(enum e_campaign_team);
extern void synchronization_enable_lock_enforcement(bool);
extern void tag_file_set_backend_by_name(char const *);
extern void tag_group_memory_inspect_single_tag(void);
extern void tag_groups_dump_memory(void);
extern void tag_groups_sync_reload_fake(char const *);
extern void tag_resources_enable_fast_prediction(bool);
extern void tag_resources_enable_optional_caching(bool);
extern void tag_resources_flush_optional_resources(void);
extern void tag_resources_set_demand_throttle_to_io(bool);
extern void tag_resources_set_incremental_publish(bool);
extern void tag_resources_set_per_frame_publish(bool);
extern void tag_resources_validate_all_pages(bool);
extern void tags_verify_all(void);
extern bool teleport_players_into_vehicle(long);
extern void terminal_clear(void);
extern void test_auto_cui_get_active_screens(long);
extern void test_auto_cui_get_component_properties(long, long, long);
extern void test_auto_cui_get_screen_components(long, long);
extern void test_auto_cui_invoke_list_item_by_boolean(long, long, long, long, long, bool);
extern void test_auto_cui_invoke_list_item_by_long(long, long, long, long, long, long);
extern void test_auto_cui_invoke_list_item_by_string_id(long, long, long, long, long, long);
extern void test_auto_cui_invoke_list_item_by_text(long, long, long, long, long, char const *);
extern void test_auto_cui_send_button_press(long, long, long, char const *);
extern void test_create_content_blf_film(char const *, char const *);
extern void test_create_content_blf_film_clip(char const *, char const *);
extern void test_create_content_blf_game_variant(char const *, char const *);
extern void test_create_content_blf_map_variant(char const *, char const *);
extern void test_create_content_blf_screenshot(char const *, char const *);
extern void test_create_content_item_screenshot(void);
extern void test_create_content_item_slayer(void);
extern void test_download_storage_file(char const *, char const *);
extern void test_fragment_utility_drive(long, long, long);
extern void test_game_results_load_from_file(char const *);
extern void test_game_results_make_random(void);
extern void test_game_results_save_to_file(char const *);
extern void test_get_squad_session_id(void);
extern bool test_global_preferences_set_campaign_state(long);
extern void test_invite_friend(long, char const *);
extern void test_memory_allocators(long, short, short, short, long);
extern void test_memory_allocators_dump_to_file(long, short, short, short, long, char const *);
extern void test_player_appearance_decode_from_sneakernet(char const *);
extern void test_player_appearance_encode_for_sneakernet(void);
extern void test_player_teleport(long, long);
extern void test_show_are_users_friends(long, char const *);
extern void test_show_guide_status(void);
extern void test_show_users_xuids(void);
extern void test_user_interface_content_resize_cache(long);
extern void test_xcr_monkey_enable(bool);
extern void texture_cache_flush(void);
extern void texture_cache_test_malloc(void);
extern void threadlib_run_unit_tests(void);
extern void trace_next_frame(long);
extern void trace_next_frame_to_file(long, char const *);
extern void trace_tick(long);
extern void unit_add_starting_profile_loadout(long, short, bool, bool);
extern void unit_animation_set_forced_seat(long);
extern bool unit_custom_animation_at_frame(long, long, long, bool, short);
extern bool unit_custom_animation_relative_at_frame(long, long, long, long, bool, short);
extern void unit_enable_eye_tracking(long, bool);
extern void unit_enable_soft_ping_region(long, long, bool);
extern void unit_falling_damage_disable(long, bool);
extern enum e_campaign_team unit_get_campaign_team(long);
extern short unit_get_custom_animation_scripting_ticks_remaining(long);
extern bool unit_has_mandibles_hidden(long);
extern bool unit_is_playing_custom_animation(long);
extern bool unit_night_vision_on(long);
extern void unit_play_random_ping(long);
extern void unit_print_soft_ping_regions(long);
extern void unit_scripting_aim_without_turning(long, bool);
extern void unit_scripting_board_vehicle(long, long);
extern void unit_scripting_can_blink(long, bool);
extern void unit_scripting_close(long);
extern bool unit_scripting_create_sync_action(long, long);
extern void unit_scripting_doesnt_drop_items(long);
extern void unit_scripting_drop_support_weapon(long);
extern void unit_scripting_enter_vehicle(long, long, long);
extern void unit_scripting_enter_vehicle_immediate(long, long, long);
extern void unit_scripting_exit_vehicle2(long, short);
extern void unit_scripting_exit_vehicle(long);
extern void unit_scripting_force_reload(long);
extern bool unit_scripting_get_enterable_by_player(long);
extern short unit_scripting_get_grenade_count(long);
extern float unit_scripting_get_health(long);
extern float unit_scripting_get_shield(long);
extern long unit_scripting_get_vehicle(long);
extern bool unit_scripting_has_any_equipment(long);
extern bool unit_scripting_has_equipment(long, long);
extern bool unit_scripting_has_weapon(long, long);
extern bool unit_scripting_has_weapon_readied(long, long);
extern void unit_scripting_impervious(long, bool);
extern bool unit_scripting_in_vehicle(long);
extern bool unit_scripting_is_emitting(long);
extern bool unit_scripting_is_emp_stunned(long);
extern void unit_scripting_kill(long);
extern void unit_scripting_kill_silent(long);
extern void unit_scripting_limit_lipsync_to_mouth_only(long, bool);
extern void unit_scripting_lower_weapon(long, short);
extern void unit_scripting_magic_melee_attack(void);
extern long unit_scripting_object_get_turret(long, short);
extern short unit_scripting_object_get_turret_count(long);
extern void unit_scripting_open(long);
extern void unit_scripting_player_lock_gaze(long, long, float);
extern void unit_scripting_player_unlock_gaze(long);
extern void unit_scripting_raise_weapon(long, short);
extern void unit_scripting_set_active_camo(long, bool, float);
extern void unit_scripting_set_animation_mode(long, long);
extern void unit_scripting_set_current_vitality(long, float, float);
extern void unit_scripting_set_emotion(long, long, float, float);
extern void unit_scripting_set_emotion_by_name(long, long, float, float);
extern void unit_scripting_set_enterable_by_player(long, bool);
extern void unit_scripting_set_integrated_flashlight(long, bool);
extern void unit_scripting_set_maximum_vitality(long, float, float);
extern void unit_scripting_set_only_takes_damage_from_players_team_bit(long, bool);
extern void unit_scripting_set_stance(long, long);
extern void unit_scripting_spew_action(long);
extern bool unit_scripting_start_user_animation_list(long, long, long, bool);
extern void unit_scripting_stop_custom_animation(long);
extern void unit_scripting_suspended(long, bool);
extern long unit_scripting_unit_driver(long);
extern long unit_scripting_unit_gunner(long);
extern bool unit_scripting_unit_in_vehicle_type(long, long);
extern long unit_scripting_unit_riders(long);
extern void unit_scripting_vehicle_set_unit_seat_interaction(long, long, bool, bool);
extern bool unit_scripting_vehicle_test_seat(long, long);
extern bool unit_scripting_vehicle_test_seat_unit(long, long, long);
extern bool unit_scripting_vehicle_test_seat_unit_list(long, long, long);
extern void unit_set_prefer_tight_camera_track(long, bool);
extern bool unit_start_user_animation(long, long, long, bool);
extern bool unit_start_user_animation_loop(long, long, long, bool);
extern bool unit_start_user_animation_relative(long, long, long, bool, long);
extern bool unit_start_user_animation_relative_loop(long, long, long, bool, long);
extern void units_scripting_set_current_vitality(long, float, float);
extern void units_scripting_set_maximum_vitality(long, float, float);
extern void user_interface_controller_hack_invert_look_all_controllers(void);
extern void user_interface_controller_hack_look_speed_all_controllers(short);
extern void user_interface_enter_game_shell(void);
extern void user_interface_memory_dump(char const *);
extern void user_interface_music_manager_toggle_debug_render_music_state(bool);
extern void user_interface_networking_game_start_when_joined(long);
extern void user_interface_networking_game_start_when_ready(void);
extern void user_interface_objectives_clear(void);
extern void user_interface_primary_objective_finish(long);
extern void user_interface_primary_objective_finish_string(long);
extern void user_interface_primary_objective_make_unavailable(long);
extern void user_interface_primary_objective_make_unavailable_string(long);
extern void user_interface_primary_objective_set_string(long, long);
extern void user_interface_primary_objective_show(long);
extern void user_interface_primary_objective_show_string(long);
extern void user_interface_primary_objectives_finish_up_to(long);
extern void user_interface_primary_objectives_show_up_to(long);
extern void user_interface_secondary_objective_finish(long);
extern void user_interface_secondary_objective_finish_string(long);
extern void user_interface_secondary_objective_make_unavailable(long);
extern void user_interface_secondary_objective_make_unavailable_string(long);
extern void user_interface_secondary_objective_set_string(long, long);
extern void user_interface_secondary_objective_show(long);
extern void user_interface_secondary_objective_show_string(long);
extern void user_interface_text_debug_display_font_index(bool);
extern void user_interface_time_step(float);
extern long vehicle_count_bipeds_killed(long);
extern void vehicle_enable_ghost_effects(bool);
extern void vehicle_hover(long, bool);
extern short vehicle_scripting_load_magic(long, long, long);
extern void vehicle_scripting_set_alternate_state(long, bool);
extern short vehicle_scripting_unload(long, long);
extern void vehicle_set_auto_turret(long, long, float, float, float);
extern void voice_set_outgoing_channel_count(long, long);
extern void water_physics_object_float_reset(long);
extern void waypoint_profile_manager_set_unlock_flag(enum e_controller_index, long, bool);
extern void weapon_hold_trigger_hs(long, long, bool);
extern void weapon_set_primary_barrel_firing(long, bool);
extern void weather_animate(long, float, float);
extern void weather_animate_force(long, float, float);
extern void window_manager_load_screen_hs(long);
extern void window_manager_reset_screens(void);
extern void write_current_map_variant_to_file(bool, char const *);
extern void zone_set_switch_trigger_volume_enable(long, bool);

/* ---------- public code */

void hs_object_definition_predict_old(long definition_index)
{
    hs_object_definition_predict_all(definition_index);
}

void user_interface_errors_post_hs(long error_name, long controller_index, bool is_toast)
{
    controller_index = (controller_index >= 0 && controller_index < 4) ? controller_index : 255;
    user_interface_error_manager_get()->post_error(error_name, static_cast<enum e_controller_index>(controller_index), is_toast);
}

void user_interface_errors_post_toast_hs(long error_name, long controller_index, bool is_toast)
{
    user_interface_error_manager_get()->post_toast(error_name);
}

void user_interface_errors_resolve_hs(long error_name, long controller_index)
{
    controller_index = (controller_index >= 0 && controller_index < 4) ? controller_index : 255;
    user_interface_error_manager_get()->resolve_error(error_name, static_cast<enum e_controller_index>(controller_index));
}

void user_interface_errors_clear_hs(long error_name, long controller_index)
{
    controller_index = (controller_index >= 0 && controller_index < 4) ? controller_index : 255;
    user_interface_error_manager_get()->clear_error(error_name, static_cast<enum e_controller_index>(controller_index));
}

c_surface_tiling::e_configuration c_surface_tiling::get_current_configuration(void)
{
    return c_surface_tiling::g_configuration;
}

long rasterizer_get_current_tiling_configuration(void)
{
    return c_surface_tiling::get_current_configuration();
}

void test_display_video_standard(void) {}
void voice_set_voice_repeater_peer_index(long) {}
void voice_set_mute(long, long, bool) {}
void saved_film_manager_play_hs(enum e_controller_index, char const *) {}
void saved_film_manager_play_last_hs(void) {}
void saved_film_manager_disable_version_checking(bool) {}
void saved_film_manager_toggle_automatic_debug_saving(bool) {}
void saved_film_manager_show_timestamp(bool) {}
void saved_film_manager_seek_to_film_tick_hs(long) {}
void saved_film_manager_seek_to_film_timestamp_hs(float) {}
void voice_set_force_match_configurations(long, long, long, bool) {}
void voice_set_force_hud(long, long) {}
void saved_film_manager_set_reproduction_enabled(bool) {}
void saved_film_manager_insert_marker_hs(char const *) {}
bool saved_film_manager_seek_to_marker_hs(long) { return false; }
long hs_simulation_profiler_recorder_set_host_detail_level(long) { return 0; }
void voice_force_global_repeater_use(bool) {}
void cache_files_clear_map_single(long) {}
void cache_files_clear_map_of_type(long) {}
void command_buffer_cache_playback_enable(bool) {}

void evaluate_hs_evaluate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_evaluate(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void not_hs_not_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_not(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void pin_hs_pin_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = hs_pin(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void dummy_function_hs_dummy_function_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_dummy_function();
    hs_return(thread_index, 0);
}

void print_hs_print_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_print(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void log_print_hs_log_print_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_log_print(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_scripting_show_thread_hs_scripting_show_thread_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_scripting_show_thread(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void debug_script_thread_hs_scripting_debug_thread_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_scripting_debug_thread(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void debug_scripting_hs_enable_debug_scripting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_enable_debug_scripting(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_scripting_globals_hs_enable_debug_globals_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_enable_debug_globals(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_scripting_variable_hs_debug_variable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_debug_variable(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void debug_scripting_variable_all_hs_debug_variable_all_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_debug_variable_all(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void breakpoint_hs_breakpoint_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_breakpoint(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void kill_active_scripts_hs_scripting_kill_all_threads_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_scripting_kill_all_threads();
    hs_return(thread_index, 0);
}

void get_executing_running_thread_hs_scripting_get_executing_thread_index_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = hs_scripting_get_executing_thread_index();
    hs_return(thread_index, return_value);
}

void kill_thread_hs_scripting_kill_running_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_scripting_kill_running_thread(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void script_started_hs_script_started_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_script_started(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void script_finished_hs_script_finished_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_script_finished(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void local_players_hs_local_players_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = hs_local_players();
    hs_return(thread_index, return_value);
}

void players_hs_players_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = hs_players();
    hs_return(thread_index, return_value);
}

void players_human_hs_players_human_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = hs_players_human();
    hs_return(thread_index, return_value);
}

void players_elite_hs_players_elite_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = hs_players_elite();
    hs_return(thread_index, return_value);
}

void player_get_hs_player_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_player_get(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void player_in_game_get_hs_player_in_game_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_player_in_game_get(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void human_player_in_game_get_hs_human_player_in_game_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_human_player_in_game_get(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void elite_player_in_game_get_hs_elite_player_in_game_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_elite_player_in_game_get(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void player_is_in_game_player_is_active_and_in_game_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_is_active_and_in_game_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void editor_mode_game_in_editor_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_in_editor();
    hs_return(thread_index, return_value);
}

void kill_volume_enable_scenario_kill_trigger_volume_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenario_kill_trigger_volume_enable(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void kill_volume_disable_scenario_kill_trigger_volume_disable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenario_kill_trigger_volume_disable(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void volume_teleport_players_not_inside_hs_teleport_players_not_in_trigger_volume_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_teleport_players_not_in_trigger_volume(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void volume_test_object_scenario_trigger_volume_test_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = scenario_trigger_volume_test_object(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void volume_test_objects_hs_trigger_volume_test_objects_any_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_trigger_volume_test_objects_any(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void volume_test_objects_all_hs_trigger_volume_test_objects_all_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_trigger_volume_test_objects_all(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void volume_test_players_scenario_trigger_volume_test_players_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = scenario_trigger_volume_test_players(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void volume_test_players_all_scenario_trigger_volume_test_players_all_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = scenario_trigger_volume_test_players_all(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void volume_return_objects_scenario_trigger_volume_return_objects_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scenario_trigger_volume_return_objects(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void volume_return_objects_by_type_scenario_trigger_volume_return_objects_by_type_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scenario_trigger_volume_return_objects_by_type(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void volume_return_objects_by_campaign_type_scenario_trigger_volume_return_objects_by_campaign_metagame_type_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scenario_trigger_volume_return_objects_by_campaign_metagame_type(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void zone_set_trigger_volume_enable_zone_set_switch_trigger_volume_enable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        zone_set_switch_trigger_volume_enable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void list_get_hs_object_list_get_element_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_object_list_get_element(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void list_count_object_list_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = object_list_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void list_count_not_dead_object_list_count_not_dead_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = object_list_count_not_dead(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void effect_new_hs_effect_new_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void effect_new_random_hs_effect_new_random_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_random(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void effect_new_random_hs_effect_new_random2_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_random2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void effect_new_at_ai_point_hs_effect_new_at_ai_point_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_at_ai_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void effect_new_at_point_set_point_hs_effect_new_at_point_set_point_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_at_point_set_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void effect_new_on_object_marker_hs_effect_new_from_object_marker_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_from_object_marker(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void effect_new_on_object_marker_loop_hs_effect_new_from_object_marker_loop_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_from_object_marker_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void effect_stop_object_marker_hs_effect_stop_from_object_marker_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_stop_from_object_marker(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void effect_new_on_ground_hs_effect_new_on_ground_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_effect_new_on_ground(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void damage_new_hs_damage_new_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_damage_new(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void damage_object_effect_hs_damage_object_effect_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_damage_object_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void damage_objects_effect_hs_damage_object_effect_list_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_damage_object_effect_list(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void damage_object_hs_damage_object_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_damage_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void damage_objects_hs_damage_object_list_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_damage_object_list(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void damage_players_hs_damage_players_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_damage_players(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void soft_ceiling_enable_scenario_soft_ceiling_enable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenario_soft_ceiling_enable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_create_hs_object_create_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_create_variant_hs_object_create_variant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create_variant(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_create_clone_hs_object_create_clone_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create_clone(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_create_anew_hs_object_create_anew_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create_anew(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_create_if_necessary_hs_object_create_if_necessary_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create_if_necessary(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_create_folder_hs_object_create_folder_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create_folder(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_create_folder_anew_hs_object_create_folder_anew_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_create_folder_anew(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_destroy_hs_object_destroy_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_destroy(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_destroy_all_hs_object_destroy_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_object_destroy_all();
    hs_return(thread_index, 0);
}

void object_destroy_type_mask_hs_object_destroy_all_type_mask_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_destroy_all_type_mask(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objects_delete_by_definition_hs_objects_delete_by_definition_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_objects_delete_by_definition(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_destroy_folder_hs_object_destroy_folder_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_destroy_folder(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_hide_hs_object_hide_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_hide(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_shadowless_hs_object_set_shadowless_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_shadowless(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_allegiance_game_allegiance_set_object_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_allegiance_set_object_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_buckling_magnitude_get_hs_object_buckling_magnitude_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = hs_object_buckling_magnitude_get(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_function_set_scripted_object_function_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_object_function_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_function_variable_object_scripting_set_function_variable_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_function_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void object_set_cinematic_function_variable_object_scripting_set_cinematic_function_variable_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_cinematic_function_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void object_clear_cinematic_function_variable_object_scripting_clear_cinematic_function_variable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_clear_cinematic_function_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_clear_all_cinematic_function_variables_object_scripting_clear_all_cinematic_function_variables_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_clear_all_cinematic_function_variables(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_dynamic_simulation_disable_object_scripting_dynamic_simulation_disable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_dynamic_simulation_disable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_phantom_power_object_scripting_set_phantom_power_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_phantom_power(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_wake_physics_object_scripting_wake_physics_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_wake_physics(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_get_at_rest_object_scripting_get_at_rest_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = object_scripting_get_at_rest(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_set_ranged_attack_inhibited_object_set_ranged_attack_inhibited_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_ranged_attack_inhibited(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_melee_attack_inhibited_object_set_melee_attack_inhibited_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_melee_attack_inhibited(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void objects_dump_memory_objects_dump_memory_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    objects_dump_memory();
    hs_return(thread_index, 0);
}

void object_get_health_object_scripting_get_health_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = object_scripting_get_health(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_get_shield_object_scripting_get_shield_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = object_scripting_get_shield(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_set_shield_effect_object_scripting_set_shield_effect_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_shield_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void object_set_physics_object_scripting_set_physics_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_physics(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_get_parent_object_scripting_get_parent_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = object_scripting_get_parent(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void objects_attach_objects_scripting_attach_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        objects_scripting_attach(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void object_at_marker_object_at_marker_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = object_at_marker(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void objects_detach_objects_scripting_detach_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        objects_scripting_detach(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_scale_objects_scripting_set_scale_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        objects_scripting_set_scale(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void object_set_velocity_object_scripting_set_velocity_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_velocity(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_get_bsp_object_scripting_get_bsp_index_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = object_scripting_get_bsp_index(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_set_as_fireteam_target_object_scripting_mark_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_mark_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_is_reserved_object_scripting_is_object_reserved_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = object_scripting_is_object_reserved(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_set_velocity_object_scripting_set_velocity2_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_velocity2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void object_set_deleted_when_deactivated_object_scripting_set_deleted_when_deactivated_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_set_deleted_when_deactivated(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_copy_player_appearance_object_scripting_copy_player_appearance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_copy_player_appearance(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_model_target_destroyed_object_model_target_destroyed_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = object_model_target_destroyed(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void object_model_targets_destroyed_object_model_targets_destroyed_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = object_model_targets_destroyed(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void object_enable_damage_section_object_enable_damage_section_by_name_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_enable_damage_section_by_name(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void object_disable_damage_section_object_disable_damage_section_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_disable_damage_section_by_name(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_damage_damage_section_object_damage_damage_section_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_damage_damage_section_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void object_cannot_die_object_scripting_cannot_die_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_cannot_die(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_cannot_die_except_kill_volumes_object_scripting_cannot_die_except_for_kill_volumes_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_cannot_die_except_for_kill_volumes(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_ignores_emp_object_scripting_ignores_emp_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_scripting_ignores_emp(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_vitality_pinned_object_scripting_vitality_pinned_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = object_scripting_vitality_pinned(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void garbage_collect_now_garbage_collect_now_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    garbage_collect_now();
    hs_return(thread_index, 0);
}

void garbage_collect_unsafe_garbage_collect_unsafe_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    garbage_collect_unsafe();
    hs_return(thread_index, 0);
}

void garbage_collect_multiplayer_game_engine_garbage_collect_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_engine_garbage_collect();
    hs_return(thread_index, 0);
}

void object_cannot_take_damage_object_cannot_take_damage_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_cannot_take_damage(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_get_recent_body_damage_object_get_recent_body_damage_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = object_get_recent_body_damage(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_get_recent_shield_damage_object_get_recent_shield_damage_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = object_get_recent_shield_damage(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_can_take_damage_object_can_take_damage_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_can_take_damage(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_immune_to_friendly_damage_object_set_friendly_damage_immunity_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_friendly_damage_immunity(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_cinematic_lod_object_cinematic_lod_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_cinematic_lod(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_cinematic_collision_object_cinematic_collision_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_cinematic_collision(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_cinematic_visibility_object_cinematic_visibility_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_cinematic_visibility(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void objects_predict_hs_objects_predict_old_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_objects_predict_old(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objects_predict_high_hs_objects_predict_high_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_objects_predict_high(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objects_predict_low_hs_objects_predict_low_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_objects_predict_low(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_type_predict_high_hs_object_definition_predict_all_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_definition_predict_all(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_type_predict_low_hs_object_definition_predict_low_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_definition_predict_low(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_type_predict_hs_object_definition_predict_old_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_definition_predict_old(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_teleport_hs_object_teleport_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_teleport(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_teleport_to_ai_point_hs_object_teleport_ai_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_teleport_ai(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_facing_hs_object_set_facing_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_facing(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_shield_hs_object_set_shield_normalized_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_shield_normalized(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_shield_stun_hs_object_set_shield_stun_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_shield_stun(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_shield_stun_infinite_hs_object_set_shield_stun_infinite_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_shield_stun_infinite(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_set_permutation_hs_object_set_permutation_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_permutation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void object_set_variant_hs_object_set_variant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_variant(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_region_state_hs_object_set_region_state_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_region_state(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void object_set_model_state_property_hs_object_set_model_state_property_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_object_set_model_state_property(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void objects_can_see_object_hs_objects_can_see_object_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_objects_can_see_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void objects_can_see_flag_hs_objects_can_see_flag_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_objects_can_see_flag(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void objects_distance_to_object_hs_objects_distance_to_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = hs_objects_distance_to_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void objects_distance_to_flag_hs_objects_distance_to_flag_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = hs_objects_distance_to_flag(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void objects_distance_to_point_hs_objects_distance_to_point_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = hs_objects_distance_to_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void map_info_hs_map_info_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_map_info();
    hs_return(thread_index, 0);
}

void position_predict_hs_position_predict_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_position_predict(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void shader_predict_hs_shader_predict_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_shader_predict(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void bitmap_predict_hs_bitmap_predict_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_bitmap_predict(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void script_recompile_hs_recompile_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_recompile();
    hs_return(thread_index, 0);
}

void script_doc_hs_doc_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_doc();
    hs_return(thread_index, 0);
}

void help_hs_help_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_help(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_engine_objects_game_engine_get_game_object_list_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = game_engine_get_game_object_list();
    hs_return(thread_index, return_value);
}

void physics_constants_reset_physics_constants_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    physics_constants_reset();
    hs_return(thread_index, 0);
}

void physics_set_gravity_physics_constants_set_gravity_halo_relative_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        physics_constants_set_gravity_halo_relative(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void physics_set_velocity_frame_global_physics_velocity_frame_set_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        global_physics_velocity_frame_set(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void physics_disable_character_ground_adhesion_forces_disable_character_ground_adhesion_forces_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        disable_character_ground_adhesion_forces(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void havok_debug_start_havok_debug_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    havok_debug_start();
    hs_return(thread_index, 0);
}

void havok_debug_stop_havok_debug_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    havok_debug_stop();
    hs_return(thread_index, 0);
}

void havok_dump_world_havok_dump_world_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        havok_dump_world(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void havok_dump_world_close_movie_havok_dump_world_close_movie_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    havok_dump_world_close_movie();
    hs_return(thread_index, 0);
}

void havok_profile_start_havok_profile_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    havok_profile_start();
    hs_return(thread_index, 0);
}

void havok_profile_stop_havok_profile_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    havok_profile_stop();
    hs_return(thread_index, 0);
}

void havok_profile_range_havok_profile_range_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        havok_profile_range(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void havok_reset_allocated_state_havok_reset_allocated_state_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    havok_reset_allocated_state();
    hs_return(thread_index, 0);
}

void breakable_surfaces_enable_breakable_surfaces_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        breakable_surfaces_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void breakable_surfaces_reset_breakable_surfaces_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    breakable_surfaces_reset();
    hs_return(thread_index, 0);
}

void recording_play_recorded_animation_play_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = recorded_animation_play(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void recording_play_and_delete_recorded_animation_play_and_delete_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = recorded_animation_play_and_delete(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void recording_play_and_hover_recorded_animation_play_and_hover_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = recorded_animation_play_and_hover(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void recording_kill_recorded_animation_kill_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        recorded_animation_kill(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void recording_time_recorded_animation_get_time_left_for_scripting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(recorded_animation_get_time_left_for_scripting(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void render_lights_lights_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = lights_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void print_light_state_dump_light_state_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    dump_light_state();
    hs_return(thread_index, 0);
}

void render_lights_enable_cinematic_shadow_render_light_set_cinematic_shadow_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_light_set_cinematic_shadow(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_set_object_marker_render_texture_camera_set_object_marker_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_object_marker(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_set_position_render_texture_camera_set_position_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_position(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_set_target_render_texture_camera_set_target_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_target(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_attach_to_object_render_texture_camera_attach_to_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_attach_to_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_target_object_render_texture_camera_target_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_target_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_position_world_offset_render_texture_camera_position_world_offset_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_position_world_offset(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_on_render_texture_camera_on_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_texture_camera_on();
    hs_return(thread_index, 0);
}

void texture_camera_bink_render_texture_camera_bink_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_texture_camera_bink();
    hs_return(thread_index, 0);
}

void texture_camera_off_render_texture_camera_off_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_texture_camera_off();
    hs_return(thread_index, 0);
}

void texture_camera_set_aspect_ratio_render_texture_camera_set_aspect_ratio_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_aspect_ratio(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_set_resolution_render_texture_camera_set_resolution_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_resolution(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_render_mode_render_texture_camera_render_mode_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_render_mode(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_set_fov_render_texture_camera_set_fov_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_fov(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_set_fov_frame_target_render_texture_camera_set_fov_frame_target_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_set_fov_frame_target(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void texture_camera_enable_dynamic_lights_render_texture_camera_enable_dynamic_lights_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_texture_camera_enable_dynamic_lights(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_on_render_hud_camera_on_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_on_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_off_render_hud_camera_off_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_off_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_set_position_render_hud_camera_set_position_hs_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_set_position_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_set_target_render_hud_camera_set_target_hs_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_set_target_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_attach_to_object_render_hud_camera_attach_to_object_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_attach_to_object_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_target_object_render_hud_camera_target_object_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_target_object_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_structure_render_hud_camera_structure_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_structure_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_highlight_object_render_hud_camera_highlight_object_hs_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_highlight_object_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<float *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_clear_objects_render_hud_camera_clear_objects_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_clear_objects_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_spin_around_render_hud_camera_spin_around_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_spin_around_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_from_player_view_render_hud_camera_from_player_view_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_from_player_view_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_camera_window_render_hud_camera_window_hs_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_hud_camera_window_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void render_debug_texture_camera_render_debug_texture_camera_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_texture_camera(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_cheap_particles_render_debug_cheap_particles_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_cheap_particles(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_rain_occlusion_render_debug_rain_occlusion_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_rain_occlusion(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_rain_fog_render_debug_rain_fog_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_rain_fog(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_rain_toggle_debug_rain_toggle_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_rain_toggle();
    hs_return(thread_index, 0);
}

void weather_animate_weather_animate_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        weather_animate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void weather_animate_force_weather_animate_force_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        weather_animate_force(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void debug_structure_cluster_debug_structure_cluster_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_structure_cluster(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_cluster_fog_render_debug_structure_cluster_fog_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_cluster_fog(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_fog_plane_render_debug_structure_fog_plane_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_fog_plane(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_fog_plane_infinite_extent_render_debug_structure_fog_plane_infinite_extent_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_fog_plane_infinite_extent(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_fog_zone_render_debug_structure_fog_zone_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_fog_zone(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_fog_zone_floodfill_render_debug_structure_fog_zone_floodfill_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_fog_zone_floodfill(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_all_fog_planes_render_debug_structure_all_fog_planes_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_all_fog_planes(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_all_cluster_errors_render_debug_structure_all_cluster_errors_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_all_cluster_errors(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_line_opacity_render_debug_structure_line_opacity_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_line_opacity(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_text_opacity_render_debug_structure_text_opacity_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_text_opacity(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_opacity_render_debug_structure_opacity_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_opacity(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_non_occluded_fog_planes_render_debug_structure_non_occluded_fog_planes_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_structure_non_occluded_fog_planes(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_structure_lightmaps_use_pervertex_render_debug_structure_lightmaps_prefer_pervertex_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_structure_lightmaps_prefer_pervertex();
    hs_return(thread_index, 0);
}

void render_debug_structure_lightmaps_use_reset_render_debug_structure_lightmaps_preference_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_structure_lightmaps_preference_reset();
    hs_return(thread_index, 0);
}

void render_debug_structure_lightmaps_sample_enable_render_debug_structure_lightmaps_sample_visualization_enable_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_structure_lightmaps_sample_visualization_enable();
    hs_return(thread_index, 0);
}

void render_debug_structure_lightmaps_sample_disable_render_debug_structure_lightmaps_sample_visualization_disable_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_structure_lightmaps_sample_visualization_disable();
    hs_return(thread_index, 0);
}

void render_debug_query_object_bitmaps_render_debug_query_object_bitmap_usage_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_query_object_bitmap_usage(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_debug_query_bsp_resources_render_debug_query_bsp_resource_usage_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_query_bsp_resource_usage(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void render_debug_query_all_object_resources_render_debug_calculate_object_resource_usage_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_calculate_object_resource_usage();
    hs_return(thread_index, 0);
}

void render_debug_query_d3d_resources_d3d_resource_tracker_output_allocated_resource_counts_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    d3d_resource_tracker_output_allocated_resource_counts();
    hs_return(thread_index, 0);
}

void render_debug_text_using_simple_font_render_debug_text_using_simple_font_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_text_using_simple_font(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_postprocess_color_tweaking_reset_render_postprocess_reset_color_tweaking_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_postprocess_reset_color_tweaking();
    hs_return(thread_index, 0);
}

void render_debug_wrinkle_weights_a_render_debug_wrinkle_weights_a_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_wrinkle_weights_a(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void render_debug_wrinkle_weights_b_render_debug_wrinkle_weights_b_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_wrinkle_weights_b(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void render_debug_wrinkle_weights_from_console_render_debug_wrinkle_weights_from_console_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_wrinkle_weights_from_console(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_scenery_animation_start_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_loop_scenery_animation_start_loop_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_relative_scenery_animation_start_relative_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_relative(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_relative_loop_scenery_animation_start_relative_loop_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_relative_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_at_frame_scenery_animation_start_at_frame_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_at_frame(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_relative_at_frame_scenery_animation_start_relative_at_frame_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_relative_at_frame(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<short *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_idle_scenery_animation_start_idle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_idle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void scenery_get_animation_time_scenery_animation_get_ticks_remaining_for_scripting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = scenery_animation_get_ticks_remaining_for_scripting(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_can_blink_unit_scripting_can_blink_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_can_blink(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_set_active_camo_unit_scripting_set_active_camo_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_active_camo(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void unit_open_unit_scripting_open_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_open(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_close_unit_scripting_close_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_close(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_kill_unit_scripting_kill_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_kill(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_kill_silent_unit_scripting_kill_silent_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_kill_silent(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_is_emitting_unit_scripting_is_emitting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_is_emitting(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_is_emp_stunned_unit_scripting_is_emp_stunned_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_is_emp_stunned(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_get_custom_animation_time_unit_get_custom_animation_scripting_ticks_remaining_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = unit_get_custom_animation_scripting_ticks_remaining(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_stop_custom_animation_unit_scripting_stop_custom_animation_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_stop_custom_animation(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void custom_animation_unit_start_user_animation_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_start_user_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void custom_animation_loop_unit_start_user_animation_loop_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_start_user_animation_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void custom_animation_relative_unit_start_user_animation_relative_5_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_start_user_animation_relative(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, return_value);
    }
}

void custom_animation_relative_loop_unit_start_user_animation_relative_loop_5_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_start_user_animation_relative_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, return_value);
    }
}

void custom_animation_list_unit_scripting_start_user_animation_list_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_start_user_animation_list(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void unit_custom_animation_at_frame_unit_custom_animation_at_frame_5_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_custom_animation_at_frame(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]), *reinterpret_cast<short *>(&actual_parameters[4]));
        hs_return(thread_index, return_value);
    }
}

void unit_custom_animation_relative_at_frame_unit_custom_animation_relative_at_frame_6_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_custom_animation_relative_at_frame(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<bool *>(&actual_parameters[4]), *reinterpret_cast<short *>(&actual_parameters[5]));
        hs_return(thread_index, return_value);
    }
}

void unit_is_playing_custom_animation_unit_is_playing_custom_animation_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_is_playing_custom_animation(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_has_mandibles_hidden_unit_has_mandibles_hidden_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_has_mandibles_hidden(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void animation_capture_set_file_name_object_animation_capture_set_file_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_animation_capture_set_file_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void animation_capture_set_origin_object_name_object_animation_capture_set_origin_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_animation_capture_set_origin_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void animation_capture_start_recording_object_animation_capture_start_recording_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    object_animation_capture_start_recording();
    hs_return(thread_index, 0);
}

void animation_capture_stop_recording_object_animation_capture_stop_recording_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    object_animation_capture_stop_recording();
    hs_return(thread_index, 0);
}

void sync_action_create_unit_scripting_create_sync_action_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_create_sync_action(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void object_running_sync_action_object_scripting_running_sync_action_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = object_scripting_running_sync_action(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void object_set_custom_animations_hold_on_last_frame_object_set_custom_animations_hold_on_last_frame_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_custom_animations_hold_on_last_frame(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_set_custom_animations_prevent_lipsync_head_movement_object_set_custom_animations_prevent_lipsync_head_movement_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_custom_animations_prevent_lipsync_head_movement(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void preferred_animation_list_add_animation_manager_add_preferred_animation_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = animation_manager_add_preferred_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void preferred_animation_list_clear_animation_manager_clear_preferred_animations_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    animation_manager_clear_preferred_animations();
    hs_return(thread_index, 0);
}

void unit_get_team_index_unit_get_campaign_team_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(unit_get_campaign_team(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void unit_aim_without_turning_unit_scripting_aim_without_turning_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_aim_without_turning(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_set_enterable_by_player_unit_scripting_set_enterable_by_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_enterable_by_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_get_enterable_by_player_unit_scripting_get_enterable_by_player_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_get_enterable_by_player(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_only_takes_damage_from_players_team_unit_scripting_set_only_takes_damage_from_players_team_bit_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_only_takes_damage_from_players_team_bit(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_enter_vehicle_unit_scripting_enter_vehicle_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_enter_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void unit_enter_vehicle_immediate_unit_scripting_enter_vehicle_immediate_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_enter_vehicle_immediate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void unit_falling_damage_disable_unit_falling_damage_disable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_falling_damage_disable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_in_vehicle_type_unit_scripting_unit_in_vehicle_type_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_unit_in_vehicle_type(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void object_get_turret_count_unit_scripting_object_get_turret_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = unit_scripting_object_get_turret_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_get_turret_unit_scripting_object_get_turret_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = unit_scripting_object_get_turret(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_board_vehicle_unit_scripting_board_vehicle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_board_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_set_emotion_unit_scripting_set_emotion_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_emotion(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void unit_set_emotion_by_name_unit_scripting_set_emotion_by_name_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_emotion_by_name(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void unit_enable_eye_tracking_unit_enable_eye_tracking_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_enable_eye_tracking(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_set_integrated_flashlight_unit_scripting_set_integrated_flashlight_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_integrated_flashlight(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_in_vehicle_unit_scripting_in_vehicle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_in_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_get_vehicle_unit_scripting_get_vehicle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = unit_scripting_get_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_set_player_interaction_unit_scripting_vehicle_set_unit_seat_interaction_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_vehicle_set_unit_seat_interaction(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void vehicle_set_unit_interaction_unit_scripting_vehicle_set_unit_seat_interaction_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_vehicle_set_unit_seat_interaction(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void vehicle_test_seat_unit_list_unit_scripting_vehicle_test_seat_unit_list_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_vehicle_test_seat_unit_list(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_test_seat_unit_unit_scripting_vehicle_test_seat_unit_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_vehicle_test_seat_unit(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_test_seat_unit_scripting_vehicle_test_seat_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_vehicle_test_seat(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_set_prefer_tight_camera_track_unit_set_prefer_tight_camera_track_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_set_prefer_tight_camera_track(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_test_seat_unit_scripting_vehicle_test_seat_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_vehicle_test_seat(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_exit_vehicle_unit_scripting_exit_vehicle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_exit_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_exit_vehicle_unit_scripting_exit_vehicle2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_exit_vehicle2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_set_maximum_vitality_unit_scripting_set_maximum_vitality_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_maximum_vitality(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void units_set_maximum_vitality_units_scripting_set_maximum_vitality_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        units_scripting_set_maximum_vitality(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void unit_set_current_vitality_unit_scripting_set_current_vitality_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_current_vitality(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void units_set_current_vitality_units_scripting_set_current_vitality_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        units_scripting_set_current_vitality(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void vehicle_load_magic_vehicle_scripting_load_magic_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = vehicle_scripting_load_magic(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_unload_vehicle_scripting_unload_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = vehicle_scripting_unload(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_set_animation_mode_unit_scripting_set_animation_mode_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_animation_mode(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void magic_melee_attack_unit_scripting_magic_melee_attack_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    unit_scripting_magic_melee_attack();
    hs_return(thread_index, 0);
}

void vehicle_riders_unit_scripting_unit_riders_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = unit_scripting_unit_riders(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_driver_unit_scripting_unit_driver_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = unit_scripting_unit_driver(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_gunner_unit_scripting_unit_gunner_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = unit_scripting_unit_gunner(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_get_health_unit_scripting_get_health_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = unit_scripting_get_health(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_get_shield_unit_scripting_get_shield_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = unit_scripting_get_shield(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_get_total_grenade_count_unit_scripting_get_grenade_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = unit_scripting_get_grenade_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_has_weapon_unit_scripting_has_weapon_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_has_weapon(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_has_weapon_readied_unit_scripting_has_weapon_readied_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_has_weapon_readied(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_has_any_equipment_unit_scripting_has_any_equipment_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_has_any_equipment(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_has_equipment_unit_scripting_has_equipment_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_scripting_has_equipment(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_lower_weapon_unit_scripting_lower_weapon_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_lower_weapon(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_raise_weapon_unit_scripting_raise_weapon_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_raise_weapon(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_drop_support_weapon_unit_scripting_drop_support_weapon_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_drop_support_weapon(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_spew_action_unit_scripting_spew_action_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_spew_action(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_force_reload_unit_scripting_force_reload_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_force_reload(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void animation_stats_dump_animation_statistics_dump_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    animation_statistics_dump();
    hs_return(thread_index, 0);
}

void unit_animation_forced_seat_unit_animation_set_forced_seat_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_animation_set_forced_seat(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_doesnt_drop_items_unit_scripting_doesnt_drop_items_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_doesnt_drop_items(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_impervious_unit_scripting_impervious_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_impervious(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_suspended_unit_scripting_suspended_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_suspended(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_add_equipment_unit_add_starting_profile_loadout_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_add_starting_profile_loadout(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void weapon_set_primary_barrel_firing_weapon_set_primary_barrel_firing_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        weapon_set_primary_barrel_firing(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void weapon_hold_trigger_weapon_hold_trigger_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        weapon_hold_trigger_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void weapon_enable_warthog_chaingun_light_objects_enable_warthog_chaingun_light_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        objects_enable_warthog_chaingun_light(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void device_set_never_appears_locked_device_set_never_appears_locked_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_set_never_appears_locked(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_set_power_device_set_power_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_set_power(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_set_position_transition_time_device_set_position_transition_time_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_set_position_transition_time(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_get_power_device_get_power_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = device_get_power(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void device_set_position_device_set_desired_position_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = device_set_desired_position(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void device_get_position_device_get_position_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = device_get_position(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void device_set_position_immediate_device_set_actual_position_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_set_actual_position(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_group_get_device_group_get_value_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = device_group_get_value(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void device_group_set_device_group_set_desired_value_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = device_group_set_desired_value(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void device_group_set_immediate_device_group_set_actual_value_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_group_set_actual_value(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_one_sided_set_device_one_sided_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_one_sided_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_ignore_player_set_device_ignore_player_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_ignore_player_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_operates_automatically_set_device_operates_automatically_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_operates_automatically_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_closes_automatically_set_device_closes_automatically_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_closes_automatically_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_group_change_only_once_more_set_device_group_change_only_once_more_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_group_change_only_once_more_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void device_set_position_track_device_set_position_track_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = device_set_position_track(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void device_set_overlay_track_device_set_overlay_track_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = device_set_overlay_track(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void device_animate_position_device_animate_position_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_animate_position(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<bool *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void device_animate_overlay_device_animate_overlay_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        device_animate_overlay(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void cheat_all_powerups_cheat_all_powerups_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cheat_all_powerups();
    hs_return(thread_index, 0);
}

void cheat_all_weapons_cheat_all_weapons_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cheat_all_weapons();
    hs_return(thread_index, 0);
}

void cheat_all_vehicles_cheat_all_vehicles_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cheat_all_vehicles();
    hs_return(thread_index, 0);
}

void cheat_teleport_to_camera_cheat_teleport_to_camera_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cheat_teleport_to_camera();
    hs_return(thread_index, 0);
}

void cheat_active_camouflage_cheat_active_camouflage_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_active_camouflage(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cheat_active_camouflage_by_player_cheat_active_camouflage_by_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_active_camouflage_by_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cheats_load_cheats_load_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cheats_load();
    hs_return(thread_index, 0);
}

void drop_safe_cheat_drop_tag_safe_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_drop_tag_safe_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void drop_cheat_drop_tag_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_drop_tag_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void drop_variant_cheat_drop_tag_name_with_variant_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_drop_tag_name_with_variant_hs(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void drop_permutation_cheat_drop_tag_name_with_permutation_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_drop_tag_name_with_permutation_hs(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void update_dropped_tag_permutation_cheat_update_dropped_tag_permutation_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cheat_update_dropped_tag_permutation_hs(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_enable_ai_globals_set_ai_active_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_set_ai_active(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_enabled_ai_globals_get_ai_active_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = ai_globals_get_ai_active();
    hs_return(thread_index, return_value);
}

void ai_grenades_ai_globals_grenades_enabled_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_grenades_enabled(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_dialogue_enable_ai_globals_dialogue_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_dialogue_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_dialogue_updating_enable_ai_globals_dialogue_updating_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_dialogue_updating_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_player_dialogue_enable_ai_globals_player_dialogue_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_player_dialogue_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_actor_dialogue_enable_ai_globals_actor_dialogue_enable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_actor_dialogue_enable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_actor_dialogue_effect_enable_ai_globals_actor_dialogue_effect_enable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_actor_dialogue_effect_enable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_infection_suppress_ai_globals_infection_suppress_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_infection_suppress(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_fast_and_dumb_ai_globals_set_fast_and_dumb_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_set_fast_and_dumb(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_lod_full_detail_actors_ai_globals_set_full_detail_actors_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_globals_set_full_detail_actors(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_lod_full_detail_actors_ai_globals_num_full_detail_actors_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_globals_num_full_detail_actors();
    hs_return(thread_index, 0);
}

void ai_force_full_lod_ai_force_full_lod_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_force_full_lod(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_force_low_lod_ai_force_low_lod_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_force_low_lod(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_clear_lod_ai_clear_lod_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_clear_lod(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_dialogue_log_reset_ai_dialogue_log_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_dialogue_log_reset();
    hs_return(thread_index, 0);
}

void ai_dialogue_log_dump_ai_dialogue_log_dump_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_dialogue_log_dump(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_get_object_ai_scripting_get_object_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_get_object(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_get_unit_ai_scripting_get_unit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_get_unit(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_get_squad_ai_scripting_get_squad_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_get_squad(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_get_turret_ai_ai_scripting_get_turret_ai_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_get_turret_ai(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_random_smart_point_ai_scripting_random_point_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_random_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void ai_nearest_point_ai_scripting_nearest_point_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_nearest_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_get_point_count_ai_scripting_point_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_point_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_point_set_get_point_ai_scripting_point_set_get_point_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_point_set_get_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_debug_dump_behavior_tree_ai_scripting_dump_behavior_tree_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_dump_behavior_tree(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_place_ai_scripting_place_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_place(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_place_ai_scripting_place2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_place2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_place_in_limbo_ai_scripting_place_in_limbo_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_place_in_limbo(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_place_in_limbo_ai_scripting_place_in_limbo2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_place_in_limbo2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_place_in_vehicle_ai_scripting_place_in_vehicle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_place_in_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_cannot_die_ai_scripting_cannot_die_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_cannot_die(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_vitality_pinned_ai_scripting_vitality_pinned_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_vitality_pinned(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_place_wave_ai_place_wave_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_place_wave(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_place_wave_ai_place_wave2_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_place_wave2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[2])));
        hs_return(thread_index, 0);
    }
}

void ai_place_wave_in_limbo_ai_place_wave_in_limbo_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_place_wave_in_limbo(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_place_wave_in_limbo_ai_place_wave_in_limbo2_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_place_wave_in_limbo2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[2])));
        hs_return(thread_index, 0);
    }
}

void ai_set_clump_ai_scripting_set_clump_index_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_clump_index(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_designer_clump_perception_range_ai_scripting_set_clump_perception_range_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_clump_perception_range(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_designer_clump_targeting_group_ai_scripting_set_clump_targeting_group_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_clump_targeting_group(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_index_from_spawn_formation_ai_scripting_ai_index_from_spawn_formation_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_ai_index_from_spawn_formation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_resurrect_ai_scripting_resurrect_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_resurrect(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_kill_ai_scripting_kill_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_kill(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_kill_silent_ai_scripting_kill_silent_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_kill_silent(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_kill_no_statistics_ai_scripting_kill_no_statistics_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_kill_no_statistics(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_erase_ai_scripting_erase_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_erase(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_erase_all_ai_scripting_erase_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_scripting_erase_all();
    hs_return(thread_index, 0);
}

void ai_disposable_ai_scripting_disposable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_disposable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_select_ai_scripting_select_squad_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_select_squad(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_deselect_ai_scripting_deselect_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_scripting_deselect();
    hs_return(thread_index, 0);
}

void ai_set_deaf_ai_scripting_set_deaf_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_deaf(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_blind_ai_scripting_set_blind_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_blind(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_weapon_up_ai_scripting_set_weapon_up_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_weapon_up(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_flood_disperse_ai_scripting_flood_disperse_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_flood_disperse(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_add_navpoint_ai_scripting_set_highlight_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_highlight(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_magically_see_ai_magically_see_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_magically_see(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_magically_see_object_ai_magically_see_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_magically_see_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_active_camo_ai_scripting_set_active_camo_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_active_camo(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_suppress_combat_ai_scripting_suppress_combat_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_suppress_combat(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_engineer_explode_ai_scripting_engineer_explode_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_engineer_explode(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_grunt_kamikaze_ai_scripting_grunt_kamikaze_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_grunt_kamikaze(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_squad_enumerate_immigrants_ai_scripting_squad_enumerate_immigrants_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_squad_enumerate_immigrants(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_migrate_ai_scripting_migrate_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_migrate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_migrate_persistent_ai_scripting_migrate_forever_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_migrate_forever(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_allegiance_ai_scripting_allegiance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_allegiance(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_allegiance_remove_ai_scripting_allegiance_remove_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_allegiance_remove(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_allegiance_break_ai_scripting_allegiance_break_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_allegiance_break(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_braindead_ai_scripting_braindead_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_braindead(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_braindead_by_unit_ai_scripting_braindead_by_unit_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_braindead_by_unit(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_disregard_ai_scripting_ignore_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_ignore(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_disregard_orphans_ai_scripting_disregard_orphans_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_disregard_orphans(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_prefer_target_ai_scripting_prefer_target_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_prefer_target(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_prefer_target_team_ai_scripting_prefer_target_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_prefer_target_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_prefer_target_ai_ai_scripting_prefer_target_ai_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_prefer_target_ai(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_set_targeting_group_ai_scripting_set_targeting_group_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_targeting_group(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_targeting_group_ai_scripting_set_targeting_group2_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_targeting_group2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_teleport_to_starting_location_if_outside_bsp_ai_scripting_teleport_to_spawn_point_if_outside_bsp_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_teleport_to_spawn_point_if_outside_bsp(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_teleport_to_spawn_point_if_outside_bsp_ai_scripting_teleport_to_spawn_point_if_outside_bsp_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_teleport_to_spawn_point_if_outside_bsp(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_teleport_ai_scripting_teleport_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_teleport(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_bring_forward_ai_scripting_bring_forward_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_bring_forward(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_renew_ai_scripting_renew_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_renew(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_force_active_ai_scripting_force_active_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_force_active(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_force_active_by_unit_ai_scripting_force_active_by_unit_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_force_active_by_unit(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_exit_limbo_ai_scripting_exit_limbo_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_exit_limbo(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_playfight_ai_scripting_playfight_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_playfight(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_reconnect_ai_scripting_reconnect_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_scripting_reconnect();
    hs_return(thread_index, 0);
}

void ai_berserk_ai_scripting_berserk_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_berserk(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_team_ai_scripting_set_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_allow_dormant_ai_scripting_allow_dormant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_allow_dormant(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_is_attacking_ai_scripting_is_attacking_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_is_attacking(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_fighting_count_ai_fighting_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_fighting_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_living_count_ai_scripting_living_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(ai_scripting_living_count(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void ai_living_fraction_ai_scripting_living_fraction_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = ai_scripting_living_fraction(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_in_vehicle_count_ai_scripting_in_vehicle_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(ai_scripting_in_vehicle_count(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void ai_body_count_ai_scripting_body_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(ai_scripting_body_count(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void ai_strength_ai_scripting_strength_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = ai_scripting_strength(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_swarm_count_ai_scripting_swarm_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(ai_scripting_swarm_count(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void ai_nonswarm_count_ai_scripting_nonswarm_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(ai_scripting_nonswarm_count(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void ai_actors_object_list_from_ai_reference_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = object_list_from_ai_reference(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_allegiance_broken_ai_scripting_allegiance_broken_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_allegiance_broken(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_spawn_count_ai_spawn_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_spawn_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void object_get_ai_object_get_ai_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = object_get_ai(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_set_task_ai_scripting_set_task_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_set_task(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void ai_set_objective_ai_scripting_set_task2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_set_task2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_task_status_ai_scripting_task_status_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_scripting_task_status(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_set_task_condition_ai_scripting_set_task_condition_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_set_task_condition(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_leadership_ai_scripting_leadership_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_leadership(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_leadership_all_ai_scripting_leadership_all_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_leadership_all(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_task_count_ai_task_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_task_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_reset_objective_ai_scripting_reset_objective_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_reset_objective(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_squad_patrol_objective_disallow_ai_scripting_objective_patrol_disallow_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_objective_patrol_disallow(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_place_cue_ai_cue_place_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_cue_place_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_remove_cue_ai_cue_remove_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_cue_remove_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void generate_pathfinding_ai_scripting_pathfinding_generate_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = ai_scripting_pathfinding_generate_all();
    hs_return(thread_index, return_value);
}

void ai_render_paths_all_ai_scripting_render_paths_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_scripting_render_paths_all();
    hs_return(thread_index, 0);
}

void ai_render_evaluations_shading_none_ai_render_evaluations_shading_none_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_render_evaluations_shading_none();
    hs_return(thread_index, 0);
}

void ai_render_evaluations_shading_all_ai_render_evaluations_shading_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_render_evaluations_shading_all();
    hs_return(thread_index, 0);
}

void ai_render_evaluations_shading_ai_render_evaluations_shading_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_render_evaluations_shading(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_activity_set_ai_scripting_set_activity_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_activity(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_activity_abort_ai_scripting_abort_activity_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_abort_activity(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_object_set_team_ai_scripting_set_object_ownership_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_object_ownership(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_object_set_targeting_bias_ai_scripting_set_object_targeting_bias_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_object_targeting_bias(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_object_set_targeting_ranges_ai_scripting_set_object_targeting_ranges_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_object_targeting_ranges(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_object_enable_targeting_from_vehicle_ai_scripting_enable_object_vehicle_targeting_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_enable_object_vehicle_targeting(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_object_enable_grenade_attack_ai_scripting_enable_object_grenade_attack_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_enable_object_grenade_attack(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_vehicle_get_ai_vehicle_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_vehicle_get(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_get_from_starting_location_ai_vehicle_get_from_spawn_point_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_vehicle_get_from_spawn_point(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_get_from_spawn_point_ai_vehicle_get_from_spawn_point_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_vehicle_get_from_spawn_point(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_get_squad_count_ai_vehicle_get_squad_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_vehicle_get_squad_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_get_from_squad_ai_vehicle_get_from_squad_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_vehicle_get_from_squad(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_reserve_seat_ai_vehicle_reserve_seat_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_vehicle_reserve_seat(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_reserve_ai_vehicle_reserve_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_vehicle_reserve(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_player_get_vehicle_squad_ai_player_get_vehicle_squad_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_player_get_vehicle_squad(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_count_ai_scripting_vehicle_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_scripting_vehicle_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_carrying_player_ai_scripting_carrying_player_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_carrying_player(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void player_in_vehicle_ai_scripting_player_in_vehicle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_player_in_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_player_needs_vehicle_ai_scripting_player_needs_vehicle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_player_needs_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_player_any_needs_vehicle_ai_scripting_player_any_needs_vehicle_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = ai_scripting_player_any_needs_vehicle();
    hs_return(thread_index, return_value);
}

void ai_vehicle_enter_ai_vehicle_enter_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_vehicle_enter(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_vehicle_enter_ai_vehicle_enter2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_vehicle_enter2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_vehicle_enter_immediate_ai_vehicle_enter_immediate_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_vehicle_enter_immediate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_vehicle_enter_immediate_ai_vehicle_enter_immediate2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_vehicle_enter_immediate2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_enter_squad_vehicles_ai_enter_squad_vehicles_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_enter_squad_vehicles(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_vehicle_exit_ai_scripting_exit_vehicle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_exit_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_vehicle_exit_ai_scripting_exit_vehicle2_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_exit_vehicle2(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void vehicle_overturned_ai_vehicle_overturned_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_vehicle_overturned(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void vehicle_flip_ai_vehicle_flip_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_vehicle_flip(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_squad_group_get_squad_ai_scripting_squad_group_get_squad_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_squad_group_get_squad(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_squad_group_get_squad_count_ai_scripting_squad_group_get_squad_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_scripting_squad_group_get_squad_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_squad_patrol_enable_squad_patrol_enable_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        squad_patrol_enable_by_name(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_combat_status_ai_scripting_combat_status_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_scripting_combat_status(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_set_combat_status_ai_scripting_set_combat_status_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_combat_status(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void flock_start_flock_start_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = flock_start(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void flock_stop_flock_stop_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = flock_stop(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void flock_create_ai_scripting_flock_create_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_flock_create(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void flock_delete_ai_scripting_flock_delete_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_flock_delete(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void flock_destroy_ai_scripting_flock_destroy_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_flock_destroy(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void flock_definition_set_ai_scripting_flock_definition_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_flock_definition_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void flock_unperch_ai_scripting_flock_unperch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_flock_unperch(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void flock_set_targeting_group_ai_scripting_flock_set_targeting_group_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_flock_set_targeting_group(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void flock_destination_set_enabled_ai_scripting_flock_destination_set_enabled_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_flock_destination_set_enabled(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void flock_destination_set_position_ai_scripting_flock_destination_set_position_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_flock_destination_set_position(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void flock_destination_copy_position_ai_scripting_flock_destination_copy_position_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_flock_destination_copy_position(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void drop_ai_ai_scripting_drop_ai_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_drop_ai(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void mantini_create_runtime_squad_ai_scripting_create_runtime_squad_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_create_runtime_squad(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void mantini_create_runtime_point_set_create_runtime_point_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = create_runtime_point_set(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void mantini_add_runtime_point_to_set_add_runtime_point_to_set_6_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = add_runtime_point_to_set(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<float *>(&actual_parameters[5]));
        hs_return(thread_index, return_value);
    }
}

void mantini_add_runtime_point_to_set_from_camera_add_runtime_point_to_set_from_camera_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = add_runtime_point_to_set_from_camera(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void mantini_add_starting_location_to_squad_add_spawn_point_to_squad_from_pointref_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = add_spawn_point_to_squad_from_pointref(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void mantini_add_starting_location_to_squad_from_camera_add_spawn_point_to_squad_from_camera_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = add_spawn_point_to_squad_from_camera(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void mantini_add_cell_to_runtime_squad_ai_scripting_add_cell_to_runtime_squad_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_add_cell_to_runtime_squad(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void mantini_get_runtime_squad_cell_count_ai_scripting_get_runtime_squad_cell_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = ai_scripting_get_runtime_squad_cell_count(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void mantini_set_squad_team_set_squad_team_index_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = set_squad_team_index(*reinterpret_cast<char const * *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, return_value);
    }
}

void mantini_set_spawn_point_weapons_ai_scripting_set_spawn_point_weapons_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_set_spawn_point_weapons(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<char const * *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void mantini_set_spawn_point_vehicle_ai_scripting_set_spawn_point_vehicle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_set_spawn_point_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void mantini_set_spawn_point_variants_set_spawn_point_variants_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = set_spawn_point_variants(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void mantini_set_squad_cell_spawn_count_set_cell_spawn_count_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = set_cell_spawn_count(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void mantini_clear_runtime_squads_ai_scripting_clear_runtime_squads_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = ai_scripting_clear_runtime_squads();
    hs_return(thread_index, return_value);
}

void mantini_remove_pointset_ai_scripting_clear_runtime_pointsets_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_clear_runtime_pointsets(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void mantini_get_loaded_map_name_ai_scripting_get_current_map_name_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<char const * *>(&return_value) = ai_scripting_get_current_map_name();
    hs_return(thread_index, return_value);
}

void ai_verify_tags_ai_scripting_verify_tags_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_scripting_verify_tags();
    hs_return(thread_index, 0);
}

void ai_wall_lean_ai_scripting_wall_lean_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_scripting_wall_lean(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void ai_fire_dialogue_event_ai_scripting_fire_dialogue_event_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_fire_dialogue_event(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_play_vocalization_ai_scripting_play_vocalization_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_play_vocalization(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_play_vocalization_on_team_ai_scripting_play_vocalization_on_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_play_vocalization_on_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_play_line_ai_play_line_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = static_cast<float>(ai_play_line(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, return_value);
    }
}

void ai_play_line_at_player_ai_play_line_at_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = static_cast<float>(ai_play_line_at_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, return_value);
    }
}

void ai_play_line_on_object_ai_play_line_on_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = static_cast<float>(ai_play_line_on_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, return_value);
    }
}

void ai_play_line_on_object_for_team_ai_play_line_on_object_for_team_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = static_cast<float>(ai_play_line_on_object_for_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[2]))));
        hs_return(thread_index, return_value);
    }
}

void ai_play_line_on_point_set_ai_play_line_on_point_set_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_play_line_on_point_set(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void ai_play_line_on_point_set_ai_play_line_on_point_set2_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = ai_play_line_on_point_set2(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void campaign_metagame_time_pause_campaign_metagame_time_pause_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        campaign_metagame_time_pause(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void campaign_metagame_award_points_campaign_metagame_award_points_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        campaign_metagame_award_points(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void campaign_metagame_award_skull_campaign_metagame_award_skull_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        campaign_metagame_award_skull(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_game_skulls *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void campaign_metagame_enabled_campaign_metagame_enabled_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = campaign_metagame_enabled();
    hs_return(thread_index, return_value);
}

void campaign_survival_enabled_game_is_survival_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_is_survival();
    hs_return(thread_index, return_value);
}

void thespian_performance_test_performance_scripting_test_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_test_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_folder_activate_performance_scripting_folder_activate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_folder_activate(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_folder_deactivate_performance_scripting_folder_deactivate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_folder_deactivate(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_performance_activate_performance_scripting_activate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_activate(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_performance_setup_and_begin_performance_scripting_setup_and_begin_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = performance_scripting_setup_and_begin(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void performance_new_performance_scripting_new_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = performance_scripting_new(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void cast_squad_in_performance_performance_scripting_cast_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_cast(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void performance_begin_performance_scripting_begin_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_begin(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_performance_kill_by_name_performance_scripting_kill_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_kill_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_performance_kill_by_ai_performance_scripting_kill_by_ai_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_kill_by_ai(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void thespian_fake_task_transition_performance_scripting_fake_task_transition_event_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_fake_task_transition_event(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void performance_play_line_by_id_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_play_line_by_id(thread_index, *reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void performance_play_line_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        performance_scripting_play_line_by_name(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void performance_get_actor_by_index_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        long return_value = 0;
        *reinterpret_cast<long *>(&return_value) = performance_scripting_get_actor_by_participant_index(thread_index, *reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void performance_get_actor_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        long return_value = 0;
        *reinterpret_cast<long *>(&return_value) = performance_scripting_get_actor_by_role_name(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void performance_get_actor_count_thread_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    *reinterpret_cast<short *>(&return_value) = performance_scripting_get_participant_count(thread_index);
    hs_return(thread_index, return_value);
}

void performance_get_role_count_thread_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    *reinterpret_cast<short *>(&return_value) = performance_scripting_get_role_count(thread_index);
    hs_return(thread_index, return_value);
}

void performance_get_line_count_thread_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    *reinterpret_cast<short *>(&return_value) = performance_scripting_get_line_count(thread_index);
    hs_return(thread_index, return_value);
}

void performance_get_last_played_line_index_thread_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    *reinterpret_cast<short *>(&return_value) = performance_scripting_get_last_played_line_index(thread_index);
    hs_return(thread_index, return_value);
}

void thespian_performance_is_blocked_thread_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    *reinterpret_cast<bool *>(&return_value) = performance_scripting_get_is_blocked(thread_index);
    hs_return(thread_index, return_value);
}

void actor_from_performance_performance_scripting_get_actor_by_role_name_from_performance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = performance_scripting_get_actor_by_role_name_from_performance(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void ai_player_add_fireteam_squad_fire_team_scripting_add_player_squad_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        fire_team_scripting_add_player_squad(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_player_remove_fireteam_squad_fire_team_scripting_remove_player_squad_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        fire_team_scripting_remove_player_squad(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_player_set_fireteam_max_fire_team_scripting_set_max_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        fire_team_scripting_set_max(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_player_set_fireteam_no_max_fire_team_scripting_set_no_max_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        fire_team_scripting_set_no_max(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_player_set_fireteam_max_squad_absorb_distance_fire_team_scripting_set_max_squad_absorb_distance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        fire_team_scripting_set_max_squad_absorb_distance(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_fireteam_absorber_ai_scripting_set_fireteam_absorber_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_fireteam_absorber(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_fireteam_fallback_squad_fire_team_scripting_set_fallback_squad_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        fire_team_scripting_set_fallback_squad(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_is_in_fireteam_fire_team_scripting_is_ai_in_fireteam_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = fire_team_scripting_is_ai_in_fireteam(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cs_run_command_script_ai_attach_cs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_attach_cs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cs_queue_command_script_ai_queue_cs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_queue_cs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cs_stack_command_script_ai_stack_cs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_stack_cs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void vs_cast_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void vs_cast_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, return_value);
    }
}

void vs_cast_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]));
        hs_return(thread_index, return_value);
    }
}

void vs_cast_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]), *reinterpret_cast<long *>(&actual_parameters[6]));
        hs_return(thread_index, return_value);
    }
}

void vs_cast_5_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]), *reinterpret_cast<long *>(&actual_parameters[6]), *reinterpret_cast<long *>(&actual_parameters[7]));
        hs_return(thread_index, return_value);
    }
}

void vs_cast_6_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]), *reinterpret_cast<long *>(&actual_parameters[6]), *reinterpret_cast<long *>(&actual_parameters[7]), *reinterpret_cast<long *>(&actual_parameters[8]));
        hs_return(thread_index, return_value);
    }
}

void vs_cast_7_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = ai_cast(thread_index, *reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]), *reinterpret_cast<long *>(&actual_parameters[6]), *reinterpret_cast<long *>(&actual_parameters[7]), *reinterpret_cast<long *>(&actual_parameters[8]), *reinterpret_cast<long *>(&actual_parameters[9]));
        hs_return(thread_index, return_value);
    }
}

void vs_role_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        long return_value = 0;
        *reinterpret_cast<long *>(&return_value) = cs_role(thread_index, *reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cs_abort_on_alert_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cs_abort_on_alert(thread_index, *reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cs_abort_on_damage_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cs_abort_on_damage(thread_index, *reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cs_abort_on_combat_status_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cs_abort_on_combat_status(thread_index, *reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cs_abort_on_vehicle_exit_thread_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cs_abort_on_vehicle_exit(thread_index, *reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cs_cs_abort_on_alert2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_abort_on_alert2(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_abort_on_damage2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_abort_on_damage2(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_abort_on_combat_status2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_abort_on_combat_status2(actor_index, cs_index, *reinterpret_cast<short *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_abort_on_vehicle_exit2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_abort_on_vehicle_exit2(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_command_script_running_cs_command_script_running_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = cs_command_script_running(*reinterpret_cast<long *>(&actual_parameters[0]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[1])));
        hs_return(thread_index, return_value);
    }
}

void cs_command_script_attached_cs_command_script_attached_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = cs_command_script_attached(*reinterpret_cast<long *>(&actual_parameters[0]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[1])));
        hs_return(thread_index, return_value);
    }
}

void cs_number_queued_cs_number_queued_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = cs_number_queued(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cs_cs_moving_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    long * actual_parameters = NULL;
    if (0)
    {
        actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    }
    {
        hs_thread_command_script_view * thread = reinterpret_cast<hs_thread_command_script_view *>(hs_thread_get(thread_index));
        long ai_index = NONE;
        long param_index = 0;
        bool blocking = false;
        if (thread->type == _hs_thread_type_runtime_internal_evaluate)
        {
            ai_index = thread->ai_index;
            blocking = true;
        }
        else if (actual_parameters != NULL)
        {
            ai_index = actual_parameters[0];
            blocking = *reinterpret_cast<bool *>(&actual_parameters[1]);
            param_index = 2;
        }
        else { generate_event(_event_error, "hs: You are attempting to call a cs function outside of a command script, but not specifying parameters that could not be implied"); }
        ai_index_actor_iterator iterator;
        ai_index_actor_iterator_new(ai_index, &iterator);
        while (ai_index_actor_iterator_next(&iterator))
        {
            long actor_index = iterator.actor_index;
            long cs_index = cs_index_from_thread(actor_index, thread_index, true);
            if (cs_index != NONE)
            {
                *reinterpret_cast<bool *>(&return_value) = cs_moving(actor_index, cs_index);
            }
        }
        hs_return(thread_index, return_value);
    }
}

void cs_cs_fly_to_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_fly_to(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_fly_to2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_fly_to2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_fly_to_and_face_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_fly_to_and_face(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_fly_to_and_face2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_fly_to_and_face2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<float *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_fly_by_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_fly_by(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_fly_by2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_fly_by2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_by_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_by(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_by2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_by2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<float *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to_and_face_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to_and_face(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to_and_posture_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to_and_posture(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_flying_attach_to_spline_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_flying_attach_to_spline(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to_nearest_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to_nearest(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_move_in_direction_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_move_in_direction(actor_index, cs_index, true, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]), *reinterpret_cast<float *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_move_towards_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_move_towards(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_move_towards2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_move_towards2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_move_towards_point_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_move_towards_point(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_swarm_to_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_swarm_to(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_swarm_from_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_swarm_from(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_pause_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_pause(actor_index, cs_index, true, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_grenade_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_grenade(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<short *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_use_equipment_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_use_equipment(actor_index, cs_index, true, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_jump_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_jump(actor_index, cs_index, true, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_jump_to_point_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_jump_to_point(actor_index, cs_index, true, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_vocalize_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_vocalize(actor_index, cs_index, true, *reinterpret_cast<short *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_play_sound_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_play_sound(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_play_sound2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_play_sound2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_play_sound3_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_play_sound3(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]), *reinterpret_cast<float *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_action_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_action(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<short *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_action_at_object_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_action_at_object(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<short *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_action_at_player_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_action_at_player(actor_index, cs_index, true, *reinterpret_cast<short *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_start_custom_animation_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_start_custom_animation(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_start_custom_animation2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_start_custom_animation2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 2]), *reinterpret_cast<long *>(&actual_parameters[param_index + 3]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_start_custom_animation_death_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_start_custom_animation_death(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_start_custom_animation_death2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_start_custom_animation_death2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 2]), *reinterpret_cast<long *>(&actual_parameters[param_index + 3]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_start_looping_custom_animation_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_start_looping_custom_animation(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 2]));
    HS_CS_END(thread_index)
}

void cs_cs_start_looping_custom_animation2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_start_looping_custom_animation2(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 2]), *reinterpret_cast<long *>(&actual_parameters[param_index + 3]));
    HS_CS_END(thread_index)
}

void cs_cs_play_line_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_play_line(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_die_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_die(actor_index, cs_index, true, *reinterpret_cast<short *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_deploy_turret_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_deploy_turret(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_approach_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_approach(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]), *reinterpret_cast<float *>(&actual_parameters[param_index + 2]), *reinterpret_cast<float *>(&actual_parameters[param_index + 3]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_approach_player_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_approach_player(actor_index, cs_index, true, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]), *reinterpret_cast<float *>(&actual_parameters[param_index + 2]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to_vehicle_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to_vehicle(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_go_to_vehicle2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_go_to_vehicle2(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_set_style_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_set_style(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_force_combat_status_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_force_combat_status(actor_index, cs_index, *reinterpret_cast<short *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_enable_targeting_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_enable_targeting(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_enable_looking_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_enable_looking(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_enable_moving_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_enable_moving(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_enable_dialogue_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_enable_dialogue(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_suppress_activity_termination_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_suppress_activity_termination(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_suppress_dialogue_global_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_suppress_dialogue_global(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_look_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_look(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_look_player_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_look_player(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_look_object_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_look_object(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_aim_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_aim(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_aim_player_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_aim_player(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_aim_object_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_aim_object(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_face_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_face(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_face_player_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_face_player(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_face_object_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_face_object(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_shoot_at_target_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_shoot_at_target(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_shoot_at_target2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_shoot_at_target2(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_shoot_at_point_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_shoot_at_point(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_shoot_secondary_trigger_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_shoot_secondary_trigger(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_lower_weapon_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_lower_weapon(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_vehicle_speed_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_vehicle_speed(actor_index, cs_index, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_vehicle_speed_instantaneous_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_vehicle_speed_instantaneous(actor_index, cs_index, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_boost_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_boost(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_turn_sharpness_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_turn_sharpness(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_enable_pathfinding_failsafe_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_enable_pathfinding_failsafe(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_set_pathfinding_radius_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_set_pathfinding_radius(actor_index, cs_index, *reinterpret_cast<float *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_ignore_obstacles_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_ignore_obstacles(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_approach_stop_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_ZERO(function_index, thread_index, initialize)
                cs_approach_stop(actor_index, cs_index);
    HS_CS_END(thread_index)
}

void cs_cs_push_stance_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_push_stance(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_crouch_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_crouch(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_crouch2_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_crouch2(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]), *reinterpret_cast<float *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_walk_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_walk(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_posture_set_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_posture_set(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<bool *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_posture_exit_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_ZERO(function_index, thread_index, initialize)
                cs_posture_exit(actor_index, cs_index);
    HS_CS_END(thread_index)
}

void cs_cs_stow_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_stow(actor_index, cs_index, *reinterpret_cast<bool *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_teleport_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_teleport(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]), *reinterpret_cast<long *>(&actual_parameters[param_index + 1]));
    HS_CS_END(thread_index)
}

void cs_cs_stop_custom_animation_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_ZERO(function_index, thread_index, initialize)
                cs_stop_custom_animation(actor_index, cs_index);
    HS_CS_END(thread_index)
}

void cs_cs_stop_sound_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN(function_index, thread_index, initialize)
                cs_stop_sound(actor_index, cs_index, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END(thread_index)
}

void cs_cs_player_melee_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_player_melee(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_melee_direction_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_melee_direction(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void cs_cs_smash_direction_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_CS_BEGIN_BLOCKING(function_index, thread_index, initialize)
                cs_smash_direction(actor_index, cs_index, true, *reinterpret_cast<long *>(&actual_parameters[param_index + 0]));
    HS_CS_END_BLOCKING(thread_index)
}

void camera_control_director_script_camera_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_script_camera(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void camera_set_scripted_camera_set_absolute_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_absolute(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void camera_set_relative_scripted_camera_set_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void camera_set_animation_scripted_camera_set_animation_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void camera_set_animation_relative_scripted_camera_set_animation_relative_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_animation_relative(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void camera_set_animation_with_speed_scripted_camera_set_animation_with_speed_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_animation_with_speed(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void camera_set_animation_relative_with_speed_scripted_camera_set_animation_relative_with_speed_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_animation_relative_with_speed(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void camera_set_animation_relative_with_speed_loop_scripted_camera_set_animation_relative_with_speed_loop_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_animation_relative_with_speed_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<bool *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void camera_set_animation_relative_with_speed_loop_offset_scripted_camera_set_animation_relative_with_speed_loop_offset_7_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_animation_relative_with_speed_loop_offset(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<bool *>(&actual_parameters[5]), *reinterpret_cast<float *>(&actual_parameters[6]));
        hs_return(thread_index, 0);
    }
}

void camera_predict_resources_at_frame_scripted_camera_predict_resources_at_frame_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_predict_resources_at_frame(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void camera_predict_resources_at_point_scripted_camera_predict_resources_at_point_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_predict_resources_at_point(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void camera_set_first_person_scripted_camera_set_first_person_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_first_person(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void camera_set_cinematic_scripted_camera_set_cinematic_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scripted_camera_set_cinematic();
    hs_return(thread_index, 0);
}

void camera_set_cinematic_scene_scripted_camera_set_cinematic_scene_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_cinematic_scene(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void camera_place_relative_scripted_camera_set_placement_relative_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void camera_place_worldspace_scripted_camera_set_placement_absolute_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void camera_time_scripted_camera_time_in_hs_ticks_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = scripted_camera_time_in_hs_ticks();
    hs_return(thread_index, return_value);
}

void camera_set_field_of_view_scripted_camera_set_field_of_view_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_field_of_view(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_camera_set_easing_in_cinematic_camera_set_easing_in_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_camera_set_easing_in(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<float *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void cinematic_camera_set_easing_out_cinematic_camera_set_easing_out_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_camera_set_easing_out(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_print_cinematic_print_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_print(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void camera_set_pan_scripted_camera_set_pan_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_set_pan(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void camera_pan_scripted_camera_pan_7_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_camera_pan(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<short *>(&actual_parameters[5]), *reinterpret_cast<float *>(&actual_parameters[6]));
        hs_return(thread_index, 0);
    }
}

void debug_camera_save_director_save_camera_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    director_save_camera();
    hs_return(thread_index, 0);
}

void debug_camera_load_director_load_camera_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    director_load_camera();
    hs_return(thread_index, 0);
}

void debug_camera_save_name_director_save_camera_named_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_save_camera_named(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_camera_load_name_director_load_camera_named_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_load_camera_named(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_camera_save_simple_name_director_save_camera_simple_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_save_camera_simple_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_camera_load_simple_name_director_load_camera_simple_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_load_camera_simple_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_camera_load_text_director_load_camera_text_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_load_camera_text(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void director_debug_camera_director_debug_camera_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_debug_camera(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void director_print_camera_transform_director_print_camera_transform_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_print_camera_transform(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void director_print_deterministic_camera_transform_director_print_deterministic_camera_transform_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        director_print_deterministic_camera_transform(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_difficulty_get_game_difficulty_level_get_ignore_easy_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<enum e_campaign_difficulty_level *>(&return_value) = game_difficulty_level_get_ignore_easy();
    hs_return(thread_index, return_value);
}

void game_difficulty_get_real_game_difficulty_level_get_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<enum e_campaign_difficulty_level *>(&return_value) = game_difficulty_level_get();
    hs_return(thread_index, return_value);
}

void game_insertion_point_get_game_insertion_point_get_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = game_insertion_point_get();
    hs_return(thread_index, return_value);
}

void pvs_set_object_game_pvs_scripted_set_object_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_pvs_scripted_set_object(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void pvs_set_camera_game_pvs_scripted_set_camera_point_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_pvs_scripted_set_camera_point(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void pvs_clear_game_pvs_scripted_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_pvs_scripted_clear();
    hs_return(thread_index, 0);
}

void pvs_reset_game_pvs_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_pvs_reset();
    hs_return(thread_index, 0);
}

void players_unzoom_all_player_control_unzoom_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_control_unzoom_all();
    hs_return(thread_index, 0);
}

void player_enable_input_player_input_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_input_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_disable_movement_player_input_mostly_inhibit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_input_mostly_inhibit(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_disable_weapon_pickup_player_weapon_pickup_inhibit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_weapon_pickup_inhibit(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_night_vision_on_player_night_vision_on_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_night_vision_on();
    hs_return(thread_index, return_value);
}

void unit_night_vision_on_unit_night_vision_on_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = unit_night_vision_on(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void player_active_camouflage_on_player_active_camouflage_on_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_active_camouflage_on();
    hs_return(thread_index, return_value);
}

void player_camera_control_scripted_player_control_set_camera_control_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = scripted_player_control_set_camera_control(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void player_action_test_reset_player_control_action_test_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_control_action_test_reset();
    hs_return(thread_index, 0);
}

void player_action_test_primary_trigger_player_control_action_test_primary_trigger_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_primary_trigger();
    hs_return(thread_index, return_value);
}

void player_action_test_grenade_trigger_player_control_action_test_grenade_trigger_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_grenade_trigger();
    hs_return(thread_index, return_value);
}

void player_action_test_vision_trigger_player_control_action_test_vision_trigger_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_vision_trigger();
    hs_return(thread_index, return_value);
}

void player_action_test_rotate_weapons_player_control_action_test_rotate_weapons_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_rotate_weapons();
    hs_return(thread_index, return_value);
}

void player_action_test_rotate_grenades_player_control_action_test_rotate_grenades_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_rotate_grenades();
    hs_return(thread_index, return_value);
}

void player_action_test_jump_player_control_action_test_jump_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_jump();
    hs_return(thread_index, return_value);
}

void player_action_test_equipment_player_control_action_test_equipment_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_equipment();
    hs_return(thread_index, return_value);
}

void player_action_test_context_primary_player_control_action_test_context_primary_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_context_primary();
    hs_return(thread_index, return_value);
}

void player_action_test_vehicle_trick_primary_player_control_action_test_vehicle_trick_primary_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_vehicle_trick_primary();
    hs_return(thread_index, return_value);
}

void player_action_test_vehicle_trick_secondary_player_control_action_test_vehicle_trick_secondary_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_vehicle_trick_secondary();
    hs_return(thread_index, return_value);
}

void player_action_test_melee_player_control_action_test_melee_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_melee();
    hs_return(thread_index, return_value);
}

void player_action_test_action_player_control_action_test_action_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_action();
    hs_return(thread_index, return_value);
}

void player_action_test_accept_player_control_action_test_accept_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_accept();
    hs_return(thread_index, return_value);
}

void player_action_test_cancel_player_control_action_test_cancel_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_cancel();
    hs_return(thread_index, return_value);
}

void player_action_test_look_relative_up_player_control_action_test_look_relative_up_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_up();
    hs_return(thread_index, return_value);
}

void player_action_test_look_relative_down_player_control_action_test_look_relative_down_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_down();
    hs_return(thread_index, return_value);
}

void player_action_test_look_relative_left_player_control_action_test_look_relative_left_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_left();
    hs_return(thread_index, return_value);
}

void player_action_test_look_relative_right_player_control_action_test_look_relative_right_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_right();
    hs_return(thread_index, return_value);
}

void player_action_test_look_relative_all_directions_player_control_action_test_look_relative_all_directions_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_all_directions();
    hs_return(thread_index, return_value);
}

void player_action_test_move_relative_all_directions_player_control_action_test_move_relative_all_directions_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_move_relative_all_directions();
    hs_return(thread_index, return_value);
}

void player_action_test_cinematic_skip_player_control_action_test_cinematic_skip_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_cinematic_skip();
    hs_return(thread_index, return_value);
}

void player_action_test_start_player_control_action_test_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_start();
    hs_return(thread_index, return_value);
}

void player_action_test_back_player_control_action_test_back_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_back();
    hs_return(thread_index, return_value);
}

void player_action_test_dpad_up_player_control_action_test_dpad_up_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_up();
    hs_return(thread_index, return_value);
}

void player_action_test_dpad_down_player_control_action_test_dpad_down_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_down();
    hs_return(thread_index, return_value);
}

void player_action_test_dpad_left_player_control_action_test_dpad_left_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_left();
    hs_return(thread_index, return_value);
}

void player_action_test_dpad_right_player_control_action_test_dpad_right_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_right();
    hs_return(thread_index, return_value);
}

void unit_action_test_reset_player_control_action_test_reset_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_control_action_test_reset(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_action_test_primary_trigger_player_control_action_test_primary_trigger_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_primary_trigger(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_grenade_trigger_player_control_action_test_grenade_trigger_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_grenade_trigger(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_vision_trigger_player_control_action_test_vision_trigger_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_vision_trigger(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_rotate_weapons_player_control_action_test_rotate_weapons_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_rotate_weapons(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_rotate_grenades_player_control_action_test_rotate_grenades_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_rotate_grenades(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_jump_player_control_action_test_jump_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_jump(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_equipment_player_control_action_test_equipment_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_equipment(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_context_primary_player_control_action_test_context_primary_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_context_primary(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_vehicle_trick_primary_player_control_action_test_vehicle_trick_primary_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_vehicle_trick_primary(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_vehicle_trick_secondary_player_control_action_test_vehicle_trick_secondary_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_vehicle_trick_secondary(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_melee_player_control_action_test_melee_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_melee(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_action_player_control_action_test_action_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_action(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_accept_player_control_action_test_accept_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_accept(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_cancel_player_control_action_test_cancel_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_cancel(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_look_relative_up_player_control_action_test_look_relative_up_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_up(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_look_relative_down_player_control_action_test_look_relative_down_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_down(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_look_relative_left_player_control_action_test_look_relative_left_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_left(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_look_relative_right_player_control_action_test_look_relative_right_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_right(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_look_relative_all_directions_player_control_action_test_look_relative_all_directions_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_look_relative_all_directions(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_move_relative_all_directions_player_control_action_test_move_relative_all_directions_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_move_relative_all_directions(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_cinematic_skip_player_control_action_test_cinematic_skip_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_cinematic_skip(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_start_player_control_action_test_start_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_start(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_back_player_control_action_test_back_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_back(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_dpad_up_player_control_action_test_dpad_up_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_up(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_dpad_down_player_control_action_test_dpad_down_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_down(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_dpad_left_player_control_action_test_dpad_left_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_left(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_action_test_dpad_right_player_control_action_test_dpad_right_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_control_action_test_dpad_right(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_confirm_message_player_control_lock_accept_button_until_pressed_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_control_lock_accept_button_until_pressed(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_confirm_cancel_message_player_control_lock_cancel_button_until_pressed_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_control_lock_cancel_button_until_pressed(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_enable_soft_ping_region_unit_enable_soft_ping_region_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_enable_soft_ping_region(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void unit_print_soft_ping_regions_unit_print_soft_ping_regions_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_print_soft_ping_regions(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player0_looking_up_player0_looking_up_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player0_looking_up();
    hs_return(thread_index, return_value);
}

void player0_looking_down_player0_looking_down_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player0_looking_down();
    hs_return(thread_index, return_value);
}

void player_set_pitch_player_set_pitch_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_set_pitch(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void player_has_female_voice_player_get_female_voice_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = player_get_female_voice(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void player_action_test_lookstick_forward_player_control_action_test_lookstick_forward_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_lookstick_forward();
    hs_return(thread_index, return_value);
}

void player_action_test_lookstick_backward_player_control_action_test_lookstick_backward_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = player_control_action_test_lookstick_backward();
    hs_return(thread_index, return_value);
}

void debug_teleport_player_test_player_teleport_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_player_teleport(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void scenario_content_status_reload_scenario_content_status_reload_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_content_status_reload();
    hs_return(thread_index, 0);
}

void scenario_content_status_force_local_scenario_content_status_force_local_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_content_status_force_local();
    hs_return(thread_index, 0);
}

void scenario_content_status_force_content_scenario_content_status_force_content_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_content_status_force_content();
    hs_return(thread_index, 0);
}

void scenario_content_status_force_clear_scenario_content_status_force_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_content_status_force_clear();
    hs_return(thread_index, 0);
}

void map_reset_main_reset_map_debug_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_reset_map_debug();
    hs_return(thread_index, 0);
}

void map_reset_random_main_reset_map_random_debug_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_reset_map_random_debug();
    hs_return(thread_index, 0);
}

void switch_zone_set_main_switch_zone_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_switch_zone_set(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void scenario_print_zone_sets_scenario_print_zone_sets_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_print_zone_sets();
    hs_return(thread_index, 0);
}

void scenario_print_current_zone_set_scenario_print_current_zone_set_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_print_current_zone_set();
    hs_return(thread_index, 0);
}

void current_zone_set_scenario_zone_set_index_get_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = scenario_zone_set_index_get();
    hs_return(thread_index, return_value);
}

void current_zone_set_fully_active_scenario_zone_set_index_get_if_fully_activated_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = scenario_zone_set_index_get_if_fully_activated();
    hs_return(thread_index, return_value);
}

void switch_map_and_zone_set_main_switch_scenario_and_zone_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_switch_scenario_and_zone_set(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void crash_main_crash_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_crash(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void version_main_print_version_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_print_version();
    hs_return(thread_index, 0);
}

void status_main_status_print_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_status_print();
    hs_return(thread_index, 0);
}

void record_movie_movie_record_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        movie_record(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void record_movie_distributed_movie_record_distributed_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        movie_record_distributed(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void screenshot_screenshot_single_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_single(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void screenshot_debug_screenshot_debug_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    screenshot_debug();
    hs_return(thread_index, 0);
}

void screenshot_big_screenshot_multiple_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_multiple(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void screenshot_big_raw_screenshot_multiple_raw_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_multiple_raw(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void screenshot_size_screenshot_size_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_size(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<char const * *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void screenshot_simple_screenshot_simple_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_simple(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void screenshot_cubemap_screenshot_cubemap_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_cubemap(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void screenshot_webmap_screenshot_single_webmap_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        screenshot_single_webmap(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cubemap_dynamic_generate_cubemap_dynamic_generate_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cubemap_dynamic_generate();
    hs_return(thread_index, 0);
}

void object_snapshot_object_snapshot_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_snapshot(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void structure_instance_snapshot_structure_instance_snapshot_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        structure_instance_snapshot(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_thumbnail_object_thumbnail_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_thumbnail(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<char const * *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void main_menu_main_menu_launch_force_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_menu_launch_force();
    hs_return(thread_index, 0);
}

void main_halt_main_halt_and_display_errors_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_halt_and_display_errors(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void map_name_main_game_launch_legacy_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_legacy(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_multiplayer_main_game_launch_set_multiplayer_engine_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_multiplayer_engine(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_campaign_main_game_launch_set_campaign_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_game_launch_set_campaign();
    hs_return(thread_index, 0);
}

void game_survival_main_game_launch_set_survival_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_game_launch_set_survival();
    hs_return(thread_index, 0);
}

void game_player_count_main_game_launch_set_player_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_player_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_set_variant_game_load_variant_and_reset_map_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_load_variant_and_reset_map(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_splitscreen_main_game_launch_set_multiplayer_splitscreen_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_multiplayer_splitscreen_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_difficulty_main_game_launch_set_difficulty_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_difficulty(*reinterpret_cast<enum e_campaign_difficulty_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_active_skulls_main_game_launch_set_active_skulls_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_active_skulls(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_coop_players_main_game_launch_set_coop_player_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_coop_player_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_initial_zone_set_main_game_launch_set_initial_zone_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_initial_zone_set(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_tick_rate_main_game_launch_set_tick_rate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_set_tick_rate(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_start_main_game_launch_legacy_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_launch_legacy(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_start_when_ready_user_interface_networking_game_start_when_ready_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    user_interface_networking_game_start_when_ready();
    hs_return(thread_index, 0);
}

void game_start_when_joined_user_interface_networking_game_start_when_joined_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_networking_game_start_when_joined(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_rate_game_time_set_rate_scale_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_time_set_rate_scale(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void texture_cache_flush_texture_cache_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    texture_cache_flush();
    hs_return(thread_index, 0);
}

void geometry_cache_flush_geometry_cache_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    geometry_cache_flush();
    hs_return(thread_index, 0);
}

void sound_cache_flush_sound_cache_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    sound_cache_flush();
    hs_return(thread_index, 0);
}

void animation_cache_flush_animation_cache_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    animation_cache_flush();
    hs_return(thread_index, 0);
}

void font_cache_flush_font_cache_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    font_cache_flush();
    hs_return(thread_index, 0);
}

void language_set_set_current_language_from_display_name_slow_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        set_current_language_from_display_name_slow(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void texture_cache_test_malloc_texture_cache_test_malloc_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    texture_cache_test_malloc();
    hs_return(thread_index, 0);
}

void debug_memory_debug_dump_memory_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_dump_memory();
    hs_return(thread_index, 0);
}

void debug_memory_by_file_debug_dump_memory_by_file_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_dump_memory_by_file();
    hs_return(thread_index, 0);
}

void debug_memory_for_file_debug_dump_memory_for_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_dump_memory_for_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_tags_tag_groups_dump_memory_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    tag_groups_dump_memory();
    hs_return(thread_index, 0);
}

void debug_single_tag_tag_group_memory_inspect_single_tag_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    tag_group_memory_inspect_single_tag();
    hs_return(thread_index, 0);
}

void tags_verify_all_tags_verify_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    tags_verify_all();
    hs_return(thread_index, 0);
}

void trace_next_frame_trace_next_frame_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        trace_next_frame(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void trace_next_frame_to_file_trace_next_frame_to_file_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        trace_next_frame_to_file(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void trace_tick_trace_tick_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        trace_tick(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void collision_log_enable_collision_log_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        collision_log_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void damage_control_get_damage_control_get_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        damage_control_get(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void damage_control_set_damage_control_set_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        damage_control_set(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_lines_ai_profile_change_render_spray_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    ai_profile_change_render_spray();
    hs_return(thread_index, 0);
}

void ai_dialogue_break_on_vocalization_ai_scripting_break_on_vocalization_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_break_on_vocalization(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void fade_in_cinematic_fade_in_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_fade_in(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[3])));
        hs_return(thread_index, 0);
    }
}

void fade_out_cinematic_fade_out_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_fade_out(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[3])));
        hs_return(thread_index, 0);
    }
}

void fade_in_for_player_game_engine_fade_in_for_player_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_fade_in_for_player(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void fade_out_for_player_game_engine_fade_out_for_player_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_fade_out_for_player(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_tag_fade_out_from_game_cinematic_fade_out_from_game_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_fade_out_from_game(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_fade_in_to_cinematic_cinematic_fade_in_to_cinematic_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_fade_in_to_cinematic(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_fade_out_from_cinematic_cinematic_fade_out_from_cinematic_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_fade_out_from_cinematic(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_fade_in_to_game_cinematic_fade_in_to_game_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_fade_in_to_game(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_transition_fade_out_from_game_cinematic_transition_fade_out_from_game_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_transition_fade_out_from_game(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_transition_fade_in_to_cinematic_cinematic_transition_fade_in_to_cinematic_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_transition_fade_in_to_cinematic(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_transition_fade_out_from_cinematic_cinematic_transition_fade_out_from_cinematic_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_transition_fade_out_from_cinematic(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_transition_fade_in_to_game_cinematic_transition_fade_in_to_game_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = static_cast<short>(cinematic_transition_fade_in_to_game(*reinterpret_cast<long *>(&actual_parameters[0])));
        hs_return(thread_index, return_value);
    }
}

void cinematic_run_script_by_name_cinematic_run_hs_script_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_run_hs_script_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_start_cinematic_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_start();
    hs_return(thread_index, 0);
}

void cinematic_stop_cinematic_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_stop();
    hs_return(thread_index, 0);
}

void cinematic_skip_start_internal_cinematic_skip_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_skip_start();
    hs_return(thread_index, 0);
}

void cinematic_skip_stop_internal_cinematic_skip_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_skip_stop();
    hs_return(thread_index, 0);
}

void cinematic_show_letterbox_cinematic_show_letterbox_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_show_letterbox(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_show_letterbox_immediate_cinematic_show_letterbox_immediate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_show_letterbox_immediate(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_set_title_cinematic_set_title_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_title(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_set_title_delayed_cinematic_set_title_delayed_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_title_delayed(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_suppress_bsp_object_creation_cinematic_scripting_suppress_bsp_object_creation_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_suppress_bsp_object_creation(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_subtitle_hs_subtitle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_subtitle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_set_cinematic_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_set_shot_cinematic_set_shot_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_shot(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_get_shot_cinematic_get_shot_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_get_shot();
    hs_return(thread_index, 0);
}

void cinematic_set_early_exit_cinematic_set_early_exit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_early_exit(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_get_early_exit_cinematic_get_early_exit_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = cinematic_get_early_exit();
    hs_return(thread_index, return_value);
}

void cinematic_set_active_camera_cinematic_set_active_camera_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_active_camera(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_object_create_cinematic_object_create_from_cinematic_scene_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_object_create_from_cinematic_scene(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_object_create_cinematic_anchor_cinematic_object_create_cinematic_anchor_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_object_create_cinematic_anchor(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void cinematic_object_destroy_cinematic_object_destroy_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_object_destroy(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_objects_destroy_all_cinematic_objects_destroy_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_objects_destroy_all();
    hs_return(thread_index, 0);
}

void cinematic_destroy_cinematic_destroy_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_destroy();
    hs_return(thread_index, 0);
}

void cinematic_in_progress_cinematic_in_progress_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = cinematic_in_progress();
    hs_return(thread_index, return_value);
}

void cinematic_can_be_skipped_cinematic_can_be_skipped_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = cinematic_can_be_skipped();
    hs_return(thread_index, return_value);
}

void cinematic_clips_initialize_for_shot_cinematic_clips_initialize_for_shot_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_clips_initialize_for_shot(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_clips_destroy_cinematic_clips_destroy_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_clips_destroy();
    hs_return(thread_index, 0);
}

void cinematic_lights_initialize_for_shot_cinematic_lights_initialize_for_shot_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_lights_initialize_for_shot(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_lights_destroy_cinematic_lights_destroy_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_lights_destroy();
    hs_return(thread_index, 0);
}

void cinematic_lights_destroy_shot_cinematic_lights_destroy_shot_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_lights_destroy_shot();
    hs_return(thread_index, 0);
}

void cinematic_light_object_cinematic_light_object_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_light_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cinematic_light_object_off_cinematic_light_object_off_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_light_object_off(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_lighting_rebuild_all_cinematic_lighting_rebuild_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_lighting_rebuild_all();
    hs_return(thread_index, 0);
}

void cinematic_lighting_update_dynamic_light_direction_cinematic_lighting_update_dynamic_light_direction_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_lighting_update_dynamic_light_direction(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void cinematic_lighting_update_vmf_light_cinematic_lighting_update_vmf_light_8_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_lighting_update_vmf_light(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<float *>(&actual_parameters[5]), *reinterpret_cast<float *>(&actual_parameters[6]), *reinterpret_cast<float *>(&actual_parameters[7]));
        hs_return(thread_index, 0);
    }
}

void cinematic_lighting_update_analytical_light_cinematic_lighting_update_analytical_light_7_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_lighting_update_analytical_light(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]), *reinterpret_cast<float *>(&actual_parameters[5]), *reinterpret_cast<float *>(&actual_parameters[6]));
        hs_return(thread_index, 0);
    }
}

void cinematic_lighting_update_ambient_light_cinematic_lighting_update_ambient_light_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_lighting_update_ambient_light(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void cinematic_lighting_update_scales_cinematic_lighting_update_scales_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_lighting_update_scales(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void cinematic_object_get_cinematic_scripting_get_object_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_scripting_get_object_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_unit_get_cinematic_scripting_get_unit_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_scripting_get_unit_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_weapon_get_cinematic_scripting_get_weapon_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_scripting_get_weapon_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_reset_cinematic_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_reset();
    hs_return(thread_index, 0);
}

void camera_set_briefing_camera_render_main_camera_to_texture_camera_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        camera_render_main_camera_to_texture_camera(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_tag_reference_get_cinematic_cinematic_tag_reference_get_cinematic_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_cinematic(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_reference_get_scene_cinematic_tag_reference_get_scene_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_scene(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_reference_get_effect_cinematic_tag_reference_get_effect_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_reference_get_dialogue_cinematic_tag_reference_get_dialogue_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_dialogue(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_reference_get_music_cinematic_tag_reference_get_music_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_music(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_reference_get_music_looping_cinematic_tag_reference_get_music_looping_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_music_looping(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_tag_reference_get_animation_cinematic_tag_reference_get_animation_3_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_scripting_object_coop_flags_valid_cinematic_scripting_object_coop_flags_valid_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = cinematic_scripting_object_coop_flags_valid(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void cinematic_scripting_fade_out_cinematic_scripting_fade_out_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_fade_out(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_object_cinematic_scripting_create_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_cinematic_object_cinematic_scripting_create_cinematic_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_cinematic_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_start_animation_cinematic_scripting_start_animation_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_start_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_destroy_object_cinematic_scripting_destroy_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_destroy_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_destroy_objects_cinematic_scripting_destroy_objects_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_destroy_objects(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_scene_cinematic_scripting_create_scene_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_scene(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_destroy_scene_cinematic_scripting_destroy_scene_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_destroy_scene(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_start_effect_cinematic_scripting_start_effect_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_start_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_start_music_cinematic_scripting_start_music_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_start_music(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_start_dialogue_cinematic_scripting_start_dialogue_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_start_dialogue(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_stop_music_cinematic_scripting_stop_music_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_stop_music(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_start_screen_effect_cinematic_scripting_start_screen_effect_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_start_screen_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_stop_screen_effect_cinematic_scripting_stop_screen_effect_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_stop_screen_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_and_animate_object_cinematic_scripting_create_and_animate_object_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_and_animate_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<bool *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_and_animate_cinematic_object_cinematic_scripting_create_and_animate_cinematic_object_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_and_animate_cinematic_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<bool *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_and_animate_object_no_animation_cinematic_scripting_create_and_animate_object_no_animation_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_and_animate_object_no_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_create_and_animate_cinematic_object_no_animation_cinematic_scripting_create_and_animate_cinematic_object_no_animation_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_create_and_animate_cinematic_object_no_animation(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_set_user_input_constraints_cinematic_scripting_set_user_input_constraints_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_set_user_input_constraints(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void attract_mode_start_attract_mode_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    attract_mode_start();
    hs_return(thread_index, 0);
}

void attract_mode_set_seconds_attract_mode_set_countdown_length_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        attract_mode_set_countdown_length(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_won_game_won_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_won();
    hs_return(thread_index, 0);
}

void game_lost_game_lost_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_lost(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_revert_main_revert_map_scripting_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_revert_map_scripting();
    hs_return(thread_index, 0);
}

void game_award_level_complete_achievements_game_react_to_level_completion_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_react_to_level_completion();
    hs_return(thread_index, 0);
}

void game_is_cooperative_game_is_cooperative_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_is_cooperative();
    hs_return(thread_index, return_value);
}

void game_is_playtest_game_is_playtest_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_is_playtest();
    hs_return(thread_index, return_value);
}

void game_can_use_flashlights_game_can_use_flashlights_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_can_use_flashlights_set(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_save_and_quit_main_save_and_exit_campaign_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_save_and_exit_campaign();
    hs_return(thread_index, 0);
}

void game_save_unsafe_main_save_map_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_save_map();
    hs_return(thread_index, 0);
}

void game_insertion_point_unlock_game_insertion_point_unlock_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_insertion_point_unlock(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_insertion_point_lock_game_insertion_point_lock_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_insertion_point_lock(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_insertion_point_set_game_insertion_point_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_insertion_point_set(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_games_delete_campaign_save_hs_saved_game_files_delete_saved_game_state_test_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_saved_game_files_delete_saved_game_state_test(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_games_autosave_free_up_space_autosave_queue_free_up_space_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    autosave_queue_free_up_space();
    hs_return(thread_index, 0);
}

void achievement_grant_to_player_player_grant_achievement_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_grant_achievement_by_name(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void achievement_grant_to_controller_controller_grant_achievement_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        controller_grant_achievement_by_name(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void achievement_grant_to_all_players_scripting_grant_achievement_to_all_players_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripting_grant_achievement_to_all_players_by_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void achievements_enable_game_achievements_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_achievements_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void achievements_skip_validation_checks_game_achievements_validation_disable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_achievements_validation_disable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_influencers_game_engine_debug_spawn_influencers_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_respawn_zones_game_engine_debug_respawn_zone_influencers_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_respawn_zone_influencers(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_proximity_forbid_game_engine_debug_spawn_influencers_proximity_forbid_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_proximity_forbid(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_moving_vehicle_game_engine_debug_spawn_influencers_vehicles_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_vehicles(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_weapon_influences_game_engine_debug_spawn_influencers_weapons_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_weapons(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_dangerous_projectiles_game_engine_debug_spawn_influencers_projectiles_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_projectiles(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_deployed_equipment_game_engine_debug_spawn_influencers_equipment_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_equipment(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_proximity_enemy_game_engine_debug_spawn_influencers_enemies_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_enemies(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_teammates_game_engine_debug_spawn_influencers_teammates_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_teammates(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_dead_teammates_game_engine_debug_spawn_influencers_dead_teammates_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_dead_teammates(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_random_influence_game_engine_debug_spawn_influencers_random_weight_component_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_random_weight_component(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_nominal_weight_game_engine_debug_spawn_influencers_nominal_weight_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_nominal_weight(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_natural_weight_game_engine_debug_spawn_influencers_natural_weight_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_natural_weight(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_target_game_engine_debug_spawn_influencers_set_target_player_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_set_target_player(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_spawning_use_history_game_engine_debug_spawn_influencers_use_historic_spawn_state_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_debug_spawn_influencers_use_historic_spawn_state(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_initial_spawn_point_objects_game_engine_toggle_initial_spawn_point_cycling_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_toggle_initial_spawn_point_cycling(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_respawn_point_objects_game_engine_toggle_respawn_point_cycling_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_toggle_respawn_point_cycling(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_export_variant_settings_game_engine_dump_variant_settings_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_dump_variant_settings(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_engine_event_test_general_game_engine_test_general_event_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_test_general_event(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_engine_event_test_flavor_game_engine_test_flavor_event_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_test_flavor_event(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void core_load_main_load_core_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_load_core();
    hs_return(thread_index, 0);
}

void core_load_name_main_load_core_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_load_core_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void core_save_main_save_core_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_save_core();
    hs_return(thread_index, 0);
}

void core_save_name_main_save_core_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_save_core_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void core_load_game_main_game_load_from_core_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_game_load_from_core();
    hs_return(thread_index, 0);
}

void core_load_game_name_main_game_load_from_core_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_game_load_from_core_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void core_regular_upload_to_debug_server_game_state_toggle_periodic_uploading_to_debug_server_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_state_toggle_periodic_uploading_to_debug_server(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void core_set_upload_option_game_state_set_test_options_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_state_set_test_options(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void core_force_immediate_save_on_core_load_game_state_force_immediate_save_on_core_load_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_state_force_immediate_save_on_core_load(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void force_debugger_not_present_assert_handler_force_debugger_not_present_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        assert_handler_force_debugger_not_present(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void force_debugger_always_present_assert_handler_force_debugger_always_present_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        assert_handler_force_debugger_always_present(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_safe_to_save_game_safe_to_save_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_safe_to_save();
    hs_return(thread_index, return_value);
}

void game_safe_to_speak_game_safe_to_speak_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_safe_to_speak();
    hs_return(thread_index, return_value);
}

void game_all_quiet_game_all_quiet_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_all_quiet();
    hs_return(thread_index, return_value);
}

void game_save_game_save_safe_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_save_safe();
    hs_return(thread_index, 0);
}

void game_save_cancel_game_save_cancel_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_save_cancel();
    hs_return(thread_index, 0);
}

void game_save_no_timeout_game_save_no_timeout_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_save_no_timeout();
    hs_return(thread_index, 0);
}

void game_save_immediate_game_save_immediate_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_save_immediate();
    hs_return(thread_index, 0);
}

void game_saving_game_saving_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_saving();
    hs_return(thread_index, return_value);
}

void game_reverted_game_state_reverted_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_state_reverted();
    hs_return(thread_index, return_value);
}

void survival_mode_respawn_dead_players_survival_mode_respawn_dead_players_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    survival_mode_respawn_dead_players();
    hs_return(thread_index, 0);
}

void survival_mode_lives_get_survival_mode_get_lives_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = survival_mode_get_lives(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void survival_mode_lives_set_survival_mode_set_lives_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_set_lives(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_get_mp_round_count_game_engine_get_number_of_rounds_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = game_engine_get_number_of_rounds();
    hs_return(thread_index, return_value);
}

void survival_mode_get_mp_round_current_game_engine_get_round_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = game_engine_get_round();
    hs_return(thread_index, return_value);
}

void survival_mode_set_get_survival_mode_get_set_index_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = survival_mode_get_set_index();
    hs_return(thread_index, return_value);
}

void survival_mode_round_get_survival_mode_get_round_index_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = survival_mode_get_round_index();
    hs_return(thread_index, return_value);
}

void survival_mode_waves_per_round_survival_mode_get_waves_per_round_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = survival_mode_get_waves_per_round();
    hs_return(thread_index, return_value);
}

void survival_mode_rounds_per_set_survival_mode_get_rounds_per_set_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = survival_mode_get_rounds_per_set();
    hs_return(thread_index, return_value);
}

void survival_mode_wave_get_survival_mode_get_wave_index_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = survival_mode_get_wave_index();
    hs_return(thread_index, return_value);
}

void survival_mode_set_multiplier_get_survival_mode_get_set_multiplier_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<float *>(&return_value) = survival_mode_get_set_multiplier();
    hs_return(thread_index, return_value);
}

void survival_mode_set_multiplier_set_survival_mode_set_set_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_set_set_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_bonus_multiplier_get_survival_mode_get_bonus_multiplier_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<float *>(&return_value) = survival_mode_get_bonus_multiplier();
    hs_return(thread_index, return_value);
}

void survival_mode_bonus_multiplier_set_survival_mode_set_bonus_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_set_bonus_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_get_wave_squad_survival_mode_get_wave_squad_type_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = survival_mode_get_wave_squad_type();
    hs_return(thread_index, return_value);
}

void survival_mode_current_wave_is_initial_survival_current_wave_is_initial_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = survival_current_wave_is_initial();
    hs_return(thread_index, return_value);
}

void survival_mode_current_wave_is_boss_survival_current_wave_is_boss_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = survival_current_wave_is_boss();
    hs_return(thread_index, return_value);
}

void survival_mode_current_wave_is_bonus_survival_current_wave_is_bonus_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = survival_current_wave_is_bonus();
    hs_return(thread_index, return_value);
}

void survival_mode_current_wave_is_last_in_set_survival_current_wave_is_last_in_set_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = survival_current_wave_is_last_in_set();
    hs_return(thread_index, return_value);
}

void survival_mode_begin_new_set_survival_mode_begin_new_set_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    survival_mode_begin_new_set();
    hs_return(thread_index, 0);
}

void survival_mode_begin_new_wave_survival_mode_begin_new_wave_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    survival_mode_begin_new_wave();
    hs_return(thread_index, 0);
}

void survival_mode_end_set_survival_mode_end_set_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    survival_mode_end_set();
    hs_return(thread_index, 0);
}

void survival_mode_end_wave_survival_mode_end_wave_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    survival_mode_end_wave();
    hs_return(thread_index, 0);
}

void survival_mode_award_hero_medal_survival_mode_award_hero_medal_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    survival_mode_award_hero_medal();
    hs_return(thread_index, 0);
}

void survival_mode_incident_new_survival_mode_incident_new_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_incident_new(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_bonus_round_show_timer_chud_scripting_bonus_round_show_timer_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_bonus_round_show_timer(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_bonus_round_start_timer_chud_scripting_bonus_round_start_timer_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_bonus_round_start_timer(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_bonus_round_set_timer_chud_scripting_bonus_round_set_timer_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_bonus_round_set_timer(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_get_time_limit_hs_survival_get_time_limit_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_time_limit());
    hs_return(thread_index, return_value);
}

void survival_mode_get_set_count_hs_survival_get_set_count_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_set_count());
    hs_return(thread_index, return_value);
}

void survival_mode_get_bonus_lives_awarded_hs_survival_get_bonus_lives_awarded_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_bonus_lives_awarded());
    hs_return(thread_index, return_value);
}

void survival_mode_get_bonus_target_hs_survival_get_bonus_target_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_bonus_target());
    hs_return(thread_index, return_value);
}

void survival_mode_get_shared_team_life_count_hs_survival_get_shared_team_life_count_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_shared_team_life_count());
    hs_return(thread_index, return_value);
}

void survival_mode_get_elite_life_count_hs_survival_get_elite_life_count_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_elite_life_count());
    hs_return(thread_index, return_value);
}

void survival_mode_max_lives_hs_survival_get_max_lives_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_max_lives());
    hs_return(thread_index, return_value);
}

void survival_mode_generator_count_hs_survival_get_generator_count_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_generator_count());
    hs_return(thread_index, return_value);
}

void survival_mode_bonus_lives_elite_death_hs_survival_get_bonus_lives_on_elite_player_death_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = static_cast<long>(hs_survival_get_bonus_lives_on_elite_player_death());
    hs_return(thread_index, return_value);
}

void survival_mode_scenario_extras_enable_hs_survival_get_enable_scenario_hazards_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = hs_survival_get_enable_scenario_hazards();
    hs_return(thread_index, return_value);
}

void survival_mode_weapon_drops_enable_hs_survival_get_enable_weapon_drops_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = hs_survival_get_enable_weapon_drops();
    hs_return(thread_index, return_value);
}

void survival_mode_ammo_crates_enable_hs_survival_get_enable_ammo_crates_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = hs_survival_get_enable_ammo_crates();
    hs_return(thread_index, return_value);
}

void survival_mode_generator_defend_all_hs_survival_get_generator_defend_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = hs_survival_get_generator_defend_all();
    hs_return(thread_index, return_value);
}

void survival_mode_generator_random_spawn_hs_survival_get_generator_random_spawn_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = hs_survival_get_generator_random_spawn();
    hs_return(thread_index, return_value);
}

void survival_mode_current_wave_uses_dropship_survival_mode_current_wave_uses_dropship_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = survival_mode_current_wave_uses_dropship();
    hs_return(thread_index, return_value);
}

void survival_mode_get_current_wave_time_limit_survival_mode_get_current_wave_time_limit_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<short *>(&return_value) = survival_mode_get_current_wave_time_limit();
    hs_return(thread_index, return_value);
}

void survival_mode_get_respawn_time_seconds_hs_survival_get_respawn_time_seconds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_survival_get_respawn_time_seconds(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void survival_mode_team_respawns_on_wave_hs_survival_get_team_respawns_on_wave_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_survival_get_team_respawns_on_wave(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void survival_mode_sudden_death_survival_mode_sudden_death_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_sudden_death(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void survival_increment_human_score_survival_mode_increment_human_score_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_increment_human_score(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void survival_increment_elite_score_survival_mode_increment_elite_score_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_increment_elite_score(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_set_spartan_license_plate_survival_mode_set_spartan_license_plate_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_set_spartan_license_plate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_set_elite_license_plate_survival_mode_set_elite_license_plate_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        survival_mode_set_elite_license_plate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void survival_mode_player_count_by_team_survival_mode_player_count_by_team_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = survival_mode_player_count_by_team(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void survival_mode_players_by_team_survival_players_by_team_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = survival_players_by_team(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void sound_impulse_predict_scripted_sound_predict_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_predict(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_trigger_scripted_sound_trigger_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_trigger(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_scripted_sound_new_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_cinematic_scripted_sound_new_cutscene_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_cutscene(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_effect_scripted_sound_new_with_effect_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_with_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_with_subtitle_scripted_sound_new_with_subtitle_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_with_subtitle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_time_scripted_sound_time_legacy_do_not_use_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scripted_sound_time_legacy_do_not_use(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void sound_impulse_time_scripted_sound_time_explicit_hs_ticks_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scripted_sound_time_explicit_hs_ticks(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void sound_impulse_language_time_scripted_sound_language_time_explicit_hs_ticks_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scripted_sound_language_time_explicit_hs_ticks(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void sound_impulse_stop_scripted_sound_stop_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_stop(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_3d_scripted_sound_new_3d_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_3d(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_mark_as_outro_scripted_sound_mark_as_outro_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_mark_as_outro(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_naked_scripted_sound_new_naked_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_naked(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_preload_dialogue_sounds_scripted_sound_preload_dialogue_sounds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_preload_dialogue_sounds(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_predict_scripted_foley_predict_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_foley_predict(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_start_with_effect_scripted_looping_sound_start_with_effect_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_start_with_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_start_scripted_looping_sound_start_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_start(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_resume_scripted_looping_sound_resume_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_resume(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_stop_scripted_looping_sound_stop_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_stop(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_stop_immediately_scripted_looping_sound_stop_immediately_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_stop_immediately(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_set_scale_scripted_looping_sound_set_scale_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_set_scale(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_set_alternate_scripted_looping_sound_set_alternate_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_set_alternate(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_activate_layer_scripted_looping_sound_activate_layer_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_activate_layer(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_deactivate_layer_scripted_looping_sound_deactivate_layer_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_deactivate_layer(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_loop_spam_scripting_looping_sound_spam_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scripting_looping_sound_spam();
    hs_return(thread_index, 0);
}

void sound_class_show_channel_sound_classes_show_in_channel_debug_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        sound_classes_show_in_channel_debug(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_class_debug_sound_start_sound_classes_debug_sound_start_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        sound_classes_debug_sound_start(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void debug_sounds_enable_debug_sound_classes_enable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_sound_classes_enable(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<unsigned char *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_class_set_gain_scripting_sound_class_set_gain_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripting_sound_class_set_gain(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_class_set_gain_db_scripting_sound_class_set_gain_db_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripting_sound_class_set_gain_db(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_class_enable_ducker_scripting_sound_class_enable_ducker_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripting_sound_class_enable_ducker(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void debug_sound_environment_parameter_platform_sound_set_debug_sound_environment_parameter_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        platform_sound_set_debug_sound_environment_parameter(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_start_global_effect_scripted_game_sound_start_global_effect_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_game_sound_start_global_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void sound_start_timed_global_effect_scripted_game_sound_start_timed_global_effect_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_game_sound_start_timed_global_effect(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_stop_global_effect_scripted_game_sound_stop_global_effect_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_game_sound_stop_global_effect(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_enable_acoustic_palette_game_sound_enable_acoustic_palette_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_sound_enable_acoustic_palette(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_disable_acoustic_palette_game_sound_disable_acoustic_palette_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_sound_disable_acoustic_palette(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void vehicle_force_alternate_state_vehicle_scripting_set_alternate_state_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        vehicle_scripting_set_alternate_state(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void vehicle_auto_turret_vehicle_set_auto_turret_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        vehicle_set_auto_turret(*reinterpret_cast<long *>(&actual_parameters[0]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[1])), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void vehicle_hover_vehicle_hover_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        vehicle_hover(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void vehicle_count_bipeds_killed_vehicle_count_bipeds_killed_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = vehicle_count_bipeds_killed(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void biped_ragdoll_biped_scripting_ragdoll_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        biped_scripting_ragdoll(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void water_float_reset_water_physics_object_float_reset_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        water_physics_object_float_reset(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_show_training_text_player_training_show_scripted_training_text_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_training_show_scripted_training_text(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_set_training_text_player_training_set_scripted_training_text_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_training_set_scripted_training_text(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hud_enable_training_player_training_enable_scripted_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_training_enable_scripted(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_training_activate_night_vision_player_training_activate_night_vision_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_training_activate_night_vision();
    hs_return(thread_index, 0);
}

void player_training_activate_crouch_player_training_activate_crouch_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_training_activate_crouch();
    hs_return(thread_index, 0);
}

void player_training_activate_stealth_player_training_activate_stealth_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_training_activate_stealth();
    hs_return(thread_index, 0);
}

void player_training_activate_equipment_player_training_activate_equipment_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_training_activate_equipment();
    hs_return(thread_index, 0);
}

void player_training_activate_jump_player_training_activate_jump_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_training_activate_jump();
    hs_return(thread_index, 0);
}

void player_training_reset_player_training_reset_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_training_reset(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_texture_cam_chud_texture_cam_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_texture_cam_set(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_chud_scripting_show_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_weapon_stats_chud_scripting_show_weapon_stats_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_weapon_stats(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_crosshair_chud_scripting_show_crosshair_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_crosshair(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_shield_chud_scripting_show_shield_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_shield(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_grenades_chud_scripting_show_grenades_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_grenades(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_messages_chud_scripting_show_messages_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_messages(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_motion_sensor_chud_scripting_show_motion_sensor_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_motion_sensor(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_cinematics_chud_scripting_show_cinematics_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_cinematics(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_weapon_stats_for_player_chud_scripting_class_fade_weapon_stats_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_weapon_stats(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_crosshair_for_player_chud_scripting_class_fade_crosshair_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_crosshair(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_shield_for_player_chud_scripting_class_fade_shield_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_shield(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_grenades_for_player_chud_scripting_class_fade_grenades_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_grenades(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_messages_for_player_chud_scripting_class_fade_messages_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_messages(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_motion_sensor_for_player_chud_scripting_class_fade_motion_sensor_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_motion_sensor(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_chapter_title_for_player_chud_scripting_class_fade_chapter_title_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_chapter_title(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_fade_cinematics_for_player_chud_scripting_class_fade_cinematics_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_class_fade_cinematics(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_cinematic_fade_chud_scripting_set_fade_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_set_fade(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_chud_scripting_track_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_with_priority_chud_scripting_track_object_with_priority_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_object_with_priority(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_with_priority_chud_scripting_track_object_with_priority_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_object_with_priority(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_track_flag_chud_scripting_track_cutscene_flag_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_cutscene_flag(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_track_flag_with_priority_chud_scripting_track_cutscene_flag_with_priority_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_cutscene_flag_with_priority(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_track_flag_with_priority_chud_scripting_track_cutscene_flag_with_priority_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_cutscene_flag_with_priority(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_for_player_chud_scripting_track_object_for_player_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_object_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_for_player_with_priority_chud_scripting_track_object_for_player_with_priority_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_object_for_player_with_priority(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_for_player_with_priority_chud_scripting_track_object_for_player_with_priority_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_object_for_player_with_priority(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void chud_track_flag_for_player_chud_scripting_track_cutscene_flag_for_player_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_cutscene_flag_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_track_flag_for_player_with_priority_chud_scripting_track_cutscene_flag_for_player_with_priority_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_cutscene_flag_for_player_with_priority(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_track_flag_for_player_with_priority_chud_scripting_track_cutscene_flag_for_player_with_priority_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_track_cutscene_flag_for_player_with_priority(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void chud_track_object_set_vertical_offset_chud_scripting_object_set_vertical_offset_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_object_set_vertical_offset(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_track_cutscene_flag_set_vertical_offset_chud_scripting_cutscene_flag_set_vertical_offset_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_cutscene_flag_set_vertical_offset(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_post_message_HACK_chud_scripting_post_message_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_post_message(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_post_message_chud_scripting_post_message_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_post_message(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_post_medal_chud_messaging_post_medal_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_messaging_post_medal(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_set_static_hs_variable_chud_scripting_set_static_hs_variable_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_set_static_hs_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_set_countdown_hs_variable_chud_scripting_set_countdown_hs_variable_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_set_countdown_hs_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_set_countup_hs_variable_chud_scripting_set_countup_hs_variable_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_set_countup_hs_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void chud_clear_hs_variable_chud_scripting_clear_hs_variable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_clear_hs_variable(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_get_hs_variable_chud_scripting_get_hs_variable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_get_hs_variable(static_cast<long>(*reinterpret_cast<float *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void chud_show_arbiter_ai_navpoint_chud_show_arbiter_ai_navpoint_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_show_arbiter_ai_navpoint(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_screen_objective_chud_scripting_show_screen_objective_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_screen_objective(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_screen_chapter_title_chud_scripting_show_screen_chapter_title_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_screen_chapter_title(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_screen_training_chud_scripting_show_screen_training_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        chud_scripting_show_screen_training(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cls_terminal_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    terminal_clear();
    hs_return(thread_index, 0);
}

void events_spam_suppression_enable_events_spam_suppression_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_spam_suppression_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void error_geometry_show_error_report_show_substring_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        error_report_show_substring(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void error_geometry_hide_error_report_hide_substring_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        error_report_hide_substring(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void error_geometry_show_all_error_report_show_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    error_report_show_all();
    hs_return(thread_index, 0);
}

void error_geometry_hide_all_error_report_hide_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    error_report_hide_all();
    hs_return(thread_index, 0);
}

void error_geometry_list_error_report_list_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    error_report_list();
    hs_return(thread_index, 0);
}

void player_effect_set_max_translation_scripted_player_effect_set_translation_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_set_translation(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void player_effect_set_max_rotation_scripted_player_effect_set_rotation_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_set_rotation(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void player_effect_set_max_rumble_scripted_player_effect_set_rumble_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_set_rumble(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void player_effect_start_scripted_player_effect_start_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_start(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void player_effect_stop_scripted_player_effect_stop_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_stop(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_effect_set_max_translation_for_player_scripted_player_effect_set_translation_for_player_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_set_translation_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void player_effect_set_max_rotation_for_player_scripted_player_effect_set_rotation_for_player_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_set_rotation_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void player_effect_set_max_rumble_for_player_scripted_player_effect_set_rumble_for_player_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_set_rumble_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void player_effect_start_for_player_scripted_player_effect_start_for_player_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_start_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void player_effect_stop_for_player_scripted_player_effect_stop_for_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_player_effect_stop_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void time_code_show_scripted_time_code_show_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_time_code_show(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void time_code_start_scripted_time_code_start_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_time_code_start(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void time_code_reset_scripted_time_code_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scripted_time_code_reset();
    hs_return(thread_index, 0);
}

void script_screen_effect_set_value_rasterizer_script_screen_effect_set_value_2_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_screen_effect_start_rasterizer_screen_effect_start_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_screen_effect_set_crossfade_rasterizer_screen_effect_set_crossfade_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_screen_effect_set_crossfade2_rasterizer_screen_effect_set_crossfade2_2_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_screen_effect_stop_rasterizer_screen_effect_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_set_near_clip_distance_rasterizer_set_near_clip_distance_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_set_far_clip_distance_rasterizer_set_far_clip_distance_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void render_atmosphere_fog_rasterizer_game_state_set_atmosphere_fog_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_atmosphere_fog_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void motion_blur_rasterizer_game_state_set_motion_blur_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_motion_blur_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void antialias_blur_rasterizer_game_state_set_antialias_blur_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_antialias_blur_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_weather_rasterizer_game_state_set_weather_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_weather_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_patchy_fog_rasterizer_game_state_set_patchy_fog_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_patchy_fog_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_ssao_rasterizer_game_state_set_ssao_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_ssao_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_planar_fog_rasterizer_game_state_set_planar_fog_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_planar_fog_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void motion_blur_enabled_rasterizer_game_state_get_motion_blur_enabled_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = rasterizer_game_state_get_motion_blur_enabled();
    hs_return(thread_index, return_value);
}

void cinematic_set_environment_map_attenuation_rasterizer_set_cinematic_environment_map_attenuation_3_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_set_environment_map_bitmap_rasterizer_set_cinematic_environment_map_bitmap_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_reset_environment_map_bitmap_rasterizer_reset_cinematic_environment_map_bitmap_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_set_environment_map_tint_rasterizer_set_cinematic_environment_map_tint_8_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_reset_environment_map_tint_rasterizer_reset_cinematic_environment_map_tint_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_layer_rasterizer_set_cinematic_layer_3_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void player_has_skills_game_arcani_get_unlockability_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_arcani_get_unlockability();
    hs_return(thread_index, return_value);
}

void player_has_mad_secret_skills_game_arcani_unlock_stylus_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_arcani_unlock_stylus(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_invert_look_user_interface_controller_hack_invert_look_all_controllers_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    user_interface_controller_hack_invert_look_all_controllers();
    hs_return(thread_index, 0);
}

void controller_look_speed_user_interface_controller_hack_look_speed_all_controllers_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_controller_hack_look_speed_all_controllers(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_invert_look_player_invert_look_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_invert_look(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void user_interface_controller_get_last_level_played_hs_user_interface_controller_get_last_level_played_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_user_interface_controller_get_last_level_played(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void controller_set_look_inverted_debug_set_controller_look_inverted_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_look_inverted(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_vibration_enabled_debug_set_controller_vibration_enabled_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_vibration_enabled(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_flight_stick_aircraft_controls_debug_set_controller_flight_stick_aircraft_controls_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_flight_stick_aircraft_controls(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_auto_center_look_debug_set_controller_auto_center_look_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_auto_center_look(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_crouch_lock_debug_set_controller_crouch_lock_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_crouch_lock(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_southpaw_debug_set_controller_southpaw_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_southpaw(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_clench_protection_debug_set_controller_clench_protection_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_controller_clench_protection(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_button_preset_debug_set_button_preset_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_button_preset(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<enum e_button_presets *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_custom_button_debug_set_custom_button_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_custom_button(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void controller_set_joystick_preset_debug_set_joystick_preset_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_joystick_preset(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<enum e_joystick_presets *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_look_sensitivity_debug_set_look_sensitivity_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_look_sensitivity(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_unlock_single_player_levels_debug_unlock_all_single_player_levels_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_unlock_all_single_player_levels(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_lock_single_player_levels_debug_lock_all_single_player_levels_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_lock_all_single_player_levels(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_unlock_skulls_debug_unlock_all_skulls_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_unlock_all_skulls(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_lock_skulls_debug_lock_all_skulls_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_lock_all_skulls(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_unlock_models_debug_unlock_all_models_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_unlock_all_models(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_lock_models_debug_lock_all_models_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_lock_all_models(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_set_single_player_level_completed_debug_set_single_player_level_completed_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_single_player_level_completed(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]), *reinterpret_cast<enum e_campaign_difficulty_level *>(&actual_parameters[3]), *reinterpret_cast<bool *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void controller_set_primary_change_color_debug_set_primary_change_color_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_primary_change_color(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void controller_set_secondary_change_color_debug_set_secondary_change_color_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_secondary_change_color(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void controller_set_tertiary_change_color_debug_set_tertiary_change_color_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_tertiary_change_color(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void controller_set_primary_emblem_color_debug_set_primary_emblem_color_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_primary_emblem_color(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void controller_set_secondary_emblem_color_debug_set_secondary_emblem_color_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_secondary_emblem_color(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void controller_set_background_emblem_color_debug_set_background_emblem_color_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_background_emblem_color(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void controller_set_player_character_type_debug_set_player_model_choice_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_player_model_choice(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<enum e_player_model_choice *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_emblem_info_debug_set_emblem_info_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_emblem_info(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void controller_set_voice_output_setting_debug_set_voice_output_setting_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_voice_output_setting(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<enum e_voice_output_setting *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_subtitle_setting_debug_set_subtitle_setting_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_subtitle_setting(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<enum e_subtitle_setting *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_nag_message_data_debug_set_nag_message_data_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_nag_message_data(static_cast<short>(*reinterpret_cast<long *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void controller_temporary_users_always_attached_set_debug_temporary_user_controllers_always_attached_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        set_debug_temporary_user_controllers_always_attached(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_set_new_user_experience_debug_set_new_user_experience_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_new_user_experience(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_initial_bonus_toast_debug_set_initial_bonus_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_initial_bonus(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_loyalty_bonus_toast_debug_set_loyalty_bonus_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_loyalty_bonus(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_generic_bonus_toast_debug_set_generic_bonus_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_generic_bonus(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_set_unsignedin_user_controller_activate_as_unsigned_in_user_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        controller_activate_as_unsigned_in_user(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void controller_display_storage_device_selection_controller_display_storage_device_selection_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        controller_display_storage_device_selection(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void font_cache_bitmap_save_font_cache_bitmap_save_to_targa_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        font_cache_bitmap_save_to_targa(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_debug_load_main_menu_user_interface_enter_game_shell_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    user_interface_enter_game_shell();
    hs_return(thread_index, 0);
}

void ui_debug_text_bounds_debug_enable_text_bounds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_enable_text_bounds(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_debug_text_font_user_interface_text_debug_display_font_index_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_text_debug_display_font_index(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_debug_show_title_safe_bounds_debug_render_title_safe_bounds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_render_title_safe_bounds(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_debug_element_bounds_set_debug_frame_element_bounds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        set_debug_frame_element_bounds(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_memory_dump_user_interface_memory_dump_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_memory_dump(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_time_scale_step_user_interface_time_step_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_time_step(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void xoverlapped_debug_render_overlapped_task_toggle_debug_rendering_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        overlapped_task_toggle_debug_rendering(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void shader_compile_target_platform_shader_compile_target_platform_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void shader_compile_shader_pipeline_shader_compile_shader_pipeline_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void shader_compile_filter_shader_type_shader_compile_filter_shader_type_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void shader_compile_filter_category_option_shader_compile_filter_category_option_2_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void gui_load_screen_window_manager_load_screen_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        window_manager_load_screen_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void gui_reset_window_manager_reset_screens_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    window_manager_reset_screens();
    hs_return(thread_index, 0);
}

void gui_start_location_manager_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    location_manager_start();
    hs_return(thread_index, 0);
}

void gui_stop_location_manager_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    location_manager_stop();
    hs_return(thread_index, 0);
}

void gui_error_post_user_interface_errors_post_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_errors_post_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void gui_error_post_toast_user_interface_errors_post_toast_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_errors_post_toast_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void gui_error_resolve_user_interface_errors_resolve_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_errors_resolve_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void gui_error_clear_user_interface_errors_clear_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_errors_clear_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void gui_dialog_show_cui_load_dialog_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_load_dialog_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void gui_debug_music_state_user_interface_music_manager_toggle_debug_render_music_state_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_music_manager_toggle_debug_render_music_state(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cc_enable_closed_caption_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        closed_caption_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cc_test_closed_caption_test_add_line_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        closed_caption_test_add_line(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_clear_user_interface_objectives_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    user_interface_objectives_clear();
    hs_return(thread_index, 0);
}

void objectives_show_up_to_user_interface_primary_objectives_show_up_to_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objectives_show_up_to(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_finish_up_to_user_interface_primary_objectives_finish_up_to_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objectives_finish_up_to(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_show_user_interface_primary_objective_show_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_show(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_finish_user_interface_primary_objective_finish_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_finish(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_unavailable_user_interface_primary_objective_make_unavailable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_make_unavailable(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_show_user_interface_secondary_objective_show_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_show(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_finish_user_interface_secondary_objective_finish_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_finish(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_unavailable_user_interface_secondary_objective_make_unavailable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_make_unavailable(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_set_string_user_interface_primary_objective_set_string_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_set_string(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_set_string_user_interface_secondary_objective_set_string_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_set_string(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void objectives_show_string_user_interface_primary_objective_show_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_show_string(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_finish_string_user_interface_primary_objective_finish_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_finish_string(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_unavailable_string_user_interface_primary_objective_make_unavailable_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_primary_objective_make_unavailable_string(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_show_string_user_interface_secondary_objective_show_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_show_string(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_finish_string_user_interface_secondary_objective_finish_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_finish_string(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void objectives_secondary_unavailable_string_user_interface_secondary_objective_make_unavailable_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        user_interface_secondary_objective_make_unavailable_string(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void input_suppress_rumble_input_feedback_suppress_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        input_feedback_suppress(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void input_disable_claw_button_combos_input_disable_claw_button_combos_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        input_disable_claw_button_combos(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void update_remote_camera_remote_camera_force_update_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    remote_camera_force_update();
    hs_return(thread_index, 0);
}

void net_build_network_config_network_build_network_configuration_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_build_network_configuration();
    hs_return(thread_index, 0);
}

void net_build_game_variant_network_build_game_variant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_build_game_variant(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_verify_game_variant_network_verify_packed_game_variant_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_verify_packed_game_variant_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_load_and_use_game_variant_network_load_and_use_packed_game_variant_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_load_and_use_packed_game_variant_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_use_hopper_directory_online_url_use_hopper_directory_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        online_url_use_hopper_directory(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_lsp_dump_services_and_servers_online_lsp_display_services_and_servers_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    online_lsp_display_services_and_servers();
    hs_return(thread_index, 0);
}

void net_lsp_force_server_online_lsp_force_server_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        online_lsp_force_server(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void net_lsp_disable_server_online_lsp_disable_server_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        online_lsp_disable_server(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_lsp_disable_service_online_lsp_disable_service_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        online_lsp_disable_service(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_dump_network_bandwidth_quality_statistics_dump_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_bandwidth_quality_statistics_dump();
    hs_return(thread_index, 0);
}

void net_quality_clear_network_bandwidth_quality_statistics_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_bandwidth_quality_statistics_clear();
    hs_return(thread_index, 0);
}

void net_quality_set_connection_badness_history_network_bandwidth_quality_set_connection_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_connection_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_squad_host_badness_history_network_bandwidth_quality_set_squad_host_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_squad_host_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_squad_client_badness_history_network_bandwidth_quality_set_squad_client_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_squad_client_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_squad_speculative_migration_badness_history_network_bandwidth_quality_set_squad_speculative_migration_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_squad_speculative_migration_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_squad_bridging_badness_history_network_bandwidth_quality_set_squad_bridging_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_squad_bridging_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_group_host_badness_history_network_bandwidth_quality_set_group_host_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_group_host_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_group_client_badness_history_network_bandwidth_quality_set_group_client_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_group_client_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_group_speculative_migration_badness_history_network_bandwidth_quality_set_group_speculative_migration_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_group_speculative_migration_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_quality_set_group_bridging_badness_history_network_bandwidth_quality_set_group_bridging_badness_history_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_bandwidth_quality_set_group_bridging_badness_history(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_join_friend_network_session_interface_join_friend_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_interface_join_friend(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_join_squad_to_friend_network_session_interface_join_squad_to_friend_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_interface_join_squad_to_friend(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_join_sessionid_network_session_interface_join_sessionid_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_interface_join_sessionid(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_join_squad_to_sessionid_network_session_interface_join_squad_to_sessionid_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_interface_join_squad_to_sessionid(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_enable_join_friend_loop_network_session_interface_enable_join_friend_loop_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_interface_enable_join_friend_loop(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_set_maximum_player_count_network_squad_session_set_maximum_player_count_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_squad_session_set_maximum_player_count(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_status_filter_network_status_filter_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_status_filter(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_ping_network_test_ping_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_test_ping();
    hs_return(thread_index, 0);
}

void net_test_channel_delete_network_test_channels_delete_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_test_channels_delete();
    hs_return(thread_index, 0);
}

void net_test_delegate_host_network_test_delegate_host_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_delegate_host(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_delegate_leader_network_test_delegate_leadership_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_delegate_leadership(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_map_name_network_test_set_map_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_set_map_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_variant_network_test_set_game_variant_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_set_game_variant(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_campaign_difficulty_network_test_set_campaign_difficulty_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_set_campaign_difficulty(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_player_color_network_test_set_player_color_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_set_player_color(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_reset_objects_network_test_reset_objects_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_test_reset_objects();
    hs_return(thread_index, 0);
}

void net_test_fatal_error_simulation_fatal_error_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_fatal_error();
    hs_return(thread_index, 0);
}

void net_set_machine_name_network_set_machine_name_ascii_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_set_machine_name_ascii(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_enabled_events_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_suppression_events_suppression_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_suppression_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_suppress_display_events_suppress_output_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_suppress_output(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_global_display_events_set_output_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_output_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_global_log_events_set_log_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_log_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_global_debugger_events_set_debug_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_debug_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_global_datamine_events_set_datamine_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_datamine_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_category_display_events_set_output_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_output_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_category_force_display_events_set_force_output_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_force_output_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_category_log_events_set_log_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_log_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_category_debugger_events_set_debug_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_debug_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_category_debugger_break_events_set_debugger_break_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_debugger_break_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_category_halt_events_set_halt_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_halt_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_category_datamine_events_set_datamine_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_datamine_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void events_list_categories_events_dump_categories_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_dump_categories(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void event_logs_snapshot_events_snapshot_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    events_snapshot();
    hs_return(thread_index, 0);
}

void events_disable_suppression_events_disable_suppression_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_disable_suppression(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void event_global_display_category_events_set_output_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_output_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void event_global_log_category_events_set_log_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_log_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void event_global_remote_log_category_events_set_datamine_level_global_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_datamine_level_global(*reinterpret_cast<enum e_event_level *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void event_display_category_events_set_output_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_output_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void event_force_display_category_events_set_force_output_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_force_output_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void event_debugger_break_category_events_set_debugger_break_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_debugger_break_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void event_halt_category_events_set_halt_level_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_set_halt_level_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<enum e_event_level *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void event_list_categories_events_dump_categories_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_dump_categories(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void events_suppress_console_display_events_suppress_output_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        events_suppress_output(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void play_bink_movie_play_bink_movie_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        play_bink_movie(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void play_bink_movie_from_tag_play_bink_movie_from_tag_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        play_bink_movie_from_tag(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void play_credits_skip_to_menu_play_credits_movie_skippable_to_main_menu_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    play_credits_movie_skippable_to_main_menu();
    hs_return(thread_index, 0);
}

void bink_time_bink_playback_time_left_hs_ticks_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = bink_playback_time_left_hs_ticks();
    hs_return(thread_index, return_value);
}

void set_global_doppler_factor_platform_sound_set_global_doppler_factor_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        platform_sound_set_global_doppler_factor(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void set_global_mixbin_headroom_platform_sound_set_global_mixbin_headroom_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        platform_sound_set_global_mixbin_headroom(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void debug_sound_environment_source_parameter_platform_sound_set_sound_environment_source_parameter_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        platform_sound_set_sound_environment_source_parameter(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void data_mine_set_mission_segment_data_mine_usability_set_mission_segment_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        data_mine_usability_set_mission_segment(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void data_mine_insert_data_mine_insert_text_and_camera_position_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        data_mine_insert_text_and_camera_position(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void data_mine_upload_data_mine_upload_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    data_mine_upload();
    hs_return(thread_index, 0);
}

void data_mine_enable_data_mine_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        data_mine_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void data_mine_flush_data_mine_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    data_mine_flush();
    hs_return(thread_index, 0);
}

void data_mine_debug_menu_setting_data_mine_usability_set_user_experience_setting_and_close_debug_menu_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        data_mine_usability_set_user_experience_setting_and_close_debug_menu(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void data_mine_open_debug_menu_data_mine_usability_open_debug_menu_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    data_mine_usability_open_debug_menu();
    hs_return(thread_index, 0);
}

void data_mine_set_display_mission_segment_data_mine_set_display_mission_segment_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        data_mine_set_display_mission_segment(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void data_mine_set_header_flag_data_mine_set_header_flag_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        data_mine_set_header_flag(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_memory_allocators_test_memory_allocators_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_memory_allocators(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void test_memory_allocators_test_memory_allocators_dump_to_file_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_memory_allocators_dump_to_file(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<short *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<char const * *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void display_video_standard_test_display_video_standard_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_display_video_standard();
    hs_return(thread_index, 0);
}

void test_xcr_monkey_enable_test_xcr_monkey_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_xcr_monkey_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void test_show_guide_status_test_show_guide_status_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_show_guide_status();
    hs_return(thread_index, 0);
}

void test_show_users_xuids_test_show_users_xuids_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_show_users_xuids();
    hs_return(thread_index, 0);
}

void test_show_are_users_friends_test_show_are_users_friends_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_show_are_users_friends(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_invite_friend_test_invite_friend_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_invite_friend(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_get_squad_session_id_test_get_squad_session_id_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_get_squad_session_id();
    hs_return(thread_index, 0);
}

void cui_get_active_screens_test_auto_cui_get_active_screens_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_get_active_screens(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_get_screen_components_test_auto_cui_get_screen_components_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_get_screen_components(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cui_get_component_properties_test_auto_cui_get_component_properties_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_get_component_properties(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cui_send_button_press_test_auto_cui_send_button_press_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_send_button_press(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<char const * *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cui_invoke_list_item_by_string_id_test_auto_cui_invoke_list_item_by_string_id_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_invoke_list_item_by_string_id(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void cui_invoke_list_item_by_long_test_auto_cui_invoke_list_item_by_long_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_invoke_list_item_by_long(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void cui_invoke_list_item_by_boolean_test_auto_cui_invoke_list_item_by_boolean_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_invoke_list_item_by_boolean(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<bool *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void cui_invoke_list_item_by_text_test_auto_cui_invoke_list_item_by_text_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_auto_cui_invoke_list_item_by_text(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<char const * *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void test_download_storage_file_test_download_storage_file_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_download_storage_file(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_game_results_save_to_file_test_game_results_save_to_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_game_results_save_to_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void test_game_results_load_from_file_test_game_results_load_from_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_game_results_load_from_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void test_game_results_make_random_test_game_results_make_random_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_game_results_make_random();
    hs_return(thread_index, 0);
}

void test_fragment_utility_drive_test_fragment_utility_drive_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_fragment_utility_drive(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void clear_webcache_network_storage_cache_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_storage_cache_clear();
    hs_return(thread_index, 0);
}

void online_files_upload_online_files_test_upload_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        online_files_test_upload(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void online_files_throttle_bandwidth_online_files_test_throttle_bandwidth_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        online_files_test_throttle_bandwidth(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void online_marketplace_refresh_online_marketplace_refresh_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    online_marketplace_refresh();
    hs_return(thread_index, 0);
}

void webstats_disable_network_webstats_disable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_webstats_disable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void webstats_test_submit_network_webstats_test_submit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_webstats_test_submit(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void webstats_test_submit_random_realistic_network_webstats_test_submit_random_realistic_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_webstats_test_submit_random_realistic();
    hs_return(thread_index, 0);
}

void webstats_throttle_bandwidth_network_webstats_set_upstream_quota_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_webstats_set_upstream_quota(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void webstats_log_uploads_network_webstats_log_uploads_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_webstats_log_uploads(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void flag_new_editor_scripted_flag_new_at_camera_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_scripted_flag_new_at_camera(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void flag_new_at_look_editor_scripted_flag_new_at_look_at_point_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_scripted_flag_new_at_look_at_point(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void flags_clear_editor_flags_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    editor_flags_clear();
    hs_return(thread_index, 0);
}

void flags_default_name_editor_set_default_flag_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_set_default_flag_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void flags_default_comment_editor_set_default_flag_description_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_set_default_flag_description(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void flags_set_filter_editor_set_flag_filter_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_set_flag_filter_string(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void bug_now_create_and_upload_bug_files_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        create_and_upload_bug_files(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void bug_now_lite_create_and_upload_bug_files_no_minidump_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        create_and_upload_bug_files_no_minidump(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void bug_now_auto_create_and_upload_bug_files_auto_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        create_and_upload_bug_files_auto_name(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void bug_now_on_next_kill_bug_now_on_next_kill_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        bug_now_on_next_kill(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_list_children_object_list_children_by_definition_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = object_list_children_by_definition(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void voice_set_outgoing_channel_count_voice_set_outgoing_channel_count_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        voice_set_outgoing_channel_count(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void voice_set_voice_repeater_peer_index_voice_set_voice_repeater_peer_index_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        voice_set_voice_repeater_peer_index(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void voice_set_mute_voice_set_mute_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        voice_set_mute(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_clear_hopper_network_test_leaderboard_clear_hopper_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_leaderboard_clear_hopper(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_clear_global_unarbitrated_network_test_leaderboard_clear_global_unarbitrated_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_leaderboard_clear_global_unarbitrated(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_refresh_network_test_leaderboard_refresh_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_test_leaderboard_refresh();
    hs_return(thread_index, 0);
}

void ai_selected_actor_jump_ai_scripting_selected_actor_jump_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_selected_actor_jump(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void dump_loaded_tags_dump_loaded_tags_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    dump_loaded_tags();
    hs_return(thread_index, 0);
}

void interpolator_start_hs_interpolator_start_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_interpolator_start(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void interpolator_stop_hs_interpolator_stop_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_interpolator_stop(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void interpolator_stop_all_hs_interpolator_stop_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_interpolator_stop_all();
    hs_return(thread_index, 0);
}

void interpolator_dump_hs_interpolator_dump_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_interpolator_dump(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void interpolator_dump_all_hs_interpolator_dump_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_interpolator_dump_all();
    hs_return(thread_index, 0);
}

void set_pc_runtime_language_scripting_set_runtime_platform_language_from_string_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void animation_cache_stats_reset_animation_cache_stats_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    animation_cache_stats_reset();
    hs_return(thread_index, 0);
}

void cinematic_clone_players_weapon_cinematic_create_and_attach_players_weapon_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_create_and_attach_players_weapon(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void cinematic_move_attached_objects_cinematic_move_attached_objects_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_move_attached_objects(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void vehicle_enable_ghost_effects_vehicle_enable_ghost_effects_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        vehicle_enable_ghost_effects(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void set_global_sound_environment_scripting_game_sound_set_global_environment_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripting_game_sound_set_global_environment(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<float *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void reset_dsp_image_platform_sound_reset_dsp_image_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void game_save_cinematic_skip_game_save_cinematic_skip_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_save_cinematic_skip();
    hs_return(thread_index, 0);
}

void cinematic_outro_start_cinematic_outro_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cinematic_outro_start();
    hs_return(thread_index, 0);
}

void cinematic_enable_ambience_details_scripting_game_sound_enable_ambience_details_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripting_game_sound_enable_ambience_details(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void rasterizer_bloom_override_rasterizer_bloom_override_enabled_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_reset_rasterizer_bloom_override_reset_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_blur_amount_rasterizer_bloom_override_blur_amount_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_threshold_rasterizer_bloom_override_threshold_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_brightness_rasterizer_bloom_override_brightness_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_box_factor_rasterizer_bloom_override_box_factor_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_max_factor_rasterizer_bloom_override_max_factor_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_silver_bullet_rasterizer_bloom_override_silver_bullet_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_only_rasterizer_bloom_override_only_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_high_res_rasterizer_bloom_override_high_res_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_brightness_alpha_rasterizer_bloom_override_brightness_alpha_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void rasterizer_bloom_override_max_factor_alpha_rasterizer_bloom_override_max_factor_alpha_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cache_block_for_one_frame_observer_block_for_one_frame_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    observer_block_for_one_frame();
    hs_return(thread_index, 0);
}

void sound_suppress_ambience_update_on_revert_scripting_game_sound_suppress_ambience_update_on_revert_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scripting_game_sound_suppress_ambience_update_on_revert();
    hs_return(thread_index, 0);
}

void render_autoexposure_enable_render_enable_autoexposure_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_enable_autoexposure(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_exposure_full_render_animate_exposure_full_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_animate_exposure_full(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void render_exposure_fade_in_render_animate_exposure_fade_in_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_animate_exposure_fade_in(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void render_exposure_fade_out_render_animate_exposure_fade_out_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_animate_exposure_fade_out(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_exposure_render_animate_exposure_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_animate_exposure(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void render_autoexposure_instant_render_autoexposure_instant_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_autoexposure_instant(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_exposure_set_environment_darken_render_exposure_set_environment_darken_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_exposure_set_environment_darken(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_depth_of_field_enable_render_enable_depth_of_field_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_enable_depth_of_field(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_depth_of_field_render_animate_depth_of_field_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_animate_depth_of_field(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void render_dof_focus_depth_render_set_depth_of_field_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_set_depth_of_field(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_dof_blur_animate_render_animate_depth_of_field_blur_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_animate_depth_of_field_blur(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void render_debug_video_mode_render_debug_video_mode_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_video_mode();
    hs_return(thread_index, 0);
}

void cinematic_lightmap_shadow_disable_hs_disable_cinematic_lightmap_shadow_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_disable_cinematic_lightmap_shadow();
    hs_return(thread_index, 0);
}

void cinematic_lightmap_shadow_enable_hs_enable_cinematic_lightmap_shadow_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_enable_cinematic_lightmap_shadow();
    hs_return(thread_index, 0);
}

void predict_animation_precache_animation_by_name_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        precache_animation_by_name(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void mp_player_count_by_team_game_engine_player_count_by_team_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = game_engine_player_count_by_team(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void mp_players_by_team_game_engine_players_by_team_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = game_engine_players_by_team(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void mp_active_player_count_by_team_game_engine_active_player_count_by_team_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = game_engine_active_player_count_by_team(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void deterministic_end_game_game_engine_finish_game_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_engine_finish_game();
    hs_return(thread_index, 0);
}

void mp_game_won_game_engine_game_won_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_game_won(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mp_respawn_override_timers_game_engine_respawn_override_timers_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_respawn_override_timers(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mp_ai_allegiance_game_engine_ai_scripting_allegiance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_ai_scripting_allegiance(*reinterpret_cast<enum e_campaign_team *>(&actual_parameters[0]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void mp_allegiance_game_engine_mp_team_allegiance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_mp_team_allegiance(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void mp_round_started_game_engine_in_round_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = game_engine_in_round();
    hs_return(thread_index, return_value);
}

void mp_round_end_with_winning_player_game_engine_end_round_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_end_round_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mp_round_end_with_winning_team_game_engine_end_round_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_engine_end_round_hs(*reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mp_round_end_game_engine_end_round_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_engine_end_round_hs();
    hs_return(thread_index, 0);
}

void mp_scripts_reset_hs_reset_scripts_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_reset_scripts();
    hs_return(thread_index, 0);
}

void tag_file_set_backend_tag_file_set_backend_by_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_file_set_backend_by_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mp_debug_goal_object_boundary_geometry_debug_multiplayer_object_boundary_geometry_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_multiplayer_object_boundary_geometry(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mp_dump_candy_monitor_state_game_engine_candy_monitor_debug_dump_state_to_disk_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_engine_candy_monitor_debug_dump_state_to_disk();
    hs_return(thread_index, 0);
}

void determinism_debug_manager_enable_logging_determinism_debug_manager_enable_logging_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_debug_manager_enable_logging(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void determinism_debug_manager_set_trace_flags_determinism_debug_manager_set_trace_flags_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_debug_manager_set_trace_flags(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void determinism_debug_manager_enable_game_state_checksum_determinism_debug_manager_enable_game_state_checksum_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_debug_manager_enable_game_state_checksum(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void determinism_debug_manager_enable_trace_determinism_debug_manager_enable_trace_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_debug_manager_enable_trace(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void determinism_debug_manager_set_consumer_sample_level_determinism_debug_manager_set_consumer_sample_level_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_debug_manager_set_consumer_sample_level(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void determinism_log_compare_log_files_determinism_log_compare_log_files_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_log_compare_log_files(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void determinism_debug_manager_enable_log_file_comparision_on_oos_determinism_debug_manager_enable_log_file_comparision_on_oos_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        determinism_debug_manager_enable_log_file_comparision_on_oos(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_film_play_saved_film_manager_play_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_play_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void saved_film_play_last_saved_film_manager_play_last_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    saved_film_manager_play_last_hs();
    hs_return(thread_index, 0);
}

void saved_film_disable_version_checking_saved_film_manager_disable_version_checking_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_disable_version_checking(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_film_toggle_debug_saving_saved_film_manager_toggle_automatic_debug_saving_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_toggle_automatic_debug_saving(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_films_show_timestamp_saved_film_manager_show_timestamp_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_show_timestamp(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void mover_set_program_mover_scripting_set_program_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = mover_scripting_set_program(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void floating_point_exceptions_enable_real_math_enable_floating_point_exceptions_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        real_math_enable_floating_point_exceptions(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tag_reload_force_tag_groups_sync_reload_fake_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_groups_sync_reload_fake(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tag_unload_force_hs_tag_unload_force_programmer_only_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_tag_unload_force_programmer_only(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tag_load_force_hs_tag_load_force_programmer_only_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_tag_load_force_programmer_only(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void predict_bink_movie_predict_bink_movie_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        predict_bink_movie(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void predict_bink_movie_from_tag_predict_bink_movie_from_tag_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        predict_bink_movie_from_tag(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void profiler_dump_history_profiler_dump_recent_history_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    profiler_dump_recent_history();
    hs_return(thread_index, 0);
}

void camera_set_mode_hs_director_set_camera_mode_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_director_set_camera_mode(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void camera_set_flying_cam_at_point_hs_director_setup_flying_camera_at_scenario_point_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_director_setup_flying_camera_at_scenario_point(*reinterpret_cast<long *>(&actual_parameters[0]), static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[1])));
        hs_return(thread_index, 0);
    }
}

void camera_set_target_hs_director_set_camera_target_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_director_set_camera_target(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void camera_set_orbiting_cam_at_target_relative_point_hs_director_setup_orbiting_camera_at_target_relative_point_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_director_setup_orbiting_camera_at_target_relative_point(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<float *>(&actual_parameters[3]), *reinterpret_cast<float *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void director_cycle_debug_camera_hs_director_cycle_debug_camera_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_director_cycle_debug_camera(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_coop_player_count_game_coop_player_count_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = game_coop_player_count();
    hs_return(thread_index, return_value);
}

void player_force_mode_player_override_desired_mode_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_override_desired_mode(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void profiler_output_pulse_profiler_export_telnet_pulse_stats_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    profiler_export_telnet_pulse_stats();
    hs_return(thread_index, 0);
}

void string_id_name_string_id_print_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        string_id_print_name(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void find_hs_find_matching_commands_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_find_matching_commands(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void add_recycling_volume_object_recycling_system_add_volume_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_recycling_system_add_volume(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void add_recycling_volume_by_type_object_recycling_system_add_volume_by_type_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_recycling_system_add_volume_by_type(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void tag_resources_set_per_frame_publish_tag_resources_set_per_frame_publish_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_resources_set_per_frame_publish(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void object_recycling_clear_history_object_recycling_clear_history_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    object_recycling_clear_history();
    hs_return(thread_index, 0);
}

void dump_cinematics_script_dump_cinematics_script_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    dump_cinematics_script();
    hs_return(thread_index, 0);
}

void dump_tag_stats_dump_tag_memory_usage_stats_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    dump_tag_memory_usage_stats();
    hs_return(thread_index, 0);
}

void global_preferences_clear_global_preferences_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    global_preferences_clear();
    hs_return(thread_index, 0);
}

void network_storage_set_storage_subdirectory_network_storage_set_storage_subdirectory_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_storage_set_storage_subdirectory(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void network_storage_set_storage_user_network_storage_set_storage_user_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_storage_set_storage_user(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void network_storage_run_locally_network_storage_run_locally_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_storage_run_locally(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void status_line_dump_status_line_dump_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    status_line_dump();
    hs_return(thread_index, 0);
}

void game_tick_get_game_time_get_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = game_time_get();
    hs_return(thread_index, return_value);
}

void loop_it_hs_looper_setup_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_looper_setup(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void loop_clear_hs_looper_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    hs_looper_clear();
    hs_return(thread_index, 0);
}

void status_lines_enable_status_lines_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        status_lines_enable(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void status_lines_disable_status_lines_disable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        status_lines_disable(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void on_target_platform_runtime_platform_on_target_platform_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = runtime_platform_on_target_platform();
    hs_return(thread_index, return_value);
}

void f7_profiler_enable_profiler_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        profiler_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void f7_profiler_substring_activate_profiler_sections_activate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        profiler_sections_activate(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void f7_profiler_substring_deactivate_profiler_sections_deactivate_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        profiler_sections_deactivate(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_game_set_player_standing_game_results_set_automation_player_standing_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_results_set_automation_player_standing(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_get_game_id_game_options_print_game_id_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_options_print_game_id();
    hs_return(thread_index, 0);
}

void generate_rsa_2048_key_pair_generate_rsa_2048_key_pair_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    generate_rsa_2048_key_pair();
    hs_return(thread_index, 0);
}

void create_secure_test_file_create_secure_test_file_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    create_secure_test_file();
    hs_return(thread_index, 0);
}

void net_test_matchmaking_hopper_list_multiplayer_game_hopper_display_hoppers_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    multiplayer_game_hopper_display_hoppers();
    hs_return(thread_index, 0);
}

void net_test_matchmaking_hopper_game_list_multiplayer_game_hopper_display_games_for_current_hopper_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    multiplayer_game_hopper_display_games_for_current_hopper();
    hs_return(thread_index, 0);
}

void net_test_matchmaking_hopper_set_game_multiplayer_game_hopper_set_game_for_current_hopper_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        multiplayer_game_hopper_set_game_for_current_hopper(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_matchmaking_set_voting_system_multiplayer_game_hopper_set_voting_system_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        multiplayer_game_hopper_set_voting_system(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_matchmaking_set_arena_season_network_lsp_leaderboard_force_set_season_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_lsp_leaderboard_force_set_season(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_matchmaking_suppress_arena_popup_network_lsp_leaderboard_suppress_popup_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_lsp_leaderboard_suppress_popup(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_matchmaking_test_arena_screen_network_lsp_leaderboard_test_screen_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_lsp_leaderboard_test_screen(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void net_test_matchmaking_set_arena_stats_network_lsp_leaderboard_set_stats_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_lsp_leaderboard_set_stats(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void saved_film_set_playback_game_speed_saved_film_manager_set_playback_game_speed_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_set_playback_game_speed(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void noguchis_mystery_tour_cache_file_builder_set_additional_music_path_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void designer_zone_sync_scenario_zone_debugger_synchronize_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_zone_debugger_synchronize();
    hs_return(thread_index, 0);
}

void dump_designer_zone_scenario_dump_designer_zone_resources_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenario_dump_designer_zone_resources(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void designer_zone_activate_main_activate_designer_zone_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_activate_designer_zone(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void designer_zone_deactivate_main_deactivate_designer_zone_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_deactivate_designer_zone(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void object_set_always_active_object_set_always_active_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_always_active(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void saved_film_seek_to_film_tick_saved_film_manager_seek_to_film_tick_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_seek_to_film_tick_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_film_seek_to_film_timestamp_saved_film_manager_seek_to_film_timestamp_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_seek_to_film_timestamp_hs(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tag_is_active_scenario_active_zone_is_tag_available_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = scenario_active_zone_is_tag_available(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void tag_resources_set_incremental_publish_tag_resources_set_incremental_publish_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_resources_set_incremental_publish(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tag_resources_enable_optional_caching_tag_resources_enable_optional_caching_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_resources_enable_optional_caching(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void dump_active_resources_scenario_zone_resource_dump_active_zone_set_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_zone_resource_dump_active_zone_set();
    hs_return(thread_index, 0);
}

void object_set_persistent_object_set_invalid_for_recycling_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_invalid_for_recycling(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void display_zone_size_estimates_scenario_display_zone_size_estimates_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenario_display_zone_size_estimates(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void report_zone_size_estimates_scenario_dump_zone_size_estimates_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_dump_zone_size_estimates();
    hs_return(thread_index, 0);
}

void net_test_disconnect_squad_networking_session_disconnect_squad_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    networking_session_disconnect_squad();
    hs_return(thread_index, 0);
}

void net_test_disconnect_group_networking_session_disconnect_group_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    networking_session_disconnect_group();
    hs_return(thread_index, 0);
}

void net_test_clear_squad_session_parameter_networking_session_clear_squad_session_parameter_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        networking_session_clear_squad_session_parameter(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_clear_group_session_parameter_networking_session_clear_group_session_parameter_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        networking_session_clear_group_session_parameter(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_test_life_cycle_pause_network_life_cycle_pause_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_life_cycle_pause(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_test_life_cycle_display_states_network_life_cycle_display_state_strings_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_life_cycle_display_state_strings();
    hs_return(thread_index, 0);
}

void net_test_life_cycle_abort_matchmaking_network_life_cycle_abort_matchmaking_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_life_cycle_abort_matchmaking();
    hs_return(thread_index, 0);
}

void overlapped_display_task_descriptions_overlapped_task_display_task_descriptions_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    overlapped_task_display_task_descriptions();
    hs_return(thread_index, 0);
}

void overlapped_task_inject_error_overlapped_task_inject_error_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        overlapped_task_inject_error(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_clear_hopper_all_users_network_test_leaderboard_clear_hopper_all_users_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_leaderboard_clear_hopper_all_users(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_clear_global_unarbitrated_all_users_network_test_leaderboard_clear_global_unarbitrated_all_users_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_test_leaderboard_clear_global_unarbitrated_all_users(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void test_sapien_crash_editor_save_progress_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    editor_save_progress();
    hs_return(thread_index, 0);
}

void output_window_add_category_editor_add_output_window_category_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_add_output_window_category(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void output_window_remove_category_editor_remove_output_window_category_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        editor_remove_output_window_category(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void output_window_list_categories_editor_list_output_window_categories_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    editor_list_output_window_categories();
    hs_return(thread_index, 0);
}

void decorators_split_decorators_split_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        decorators_split(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void bandwidth_profiler_enable_bandwidth_profiler_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        bandwidth_profiler_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void bandwidth_profiler_set_context_bandwidth_profiler_set_context_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        bandwidth_profiler_set_context(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void simulation_priority_display_set_enabled_simulation_priority_display_set_enabled_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        simulation_priority_display_set_enabled(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void simulation_priority_display_set_object_names_simulation_priority_display_set_object_names_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        simulation_priority_display_set_object_names(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void simulation_priority_display_set_machine_filter_simulation_priority_display_set_machine_filter_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_machine_filter();
    hs_return(thread_index, 0);
}

void simulation_priority_display_set_priority_scope_tick_simulation_priority_display_set_priority_scope_tick_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_priority_scope_tick();
    hs_return(thread_index, 0);
}

void simulation_priority_display_set_priority_scope_second_worst_simulation_priority_display_set_priority_scope_second_worst_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_priority_scope_second_worst();
    hs_return(thread_index, 0);
}

void simulation_priority_display_set_priority_scope_second_best_simulation_priority_display_set_priority_scope_second_best_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_priority_scope_second_best();
    hs_return(thread_index, 0);
}

void simulation_priority_display_set_color_by_relevance_simulation_priority_display_set_color_by_relevance_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_color_by_relevance();
    hs_return(thread_index, 0);
}

void simulation_priority_display_set_color_by_update_period_simulation_priority_display_set_color_by_update_period_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_color_by_update_period();
    hs_return(thread_index, 0);
}

void simulation_priority_display_set_color_by_final_priority_simulation_priority_display_set_color_by_final_priority_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_priority_display_set_color_by_final_priority();
    hs_return(thread_index, 0);
}

void overlapped_task_pause_overlapped_task_pause_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        overlapped_task_pause(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_banhammer_set_controller_cheat_flags_network_banhammer_set_controller_cheat_flags_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_banhammer_set_controller_cheat_flags(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void net_banhammer_set_controller_ban_flags_network_banhammer_set_controller_ban_flags_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_banhammer_set_controller_ban_flags(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void net_banhammer_dump_strings_network_banhammer_display_strings_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_banhammer_display_strings();
    hs_return(thread_index, 0);
}

void net_banhammer_dump_repeated_play_list_network_banhammer_display_repeated_play_list_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_banhammer_display_repeated_play_list();
    hs_return(thread_index, 0);
}

void net_banhammer_set_locality_override_network_banhammer_set_machine_locality_override_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_banhammer_set_machine_locality_override(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_set_user_stats_network_leaderboard_set_user_stats_6_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_leaderboard_set_user_stats(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]));
        hs_return(thread_index, 0);
    }
}

void net_leaderboard_set_user_game_stats_network_leaderboard_set_user_game_stats_5_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_leaderboard_set_user_game_stats(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]));
        hs_return(thread_index, 0);
    }
}

void net_build_map_variant_network_build_map_variant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_build_map_variant(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_verify_map_variant_network_verify_packed_map_variant_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_verify_packed_map_variant_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_load_and_use_map_variant_network_load_and_use_packed_map_variant_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_load_and_use_packed_map_variant_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void write_current_map_variant_write_current_map_variant_to_file_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        write_current_map_variant_to_file(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void read_map_variant_and_make_current_read_map_variant_from_file_and_make_current_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        read_map_variant_from_file_and_make_current(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void async_set_thread_work_delay_milliseconds_async_setup_set_thread_work_delay_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        async_setup_set_thread_work_delay(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void tag_resources_set_demand_throttle_to_io_tag_resources_set_demand_throttle_to_io_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_resources_set_demand_throttle_to_io(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tag_resources_flush_optional_tag_resources_flush_optional_resources_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    tag_resources_flush_optional_resources();
    hs_return(thread_index, 0);
}

void set_performance_throttle_set_performance_throttle_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        set_performance_throttle(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void get_performance_throttle_get_performance_throttle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = get_performance_throttle(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void voice_set_headset_boost_sound_xaudio_xenon_voice_set_headset_boost_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        sound_xaudio_xenon_voice_set_headset_boost(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_zone_activate_main_activate_cinematic_zone_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_activate_cinematic_zone(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_zone_deactivate_main_deactivate_cinematic_zone_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_deactivate_cinematic_zone(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_zone_activate_from_editor_main_activate_cinematic_zone_from_tag_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_activate_cinematic_zone_from_tag(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_zone_deactivate_from_editor_main_deactivate_cinematic_zone_from_tag_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_deactivate_cinematic_zone_from_tag(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void tiling_current_rasterizer_get_current_tiling_configuration_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<long *>(&return_value) = rasterizer_get_current_tiling_configuration();
    hs_return(thread_index, return_value);
}

void unit_limit_lipsync_to_mouth_only_unit_scripting_limit_lipsync_to_mouth_only_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_limit_lipsync_to_mouth_only(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void dump_active_zone_tags_scenario_zone_resource_dump_active_zone_set_attachment_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    scenario_zone_resource_dump_active_zone_set_attachment();
    hs_return(thread_index, 0);
}

void calculate_tag_prediction_scenario_visit_tag_prediction_scripting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void tag_resources_enable_fast_prediction_tag_resources_enable_fast_prediction_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_resources_enable_fast_prediction(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_start_first_person_custom_animation_first_person_setup_custom_animation_on_unit_4_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = first_person_setup_custom_animation_on_unit(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, return_value);
    }
}

void unit_is_playing_custom_first_person_animation_first_person_custom_animation_running_on_unit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = first_person_custom_animation_running_on_unit(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void unit_stop_first_person_custom_animation_first_person_end_custom_animation_on_unit_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        first_person_end_custom_animation_on_unit(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void prepare_to_switch_to_zone_set_main_prepare_for_switch_zone_set_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_prepare_for_switch_zone_set(static_cast<long>(*reinterpret_cast<short *>(&actual_parameters[0])));
        hs_return(thread_index, 0);
    }
}

void cinematic_zone_activate_for_debugging_main_activate_cinematic_zone_for_debugging_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_activate_cinematic_zone_for_debugging(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void unit_play_random_ping_unit_play_random_ping_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_play_random_ping(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_control_fade_out_all_input_player_control_fade_out_all_input_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_control_fade_out_all_input(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_control_fade_in_all_input_player_control_fade_in_all_input_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_control_fade_in_all_input(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_control_lock_gaze_unit_scripting_player_lock_gaze_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_player_lock_gaze(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void player_control_unlock_gaze_unit_scripting_player_unlock_gaze_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_player_unlock_gaze(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_control_scale_all_input_player_control_scale_all_input_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_control_scale_all_input(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void run_like_dvd_asdf_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void profiler_auto_core_save_profiler_auto_core_save_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        profiler_auto_core_save(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void run_no_hdd_asdf2_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void cinematic_tag_reference_get_bink_cinematic_tag_reference_get_bink_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_tag_reference_get_bink(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void voice_set_force_match_configurations_voice_set_force_match_configurations_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        voice_set_force_match_configurations(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void voice_set_force_hud_voice_set_force_hud_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        voice_set_force_hud(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void object_set_custom_animation_speed_object_set_custom_animation_speed_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        object_set_custom_animation_speed(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void scenery_animation_start_at_frame_loop_scenery_animation_start_at_frame_loop_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scenery_animation_start_at_frame_loop(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<short *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void saved_film_set_repro_mode_saved_film_manager_set_reproduction_enabled_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_set_reproduction_enabled(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void font_set_emergency_font_initialize_emergency_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    font_initialize_emergency();
    hs_return(thread_index, 0);
}

void biped_force_ground_fitting_on_biped_force_ground_fitting_on_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        biped_force_ground_fitting_on(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_set_chud_objective_cinematic_set_chud_objective_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_chud_objective(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void chud_show_cinematic_title_cinematic_set_chud_objective_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_chud_objective(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void budget_resource_get_animation_graph_scenario_budget_resource_get_model_animation_graph_reference_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scenario_budget_resource_get_model_animation_graph_reference(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void budget_resource_get_looping_sound_scenario_budget_resource_get_looping_sound_reference_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scenario_budget_resource_get_looping_sound_reference(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void game_safe_to_respawn_players_set_safe_to_respawn_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        players_set_safe_to_respawn(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_safe_to_respawn_players_set_safe_to_respawn_for_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        players_set_safe_to_respawn_for_player(*reinterpret_cast<bool *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_create_content_item_slayer_test_create_content_item_slayer_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_create_content_item_slayer();
    hs_return(thread_index, 0);
}

void test_create_content_item_screenshot_test_create_content_item_screenshot_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_create_content_item_screenshot();
    hs_return(thread_index, 0);
}

void test_create_content_blf_screenshot_test_create_content_blf_screenshot_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_create_content_blf_screenshot(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_create_content_blf_film_test_create_content_blf_film_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_create_content_blf_film(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_create_content_blf_film_clip_test_create_content_blf_film_clip_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_create_content_blf_film_clip(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_create_content_blf_game_variant_test_create_content_blf_game_variant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_create_content_blf_game_variant(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void test_create_content_blf_map_variant_test_create_content_blf_map_variant_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_create_content_blf_map_variant(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_migrate_infanty_ai_scripting_migrate_infantry_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_migrate_infantry(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void render_cinematic_motion_blur_rasterizer_game_state_set_cinematic_motion_blur_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        rasterizer_game_state_set_cinematic_motion_blur_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_dont_do_avoidance_ai_scripting_dont_do_avoidance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_dont_do_avoidance(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_clean_up_cinematic_scripting_clean_up_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_scripting_clean_up(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ai_erase_inactive_ai_scripting_erase_inactive_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_erase_inactive(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_survival_cleanup_ai_scripting_survival_cleanup_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_survival_cleanup(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void ai_enable_stuck_flying_kill_ai_scripting_stuck_flying_enable_kill_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_stuck_flying_enable_kill(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void ai_set_stuck_velocity_threshold_ai_scripting_set_stuck_velocity_threshold_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        ai_scripting_set_stuck_velocity_threshold(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void stop_bink_movie_bink_playback_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    bink_playback_stop();
    hs_return(thread_index, 0);
}

void play_credits_unskippable_play_credits_movie_unskippable_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    play_credits_movie_unskippable();
    hs_return(thread_index, 0);
}

void budget_resource_get_sound_scenario_budget_resource_get_sound_reference_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = scenario_budget_resource_get_sound_reference(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void controller_set_single_player_level_unlocked_debug_set_single_player_level_unlocked_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_set_single_player_level_unlocked(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void physical_memory_dump_physical_memory_dump_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    physical_memory_dump();
    hs_return(thread_index, 0);
}

void tag_resources_validate_all_pages_tag_resources_validate_all_pages_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        tag_resources_validate_all_pages(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_set_debug_mode_cinematic_set_debug_mode_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cinematic_set_debug_mode(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cinematic_scripting_get_object_cinematic_scripting_get_object_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = cinematic_scripting_get_object(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void player_override_team_player_override_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_override_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void unit_set_stance_unit_scripting_set_stance_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        unit_scripting_set_stance(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void player_set_stance_player_scripting_set_stance_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_scripting_set_stance(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_editor_scripted_sound_new_editor_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_editor(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_effect_editor_scripted_sound_new_with_effect_editor_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_with_effect_editor(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void sound_impulse_start_3d_editor_scripted_sound_new_3d_editor_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_sound_new_3d_editor(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void sound_looping_start_editor_scripted_looping_sound_start_editor_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        scripted_looping_sound_start_editor(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<float *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void debug_sound_channels_log_start_sound_manager_debug_sound_channel_log_start_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    sound_manager_debug_sound_channel_log_start();
    hs_return(thread_index, 0);
}

void debug_sound_channels_log_start_named_sound_manager_debug_sound_channel_log_start_named_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        sound_manager_debug_sound_channel_log_start_named(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_sound_channels_log_stop_sound_manager_debug_sound_channel_log_stop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    sound_manager_debug_sound_channel_log_stop();
    hs_return(thread_index, 0);
}

void simulation_profiler_enable_simulation_profiler_graph_display_enable_for_high_level_use_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    simulation_profiler_graph_display_enable_for_high_level_use();
    hs_return(thread_index, 0);
}

void saved_film_insert_marker_saved_film_manager_insert_marker_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_insert_marker_hs(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void saved_film_seek_to_marker_saved_film_manager_seek_to_marker_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        saved_film_manager_seek_to_marker_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_currency_issue_award_to_team_game_currency_issue_award_to_team_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_currency_issue_award_to_team_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void xsync_pony_tag_not_actually_implemented_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void xsync_pony_map_not_actually_implemented_1_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void net_simulation_set_stream_bandwidth_net_simulation_set_stream_bandwidth_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        net_simulation_set_stream_bandwidth_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_sound_fadeout_time_sound_manager_debug_sound_channel_set_fadeout_time_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        sound_manager_debug_sound_channel_set_fadeout_time(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void render_model_marker_name_filter_render_model_marker_name_filter_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_model_marker_name_filter(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void skull_enable_game_skull_enable_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_skull_enable(*reinterpret_cast<enum e_game_skulls *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void allow_object_to_be_lased_hs_laser_designation_allow_object_to_be_lased_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_laser_designation_allow_object_to_be_lased(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void is_object_being_lased_hs_laser_designation_is_object_being_lased_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_laser_designation_is_object_being_lased(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void simulation_profiler_detail_level_hs_simulation_profiler_recorder_set_host_detail_level_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = hs_simulation_profiler_recorder_set_host_detail_level(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void simulation_profiler_enable_downstream_processing_hs_simulation_profiler_database_enable_downstream_processing_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = hs_simulation_profiler_database_enable_downstream_processing(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void campaign_metagame_get_player_score_campaign_metagame_get_player_score_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = campaign_metagame_get_player_score(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void collision_debug_lightmaps_print_collision_debug_console_print_lightmap_debug_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    collision_debug_console_print_lightmap_debug();
    hs_return(thread_index, 0);
}

void load_binary_game_engine_megalogamengine_load_binary_game_engine_from_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        megalogamengine_load_binary_game_engine_from_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void network_storage_files_display_file_names_network_storage_files_display_file_names_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_storage_files_display_file_names();
    hs_return(thread_index, 0);
}

void network_storage_files_force_download_network_storage_files_force_download_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_storage_files_force_download(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_lightmap_inspect_inspect_lightmap_status_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    inspect_lightmap_status();
    hs_return(thread_index, 0);
}

void render_debug_colorbars_render_debug_colorbars_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_colorbars(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void voice_force_global_repeater_use_voice_force_global_repeater_use_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        voice_force_global_repeater_use(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void levels_add_campaign_map_with_id_levels_add_campaign_map_from_scripting_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        levels_add_campaign_map_from_scripting(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void levels_add_campaign_map_levels_add_fake_campaign_map_from_scripting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        levels_add_fake_campaign_map_from_scripting(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void levels_add_multiplayer_map_levels_add_fake_multiplayer_map_from_scripting_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        levels_add_fake_multiplayer_map_from_scripting(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void run_like_package_asdf_0_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_return(thread_index, 0);
}

void clear_map_slot_cache_files_clear_map_single_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cache_files_clear_map_single(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void clear_map_type_cache_files_clear_map_of_type_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cache_files_clear_map_of_type(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void network_team_picker_unit_test_network_team_picker_unit_test_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_team_picker_unit_test();
    hs_return(thread_index, 0);
}

void debug_objects_unit_seats_filter_debug_objects_set_unit_seat_filter_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_objects_set_unit_seat_filter(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_lock_enforcement_synchronization_enable_lock_enforcement_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        synchronization_enable_lock_enforcement(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void lsp_presence_dump_blfs_network_lsp_presence_write_blfs_to_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_lsp_presence_write_blfs_to_file(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void lsp_leaderboard_dump_blfs_network_lsp_leaderboard_write_blfs_to_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_lsp_leaderboard_write_blfs_to_file(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void rewards_flush_player_rewards_flush_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_rewards_flush();
    hs_return(thread_index, 0);
}

void rewards_profile_write_player_rewards_write_to_profile_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_rewards_write_to_profile_hs();
    hs_return(thread_index, 0);
}

void rewards_lsp_sync_player_rewards_sync_with_lsp_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_rewards_sync_with_lsp_hs();
    hs_return(thread_index, 0);
}

void rewards_force_unlock_all_purchasable_items_player_rewards_force_unlock_all_purchasable_items_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_rewards_force_unlock_all_purchasable_items_hs();
    hs_return(thread_index, 0);
}

void rewards_cookies_grant_to_controller_player_rewards_add_cookies_to_controller_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_add_cookies_to_controller_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void rewards_cookies_grant_to_player_player_rewards_add_cookies_to_player_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_add_cookies_to_player_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void rewards_commendation_increment_for_controller_player_rewards_commendation_progress_increment_for_controller_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_commendation_progress_increment_for_controller(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void rewards_commendation_increment_for_player_player_rewards_commendation_progress_increment_for_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_commendation_progress_increment_for_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void rewards_commendation_set_for_controller_player_rewards_commendation_set_progress_for_controller_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_commendation_set_progress_for_controller_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void rewards_purchase_cookie_purchase_item_buy_hs_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cookie_purchase_item_buy_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void rewards_set_player_appearance_from_purchase_cookie_purchase_item_set_player_appearance_hs_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cookie_purchase_item_set_player_appearance_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void rewards_dump_player_rewards_dump_current_reward_state_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    player_rewards_dump_current_reward_state_hs();
    hs_return(thread_index, 0);
}

void rewards_reinitialize_from_storage_player_rewards_reinitialize_reward_state_from_storage_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_reinitialize_reward_state_from_storage_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void rewards_reset_to_default_state_player_rewards_reset_reward_state_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_reset_reward_state_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void rewards_get_cookie_total_player_rewards_get_cookie_total_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = player_rewards_get_cookie_total(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void rewards_set_purchase_state_player_rewards_set_purchase_state_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_rewards_set_purchase_state_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void challenges_enable_lsp_synchronization_challenges_enable_lsp_synchronization_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenges_enable_lsp_synchronization_hs(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void challenges_clear_challenges_clear_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    challenges_clear_hs();
    hs_return(thread_index, 0);
}

void challenges_activate_challenge_challenges_activate_challenge_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenges_activate_challenge_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void challenges_list_active_challenges_for_controller_challenges_list_active_challenges_for_controller_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenges_list_active_challenges_for_controller_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void challenge_advance_for_controller_challenge_advance_for_controller_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenge_advance_for_controller_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void challenge_complete_for_controller_challenge_complete_for_controller_hs_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenge_complete_for_controller_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void challenge_advance_for_controller_by_indices_challenge_advance_for_controller_by_indices_hs_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenge_advance_for_controller_by_indices_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void challenge_complete_for_controller_by_indices_challenge_complete_for_controller_by_indices_hs_4_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        challenge_complete_for_controller_by_indices_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<bool *>(&actual_parameters[3]));
        hs_return(thread_index, 0);
    }
}

void cui_set_screen_name_override_prefix_cui_load_set_screen_name_override_prefix_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_load_set_screen_name_override_prefix(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_load_screen_cui_load_screen_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_load_screen_hs(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_load_themed_screen_cui_load_themed_screen_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_load_themed_screen_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void rewards_get_grade_player_rewards_get_controller_grade_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = player_rewards_get_controller_grade_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void rewards_get_sub_grade_player_rewards_get_controller_sub_grade_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<long *>(&return_value) = player_rewards_get_controller_sub_grade_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void exit_experience_set_params_exit_experience_set_test_parameters_hs_7_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        exit_experience_set_test_parameters_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<char const * *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]), *reinterpret_cast<long *>(&actual_parameters[3]), *reinterpret_cast<long *>(&actual_parameters[4]), *reinterpret_cast<long *>(&actual_parameters[5]), *reinterpret_cast<long *>(&actual_parameters[6]));
        hs_return(thread_index, 0);
    }
}

void player_profile_clear_to_default_values_player_profile_clear_to_default_values_hs_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_profile_clear_to_default_values_hs(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_submit_incident_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_player_submit_incident_with_cause_player_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_with_cause_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_team_submit_incident_with_cause_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_with_cause_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_player_and_effect_player_submit_incident_with_cause_player_and_effect_player_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_with_cause_player_and_effect_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_player_and_effect_team_submit_incident_with_cause_player_and_effect_team_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_with_cause_player_and_effect_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_team_and_effect_player_submit_incident_with_cause_team_and_effect_player_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_with_cause_team_and_effect_player(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_team_and_effect_team_submit_incident_with_cause_team_and_effect_team_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_with_cause_team_and_effect_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[1]), *reinterpret_cast<enum e_multiplayer_team *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void submit_incident_with_cause_campaign_team_submit_incident_for_campaign_team_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        submit_incident_for_campaign_team(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<enum e_campaign_team *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void net_set_campaign_insertion_point_network_squad_session_set_campaign_insertion_point_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_squad_session_set_campaign_insertion_point(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void hs_make_interactive_scripts_deterministic_hs_make_interactive_scripts_deterministic_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        hs_make_interactive_scripts_deterministic(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void threadlib_runtests_threadlib_run_unit_tests_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    threadlib_run_unit_tests();
    hs_return(thread_index, 0);
}

void player_set_respawn_vehicle_player_set_respawn_vehicle_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_set_respawn_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void teleport_players_into_vehicle_teleport_players_into_vehicle_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<bool *>(&return_value) = teleport_players_into_vehicle(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, return_value);
    }
}

void content_test_set_active_content_test_set_active_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        content_test_set_active(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void content_test_set_active_test_pass_content_test_set_active_test_pass_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        content_test_set_active_test_pass(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void command_buffer_cache_playback_enable_command_buffer_cache_playback_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        command_buffer_cache_playback_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_set_spartan_loadout_player_set_loadout_palette_to_default_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_set_loadout_palette_to_default(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_set_elite_loadout_player_set_loadout_palette_to_elite_default_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_set_loadout_palette_to_elite_default(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void auto_graph_render_debug_auto_graph_toggle_activation_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_auto_graph_toggle_activation(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void auto_graph_reset_render_debug_auto_graph_deactivate_all_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_auto_graph_deactivate_all();
    hs_return(thread_index, 0);
}

void auto_graph_enable_list_render_debug_auto_graph_track_available_series_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_auto_graph_track_available_series(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void auto_graph_filter_list_render_debug_auto_graph_filter_tracked_available_series_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        render_debug_auto_graph_filter_tracked_available_series(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void auto_graph_list_render_debug_auto_graph_display_tracked_available_series_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_auto_graph_display_tracked_available_series();
    hs_return(thread_index, 0);
}

void auto_graph_hide_render_debug_auto_graph_toggle_hidden_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    render_debug_auto_graph_toggle_hidden();
    hs_return(thread_index, 0);
}

void location_names_print_location_names_print_hs_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    location_names_print_hs();
    hs_return(thread_index, 0);
}

void net_force_host_network_force_host_by_machine_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_force_host_by_machine_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_force_host_squad_network_force_squad_host_by_machine_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_force_squad_host_by_machine_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_force_host_posse_network_force_posse_host_by_machine_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_force_posse_host_by_machine_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_force_host_group_network_force_group_host_by_machine_name_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_force_group_host_by_machine_name(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void sandbox_load_label_strings_sandbox_load_label_strings_from_megalo_engine_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        sandbox_load_label_strings_from_megalo_engine(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_dump_network_statistics_network_banhammer_dump_network_statistics_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    network_banhammer_dump_network_statistics();
    hs_return(thread_index, 0);
}

void net_enable_block_detection_network_set_block_detection_threshold_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_set_block_detection_threshold(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void main_enable_block_detection_main_set_block_detection_threshold_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        main_set_block_detection_threshold(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void main_synchronous_networking_request_vblank_slip_main_synchronous_networking_request_vblank_slip_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    main_synchronous_networking_request_vblank_slip();
    hs_return(thread_index, 0);
}

void debug_button_action_mapping_set_debug_button_action_mapping_set_hs_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        debug_button_action_mapping_set_hs(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void player_appearance_force_model_area_player_appearance_force_model_area_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_appearance_force_model_area(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void player_appearance_force_model_area_disable_player_appearance_force_model_area_disable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_appearance_force_model_area_disable(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void debug_instanced_geometry_names_filter_set_debug_instanced_geometry_names_filter_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        set_debug_instanced_geometry_names_filter(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void stream_manager_load_core_stream_manager_load_core_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        stream_manager_load_core(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void stream_manager_save_cores_stream_manager_save_cores_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        stream_manager_save_cores(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void controller_set_waypoint_flags_controller_set_waypoint_flags_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        controller_set_waypoint_flags(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void waypoint_set_unlock_flag_waypoint_profile_manager_set_unlock_flag_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        waypoint_profile_manager_set_unlock_flag(*reinterpret_cast<enum e_controller_index *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<bool *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void async_test_hang_async_test_hang_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        async_test_hang(*reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void incidents_force_campaign_debug_game_mode_flags_force_campaign_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_campaign();
    hs_return(thread_index, 0);
}

void incidents_force_firefight_debug_game_mode_flags_force_survival_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_survival();
    hs_return(thread_index, 0);
}

void incidents_force_multiplayer_debug_game_mode_flags_force_multiplayer_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_multiplayer();
    hs_return(thread_index, 0);
}

void incidents_force_matchmaking_debug_game_mode_flags_force_matchmaking_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_matchmaking();
    hs_return(thread_index, 0);
}

void incidents_force_custom_games_debug_game_mode_flags_force_custom_games_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_custom_games();
    hs_return(thread_index, 0);
}

void incidents_force_solo_debug_game_mode_flags_force_solo_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_solo();
    hs_return(thread_index, 0);
}

void incidents_force_coop_debug_game_mode_flags_force_coop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_coop();
    hs_return(thread_index, 0);
}

void incidents_force_four_player_coop_debug_game_mode_flags_force_four_player_coop_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    debug_game_mode_flags_force_four_player_coop();
    hs_return(thread_index, 0);
}

void game_sound_stress_test_message_queue_game_sound_stress_test_message_queue_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_sound_stress_test_message_queue();
    hs_return(thread_index, 0);
}

void net_log_channel_message_queue_state_net_log_channel_message_queue_state_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        net_log_channel_message_queue_state(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void global_preferences_set_campaign_state_test_global_preferences_set_campaign_state_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_global_preferences_set_campaign_state(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_load_machine_file_network_banhammer_load_machine_file_from_file_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_banhammer_load_machine_file_from_file(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void lightmap_memory_inspect_inspect_lightmap_memories_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    inspect_lightmap_memories();
    hs_return(thread_index, 0);
}

void game_set_random_holiday_game_set_random_holiday_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_set_random_holiday();
    hs_return(thread_index, 0);
}

void airstrike_enable_airstrike_enable_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        airstrike_enable(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void airstrike_weapons_exist_airstrike_weapons_exist_0_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    *reinterpret_cast<bool *>(&return_value) = airstrike_weapons_exist();
    hs_return(thread_index, return_value);
}

void airstrike_set_launches_airstrike_set_launches_remaining_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        airstrike_set_launches_remaining(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_add_global_property_watch_cui_debug_add_global_property_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_add_global_property_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_add_property_watch_cui_debug_add_property_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_add_property_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_remove_global_property_watch_cui_debug_remove_global_property_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_remove_global_property_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_remove_property_watch_cui_debug_remove_property_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_remove_property_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_clear_global_property_watches_cui_debug_clear_global_property_watches_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cui_debug_clear_global_property_watches();
    hs_return(thread_index, 0);
}

void cui_debug_clear_property_watches_cui_debug_clear_property_watches_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cui_debug_clear_property_watches();
    hs_return(thread_index, 0);
}

void cui_debug_add_global_binding_watch_cui_debug_add_global_binding_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_add_global_binding_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_add_binding_watch_cui_debug_add_binding_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_add_binding_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_remove_global_binding_watch_cui_debug_remove_global_binding_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_remove_global_binding_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_remove_binding_watch_cui_debug_remove_binding_watch_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        cui_debug_remove_binding_watch(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void cui_debug_clear_global_binding_watches_cui_debug_clear_global_binding_watches_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cui_debug_clear_global_binding_watches();
    hs_return(thread_index, 0);
}

void cui_debug_clear_binding_watches_cui_debug_clear_binding_watches_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cui_debug_clear_binding_watches();
    hs_return(thread_index, 0);
}

void cui_debug_clear_global_cui_debug_clear_global_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cui_debug_clear_global();
    hs_return(thread_index, 0);
}

void cui_debug_clear_cui_debug_clear_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    cui_debug_clear();
    hs_return(thread_index, 0);
}

void game_grief_record_custom_penalty_game_grief_record_custom_penalty_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_record_custom_penalty(*reinterpret_cast<long *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void game_grief_reset_game_grief_reset_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_grief_reset();
    hs_return(thread_index, 0);
}

void game_grief_force_social_matchmaking_game_grief_force_social_matchmaking_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_grief_force_social_matchmaking();
    hs_return(thread_index, 0);
}

void game_grief_force_ranked_matchmaking_game_grief_force_ranked_matchmaking_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    game_grief_force_ranked_matchmaking();
    hs_return(thread_index, 0);
}

void game_grief_set_ranked_matchmaking_multiplier_game_grief_set_ranked_matchmaking_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_ranked_matchmaking_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_social_matchmaking_multiplier_game_grief_set_social_matchmaking_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_social_matchmaking_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_custom_game_multiplier_game_grief_set_custom_game_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_custom_game_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_objects_in_sphere_radius_game_grief_set_objects_in_sphere_radius_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_objects_in_sphere_radius(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_ai_multiplier_game_grief_set_ai_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_ai_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_enemy_ai_nearby_multiplier_game_grief_set_enemy_ai_nearby_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_enemy_ai_nearby_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_enemy_player_nearby_multiplier_game_grief_set_enemy_player_nearby_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_enemy_player_nearby_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_same_squad_multiplier_game_grief_set_same_squad_multiplier_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_same_squad_multiplier(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_shield_damage_base_penalty_game_grief_set_shield_damage_base_penalty_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_shield_damage_base_penalty(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_body_damage_base_penalty_game_grief_set_body_damage_base_penalty_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_body_damage_base_penalty(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_betrayal_base_penalty_game_grief_set_betrayal_base_penalty_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_betrayal_base_penalty(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_betrayal_boot_cutoff_game_grief_set_betrayal_boot_cutoff_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_betrayal_boot_cutoff(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_ejection_cutoff_game_grief_set_ejection_cutoff_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_ejection_cutoff(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_betrayal_decay_seconds_game_grief_set_betrayal_decay_seconds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_betrayal_decay_seconds(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void game_grief_set_eject_decay_seconds_game_grief_set_eject_decay_seconds_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        game_grief_set_eject_decay_seconds(*reinterpret_cast<float *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void net_disconnect_and_reconnect_all_channels_net_disconnect_and_reconnect_all_channels_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    net_disconnect_and_reconnect_all_channels();
    hs_return(thread_index, 0);
}

void player_set_profile_player_set_global_campaign_profile_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_set_global_campaign_profile(*reinterpret_cast<short *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void player_set_profile_player_set_campaign_profile_2_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        player_set_campaign_profile(*reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<long *>(&actual_parameters[1]));
        hs_return(thread_index, 0);
    }
}

void security_run_unit_tests_security_run_unit_tests_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    security_run_unit_tests();
    hs_return(thread_index, 0);
}

void network_session_security_set_challenge_response_network_session_security_set_challenge_response_3_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_security_set_challenge_response(*reinterpret_cast<char const * *>(&actual_parameters[0]), *reinterpret_cast<bool *>(&actual_parameters[1]), *reinterpret_cast<long *>(&actual_parameters[2]));
        hs_return(thread_index, 0);
    }
}

void network_session_security_set_challenge_failure_on_timeout_network_session_security_set_challenge_failure_on_timeout_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_security_set_challenge_failure_on_timeout(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void network_session_security_set_challenge_force_fail_network_session_security_set_challenge_force_fail_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_security_set_challenge_force_fail(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void network_session_security_disable_challenges_network_session_security_disable_challenges_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        network_session_security_disable_challenges(*reinterpret_cast<bool *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void test_player_appearance_encode_for_sneakernet_test_player_appearance_encode_for_sneakernet_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    test_player_appearance_encode_for_sneakernet();
    hs_return(thread_index, 0);
}

void test_player_appearance_decode_from_sneakernet_test_player_appearance_decode_from_sneakernet_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_player_appearance_decode_from_sneakernet(*reinterpret_cast<char const * *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void ui_content_resize_cache_test_user_interface_content_resize_cache_1_evaluate(short function_index, long thread_index, bool initialize)
{
    if (long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize))
    {
        test_user_interface_content_resize_cache(*reinterpret_cast<long *>(&actual_parameters[0]));
        hs_return(thread_index, 0);
    }
}

void motl_dump_bitvector_for_scenario_multiplayer_object_type_list_dump_bitvector_for_scenario_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    multiplayer_object_type_list_dump_bitvector_for_scenario();
    hs_return(thread_index, 0);
}

void motl_verify_mapinfo_for_scenario_multiplayer_object_type_list_verify_mapinfo_for_scenario_0_evaluate(short function_index, long thread_index, bool initialize)
{
    HS_TRACE_ZERO_ARG_EVALUATE(function_index, thread_index);
    multiplayer_object_type_list_verify_mapinfo_for_scenario();
    hs_return(thread_index, 0);
}

void random_range_hs_random_range_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<short *>(&return_value) = _random_range(get_random_seed_address(), "hs-random-range", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\hs\\hs_function.h", 250, *reinterpret_cast<short *>(&actual_parameters[0]), *reinterpret_cast<short *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void real_random_range_hs_real_random_range_2_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        *reinterpret_cast<float *>(&return_value) = _real_random_range(get_random_seed_address(), "hs-real-random-range", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\hs\\hs_function.h", 251, *reinterpret_cast<float *>(&actual_parameters[0]), *reinterpret_cast<float *>(&actual_parameters[1]));
        hs_return(thread_index, return_value);
    }
}

void unit_get_primary_weapon_unit_get_current_primary_weapon_1_evaluate(short function_index, long thread_index, bool initialize)
{
    long return_value = 0;
    long * actual_parameters = hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (actual_parameters)
    {
        return_value = unit_inventory_get_weapon(actual_parameters[0], reinterpret_cast<hs_unit_weapon_view *>(object_get_and_verify_type_const(actual_parameters[0], 4099))->active_weapon_index);
        hs_return(thread_index, return_value);
    }
}
