#pragma once
#ifndef __HS_H__
#define __HS_H__

/* ---------- headers */

/* ---------- constants */

enum e_hs_type
{
    _hs_unparsed = 0,
    _hs_special_form = 1,
    _hs_function_name = 2,
    _hs_passthrough = 3,
    FIRST_HS_TYPE = 4,
    _hs_type_void = FIRST_HS_TYPE,
    _hs_type_boolean = 5,
    _hs_type_real = 6,
    _hs_type_short_integer = 7,
    _hs_type_long_integer = 8,
    _hs_type_string = 9,
    _hs_type_script = 10,
    _hs_type_string_id = 11,
    _hs_type_unit_seat_mapping = 12,
    _hs_type_trigger_volume = 13,
    _hs_type_cutscene_flag = 14,
    _hs_type_cutscene_camera_point = 15,
    _hs_type_cutscene_title = 16,
    _hs_type_cutscene_recording = 17,
    _hs_type_device_group = 18,
    _hs_type_ai = 19,
    _hs_type_ai_command_list = 20,
    _hs_type_ai_command_script = 21,
    _hs_type_ai_behavior = 22,
    _hs_type_ai_orders = 23,
    _hs_type_ai_line = 24,
    _hs_type_starting_profile = 25,
    _hs_type_conversation = 26,
    _hs_type_player = 27,
    _hs_type_zone_set = 28,
    _hs_type_designer_zone = 29,
    _hs_type_point_reference = 30,
    _hs_type_style = 31,
    _hs_type_object_list = 32,
    _hs_type_folder = 33,
    _hs_type_sound = 34,
    _hs_type_effect = 35,
    _hs_type_damage = 36,
    _hs_type_looping_sound = 37,
    _hs_type_animation_graph = 38,
    _hs_type_damage_effect = 39,
    _hs_type_object_definition = 40,
    _hs_type_bitmap = 41,
    _hs_type_shader = 42,
    _hs_type_render_model = 43,
    _hs_type_structure_definition = 44,
    _hs_type_lightmap_definition = 45,
    _hs_type_cinematic_definition = 46,
    _hs_type_cinematic_scene_definition = 47,
    _hs_type_cinematic_transition_definition = 48,
    _hs_type_bink_definition = 49,
    _hs_type_cui_screen_definition = 50,
    _hs_type_any_tag = 51,
    _hs_type_any_tag_not_resolving = 52,
    _hs_type_game_difficulty = 53,
    _hs_type_team = 54,
    _hs_type_mp_team = 55,
    _hs_type_controller = 56,
    _hs_type_button_preset = 57,
    _hs_type_joystick_preset = 58,
    _hs_type_player_color = 59,
    _hs_type_player_model_choice = 60,
    _hs_type_voice_output_setting = 61,
    _hs_type_voice_mask = 62,
    _hs_type_subtitle_setting = 63,
    _hs_type_actor_type = 64,
    _hs_type_model_state = 65,
    _hs_type_event = 66,
    _hs_type_character_physics = 67,
    _hs_type_skull = 68,
    _hs_type_firing_point_evaluator = 69,
    _hs_type_damage_region = 70,
    _hs_type_object = 71,
    _hs_type_unit = 72,
    _hs_type_vehicle = 73,
    _hs_type_weapon = 74,
    _hs_type_device = 75,
    _hs_type_scenery = 76,
    _hs_type_effect_scenery = 77,
    _hs_type_object_name = 78,
    _hs_type_unit_name = 79,
    _hs_type_vehicle_name = 80,
    _hs_type_weapon_name = 81,
    _hs_type_device_name = 82,
    _hs_type_scenery_name = 83,
    _hs_type_effect_scenery_name = 84,
    _hs_type_cinematic_lightprobe = 85,
    _hs_type_animation_budget_reference = 86,
    _hs_type_looping_sound_budget_reference = 87,
    _hs_type_sound_budget_reference = 88,
    NUMBER_OF_HS_NODE_TYPES = 89,
};

#define hs_type_valid(type) ((type) >= FIRST_HS_TYPE && (type) < NUMBER_OF_HS_NODE_TYPES)

/* ---------- definitions */

template<typename t_element>
class c_wrapped_array;

class c_hs_compile_error_listener
{
public:
    c_hs_compile_error_listener(void) {}
    virtual ~c_hs_compile_error_listener(void) {}
    virtual void handle_error(
        char const * file_name,
        long line_number,
        char const * error_message,
        char const * error_source,
        c_wrapped_array<char const> * line_text,
        char const * additional_info) = 0;
};

struct hs_global_external
{
    char const *name;
    e_hs_type type;
    void *pointer;
};

/* ---------- prototypes */

extern void hs_initialize_for_new_map(void);
extern void hs_dispose_from_old_map(void);

// void hs_initialize(void);
// bool hs_scenario_clean(struct scenario *);
// bool hs_scenario_merge(struct scenario *, struct scenario const *);
// void hs_find_or_add_tag_reference(struct scenario *, long);
// bool hs_scenario_postprocess(bool, bool, bool);
// void hs_initialize_for_new_map(void);
// void hs_initialize_for_new_map(bool, bool);
// void hs_dispose_from_old_map(void);
// void hs_reset_time(long);
// void hs_dispose(void);
// float hs_ticks_to_seconds(long);
// long hs_seconds_to_ticks(float);
// void hs_recompile(void);
// void hs_update(void);
extern void hs_node_gc(void);
// struct hs_function_definition const * hs_function_get(short);
// short hs_find_script_by_name(long, short);
// short hs_find_tag_reference_by_index(long);
extern hs_global_external * hs_global_external_get(short global_index);
// extern short hs_global_get_type(short designator);
// extern char const * hs_global_get_name(short designator);
// extern short hs_script_find_parameter_by_name(long script_index, char const * name);
// short hs_find_global_by_name(char const *);
// short hs_find_function_by_name(char const *, short, short);
// short hs_verify_function(char const *, short, short);
// void hs_enumerate_special_form_names(void);
// void hs_tokens_enumerate_add_string(char const *);
// void hs_enumerate_script_type_names(void);
// void hs_enumerate_from_string_list(char const **, short, short);
// void hs_enumerate_type_names(void);
// void hs_enumerate_function_names(void);
// void hs_enumerate_script_names(void);
// void hs_enumerate_scenario_data_string_id(short, short, long);
// void hs_enumerate_block_data_string_id(struct s_tag_block const *, short, long);
// void hs_enumerate_variable_names(void);
// void hs_enumerate_scenario_data(short, short, long);
// void hs_enumerate_block_data(struct s_tag_block const *, short, long);
// void hs_enumerate_ai_names(void);
// void hs_enumerate_ai_command_list_names(void);
// void hs_enumerate_ai_command_script_names(void);
// void hs_enumerate_ai_behavior_names(void);
// void hs_enumerate_starting_profile_names(void);
// void hs_enumerate_conversation_names(void);
// void hs_enumerate_object_names(void);
// void hs_enumerate_trigger_volume_names(void);
// void hs_enumerate_cutscene_flag_names(void);
// void hs_enumerate_cutscene_camera_point_names(void);
// void hs_enumerate_cutscene_title_names(void);
// void hs_enumerate_cutscene_recording_names(void);
// void hs_enumerate_enum_skull_names(void);
// void hs_enumerate_enum_fp_evaluator_names(void);
// short hs_tokens_enumerate(char const *, long, char const **, short);
// bool sort_by_found_index(long, long, void const *);
// bool alphabetize(long, long, void const *);
// bool hs_initialize_source_file(struct hs_source_file *, struct s_file_reference *);
// bool hs_rebuild_source_file(struct hs_source_file *, struct s_file_reference const *);
// void hs_build_source_directory(char const *, char *, long, char *, long);
// bool hs_compile_register_error_listener(class c_hs_compile_error_listener *);
// void hs_compile_unregister_error_listener(class c_hs_compile_error_listener *);
extern bool hs_compile_register_error_listener(class c_hs_compile_error_listener *);
extern void hs_compile_unregister_error_listener(class c_hs_compile_error_listener *);
extern void hs_compile_source_error(char const * file_name, char const * error_message, char const * error_source, char const * source);
// void hs_help(char const *);
// void hs_doc(void);
// void hs_get_function_parameters_string(short, char *, long);
// void hs_get_function_documentation_string(short, char *, long);
// bool char_is_delimiter(char, char const *);
extern void hs_validify_expression(char const * expression, char * out_valid_expression, long expression_length);
extern bool hs_compile_and_evaluate(enum e_event_level, char const *, char const *, bool);
extern bool hs_compile_and_evaluate_no_networking(enum e_event_level, char const *, char const *, bool);
extern void hs_make_interactive_scripts_deterministic(bool);
extern bool hs_get_interactive_scripts_deterministic(void);
extern void hs_set_executing_determinized_script(bool);
// bool hs_get_executing_determinized_script(void);
extern bool hs_get_executing_determinized_script(void);
extern bool hs_compile_and_evaluate_result(enum e_event_level event_level, char const * source, char const * expression, bool interactive, bool deterministic, long * out_result, enum e_hs_type * out_result_type);
extern void hs_result_coerce_to_native(long * result, enum e_hs_type * result_type);
extern void hs_rebuild_and_compile(char *, long, bool);
// void resize_scenario_syntax_data(long);
// public: c_wrapped_array<char>::ctor<4096>(char (&)[4096]);

extern short hs_find_script_by_name(long script_name, short parameter_count);

/* ---------- globals */

extern short const hs_type_sizes[];

/* ---------- public code */

#endif // __HS_H__
