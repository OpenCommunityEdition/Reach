#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\cinematics.cpp"

/* ---------- headers */

#include <math.h>
#include <string.h>

#include "omaha\cutscene\cinematics.h"
#include "omaha\cutscene\cinematics_definitions.h"
#include "omaha\cutscene\cinematic_lighting.h"

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\debug_director.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\language.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\formatted_output.h"
#include "omaha\effects\screen_effect.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_library_external.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\main\console.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\models\render_models.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_zone_sets.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"
#include "omaha\toolbox\stop_watch.h"
#include "omaha\units\units.h"
#include "omaha\visibility\visibility_collection.h"

/* ---------- constants */

static float const k_subtitle_fade_time = 1.5f;

/* ---------- definitions */

typedef void (*t_iterate_future_shots_callback)(s_cinematic_scene *, long, long, c_tag_resource_collector *);

/* ---------- prototypes */

extern bool hs_compile_register_error_listener(c_hs_compile_error_listener * listener);
extern void hs_compile_unregister_error_listener(c_hs_compile_error_listener * listener);
extern bool hs_running_game_scripts(void);
extern void hs_runtime_push_script(short script_index);
extern long hs_scripting_get_executing_thread_index(void);
extern s_file_reference * create_report_file_reference(s_file_reference * file, char const * name, bool create_directory);
extern void object_set_custom_animations_prevent_lipsync_head_movement(bool prevent);
extern void object_set_custom_animations_hold_on_last_frame(bool hold);
extern void game_pvs_clear_scripted_camera_pvs(void);
extern void game_pvs_enable_scripted_camera_pvs(void);
extern void player_input_enable(bool enable);
extern void ai_globals_dialogue_enable(bool enable);
extern void incident_set_paused(bool paused);
extern void chud_scripting_set_fade(float fade, float time);
extern void scripted_camera_cinematic_stop(void);
extern void scripted_camera_set_cinematic(void);
extern void reset_shadow_apply_depth_bias(void);
extern void rasterizer_reset_global_z_planes(void);
extern void user_interface_update_toast_position(void);
extern unsigned long online_guide_delay_toasts(long milliseconds);
extern void sound_game_pause_handler(bool paused);
extern bool main_load_next_map_loading(void);
extern bool game_has_nonlocal_players(void);
extern bool game_is_campaign(void);
extern bool game_in_progress(void);
extern bool game_is_playback(void);
extern void projectiles_delete_all(void);
extern void scripting_game_sound_enable_ambience_details(bool enable);
extern void structures_context_cache_validate(void);
extern void havok_can_modify_state_allow(void);
extern void havok_can_modify_state_disallow(void);
extern long global_scenario_game_globals_index_get(void);
extern void rasterizer_quad_screenspace(int16_point2d const (&points)[4], unsigned long color, s_tag_reference const * tag_ref, short flags, bool use_alpha);
extern bool string_list_get_normal_string(long string_list_tag_index, long string_id, c_static_wchar_string<256> * out_string, bool * out_female);
extern bool user_interface_parse_string(e_controller_index controller, wchar_t * string, long max_length);
extern void interface_get_current_display_settings(short_rectangle2d * display_bounds, short_rectangle2d * safe_bounds, short_rectangle2d * title_safe_bounds, short_rectangle2d * window_bounds);
extern vector2d interface_get_aspect_ratio_scaling(void);
extern void interface_scale_rectangle2d_for_xenon_scaler(short_rectangle2d * rect, vector2d const * scale);
extern e_language get_current_language(void);
extern e_language get_map_language(void);
extern void chud_set_campaign_objective(wchar_t const * text, float duration);
extern void chud_set_campaign_objective(e_output_user_index output_user_index, wchar_t const * text, float duration);
extern void scripted_sound_predict(long sound_tag_index);
extern long cinematic_transition_fade_post_core_load(long tag_index);
extern bool object_mark(long object_index, s_object_marking_data * marking_data);
extern void object_detach(long object_index);
extern void object_attach_to_marker(long parent_index, long parent_marker, long child_index, long child_marker);
extern short object_get_markers_by_string_id(long object_index, long marker_name, object_marker * markers, short max_markers);
extern s_object_marking_data * object_marker_begin(s_object_marking_data * marking_data);
extern void object_marker_end(s_object_marking_data * marking_data);
extern bool cinematic_get_name_from_object_index(long object_index, char * buffer, long buffer_size);
extern void render_lightmap_shadows_enabled_dummy(void);

extern bool render_lightmap_shadows_enabled;
extern bool render_water_tessellation_enabled;
extern bool render_water_refraction_enabled;
extern float debug_game_speed;
extern bool g_run_game_scripts;
extern bool g_events_debug_render_enable;
extern bool g_terminal_render_enable;
extern rgb_color const * global_real_rgb_black;

extern void predict_shot_dialogue_by_frame(s_cinematic_scene * scene_ptr, long shot_index, long start_frame, long end_frame);
extern void predict_shot_dialogue(s_cinematic_scene * scene, long shot_index, long end_frame, c_tag_resource_collector * collector);
extern bool render_debug_show_4x3_bounds;
extern bool render_debug_pix_events;
extern unsigned long g_rasterizer_profile_pix_colors[];
extern bool cinematic_fade_active(void);
extern bool cinematic_fade_active_for_user_skip(void);

extern e_gamepad_button debug_director_get_camera_mode_change_button(void);
extern bool director_in_scripted_camera(void);
extern void director_script_camera(bool enable);
extern void director_set_mode(e_output_user_index output_user_index, e_director_mode mode);
extern void append_formatted_cinematic_shot_function_name(char * buffer, long buffer_size, char const * scene_name, long shot_index, bool flag);
extern void cinematic_print_cinematic_footer(char * buffer, long buffer_size, long unused, char const * tag_name, e_cinematic_channel_type channel_type, bool a, bool b, bool c);
extern bool hs_compile_and_evaluate(e_event_level level, char const * file_name, char const * expression, bool interactive);
extern bool scripted_camera_get_cinematic_data(long * out_a, long * out_b, long * out_frame);
extern void main_skip_cinematic(void);
extern void sound_set_cinematic_skip_fade(float fade);
extern bool director_debug_supress_black_screen(e_output_user_index user_index);
extern bool user_interface_global_string_get(long string_id, c_static_wchar_string<1024> * out_string);
extern bool string_list_get_interface_string(long string_list_tag_index, long string_id, c_static_wchar_string<1024> * out_string, bool * out_female);
extern long cinematic_globals_find_character_by_name(struct s_cinematics_globals_definition * globals, long character_name);
extern struct s_scene_shot_frame_constant const * scene_shot_get_frame_constants(struct s_scene_shot * shot, long frame_index);
extern bool cinematic_skip_ui_get_active(void);

extern long game_seconds_to_ticks_round(float seconds);
extern void chud_set_campaign_objective(wchar_t const * text, float duration);
extern void chud_set_campaign_objective(e_output_user_index output_user_index, wchar_t const * text, float duration);
extern void scripted_sound_predict(long sound_tag_index);
extern short scenario_object_name_index_from_string(scenario const * active_scenario, long name);
extern long object_index_from_name_index(short name_index);
extern void objects_copy_region_information_with_blacklist(long source_object_index, long dest_object_index, long * blacklist, long blacklist_count, bool reset);
extern void objects_copy_region_information(long source_object_index, long dest_object_index, bool reset);
extern void player_copy_object_appearance(long player_index, long object_index);
extern void vectors3d_from_euler_angles2d(vector3d * forward, vector3d * up, euler_angles2d const * angles);
extern void hs_scripting_kill_running_thread(long thread_index);
extern void set_debug_force_scripted_camera_disable(bool disable);
extern struct s_tag_resource * sound_definition_try_and_get_facial_animation_tag_resource(struct sound_definition * sound_def);
extern void predicted_resources_add_all_resources_from_object_definition(c_tag_resource_collector * collector, long object_tag_index);
extern void predicted_resources_try_to_add_resources_from_object_index(c_tag_resource_collector * collector, long object_index);
extern void cinematic_fade_in(float red, float green, float blue, long ticks);

/* ---------- globals */

long cinematic_skip_ui_last_active_time = NONE;
e_font_id g_cinematic_status_font_id = _subtitle_font;
bool g_cinematic_render_enable = true;
long cinematic_status_line_count;
bool g_enable_time_code;
bool g_debug_cinematic_controls_enable;
bool g_cinematic_debugging_enable;
bool g_cinematic_debugging_verbose_enable;
long g_letter_box_style;

__declspec(thread) s_cinematic_globals * cinematic_globals;
__declspec(thread) s_cinematic_globals_non_deterministic * cinematic_globals_non_deterministic;
__declspec(thread) s_cinematic_new_globals_definition * cinematic_new_globals;
__declspec(thread) s_cinematic_light_globals * cinematic_light_globals;

void __tls_set_g_cinematic_globals_allocator(void * new_address);
void __tls_set_g_cinematic_globals_non_deterministic_allocator(void * new_address);
void __tls_set_g_cinematic_new_globals_allocator(void * new_address);
void __tls_set_g_cinematic_light_globals_allocator(void * new_address);

t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_cinematic_globals_allocator> g_cinematic_globals_allocator;
t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_cinematic_globals_non_deterministic_allocator> g_cinematic_globals_non_deterministic_allocator;
t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_cinematic_new_globals_allocator> g_cinematic_new_globals_allocator;
t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_cinematic_light_globals_allocator> g_cinematic_light_globals_allocator;

c_status_line g_time_code_status_line[3];
c_stop_watch_template<c_game_time_stop_watch_traits> g_time_code_stopwatch(0, true);
c_stop_watch_template<c_rasterizer_frame_stop_watch_traits> g_time_code_reference_stopwatch(0, true);
c_stop_watch_template<c_default_stop_watch_traits> g_time_code_absolute_stopwatch(0, true);
s_cinematic_status_line cinematic_bottom_status_lines[2];
s_cinematic_status_line cinematic_top_status_line[2];

static struct
{
    long cinematic_hs_thread_index;
    bool looping;
    bool user_stopped;
    bool reserved_06;
    bool reserved_07;
    c_hs_compile_dump_cinematic_error_listener error_listener;
    bool debug_mode;
} cinematic_static_globals;

static long k_cinematic_prediction_time = 300;

/* ---------- private code */

void c_hs_compile_dump_cinematic_error_listener::handle_error(
    char const * file_name,
    long line_number,
    char const * error_message,
    char const * error_source,
    c_wrapped_array<char const> * line_text,
    char const * additional_info)
{
    if (strcmp(file_name, "auto_generated_cinematic_script") == 0)
    {
        s_file_reference type;
        create_report_file_reference(&type, "cinematic_errors.txt", true);
        if (!file_exists(&type))
        {
            file_create(&type);
        }
        unsigned long error_code = 0;
        if (file_open(&type, 6, &error_code))
        {
            {
                c_file_formatted_output out(&type);
                out.printf("[error][line %d] %s: %.*s\r\n", line_number, error_message, line_text->count(), line_text->get_elements());
            }
            file_close(&type);
        }
    }
}

static void subtitle_delete(void)
{
    memset(cinematic_globals_non_deterministic, 0, sizeof(s_cinematic_globals_non_deterministic));
}

static void subtitle_update(void)
{
#line 2047
    assert_tag_debug_untracked_jul_11_2011(2047, cinematic_globals_non_deterministic);
    bool expired = false;
    s_subtitle * subtitle = &cinematic_globals_non_deterministic->subtitle;
    if (subtitle->string != 0)
    {
        subtitle->current_duration -= game_tick_length();
        if (subtitle->current_duration <= 0.0f)
        {
            expired = true;
        }
    }
    if (expired)
    {
        subtitle_delete();
    }
}

static float subtitle_compute_alpha(s_subtitle const * subtitle)
{
    float alpha = 1.0f;
    if (subtitle->current_duration <= k_subtitle_fade_time)
    {
        alpha = subtitle->current_duration / k_subtitle_fade_time;
        alpha = pow(alpha, 1.9f);
    }
    return alpha;
}

static bool subtitle_should_render(void)
{
    bool should_render = false;
    e_language current_language = get_current_language();
    e_language map_language = get_map_language();
    for (e_controller_index controller = first_controller();
        controller != k_no_controller && !should_render;
        controller = next_controller(controller))
    {
        c_controller_interface * ctrl = controller_get(controller);
        if (ctrl->in_use())
        {
            c_player_profile_interface const * profile = ctrl->get_player_profile_interface();
            switch (profile->get_subtitle_setting())
            {
            case 1:
                should_render = true;
                break;
            case 0:
                should_render = (current_language != map_language);
                break;
            }
        }
    }
    return should_render;
}

static void subtitle_render(void)
{
    bool should_render = subtitle_should_render();
    if (should_render)
    {
        scenario * active_scenario = global_scenario_try_and_get();
        if (active_scenario != NULL && *reinterpret_cast<long const *>(reinterpret_cast<char const *>(active_scenario) + 0x650) != NONE)
        {
    long line_count = 0;
    c_rasterizer_draw_string draw_string;
    c_font_cache_mt_safe font_cache;
    char const * globals = (reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260)->count != 0)
        ? static_cast<char const *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260),
            0,
            sizeof(s_cinematic_globals_block_layout)))
        : NULL;
    draw_string.set_font(static_cast<e_font_id>(9));
    draw_string.set_justification(static_cast<e_text_justification>(2));
    draw_string.set_wrap_horizontally(true);
    long top_padding = draw_string.get_line_height();
    s_subtitle * subtitle = &cinematic_globals_non_deterministic->subtitle;
    short_rectangle2d globals_block;
    interface_get_current_display_settings(NULL, NULL, NULL, &globals_block);
    short_rectangle2d bounds;
    short_rectangle2d upper_bound;
    short_rectangle2d lower_bound;
    get_cinematic_bounds(&bounds, &upper_bound, &lower_bound);
    long const y_offset = 4;
    lower_bound.y0 += static_cast<short>(y_offset);
    lower_bound.x0 = PIN(lower_bound.x0, globals_block.x0, globals_block.x1);
    lower_bound.x1 = PIN(lower_bound.x1, globals_block.x0, globals_block.x1);
    lower_bound.y0 = PIN(lower_bound.y0, globals_block.y0, globals_block.y1);
    lower_bound.y1 = PIN(lower_bound.y1, globals_block.y0, globals_block.y1);
    if (globals != NULL)
    {
        float bounds_width = static_cast<float>(lower_bound.x1 - lower_bound.x0);
        lower_bound.x0 += *reinterpret_cast<float const *>(globals + 0x18) * bounds_width;
        lower_bound.x1 -= *reinterpret_cast<float const *>(globals + 0x1C) * bounds_width;
        float bounds_height = static_cast<float>(lower_bound.y1 - lower_bound.y0);
        lower_bound.y0 += *reinterpret_cast<float const *>(globals + 0x20) * bounds_height;
        lower_bound.y1 -= *reinterpret_cast<float const *>(globals + 0x24) * bounds_height;
    }
    bool ready = false;
    if (subtitle->string != 0)
    {
        c_static_wchar_string<1024> full_text;
        c_static_wchar_string<256> line_text;
        string_list_get_interface_string(
            *reinterpret_cast<long const *>(reinterpret_cast<char const *>(active_scenario) + 0x650),
            subtitle->string,
            &full_text,
            NULL);
        user_interface_parse_string(k_no_controller, full_text.get_buffer(), 1024);
        wchar_t segment_buffer[256];
        {
        long break_count = 0;
        long idx;
        for (idx = 0; idx < full_text.length() - 1; ++idx)
        {
            if (static_cast<wchar_t const *>(full_text)[idx] == L'|' && static_cast<wchar_t const *>(full_text)[idx + 1] == L'n')
            {
                ++break_count;
            }
        }
        long target_seg = static_cast<long>(
            (subtitle->total_duration < k_subtitle_fade_time + 0.0001f)
                ? static_cast<float>(break_count)
                : ((subtitle->total_duration - subtitle->current_duration) * static_cast<float>(break_count + 1)) / (subtitle->total_duration - k_subtitle_fade_time));
        long current_segment = 0;
        long src_index = 0;
        long output_index = 0;
        while (current_segment <= target_seg)
        {
            segment_buffer[output_index] = static_cast<wchar_t const *>(full_text)[src_index];
            ++src_index;
            ++output_index;
            if (src_index >= full_text.length() || output_index + 1 >= 256u)
            {
#line 2283
                vassert_tag_debug_untracked_jul_11_2011(2283, output_index < 256u, "Subtitle text line more than 255 characters.");
                segment_buffer[output_index] = 0;
                current_segment = target_seg + 1;
            }
            else if (src_index + 1 < full_text.length()
                && static_cast<wchar_t const *>(full_text)[src_index] == L'|'
                && static_cast<wchar_t const *>(full_text)[src_index + 1] == L'n')
            {
                ++current_segment;
                segment_buffer[output_index] = 0;
                output_index = 0;
                src_index += 2;
            }
        }
        line_text.set(segment_buffer);
        }
        ready = draw_string.precache_wchar_string(&font_cache, line_text);
        if (ready)
        {
            draw_string.set_bounds(&lower_bound);
            short_rectangle2d text_bounds;
            short_rectangle2d cursor_bounds;
            draw_string.compute_wchar_string_bounds(&font_cache, line_text, &text_bounds, &cursor_bounds);
            if (top_padding > 0)
            {
                long wrapped_lines = (text_bounds.y1 - text_bounds.y0) / top_padding;
                wrapped_lines = (wrapped_lines < 1) ? 1 : wrapped_lines;
                line_count += wrapped_lines;
            }
            else
            {
                line_count = 1;
            }
        }
        lower_bound.y0 = static_cast<short>(lower_bound.y1 - line_count * top_padding);
        if (ready)
        {
            float alpha = subtitle_compute_alpha(subtitle);
            argb_color color;
            color.red = 0.76078433f;
            color.green = 0.92941177f;
            color.blue = 1.0f;
            color.alpha = alpha;
            argb_color shadow_color;
            shadow_color.red = 0.0f;
            shadow_color.green = 0.0f;
            shadow_color.blue = 0.0f;
            shadow_color.alpha = alpha;
            if (globals != NULL)
            {
                color.rgb = *reinterpret_cast<rgb_color const *>(globals + 0x28);
                shadow_color.rgb = *reinterpret_cast<rgb_color const *>(globals + 0x34);
                if (subtitle->character != 0 && subtitle->character != -1)
                {
                    long char_index = cinematic_globals_find_character_by_name(
                        reinterpret_cast<struct s_cinematics_globals_definition *>(const_cast<char *>(globals)),
                        subtitle->character);
                    if (char_index != NONE)
                    {
                        char const * character = static_cast<char const *>(tag_block_get_element_with_size(
                            reinterpret_cast<s_tag_block const *>(globals + 0x40),
                            char_index,
                            0x1C));
#line 2358
                        vassert_tag_debug_untracked_jul_11_2011(2358, subtitle->character == *reinterpret_cast<long const *>(character), "subtitle->character_id==cinematic_character->character_name");
                        color.rgb = *reinterpret_cast<rgb_color const *>(character + 0x04);
                        shadow_color.rgb = *reinterpret_cast<rgb_color const *>(character + 0x10);
                    }
                }
            }
            draw_string.set_color_deprecated(&color, false);
            draw_string.set_shadow_color(&shadow_color);
            draw_string.set_bounds(&lower_bound);
            draw_string.draw(&font_cache, static_cast<wchar_t const *>(line_text));
        }
    }
        }
    }
}

static void subtitle_add(long string_id, float duration, long character)
{
    bool found = false;
    scenario * active_scenario = global_scenario_try_and_get();
    if (active_scenario != NULL)
    {
        c_static_wchar_string<256> buffer;
        string_list_get_normal_string(*reinterpret_cast<long const *>(reinterpret_cast<char const *>(active_scenario) + 0x650), string_id, &buffer, NULL);
        user_interface_parse_string(k_no_controller, buffer.get_buffer(), 256);
#line 2008
        vassert_tag_debug_untracked_jul_11_2011(2008, buffer.operator wchar_t const *(), "string");
        if (static_cast<wchar_t const *>(buffer)[0] != 0)
        {
            found = true;
        }
    }
    if (!found)
    {
        char const * name = string_id_get_string_const(string_id);
        if (name == NULL)
        {
            name = "";
        }
        generate_event(_event_warning, "subtitle: failed to find string %s", name);
    }
    if (found)
    {
        cinematic_globals_non_deterministic->subtitle.string = string_id;
        cinematic_globals_non_deterministic->subtitle.total_duration = duration + k_subtitle_fade_time;
        cinematic_globals_non_deterministic->subtitle.current_duration = cinematic_globals_non_deterministic->subtitle.total_duration;
        cinematic_globals_non_deterministic->subtitle.character = character;
    }
}

/* ---------- public code */

void __tls_set_g_cinematic_globals_allocator(void * new_address)
{
    cinematic_globals = static_cast<s_cinematic_globals *>(new_address);
}

void __tls_set_g_cinematic_globals_non_deterministic_allocator(void * new_address)
{
    cinematic_globals_non_deterministic = static_cast<s_cinematic_globals_non_deterministic *>(new_address);
}

void __tls_set_g_cinematic_new_globals_allocator(void * new_address)
{
    cinematic_new_globals = static_cast<s_cinematic_new_globals_definition *>(new_address);
}

void __tls_set_g_cinematic_light_globals_allocator(void * new_address)
{
    cinematic_light_globals = static_cast<s_cinematic_light_globals *>(new_address);
}

void cinematic_new_globals_initialize(void)
{
    cinematic_new_globals = static_cast<s_cinematic_new_globals_definition *>(
        g_cinematic_new_globals_allocator.reserve_memory("cinematic new globals", NULL, sizeof(s_cinematic_new_globals_definition), 0));
#line 362
    assert_tag_debug_untracked_jul_11_2011(362, cinematic_new_globals);
    memset(cinematic_new_globals, 0, sizeof(s_cinematic_new_globals_definition));

    cinematic_light_globals = static_cast<s_cinematic_light_globals *>(
        g_cinematic_light_globals_allocator.reserve_memory("cinematic light globals", NULL, sizeof(s_cinematic_light_globals), 0));
#line 366
    assert_tag_debug_untracked_jul_11_2011(366, cinematic_light_globals);
    memset(cinematic_light_globals, 0, sizeof(s_cinematic_light_globals));

    cinematic_new_globals->post_core_load_transition_tag_index = NONE;
    cinematic_new_globals->cinematic_tag_index = NONE;
    cinematic_new_globals->scene_tag_index = NONE;
    cinematic_static_globals.cinematic_hs_thread_index = NONE;
    cinematic_static_globals.looping = false;
    cinematic_static_globals.user_stopped = false;

    s_file_reference desc;
    create_report_file_reference(&desc, "cinematic_errors.txt", true);
    if (!file_exists(&desc))
    {
        file_create(&desc);
    }
    unsigned long error_code = 0;
    if (file_open(&desc, 2, &error_code))
    {
        {
            c_file_formatted_output out(&desc);
            out.printf("");
        }
        file_close(&desc);
    }

    if (!hs_compile_register_error_listener(&cinematic_static_globals.error_listener))
    {
        generate_event(_event_error, "hs:cinematics: Couldn't add cinematic error listener");
    }
}

void cinematic_initialize(void)
{
    cinematic_globals = static_cast<s_cinematic_globals *>(
        g_cinematic_globals_allocator.reserve_memory("cinematic globals", NULL, sizeof(s_cinematic_globals), 0));
    cinematic_globals_non_deterministic = static_cast<s_cinematic_globals_non_deterministic *>(
        g_cinematic_globals_non_deterministic_allocator.reserve_memory("cinematic globals non deterministic", NULL, sizeof(s_cinematic_globals_non_deterministic), 0));
#line 423
    assert_tag_debug_untracked_jul_11_2011(423, cinematic_globals);
    memset(cinematic_globals, 0, sizeof(s_cinematic_globals));
    cinematic_new_globals_initialize();
    status_lines_initialize(g_time_code_status_line, &g_enable_time_code, 3);
}

void cinematic_dispose(void)
{
    hs_compile_unregister_error_listener(&cinematic_static_globals.error_listener);
}

void cinematic_screen_effect_destroy_internal(long screen_effect_index)
{
    if (screen_effect_index >= 0 && screen_effect_index < k_cinematic_screen_effect_max)
    {
        cinematic_new_globals->screen_effects[screen_effect_index].scene_index = NONE;
        cinematic_new_globals->screen_effects[screen_effect_index].shot_index = NONE;
        cinematic_new_globals->screen_effects[screen_effect_index].screen_effect_index = NONE;
        cinematic_new_globals->screen_effects[screen_effect_index].start_time = NONE;
    }
}

void scripted_time_code_reset(void)
{
    if (g_time_code_stopwatch.paused())
    {
        g_time_code_stopwatch.stop();
        g_time_code_reference_stopwatch.stop();
        g_time_code_absolute_stopwatch.stop();
    }
    else
    {
        g_time_code_stopwatch.reset();
        g_time_code_reference_stopwatch.reset();
        g_time_code_absolute_stopwatch.reset();
    }
}

void scripted_time_code_start(bool start)
{
    if (start)
    {
        g_time_code_stopwatch.start();
        g_time_code_reference_stopwatch.start();
        g_time_code_absolute_stopwatch.start();
    }
    else
    {
        g_time_code_stopwatch.hold();
        g_time_code_reference_stopwatch.hold();
        g_time_code_absolute_stopwatch.hold();
    }
}

void scripted_time_code_show(bool show)
{
    g_enable_time_code = show;
}

void cinematic_initialize_for_new_map(void)
{
#line 449
    assert_tag_debug_untracked_jul_11_2011(449, cinematic_globals);
    memset(cinematic_globals, 0, sizeof(s_cinematic_globals));
    memset(cinematic_globals_non_deterministic, 0, sizeof(s_cinematic_globals_non_deterministic));
    memset(cinematic_new_globals, 0, sizeof(s_cinematic_new_globals_definition));
    memset(cinematic_light_globals, 0, sizeof(s_cinematic_light_globals));
    memset(cinematic_globals->active_titles, -1, sizeof(cinematic_globals->active_titles));
    cinematic_static_globals.cinematic_hs_thread_index = NONE;
    cinematic_new_globals->post_core_load_transition_tag_index = NONE;
    cinematic_new_globals->cinematic_tag_index = NONE;
    cinematic_new_globals->scene_tag_index = NONE;
    for (long i = 0; i < k_cinematic_screen_effect_max; ++i)
    {
        cinematic_screen_effect_destroy_internal(i);
    }
    scripted_time_code_reset();
    if (game_is_campaign() && hs_running_game_scripts() && !game_in_editor())
    {
        if ((*reinterpret_cast<unsigned short const *>(reinterpret_cast<char const *>(global_scenario_get()) + 2) & 0x40) != 0)
        {
            cinematic_fade_out(1.0f, 1.0f, 1.0f, 0);
        }
    }
}

void cinematic_dispose_from_old_map(void)
{
#line 486
    assert_tag_debug_untracked_jul_11_2011(486, cinematic_globals);
    cinematic_globals->cinematic_in_progress = false;
    cinematic_globals->cinematic_is_outro = false;
    cinematic_globals->cinematic_should_prefetch_next_level = false;
}

void cinematic_prepare_for_new_zone_set(unsigned long, unsigned long)
{
}

void cinematic_initialize_for_new_structure_bsp(unsigned long)
{
}

void cinematic_dispose_from_old_structure_bsp(unsigned long)
{
}

void cinematic_initialize_for_new_non_bsp_zone_set(s_game_non_bsp_zone_set const *)
{
}

void cinematic_dispose_from_old_non_bsp_zone_set(s_game_non_bsp_zone_set const *)
{
}

void cinematic_skip_stop(void)
{
    cinematic_globals->cinematic_skip_in_progress = false;
}

void cinematic_skip_start(void)
{
    cinematic_globals->cinematic_skip_in_progress = true;
}

void cinematic_load_from_game_state(long flags)
{
    if ((flags & 0x10) != 0 || (flags & 0x20) != 0 || (flags & 0x80) != 0)
    {
        if (cinematic_new_globals->post_core_load_transition_tag_index != NONE)
        {
            cinematic_transition_fade_post_core_load(cinematic_new_globals->post_core_load_transition_tag_index);
            cinematic_new_globals->post_core_load_transition_tag_index = NONE;
        }
    }
    if ((flags & 0x80) != 0)
    {
        cinematic_skip_stop();
    }
}

void cinematic_skip_ui_set_active(bool active)
{
    if (active)
    {
        if (!cinematic_globals->cinematic_fade_active_for_user_skip)
        {
            cinematic_skip_ui_last_active_time = game_time_get();
        }
    }
    else
    {
        cinematic_skip_ui_last_active_time = NONE;
    }
}

void cinematic_start(void)
{
    object_set_custom_animations_prevent_lipsync_head_movement(true);
    object_set_custom_animations_hold_on_last_frame(true);
    player_input_enable(false);
    ai_globals_dialogue_enable(false);
    if (g_cinematic_debugging_enable)
    {
        g_run_game_scripts = true;
    }
    cinematic_globals->cinematic_in_progress = true;
    projectiles_delete_all();
    game_pvs_enable_scripted_camera_pvs();
    scripting_game_sound_enable_ambience_details(true);
    chud_scripting_set_fade(0.0f, 0.0f);
    incident_set_paused(true);
    render_water_tessellation_enabled = false;
    render_water_refraction_enabled = false;
    reset_shadow_apply_depth_bias();
    game_is_playback();
    user_interface_update_toast_position();
    scripted_camera_set_cinematic();
    cinematic_skip_ui_set_active(false);
}

void cinematic_stop(void)
{
    object_set_custom_animations_prevent_lipsync_head_movement(false);
    object_set_custom_animations_hold_on_last_frame(false);
    game_pvs_clear_scripted_camera_pvs();
    player_input_enable(true);
    ai_globals_dialogue_enable(true);
    cinematic_globals->cinematic_in_progress = false;
    cinematic_skip_ui_set_active(false);
    incident_set_paused(false);
    chud_scripting_set_fade(1.0f, 0.0f);
    rasterizer_reset_global_z_planes();
    scripted_camera_cinematic_stop();
    cinematic_destroy();
    render_lightmap_shadows_enabled = true;
    render_water_tessellation_enabled = true;
    render_water_refraction_enabled = true;
    reset_shadow_apply_depth_bias();
    user_interface_update_toast_position();
    unsigned long result = online_guide_delay_toasts(0);
    if (result != 0)
    {
        generate_event(_event_error, "online_guide_delay_toasts failed with error %d", result);
    }
    if (g_debug_cinematic_controls_enable)
    {
        debug_game_speed = 1.0f;
    }
}

void cinematic_game_pause_handler(bool paused)
{
    if (paused)
    {
        if (cinematic_in_progress())
        {
            online_guide_delay_toasts(0);
            sound_game_pause_handler(paused);
        }
    }
    else
    {
        sound_game_pause_handler(paused);
    }
}

bool cinematic_can_be_skipped(void)
{
#line 754
    vassert_tag_debug_untracked_jul_11_2011(754, game_is_campaign(), "Don't test for cinematic skip outside of campaign!");
    bool can_skip = cinematic_globals->cinematic_skip_in_progress;
    if (can_skip && cinematic_globals->cinematic_is_outro)
    {
        if (game_has_nonlocal_players())
        {
            unsigned short flags = *reinterpret_cast<unsigned short const *>(reinterpret_cast<char const *>(global_scenario_get()) + 2);
            if ((flags & 0x200) != 0)
            {
                can_skip = false;
            }
            else
            {
                can_skip = true;
            }
        }
        else
        {
            can_skip = !main_load_next_map_loading();
        }
    }
    return can_skip;
}

bool cinematic_suppressing_bsp_object_creation(void)
{
    return cinematic_globals->cinematic_suppress_bsp_object_creation;
}

void cinematic_show_letterbox(bool show)
{
    cinematic_globals->letter_box = show;
}

void cinematic_show_letterbox_immediate(bool show)
{
    cinematic_globals->letter_box = show;
    cinematic_globals->letter_box_amount = show ? 1.0f : 0.0f;
}

void cinematic_outro_start(void)
{
    cinematic_globals->cinematic_is_outro = true;
}

void cinematic_prefetch_next_level_start(void)
{
    cinematic_globals->cinematic_should_prefetch_next_level = true;
}

bool cinematic_should_prefetch_next_level(void)
{
    return game_in_progress() && cinematic_globals != NULL && cinematic_globals->cinematic_should_prefetch_next_level;
}

void draw_quad(short_rectangle2d const * rect, unsigned long color)
{
#line 879
    assert_tag_debug_untracked_jul_11_2011(879, rect!=NULL);
    if ((color >> 24) != 0)
    {
        int16_point2d points[4];
        points[0].x = rect->x0;
        points[0].y = rect->y0;
        points[1].x = rect->x1;
        points[1].y = rect->y0;
        points[2].x = rect->x1;
        points[2].y = rect->y1;
        points[3].x = rect->x0;
        points[3].y = rect->y1;
        rasterizer_quad_screenspace(points, color, NULL, 0, false);
    }
}

void cinematic_set_title(short title_index)
{
    cinematic_set_title_delayed(title_index, 0.0f);
}

void cinematic_force_title(short title_index)
{
    cinematic_globals->active_titles[0].title_index = title_index;
    cinematic_globals->active_titles[0].title_timer = 0;
}

void cinematic_scripting_suppress_bsp_object_creation(bool suppress)
{
    cinematic_globals->cinematic_suppress_bsp_object_creation = suppress;
}

void cinematic_move_attached_objects(long parent_object_index, long old_marker_name, long new_object_index, long new_marker_name)
{
    if (parent_object_index != NONE)
    {
        object_marker marker;
        if (object_get_markers_by_string_id(parent_object_index, old_marker_name, &marker, 1) == 1)
        {
            object_datum * world = static_cast<object_datum *>(object_get_and_verify_type(parent_object_index, -1));
            long params = world->object.first_child_object_index;
            s_object_marking_data region;
            s_object_marking_data * marking = object_marker_begin(&region);
            while (params != NONE)
            {
                object_datum * target = static_cast<object_datum *>(object_get_and_verify_type(params, -1));
                long next_child_index = target->object.next_object_index;
                if (object_mark(params, marking) && target->object.parent_node_index == marker.node_index)
                {
                    object_detach(params);
                    object_attach_to_marker(parent_object_index, new_object_index, params, new_marker_name);
                }
                params = next_child_index;
            }
            object_marker_end(marking);
        }
    }
}

float cinematic_get_fade_amount(void)
{
    float t = static_cast<float>(game_time_get() - cinematic_globals->cinematic_fade_start_time)
        / static_cast<float>(cinematic_globals->cinematic_fade_stop_time - cinematic_globals->cinematic_fade_start_time);
    return PIN(t, 0.0f, 1.0f);
}

void cinematic_get_default_chapter_title_bounds(short_rectangle2d * bounds)
{
    long const top_bottom_margin = 40;
    long const right_margin = 25;
    long const width = 50;
    interface_get_current_display_settings(NULL, NULL, bounds, NULL);
    bounds->x0 += static_cast<short>(top_bottom_margin);
    bounds->x1 -= static_cast<short>(top_bottom_margin);
    bounds->y0 = bounds->y1 - static_cast<short>(width) - static_cast<short>(right_margin);
    bounds->y1 -= static_cast<short>(right_margin);
}

bool cinematic_in_progress(void)
{
    bool in_progress = false;
    if (cinematic_globals != NULL)
    {
        in_progress = cinematic_globals->cinematic_in_progress;
    }
    return in_progress;
}

bool cinematic_skip_in_progress(void)
{
    bool skip_in_progress = false;
    if (cinematic_globals != NULL)
    {
        skip_in_progress = cinematic_globals->cinematic_skip_in_progress;
    }
    return skip_in_progress;
}

long cinematic_get_tag_index(void)
{
    long tag_index = NONE;
    if (cinematic_new_globals != NULL)
    {
        tag_index = cinematic_new_globals->cinematic_tag_index;
    }
    return tag_index;
}

void cinematic_clear_letterbox_bars(bool clear_depth)
{
    short_rectangle2d bottom;
    short_rectangle2d root;
    short_rectangle2d end;
    get_cinematic_bounds_screen_space(&end, &bottom, &root);
    unsigned long clear_flags = 1;
    if (clear_depth)
    {
        clear_flags |= 2;
    }
    if ((bottom.x1 - bottom.x0) > 0 && (bottom.y1 - bottom.y0) > 0)
    {
        c_rasterizer_states::set_viewport(bottom, 0.0f, 1.0f);
        c_rasterizer_states::set_scissor_rect(&bottom);
        c_rasterizer::clear(clear_flags, 0, 1.0f, 0);
    }
    if ((root.x1 - root.x0) > 0 && (root.y1 - root.y0) > 0)
    {
        c_rasterizer_states::set_viewport(root, 0.0f, 1.0f);
        c_rasterizer_states::set_scissor_rect(&root);
        c_rasterizer::clear(clear_flags, 0, 1.0f, 0);
    }
    c_rasterizer_states::restore_last_viewport();
    c_rasterizer_states::restore_last_scissor_rect();
}

float cinematic_get_letterbox_coverage(void)
{
    short_rectangle2d title_safe;
    interface_get_current_display_settings(NULL, NULL, &title_safe, NULL);
    float bar_fraction = 0.0f;
    float global = c_rasterizer::get_is_widescreen() ? 1.7777778f : 1.3333334f;
    switch (g_letter_box_style)
    {
    case _letter_box_academy:
        bar_fraction = (((1.0f - (global / 1.85f)) > 0.0f) ? (1.0f - (global / 1.85f)) : 0.0f) / 2.0f;
        break;
    case _letter_box_anamorphic_scope:
        bar_fraction = (((1.0f - (global / 2.35f)) > 0.0f) ? (1.0f - (global / 2.35f)) : 0.0f) / 2.0f;
        break;
    default:
        bar_fraction = (((1.0f - (global / 1.7777778f)) > 0.0f) ? (1.0f - (global / 1.7777778f)) : 0.0f) / 2.0f;
        break;
    }
    bar_fraction *= cinematic_globals->letter_box_amount;
    return bar_fraction;
}

void cinematic_debug_camera_control_update(void)
{
    e_input_user_index input_user = player_mapping_first_active_input_user();
    long player_index = (input_user != k_input_user_none) ? player_mapping_get_player_by_input_user(input_user) : NONE;
    if (player_index != NONE && cinematic_new_globals->cinematic_tag_index != NONE && g_debug_cinematic_controls_enable)
    {
        e_controller_index controller = player_mapping_get_input_controller(player_index);
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
        if (controller != k_no_controller && !camera_input_inhibited(controller))
        {
            if (*reinterpret_cast<short const *>(reinterpret_cast<char const *>(cinematic) + 0x2C) != _cinematic_channel_type_vignette || cinematic_get_debug_mode())
            {
                s_game_input_state * input_state;
                input_abstraction_get_input_state(controller, &input_state);
                if (!cinematic_static_globals.user_stopped)
                {
                    debug_game_speed = 1.0f;
                }
                if (input_state->abstract_gamepad_buttons[0].down_amount() > 0.0f)
                {
                    debug_game_speed = 1.0f + (-1.0f) * input_state->abstract_gamepad_buttons[0].down_amount();
                }
                if (input_state->abstract_gamepad_buttons[1].down_amount() > 0.0f)
                {
                    debug_game_speed = 4.0f * input_state->abstract_gamepad_buttons[1].down_amount();
                }
                if (input_state->abstract_gamepad_buttons[13].down_frames() > 0)
                {
                    input_state->abstract_gamepad_buttons[13].latch();
                    bool enabled = !g_cinematic_render_enable;
                    *console_status_render = enabled;
                    g_events_debug_render_enable = enabled;
                    g_terminal_render_enable = enabled;
                    g_cinematic_render_enable = enabled;
                    g_cinematic_debugging_enable = true;
                }
                if (input_state->abstract_gamepad_buttons[9].down_frames() > 0)
                {
                    input_state->abstract_gamepad_buttons[9].latch();
                    cinematic_static_globals.looping = !cinematic_static_globals.looping;
                    c_static_string<1024> client;
                    if (cinematic_static_globals.looping && cinematic_new_globals->scene_tag_index != NONE)
                    {
                        s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
                        char finish[50];
                        csnzprintf(finish, sizeof(finish), "");
                        append_formatted_cinematic_shot_function_name(
                            finish,
                            sizeof(finish),
                            string_id_get_string_const(*reinterpret_cast<long const *>(scene)),
                            cinematic_new_globals->shot_index,
                            false);
                        client.print("begin (loop_clear) (loop_it {(%s)})", finish);
                        cinematic_print("Looping shot");
                    }
                    else
                    {
                        s_cinematic_tag_layout * cine = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
                        client.print("begin (loop_clear) (loop_it {(%s_debug)})", string_id_get_string_const(cine->name));
                        cinematic_print("Looping cinematic");
                    }
                    if (!hs_compile_and_evaluate(static_cast<e_event_level>(0), "auto_generated_cinematic_script", client.get_string(), false))
                    {
                        generate_event(_event_error, "hs_compile_and_evaluate failed.");
                    }
                }
                if (input_state->abstract_gamepad_buttons[11].down_frames() > 0)
                {
                    input_state->abstract_gamepad_buttons[11].latch();
                    if (fabs(debug_game_speed - 0.0f) >= 0.0001f)
                    {
                        debug_game_speed = 0.0f;
                        cinematic_static_globals.user_stopped = true;
                    }
                    else
                    {
                        debug_game_speed = 1.0f;
                        cinematic_static_globals.user_stopped = false;
                    }
                }
                if (input_state->abstract_gamepad_buttons[3].down_amount() > 0.0f)
                {
                    input_state->abstract_gamepad_buttons[3].latch();
                    debug_game_speed = 1.0f;
                    cinematic_static_globals.user_stopped = true;
                }
                if (debug_director_should_camera_mode_change(input_state))
                {
                    input_state->abstract_gamepad_buttons[debug_director_get_camera_mode_change_button()].latch();
                    if (director_in_scripted_camera())
                    {
                        e_output_user_index slot = player_mapping_first_active_output_user();
                        director_script_camera(false);
                        if (slot >= 0 && slot < 4)
                        {
                            director_set_mode(slot, static_cast<e_director_mode>(3));
                        }
                        set_debug_force_scripted_camera_disable(true);
                    }
                    else
                    {
                        set_debug_force_scripted_camera_disable(false);
                        director_script_camera(true);
                    }
                }
                if (input_state->abstract_gamepad_buttons[10].down_frames() > 0)
                {
                    input_state->abstract_gamepad_buttons[10].latch();
                    s_cinematic_tag_layout * cine;
                    c_static_string<1024> client;
                    cine = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
                    client.print("begin (loop_clear)");
                    cinematic_print_cinematic_footer(
                        client.get_buffer(),
                        1024,
                        NONE,
                        tag_get_name(cinematic_new_globals->cinematic_tag_index),
                        static_cast<e_cinematic_channel_type>(*reinterpret_cast<short const *>(reinterpret_cast<char const *>(cine) + 0x2C)),
                        true,
                        true,
                        true);
                    client.append(" (cinematic_reset) (fade_in 0 0 0 0)");
                    if (!hs_compile_and_evaluate(static_cast<e_event_level>(0), "auto_generated_cinematic_script", client.get_string(), false))
                    {
                        generate_event(_event_error, "hs_compile_and_evaluate failed.");
                    }
                }
            }
        }
    }
}

void cinematic_update(void)
{
    subtitle_update();
    if (cinematic_globals != NULL)
    {
        scenario * tail = global_scenario_get();
        if (cinematic_globals->letter_box || cinematic_globals->letter_box_amount > 0.0f)
        {
            if (cinematic_globals->letter_box)
            {
                cinematic_globals->letter_box_amount += game_tick_length();
                cinematic_globals->letter_box_amount = (cinematic_globals->letter_box_amount > 1.0f) ? 1.0f : cinematic_globals->letter_box_amount;
            }
            else
            {
                cinematic_globals->letter_box_amount -= game_tick_length();
                cinematic_globals->letter_box_amount = (cinematic_globals->letter_box_amount > 0.0f) ? cinematic_globals->letter_box_amount : 0.0f;
            }
        }
        for (long i = 0; i < 4; ++i)
        {
            s_cinematic_title_datum * sector = &cinematic_globals->active_titles[i];
            if (sector->title_index >= 0 && sector->title_index < reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tail) + 0x498)->count)
            {
                char const * child = static_cast<char const *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tail) + 0x498),
                    sector->title_index,
                    sizeof(s_cutscene_title_layout)));
                sector->title_timer += 1;
                if (game_ticks_to_seconds(static_cast<float>(sector->title_timer))
                    >= *reinterpret_cast<float const *>(child + 0x28) + *reinterpret_cast<float const *>(child + 0x2C))
                {
                    sector->title_index = NONE;
                    sector->title_timer = NONE;
                }
            }
        }
    }
    if (g_enable_time_code)
    {
        long long node = g_time_code_reference_stopwatch.total_elapsed_time_in_cycles() * c_stop_watch_template<c_game_time_stop_watch_traits>::cycles_per_second();
        long long low = g_time_code_stopwatch.total_elapsed_time_in_cycles() * c_stop_watch_template<c_rasterizer_frame_stop_watch_traits>::cycles_per_second();
        long long array = node - low;
        float saved = c_stop_watch_template<c_rasterizer_frame_stop_watch_traits>::cycles_to_seconds(array);
        status_line_printf(&g_time_code_status_line[0], "TIME CODE: %d", static_cast<long>(g_time_code_stopwatch.total_elapsed_time_in_cycles()));
        status_line_printf(&g_time_code_status_line[1], "TIME CODE DRIFT: %.2f", saved);
    }
    if (cinematic_in_progress() && cinematic_new_globals->cinematic_tag_index != NONE && cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene_layout * span = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        long const table = 15;
        if (cinematic_new_globals->shot_index >= 0 && cinematic_new_globals->shot_index < span->shot_count)
        {
            s_scene_shot_layout * record = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(&span->shot_count),
                cinematic_new_globals->shot_index,
                sizeof(s_scene_shot_layout)));
            long list;
            scripted_camera_get_cinematic_data(NULL, NULL, &list);
            long head = table - (record->camera_frame_count - list);
            predict_shot_dialogue_by_frame(
                reinterpret_cast<s_cinematic_scene *>(span),
                cinematic_new_globals->shot_index,
                list,
                list + table);
            if (head > 0)
            {
                iterate_future_shots(head, &predict_shot_dialogue, NULL);
            }
        }
    }
    if (game_time_get() > cinematic_globals->cinematic_fade_stop_time && cinematic_fade_active_for_user_skip())
    {
        main_skip_cinematic();
        sound_set_cinematic_skip_fade(1.0f - cinematic_get_fade_amount());
    }
    if (cinematic_in_progress() && cinematic_new_globals->cinematic_tag_index != NONE)
    {
        long map = scenario_get_cinematic_index(global_scenario_index_get(), cinematic_new_globals->cinematic_tag_index);
        if (map != NONE)
        {
            long local = scenario_zone_set_index_get();
            unsigned long required_mask = scenario_zone_set_cinematic_zone_required_mask_get(local);
            s_scenario_cinematic_reference * min_val = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(
                &global_scenario_get()->cinematics,
                map,
                sizeof(s_scenario_cinematic_reference)));
            if ((required_mask & (1u << map)) == 0)
            {
                if (!reinterpret_cast<c_flags_no_init<e_cinematic_reference_flags, unsigned char, k_number_of_cinematic_reference_flags> const *>(&min_val->flags)->test(_cinematic_reference_flag_reverts_when_skipped_bit))
                {
                    generate_event(_event_error, "Cinematic is not attached to the current zone set");
                }
            }
        }
    }
}

void cinematic_render(bool render_letterbox, bool render_ui)
{
    static long separation = profiler_add_new_definition("cinematic_render", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1565);
    c_profile_instance profile(separation);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[0], "cinematic_render");
    }
    if (cinematic_globals != NULL)
    {
        if (render_debug_show_4x3_bounds && c_rasterizer::get_is_widescreen())
        {
            short_rectangle2d succeeded;
            short_rectangle2d group;
            short_rectangle2d bounds;
            short_rectangle2d info;
            short_rectangle2d lookup;
            get_cinematic_bounds(&bounds, &info, &lookup);
            float border_width = 0.125f;
            succeeded.x0 = succeeded.y0 = 0;
            succeeded.y1 = lookup.y1;
            succeeded.x1 = static_cast<short>(static_cast<float>(bounds.x1 - bounds.x0) * border_width);
            group.x1 = bounds.x1;
            group.y0 = 0;
            group.y1 = bounds.y1;
            group.x0 = static_cast<short>(static_cast<float>(bounds.x1) - static_cast<float>(bounds.x1 - bounds.x0) * border_width);
            draw_quad(&succeeded, 0xFF000000);
            draw_quad(&group, 0xFF000000);
        }
        if (render_letterbox && cinematic_globals->letter_box_amount > 0.0f)
        {
            short_rectangle2d bounds;
            short_rectangle2d info;
            short_rectangle2d lookup;
            unsigned long extent = 0xFF000000;
            get_cinematic_bounds(&bounds, &info, &lookup);
            draw_quad(&info, extent);
            draw_quad(&lookup, extent);
        }
        if (!director_debug_supress_black_screen(player_mapping_first_active_output_user()))
        {
            argb_color dest = cinematic_globals->cinematic_fade_color;
            if (cinematic_fade_active())
            {
                if (cinematic_globals->cinematic_fade_in)
                {
                    dest.alpha = 1.0f - cinematic_get_fade_amount();
                }
                else
                {
                    dest.alpha = cinematic_get_fade_amount();
                }
            }
            short_rectangle2d gap;
            interface_get_current_display_settings(NULL, NULL, &gap, NULL);
            draw_quad(&gap, real_argb_color_to_pixel32(&dest));
        }
        if (render_ui)
        {
            for (long i = 0; i < 4; ++i)
            {
                s_cinematic_title_datum * layer = &cinematic_globals->active_titles[i];
                if (layer->title_index != NONE)
                {
                    char const * token = static_cast<char const *>(tag_block_get_element_with_size(
                        reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x498),
                        layer->title_index,
                        sizeof(s_cutscene_title_layout)));
                    long cached = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x4C0);
                    if (cached != NONE)
                    {
                        c_rasterizer_draw_string limit;
                        c_static_wchar_string<256> text;
                        c_font_cache_mt_safe font_cache_scope;
                        string_list_get_normal_string(cached, *reinterpret_cast<long const *>(token), &text, NULL);
                        limit.set_font(static_cast<e_font_id>(*reinterpret_cast<short const *>(token + 0x18)));
                        bool magnitude = limit.precache_wchar_string(&font_cache_scope, text);
                        if (magnitude)
                        {
                            float chapter_alpha = 1.0f;
                            short_rectangle2d display_rect;
                            interface_get_current_display_settings(NULL, NULL, &display_rect, NULL);
                            long left_margin = static_cast<long>(static_cast<float>(display_rect.x1 - display_rect.x0) * 0.15f * 0.5f);
                            long inset_y = static_cast<long>(static_cast<float>(display_rect.y1 - display_rect.y0) * 0.10f * 0.5f);
                            inset_rectangle2d(&display_rect, static_cast<short>(left_margin), static_cast<short>(inset_y));
                            short_rectangle2d right;
                            interface_get_current_display_settings(NULL, NULL, &right, NULL);
                            short_rectangle2d draw_rect;
                            draw_rect.x0 = static_cast<short>(*reinterpret_cast<float const *>(token + 0x04) * static_cast<float>(right.x1 - right.x0));
                            draw_rect.x1 = static_cast<short>(*reinterpret_cast<float const *>(token + 0x08) * static_cast<float>(right.x1 - right.x0));
                            draw_rect.y0 = static_cast<short>(*reinterpret_cast<float const *>(token + 0x0C) * static_cast<float>(right.y1 - right.y0));
                            draw_rect.y1 = static_cast<short>(*reinterpret_cast<float const *>(token + 0x10) * static_cast<float>(right.y1 - right.y0));
                            draw_rect.x0 = PIN(draw_rect.x0, display_rect.x0, display_rect.x1);
                            draw_rect.x1 = PIN(draw_rect.x1, display_rect.x0, display_rect.x1);
                            draw_rect.y0 = PIN(draw_rect.y0, display_rect.y0, display_rect.y1);
                            draw_rect.y1 = PIN(draw_rect.y1, display_rect.y0, display_rect.y1);
                            if (draw_rect.x1 == draw_rect.x0 || draw_rect.y1 == draw_rect.y0)
                            {
                                cinematic_get_default_chapter_title_bounds(&draw_rect);
                                draw_rect.x0 = PIN(draw_rect.x0, display_rect.x0, display_rect.x1);
                                draw_rect.x1 = PIN(draw_rect.x1, display_rect.x0, display_rect.x1);
                                draw_rect.y0 = PIN(draw_rect.y0, display_rect.y0, display_rect.y1);
                                draw_rect.y1 = PIN(draw_rect.y1, display_rect.y0, display_rect.y1);
                            }
                            float stack = game_ticks_to_seconds(static_cast<float>(layer->title_timer));
                            if (stack < *reinterpret_cast<float const *>(token + 0x24))
                            {
                                chapter_alpha = stack / *reinterpret_cast<float const *>(token + 0x24);
                            }
                            else if (stack > *reinterpret_cast<float const *>(token + 0x28))
                            {
                                chapter_alpha = 1.0f - (stack - *reinterpret_cast<float const *>(token + 0x28)) / *reinterpret_cast<float const *>(token + 0x2C);
                            }
                            chapter_alpha = PIN(chapter_alpha, 0.0f, 1.0f);
                            argb_color depth;
                            pixel32_to_real_rgb_color(*reinterpret_cast<unsigned long const *>(token + 0x1C), &depth.rgb);
                            if (fabs(depth.red - 1.0f) < 0.0001f
                                && fabs(depth.green - 1.0f) < 0.0001f
                                && fabs(depth.blue - 1.0f) < 0.0001f)
                            {
                                depth.red = (depth.red > 0.8f) ? 0.8f : depth.red;
                                depth.green = (depth.green > 0.8f) ? 0.8f : depth.green;
                                depth.blue = (depth.blue > 0.8f) ? 0.8f : depth.blue;
                            }
                            argb_color shadow;
                            pixel32_to_real_rgb_color(*reinterpret_cast<unsigned long const *>(token + 0x20), &shadow.rgb);
                            depth.alpha = chapter_alpha;
                            shadow.alpha = chapter_alpha;
                            switch (*reinterpret_cast<unsigned short const *>(token + 0x16))
                            {
                            case 1:
                                limit.set_center_vertically(false);
                                limit.set_align_bottom_vertically(false);
                                break;
                            case 2:
                                limit.set_center_vertically(true);
                                break;
                            case 0:
                            case 3:
                                limit.set_align_bottom_vertically(true);
                                break;
                            }
                            limit.set_justification(static_cast<e_text_justification>(*reinterpret_cast<short const *>(token + 0x14)));
                            limit.set_wrap_horizontally(true);
                            limit.set_color_deprecated(&depth, false);
                            limit.set_shadow_color(&shadow);
                            limit.set_bounds(&draw_rect);
                            limit.draw(&font_cache_scope, static_cast<wchar_t const *>(text));
                        }
                    }
                }
            }
        }
    }
    if (cinematic_skip_ui_get_active())
    {
        c_static_wchar_string<1024> config;
        if (user_interface_global_string_get(1195, &config))
        {
            c_rasterizer_draw_string limit;
            c_font_cache_mt_safe owner;
            bool magnitude = limit.precache_wchar_string(&owner, config.get_string());
            if (magnitude)
            {
                short_rectangle2d bounds;
                interface_get_current_display_settings(NULL, NULL, NULL, &bounds);
                bounds.y1 = static_cast<short>(bounds.y0 + 200);
                limit.set_bounds(&bounds);
                limit.set_font(static_cast<e_font_id>(6));
                limit.draw(&owner, config.get_string());
            }
        }
    }
    subtitle_render();
    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

void cinematic_set_frame_status(long scene_tag_index, long frame_index, long shot_index, long shot_frame_index, long overage)
{
    char const * base = tag_get_name(scene_tag_index);
    char const * prefix = "cinematics\\ubercam_exports\\";
    base = (strstr(base, prefix) != NULL) ? (strstr(base, prefix) + strlen(prefix)) : base;
    cinematic_top_status_line[0].text.print("SCENE: %s", base);
    long override_val = frame_index;
    long seconds = override_val / 30;
    long minutes = seconds / 60;
    override_val %= 30;
    seconds %= 60;
    minutes %= 60;
    cinematic_top_status_line[1].text.print(
        "TIME: %.2d:%.2d:%.2d SHOT: %d FRAME: %.3d OVERAGE: %d",
        minutes,
        seconds,
        override_val,
        shot_index + 1,
        shot_frame_index + 1,
        overage);
    if (g_cinematic_debugging_verbose_enable && scene_tag_index != NONE)
    {
        s_cinematic_scene_layout * stream = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', scene_tag_index));
        if (shot_index != NONE)
        {
            s_scene_shot_layout * entry = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(&stream->shot_count),
                shot_index,
                sizeof(s_scene_shot_layout)));
            if (shot_frame_index != NONE && shot_frame_index >= 0 && shot_frame_index < entry->camera_frame_count)
            {
                s_scene_shot_frame_constant const * last = scene_shot_get_frame_constants(
                    reinterpret_cast<struct s_scene_shot *>(entry),
                    shot_frame_index);
                cinematic_top_status_line[1].text.append_print(
                    " FOV: %f",
                    (k_radians_to_degrees * 2.0f) * atan(
                        ((reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260)->count != 0)
                            ? static_cast<s_cinematic_globals_block_layout *>(tag_block_get_element_with_size(
                                reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260),
                                0,
                                sizeof(s_cinematic_globals_block_layout)))
                            : NULL)->film_aperture
                        / (2.0f * *reinterpret_cast<float const *>(reinterpret_cast<char const *>(last) + 0x04))));
            }
        }
    }
}

void cinematic_status_draw(void)
{
    if (g_cinematic_debugging_enable)
    {
        long const secondary = 10;
        float const server = 1.0f;
        if (cinematic_new_globals->scene_tag_index != NONE && g_cinematic_render_enable)
        {
            for (long i = 0; i < 2u; ++i)
            {
                c_rasterizer_draw_string high;
                c_font_cache_mt_safe kind;
                high.set_font(g_cinematic_status_font_id);
                high.set_justification(static_cast<e_text_justification>(1));
                long element = high.get_line_height();
                short_rectangle2d pair;
                interface_get_current_display_settings(NULL, NULL, NULL, &pair);
                pair.y0 += element * i + secondary;
                pair.y1 = static_cast<short>(pair.y0 + element);
                pair.x1 -= static_cast<short>(secondary);
                high.set_bounds(&pair);
                argb_color default_val = *global_real_argb_black;
                default_val.alpha = 1.0f;
                high.set_shadow_color(&default_val);
                argb_color cluster = *global_real_argb_yellow;
                cluster.alpha = 1.0f;
                high.set_color(&cluster);
                high.draw(&kind, cinematic_top_status_line[i].text.get_string());
            }
            for (long i = 0; i < cinematic_status_line_count; ++i)
            {
                float max_val = static_cast<float>(game_time_get() - cinematic_bottom_status_lines[i].display_time_start) / 30.0f;
                if (max_val < server)
                {
                    c_rasterizer_draw_string high;
                    c_font_cache_mt_safe kind;
                    high.set_font(g_cinematic_status_font_id);
                    high.set_justification(static_cast<e_text_justification>(1));
                    long element = high.get_line_height();
                    short_rectangle2d pair;
                    interface_get_current_display_settings(NULL, NULL, NULL, &pair);
                    pair.y1 = pair.y1 - element * i;
                    pair.y1 -= static_cast<short>(secondary);
                    pair.y0 = static_cast<short>(pair.y1 - element);
                    pair.x1 -= static_cast<short>(secondary);
                    high.set_bounds(&pair);
                    float line_alpha = (server - max_val < 1.0f) ? (server - max_val) : 1.0f;
                    argb_color default_val = *global_real_argb_black;
                    default_val.alpha = line_alpha;
                    high.set_shadow_color(&default_val);
                    argb_color status_color = *global_real_argb_yellow;
                    status_color.alpha = line_alpha;
                    high.set_color(&status_color);
                    high.draw(&kind, cinematic_bottom_status_lines[i].text.get_string());
                }
            }
        }
    }
}

void get_cinematic_bounds(short_rectangle2d * bounds, short_rectangle2d * upper_bound, short_rectangle2d * lower_bound)
{
    short_rectangle2d step;
    interface_get_current_display_settings(NULL, NULL, &step, NULL);
    float height;
    float key;
    key = cinematic_get_letterbox_coverage();
    height = static_cast<float>(step.y1 - step.y0);
    bounds->x0 = static_cast<short>(static_cast<long>(static_cast<float>(step.x0) + real_sgn(static_cast<float>(step.x0)) * 0.5f));
    bounds->x1 = static_cast<short>(static_cast<long>(static_cast<float>(step.x1) + real_sgn(static_cast<float>(step.x1)) * 0.5f));
    bounds->y0 = static_cast<short>(static_cast<long>((static_cast<float>(step.y0) + height * key) + real_sgn(static_cast<float>(step.y0) + height * key) * 0.5f));
    bounds->y1 = static_cast<short>(static_cast<long>((static_cast<float>(step.y1) - height * key) + real_sgn(static_cast<float>(step.y1) - height * key) * 0.5f));
    upper_bound->x0 = static_cast<short>(static_cast<long>(static_cast<float>(step.x0) + real_sgn(static_cast<float>(step.x0)) * 0.5f));
    upper_bound->x1 = static_cast<short>(static_cast<long>(static_cast<float>(step.x1) + real_sgn(static_cast<float>(step.x1)) * 0.5f));
    upper_bound->y0 = static_cast<short>(static_cast<long>(static_cast<float>(step.y0) + real_sgn(static_cast<float>(step.y0)) * 0.5f));
    upper_bound->y1 = static_cast<short>(static_cast<long>((static_cast<float>(step.y0) + height * key) + real_sgn(static_cast<float>(step.y0) + height * key) * 0.5f));
    lower_bound->x0 = static_cast<short>(static_cast<long>(static_cast<float>(step.x0) + real_sgn(static_cast<float>(step.x0)) * 0.5f));
    lower_bound->x1 = static_cast<short>(static_cast<long>(static_cast<float>(step.x1) + real_sgn(static_cast<float>(step.x1)) * 0.5f));
    lower_bound->y0 = static_cast<short>(static_cast<long>((static_cast<float>(step.y1) - height * key) + real_sgn(static_cast<float>(step.y1) - height * key) * 0.5f));
    lower_bound->y1 = static_cast<short>(static_cast<long>(static_cast<float>(step.y1) + real_sgn(static_cast<float>(step.y1)) * 0.5f));
}

void get_cinematic_bounds_screen_space(short_rectangle2d * bounds, short_rectangle2d * upper_bound, short_rectangle2d * lower_bound)
{
    get_cinematic_bounds(bounds, upper_bound, lower_bound);
    vector2d scale = interface_get_aspect_ratio_scaling();
    interface_scale_rectangle2d_for_xenon_scaler(bounds, &scale);
    interface_scale_rectangle2d_for_xenon_scaler(upper_bound, &scale);
    interface_scale_rectangle2d_for_xenon_scaler(lower_bound, &scale);
}

void hs_subtitle(long string_id, float duration)
{
    hs_subtitle(string_id, duration, 1);
}

void hs_subtitle(long string_id, float duration, long character)
{
    subtitle_add(string_id, duration, character);
}

void cinematic_set_post_core_load_transition(long tag_index)
{
    cinematic_new_globals->post_core_load_transition_tag_index = tag_index;
}

void cinematic_set(long tag_index)
{
    cinematic_new_globals->cinematic_tag_index = tag_index;
    cinematic_static_globals.cinematic_hs_thread_index = hs_scripting_get_executing_thread_index();
}

void cinematic_set_shot(long scene_tag_index, long shot_index)
{
    cinematic_new_globals->scene_tag_index = scene_tag_index;
    cinematic_new_globals->shot_index = shot_index;
}

void cinematic_get_shot(void)
{
    output_message(
        "Cinematic Tag: %s, Scene Index: %s, Shot Index: %d",
        tag_get_name(cinematic_new_globals->cinematic_tag_index),
        tag_get_name(cinematic_new_globals->scene_tag_index),
        cinematic_new_globals->shot_index);
}

long cinematic_get_shot_index(void)
{
    return cinematic_new_globals->shot_index;
}

void cinematic_set_early_exit(long state)
{
    cinematic_new_globals->early_exit = state;
}

long cinematic_get_early_exit(void)
{
    return cinematic_new_globals->early_exit;
}

long cinematic_object_get_internal(long object_name)
{
    long i;
    long previous = NONE;
    i = 0;
    while (i < cinematic_new_globals->object_count && previous == NONE)
    {
        if (object_name == cinematic_new_globals->objects[i].object_name)
        {
            previous = cinematic_new_globals->objects[i].object_index;
        }
        ++i;
    }
    return previous;
}

s_cinematic_light_globals * get_cinematic_light_globals(void)
{
    return cinematic_light_globals;
}

long cinematic_try_and_find_object_index(long object_index)
{
    long result = NONE;
    for (long i = 0; i < cinematic_new_globals->object_count; ++i)
    {
        if (cinematic_new_globals->objects[i].object_index == object_index)
        {
            result = i;
            break;
        }
    }
    return result;
}

bool cinematic_object_get_name_from_object_index(long object_index, char * buffer, long buffer_size)
{
    bool found = false;
    csstrnzcpy(buffer, "", buffer_size);
    for (long i = 0; i < cinematic_new_globals->object_count; ++i)
    {
        if (cinematic_new_globals->objects[i].object_index == object_index)
        {
            csstrnzcpy(buffer, string_id_get_string_const(cinematic_new_globals->objects[i].object_name), buffer_size);
            found = true;
            break;
        }
    }
    return found;
}

void cinematic_object_destroy_internal(long index)
{
    if (cinematic_new_globals->objects[index].object_index != NONE)
    {
        generate_event(_event_message, "cinematics:objects:destroy: destroying '%s'", cinematic_new_globals->objects[index].object_name);
        if (object_try_and_get_and_verify_type(cinematic_new_globals->objects[index].object_index, -1) != NULL)
        {
            object_delete_immediately(cinematic_new_globals->objects[index].object_index);
        }
        cinematic_new_globals->objects[index].object_index = NONE;
    }
    cinematic_new_globals->objects[index].object_name = 0;
}

void cinematic_screen_effect_new(long scene_index, long shot_index, long screen_effect_index)
{
    bool placed = false;
    for (long i = 0; i < k_cinematic_screen_effect_max && !placed; ++i)
    {
        if (cinematic_new_globals->screen_effects[i].screen_effect_index == NONE)
        {
            cinematic_new_globals->screen_effects[i].scene_index = scene_index;
            cinematic_new_globals->screen_effects[i].shot_index = shot_index;
            cinematic_new_globals->screen_effects[i].screen_effect_index = screen_effect_index;
            cinematic_new_globals->screen_effects[i].start_time = game_time_get();
            placed = true;
        }
    }
}

void cinematic_screen_effect_destroy(long scene_index, long shot_index, long screen_effect_index)
{
    for (long i = 0; i < k_cinematic_screen_effect_max; ++i)
    {
        if (cinematic_new_globals->screen_effects[i].scene_index == scene_index
            && cinematic_new_globals->screen_effects[i].shot_index == shot_index
            && cinematic_new_globals->screen_effects[i].screen_effect_index == screen_effect_index)
        {
            cinematic_screen_effect_destroy_internal(i);
        }
    }
}

void cinematics_assemble_screen_effects(c_global_screen_effect_state * state)
{
    if (cinematic_get_tag_index() != NONE)
    {
        for (long i = 0; i < k_cinematic_screen_effect_max; ++i)
        {
            s_cinematic_screen_effect * fx = &cinematic_new_globals->screen_effects[i];
            if (fx->screen_effect_index != NONE)
            {
                long fx_tag_index = cinematic_tag_reference_get_screen_effect(fx->scene_index, fx->shot_index, fx->screen_effect_index);
                if (fx_tag_index != NONE)
                {
                    state->add_screen_effect(fx_tag_index, static_cast<float>(game_time_get() - fx->start_time));
                }
            }
        }
    }
}

long cinematic_tag_reference_get_music_looping(long cinematic_index, long scene_index, long shot_index, long music_index)
{
    return cinematic_tag_reference_get_music(cinematic_index, scene_index, shot_index, music_index);
}

void cinematic_destroy(void)
{
    cinematic_lights_destroy();
    cinematic_objects_destroy_all();
    for (long i = 0; i < k_cinematic_screen_effect_max; ++i)
    {
        cinematic_screen_effect_destroy_internal(i);
    }
    cinematic_new_globals->object_count = 0;
    cinematic_new_globals->post_core_load_transition_tag_index = NONE;
    cinematic_new_globals->cinematic_tag_index = NONE;
    cinematic_new_globals->scene_tag_index = NONE;
    cinematic_new_globals->shot_index = 0;
    cinematic_static_globals.cinematic_hs_thread_index = NONE;
}

long cinematic_get_local_player_to_display(void)
{
    c_player_in_game_iterator chunk;
    long pass = NONE;
    long best_unit_index = NONE;
    chunk.begin();
    while (chunk.next() && best_unit_index == NONE)
    {
        if (player_is_local(chunk.get_index()))
        {
            pass = chunk.get_index();
            best_unit_index = player_get_unit_index_even_if_dead(chunk.get_index());
        }
    }
    return pass;
}

void cinematic_clips_destroy(void)
{
    cinematic_new_globals->clip_count = 0;
    for (unsigned long i = 0; i < static_cast<unsigned long>(k_cinematic_clip_max); ++i)
    {
        s_cinematic_clip_global * clip = &cinematic_new_globals->clips[static_cast<long>(i)];
        clip->object_count = 0;
        for (unsigned long j = 0; j < static_cast<unsigned long>(k_cinematic_clip_object_max); ++j)
        {
            clip->object_indices[static_cast<long>(j)] = NONE;
        }
    }
    s_cinematic_scene * scene = global_cinematic_scene_try_and_get();
    if (scene != NULL)
    {
        for (long i = 0; i < scene->objects.count; ++i)
        {
            long object_index = cinematic_object_try_and_get_by_index(i);
            if (object_index != NONE)
            {
                object_datum * obj = static_cast<object_datum *>(object_get_and_verify_type(object_index, -1));
                obj->object.flags.set(static_cast<e_object_data_flags>(14), false);
            }
        }
    }
}

s_cinematic_clip_global const * const cinematic_get_clip_planes(long * out_count)
{
    *out_count = cinematic_new_globals->clip_count;
    return cinematic_new_globals->clips.get_elements();
}

void cinematic_handle_thread_delete(long thread_index)
{
    if (thread_index == cinematic_static_globals.cinematic_hs_thread_index)
    {
        cinematic_static_globals.cinematic_hs_thread_index = NONE;
    }
}

void cinematic_print(char const * text)
{
    if (g_cinematic_debugging_enable)
    {
        for (long i = cinematic_status_line_count - 1; i > 0; --i)
        {
            cinematic_bottom_status_lines[i] = cinematic_bottom_status_lines[i - 1];
        }
        cinematic_bottom_status_lines[0].text.print("%s", text);
        cinematic_bottom_status_lines[0].display_time_start = game_time_get();
        cinematic_status_line_count = (cinematic_status_line_count + 1 > 2u) ? 2 : (cinematic_status_line_count + 1);
        generate_event(_event_status, text);
    }
}

bool cinematic_fade_active(void)
{
    return game_time_initialized() && cinematic_globals->cinematic_fade_stop_time > game_time_get();
}

bool cinematic_fade_active_for_user_skip(void)
{
    return cinematic_globals->cinematic_fade_active_for_user_skip;
}

void cinematic_fade_out(float red, float green, float blue, long ticks)
{
    if (game_time_initialized() && !cinematic_fade_active())
    {
        cinematic_globals->cinematic_fade_active_for_user_skip = false;
        cinematic_globals->cinematic_fade_in = false;
        cinematic_globals->cinematic_fade_start_time = game_time_get();
        cinematic_globals->cinematic_fade_stop_time = game_time_get() + ticks;
        set_real_argb_color(
            &cinematic_globals->cinematic_fade_color,
            1.0f,
            PIN(red, 0.0f, 1.0f),
            PIN(green, 0.0f, 1.0f),
            PIN(blue, 0.0f, 1.0f));
    }
}

void cinematic_fade_in(float red, float green, float blue, long ticks)
{
    if (game_time_initialized() && !cinematic_fade_active())
    {
        cinematic_globals->cinematic_fade_active_for_user_skip = false;
        cinematic_globals->cinematic_fade_in = true;
        cinematic_globals->cinematic_fade_start_time = game_time_get();
        cinematic_globals->cinematic_fade_stop_time = game_time_get() + ticks;
        set_real_argb_color(
            &cinematic_globals->cinematic_fade_color,
            0.0f,
            PIN(red, 0.0f, 1.0f),
            PIN(green, 0.0f, 1.0f),
            PIN(blue, 0.0f, 1.0f));
    }
}

void cinematic_set_debug_mode(bool debug_mode)
{
    cinematic_static_globals.debug_mode = debug_mode;
}

bool cinematic_get_debug_mode(void)
{
    return cinematic_static_globals.debug_mode;
}

void cinematic_run_hs_script_by_name(long script_name)
{
    long script_index = hs_find_script_by_name(script_name, 0);
    if (script_index == NONE)
    {
        generate_event(_event_error, "cinematic: tried to start a cinematic that doesn't exist: %s", string_id_get_string_const(script_name));
    }
    else
    {
        hs_runtime_push_script(static_cast<short>(script_index));
    }
}

static inline s_cinematic_globals_block_layout * get_cinematics_globals_block(void)
{
    long globals_tag_index = global_scenario_game_globals_index_get();
    s_tag_block const * block = reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', globals_tag_index)) + 0x260);
    if (block->count != 0)
    {
        return static_cast<s_cinematic_globals_block_layout *>(tag_block_get_element_with_size(block, 0, sizeof(s_cinematic_globals_block_layout)));
    }
    return NULL;
}

bool cinematic_skip_ui_get_active(void)
{
    long up_ticks = game_seconds_to_ticks_round(
        ((reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260)->count != 0)
            ? static_cast<s_cinematic_globals_block_layout *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260),
                0,
                sizeof(s_cinematic_globals_block_layout)))
            : NULL)->skip_ui_up_time);
    return cinematic_in_progress() && cinematic_skip_ui_last_active_time != NONE && (game_time_get() - cinematic_skip_ui_last_active_time) < up_ticks;
}

void cinematic_set_title_delayed(short title_index, float delay)
{
    short slot_index;
    for (slot_index = 0; slot_index < 4 && cinematic_globals->active_titles[slot_index].title_index != NONE; ++slot_index)
    {
    }
    if (slot_index < 4)
    {
        cinematic_globals->active_titles[slot_index].title_index = title_index;
        cinematic_globals->active_titles[slot_index].title_timer = static_cast<short>(-game_seconds_to_ticks_round(delay));
    }
    else
    {
        generate_event(
            _event_warning,
            "no free chapter title slots to display title '%s'",
            string_id_get_string_const(static_cast<s_cutscene_title_layout *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x498),
                title_index,
                sizeof(s_cutscene_title_layout)))->name));
    }
}

void cinematic_set_chud_objective(short title_index)
{
    scenario * active_scenario = global_scenario_get();
    if (title_index >= 0 && title_index < reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(active_scenario) + 0x498)->count)
    {
        s_cutscene_title_layout * title = static_cast<s_cutscene_title_layout *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(active_scenario) + 0x498),
            title_index,
            sizeof(s_cutscene_title_layout)));
        long string_list_tag_index = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x4C0);
        if (string_list_tag_index != NONE)
        {
            c_static_wchar_string<256> buffer;
            string_list_get_normal_string(string_list_tag_index, title->name, &buffer, NULL);
            chud_set_campaign_objective(buffer.get_string(), title->up_time);
        }
    }
}

void cinematic_set_chud_objective(long player_index, short title_index)
{
    scenario * active_scenario = global_scenario_get();
    if (player_index != NONE && title_index >= 0
        && title_index < reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(active_scenario) + 0x498)->count)
    {
        s_cutscene_title_layout * title = static_cast<s_cutscene_title_layout *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(active_scenario) + 0x498),
            title_index,
            sizeof(s_cutscene_title_layout)));
        long string_list_tag_index = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x4C0);
        if (string_list_tag_index != NONE)
        {
            c_static_wchar_string<256> buffer;
            string_list_get_normal_string(string_list_tag_index, title->name, &buffer, NULL);
            c_player_output_user_iterator iterator;
            iterator.begin_player(player_index);
            while (iterator.next())
            {
                chud_set_campaign_objective(iterator.get_output_user_index(), buffer.get_string(), title->up_time);
            }
        }
    }
}

void cinematic_create_and_attach_players_weapon(long parent_object_index, long parent_marker, long child_marker)
{
    if (parent_object_index != NONE)
    {
        long target_weapon_tag_index = NONE;
        long const k_max_weapons = 4;
        c_static_stack<long, k_max_weapons> weapon_candidates;
        c_player_with_unit_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            long unit_index = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(iterator.get_datum()) + 0x28);
            if (unit_index != NONE)
            {
                if (!static_cast<object_datum *>(object_get_and_verify_type(unit_index, -1))->object.damage_flags.test(static_cast<e_object_damage_flags>(2)))
                {
                    long weapons[3];
                    weapons[0] = unit_inventory_get_weapon(
                        unit_index,
                        *reinterpret_cast<char const *>(reinterpret_cast<char const *>(object_get_and_verify_type_const(unit_index, 0x1003)) + 0x342));
                    weapons[1] = unit_inventory_get_weapon(
                        unit_index,
                        *reinterpret_cast<char const *>(reinterpret_cast<char const *>(object_get_and_verify_type_const(unit_index, 0x1003)) + 0x343));
                    weapons[2] = unit_get_current_backpack_weapon(unit_index);
                    for (long i = 0; i < 3u; ++i)
                    {
                        long weapon_index = weapons[i];
                        if (weapon_index != NONE)
                        {
                            weapon_candidates.push_back(*reinterpret_cast<long const *>(object_get_and_verify_type(weapon_index, -1)));
                        }
                    }
                    break;
                }
            }
        }
        if (weapon_candidates.empty())
        {
            scenario * active_scenario = global_scenario_get();
            if (reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(active_scenario) + 0x270)->count > 0)
            {
                char const * profile = static_cast<char const *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(active_scenario) + 0x270),
                    0,
                    0x68));
                for (unsigned long i = 0; i < 2; ++i)
                {
                    if (*reinterpret_cast<long const *>(profile + 0x28 + i * 0x14 + 0x0C) != NONE)
                    {
                        weapon_candidates.push_back(*reinterpret_cast<long const *>(profile + 0x28 + i * 0x14 + 0x0C));
                    }
                }
            }
        }
        if (weapon_candidates.empty() && object_get_type(parent_object_index) == _object_type_biped)
        {
            object_datum * biped_object = static_cast<object_datum *>(object_get_and_verify_type(parent_object_index, -1));
            char const * biped_tag = static_cast<char const *>(tag_get('bipd', *reinterpret_cast<long const *>(biped_object)));
            for (long i = 0; i < reinterpret_cast<s_tag_block const *>(biped_tag + 0x470)->count; ++i)
            {
                char const * weapon_entry = static_cast<char const *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(biped_tag + 0x470),
                    i,
                    0x14));
                if (*reinterpret_cast<long const *>(weapon_entry + 0x0C) != NONE)
                {
                    weapon_candidates.push_back(*reinterpret_cast<long const *>(weapon_entry + 0x0C));
                }
            }
        }
        {
        long selected_priority = 0x7FFFFFFF;
        long selected_weapon = NONE;
        for (long i = 0; i < weapon_candidates.count(); ++i)
        {
            long weapon_tag_index = *weapon_candidates.get(i);
            char const * weapon_tag = static_cast<char const *>(tag_get('weap', weapon_tag_index));
            long priority;
            switch (*reinterpret_cast<long const *>(weapon_tag + 0x3E0))
            {
            case 778:
                priority = 0;
                break;
            case 779:
                priority = 1;
                break;
            case 10:
            case 780:
                priority = 2;
                break;
            case 776:
            case 777:
                priority = 3;
                break;
            default:
                priority = 4;
                break;
            }
            if (priority == 0)
            {
                target_weapon_tag_index = weapon_tag_index;
                break;
            }
            else if (selected_weapon == NONE || priority < selected_priority)
            {
                selected_priority = priority;
                selected_weapon = weapon_tag_index;
            }
        }
        if (target_weapon_tag_index == NONE)
        {
            target_weapon_tag_index = selected_weapon;
        }
        }
        if (target_weapon_tag_index != NONE)
        {
            s_object_placement_data object_placement_data;
            object_placement_data_new(&object_placement_data, target_weapon_tag_index, parent_object_index, NULL);
            long new_weapon_index = object_new(&object_placement_data);
            if (new_weapon_index != NONE)
            {
                object_attach_to_marker(parent_object_index, parent_marker, new_weapon_index, child_marker);
                object_set_scale(new_weapon_index, 1.0f, 0.0f);
            }
        }
        else
        {
            generate_event(_event_warning, "couldn't find a weapon to clone!");
        }
    }
}

void predict_shot_dialogue_by_frame(s_cinematic_scene * scene_ptr, long shot_index, long start_frame, long end_frame)
{
    if (scene_ptr != NULL && shot_index >= 0 && shot_index < reinterpret_cast<s_cinematic_scene_layout *>(scene_ptr)->shot_count)
    {
        s_scene_shot_layout * shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(&reinterpret_cast<s_cinematic_scene_layout *>(scene_ptr)->shot_count),
            shot_index,
            sizeof(s_scene_shot_layout)));
        for (long i = 0; i < shot->dialogue_count; ++i)
        {
            char const * dialogue = static_cast<char const *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(&shot->dialogue_count),
                i,
                0x3C));
            if (*reinterpret_cast<long const *>(dialogue + 0x20) >= start_frame && *reinterpret_cast<long const *>(dialogue + 0x20) < end_frame)
            {
                scripted_sound_predict(*reinterpret_cast<long const *>(dialogue + 0x0C));
                scripted_sound_predict(*reinterpret_cast<long const *>(dialogue + 0x1C));
            }
        }
    }
}

void predict_shot_dialogue(s_cinematic_scene * scene, long shot_index, long end_frame, c_tag_resource_collector *)
{
    predict_shot_dialogue_by_frame(scene, shot_index, 0, end_frame);
}

bool cinematic_is_letterbox(void)
{
    bool is_letterbox = false;
    if (cinematic_globals != NULL)
    {
        is_letterbox = cinematic_globals->cinematic_in_progress;
        if (cinematic_new_globals->cinematic_tag_index != NONE)
        {
            s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
            is_letterbox = (is_letterbox && *reinterpret_cast<short const *>(reinterpret_cast<char const *>(cinematic) + 0x2C) == _cinematic_channel_type_letterbox);
        }
    }
    return is_letterbox;
}

bool cinematic_reverts_when_skipped(void)
{
    bool reverts = true;
    if (cinematic_in_progress() && cinematic_new_globals != NULL && cinematic_new_globals->cinematic_tag_index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
        reverts = (*reinterpret_cast<short const *>(reinterpret_cast<char const *>(cinematic) + 0x2C) != _cinematic_channel_type_perspective);
    }
    return reverts;
}

e_cinematic_channel_type cinematic_get_channel_type(void)
{
    e_cinematic_channel_type channel_type = static_cast<e_cinematic_channel_type>(NONE);
    if (cinematic_in_progress() && cinematic_new_globals != NULL && cinematic_new_globals->cinematic_tag_index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
        channel_type = static_cast<e_cinematic_channel_type>(*reinterpret_cast<short const *>(reinterpret_cast<char const *>(cinematic) + 0x2C));
    }
    return channel_type;
}

long cinematic_object_create(long object_name, long variant_name, long tag_index, unsigned long flags)
{
    long result = NONE;
    if (object_name != 0 && cinematic_object_get_internal(object_name) == NONE)
    {
        result = 0;
        while (result < k_cinematic_object_max && cinematic_new_globals->objects[result].object_index != NONE && result < cinematic_new_globals->object_count)
        {
            ++result;
        }
        if (result >= cinematic_new_globals->object_count)
        {
            cinematic_new_globals->object_count = result + 1;
            if (cinematic_new_globals->object_count > k_cinematic_object_max)
            {
                generate_event(_event_error, "cinematics:objects:create: Cinematic object names ran out of memory!");
                result = NONE;
            }
        }
        if (result != NONE)
        {
            s_object_placement_data placement_data;
            object_placement_data_new(&placement_data, tag_index, NONE, NULL);
            *reinterpret_cast<real_point3d *>(reinterpret_cast<char *>(&placement_data) + 0x1C) = *global_origin3d;
            placement_data.variant_name = variant_name;
            placement_data.flags.set(static_cast<e_object_placement_flags>(8), true);
            cinematic_new_globals->objects[result].object_index = object_new(&placement_data);
            cinematic_new_globals->objects[result].object_name = object_name;
            cinematic_new_globals->objects[result].creation_flags = flags;
            if (cinematic_new_globals->objects[result].object_index == NONE)
            {
                generate_event(_event_error, "Object did not create properly: %s", string_id_get_string_const(object_name));
                result = NONE;
            }
            else
            {
                generate_event(_event_message, "cinematics:objects:create: created '%s'", string_id_get_string_const(object_name));
            }
        }
    }
    else
    {
        result = NONE;
    }
    return result;
}

void cinematic_object_create_from_cinematic_scene(long object_name)
{
    if (cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene_layout * selection = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        long mask = NONE;
        for (long i = 0; i < selection->object_count; ++i)
        {
            s_scene_object_layout * volume = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(&selection->object_count),
                i,
                sizeof(s_scene_object_layout)));
            if (volume->name == object_name)
            {
                mask = i;
            }
        }
        if (mask != NONE)
        {
            long obj_tag_index = NONE;
            s_tag_block const * children = NULL;
            s_scene_object_layout * volume = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(&selection->object_count),
                mask,
                sizeof(s_scene_object_layout)));
            obj_tag_index = volume->tag_index;
            children = reinterpret_cast<s_tag_block const *>(&volume->attachment_count);
            long segment = cinematic_object_create(
                object_name,
                *reinterpret_cast<long const *>(reinterpret_cast<char const *>(volume) + 0x08),
                obj_tag_index,
                *reinterpret_cast<unsigned long const *>(reinterpret_cast<char const *>(volume) + 0x1C));
            if (segment != NONE)
            {
                for (long i = 0; i < children->count; ++i)
                {
                    char const * bucket = static_cast<char const *>(tag_block_get_element_with_size(children, i, 0x20));
                    long parent = cinematic_object_create(
                        *reinterpret_cast<long const *>(bucket + 0x08),
                        0,
                        *reinterpret_cast<long const *>(bucket + 0x1C),
                        'unit');
                    if (parent != NONE)
                    {
                        long pending = cinematic_new_globals->objects[parent].object_index;
                        object_attach_to_marker(
                            cinematic_new_globals->objects[segment].object_index,
                            *reinterpret_cast<long const *>(bucket + 0x04),
                            pending,
                            *reinterpret_cast<long const *>(bucket + 0x0C));
                        if (pending != NONE)
                        {
                            hs_object_hide(
                                pending,
                                reinterpret_cast<c_flags_no_init<e_scene_object_attachment_flags, unsigned char, k_number_of_scene_object_attachment_flags> const *>(bucket)->test(_scene_object_attachment_flag_invisible_bit));
                            object_set_always_active(pending, true);
                            object_cinematic_visibility(pending, true);
                        }
                    }
                }
            }
        }
    }
}

void cinematic_attach_resources_to_bsp_zone(long, long, c_game_system_resource_registrar * registrar)
{
    for (long cinematic_index = 0; cinematic_index < global_scenario_get()->cinematics.count; ++cinematic_index)
    {
        s_scenario_cinematic_reference * ref = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
        if (ref->cinematic.index != NONE)
        {
            s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', ref->cinematic.index));
            for (long scene_index = 0; scene_index < cinematic->scene_count; ++scene_index)
            {
                s_cinematic_tag_scene_ref * scene_ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
                if (scene_ref->tag_index != NONE)
                {
                    s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', scene_ref->tag_index));
                    for (long obj_index = 0; obj_index < scene->object_count; ++obj_index)
                    {
                        s_scene_object_layout * obj = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->object_count), obj_index, 0x5C));
                        if (obj->tag_index != NONE)
                        {
                            void * obj_def = tag_get('obje', obj->tag_index);
                            registrar->register_resource(
                                2,
                                *reinterpret_cast<long const *>(reinterpret_cast<char const *>(obj_def) + 0x70),
                                *reinterpret_cast<long const *>(reinterpret_cast<char const *>(obj) + 0x08));
                        }
                    }
                }
            }
        }
    }
}

void cinematic_prepare_for_non_bsp_zone_set_switch(s_game_non_bsp_zone_set const *, s_game_non_bsp_zone_set const * new_zone_set, c_scenario_resource_registry *)
{
    structures_context_cache_validate();
    if (cinematic_new_globals->cinematic_tag_index != NONE)
    {
        s_tag_block const * outer;
        bool still_active = false;
        outer = &global_scenario_get()->cinematics;
        for (long i = 0; i < outer->count; ++i)
        {
            s_scenario_cinematic_reference * phase = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(outer, i, 0x14));
            if (phase->cinematic.index == cinematic_new_globals->cinematic_tag_index
                && (new_zone_set->active_cinematics_mask & (1u << i)) != 0)
            {
                still_active = true;
            }
        }
        if (!still_active)
        {
            generate_event(
                _event_warning,
                "Cinematic zone has been unloaded or skipped.  Stopping cinematic.  Cinematic: %s, New Cinematic Zone Mask: %d",
                tag_get_name(cinematic_new_globals->cinematic_tag_index),
                new_zone_set->active_cinematics_mask);
            havok_can_modify_state_allow();
            cinematic_stop();
            havok_can_modify_state_disallow();
        }
    }
    structures_context_cache_validate();
}

s_cinematic_scene * global_cinematic_scene_try_and_get(void)
{
    s_cinematic_scene * scene = NULL;
    if (cinematic_new_globals->scene_tag_index != NONE)
    {
        scene = static_cast<s_cinematic_scene *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
    }
    return scene;
}

long cinematic_object_try_and_get_by_index(long object_index)
{
    long result = NONE;
    if (cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        if (object_index >= 0 && object_index < scene->object_count)
        {
            s_scene_object_layout * obj = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->object_count), object_index, sizeof(s_scene_object_layout)));
            if ((obj->flags & 1) != 0)
            {
                result = object_index_from_name_index(scenario_object_name_index_from_string(global_scenario_get(), obj->name));
            }
            else
            {
                result = cinematic_object_get_internal(obj->name);
            }
        }
    }
    return result;
}

long cinematic_scene_object_try_and_get_by_name(long name)
{
    long result = NONE;
    if (cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        for (long i = 0; i < scene->object_count; ++i)
        {
            s_scene_object_layout * obj = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->object_count), i, sizeof(s_scene_object_layout)));
            if (obj->name == name)
            {
                result = i;
            }
        }
    }
    return result;
}

void cinematic_object_destroy(long object_name)
{
    for (long i = 0; i < cinematic_new_globals->object_count; ++i)
    {
        if (object_name == cinematic_new_globals->objects[i].object_name)
        {
            cinematic_object_destroy_internal(i);
        }
    }
}

void cinematic_objects_destroy_all(void)
{
    for (long i = 0; i < cinematic_new_globals->object_count; ++i)
    {
        cinematic_object_destroy_internal(i);
    }
}

long cinematic_tag_reference_get_screen_effect(long scene_index, long shot_index, long screen_effect_index)
{
    long result = NONE;
    if (cinematic_get_tag_index() != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_get_tag_index()));
        if (scene_index >= 0 && scene_index < cinematic->scene_count)
        {
            s_cinematic_tag_scene_ref * scene_ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
            if (scene_ref->tag_index != NONE)
            {
                s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', scene_ref->tag_index));
                if (shot_index >= 0 && shot_index < scene->shot_count)
                {
                    s_scene_shot_layout * shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->shot_count), shot_index, sizeof(s_scene_shot_layout)));
                    if (screen_effect_index >= 0 && screen_effect_index < shot->screen_effect_count)
                    {
                        void * fx = tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&shot->screen_effect_count), screen_effect_index, 0x18);
                        result = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(fx) + 0x0C);
                    }
                }
            }
        }
    }
    return result;
}

long cinematic_tag_reference_get_cinematic(long cinematic_index)
{
    s_scenario_cinematic_reference * ref = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
    return ref->cinematic.index;
}

long cinematic_tag_reference_get_scene(long scene_index)
{
    long result = NONE;
    if (cinematic_get_tag_index() != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_get_tag_index()));
        if (scene_index >= 0 && scene_index < cinematic->scene_count)
        {
            s_cinematic_tag_scene_ref * scene_ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
            result = scene_ref->tag_index;
        }
    }
    return result;
}

long cinematic_tag_reference_get_effect(long cinematic_index, long scene_index, long shot_index, long effect_index)
{
    long range = NONE;
    s_scenario_cinematic_reference * data;
    data = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
    if (data->cinematic.index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', data->cinematic.index));
        if (scene_index >= 0 && scene_index < cinematic->scene_count)
        {
            s_cinematic_tag_scene_ref * top = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
            if (top->tag_index != NONE)
            {
                s_cinematic_scene_layout * status = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', top->tag_index));
                if (shot_index >= 0 && shot_index < status->shot_count)
                {
                    s_scene_shot_layout * stage = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&status->shot_count), shot_index, sizeof(s_scene_shot_layout)));
                    if (effect_index >= 0 && effect_index < stage->effect_count)
                    {
                        void * bits = tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&stage->effect_count), effect_index, 0x28);
                        range = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(bits) + 0x10);
                    }
                }
            }
        }
    }
    return range;
}

long cinematic_tag_reference_get_dialogue(long cinematic_index, long scene_index, long shot_index, long dialogue_index)
{
    long result = NONE;
    s_scenario_cinematic_reference * handle;
    handle = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
    if (handle->cinematic.index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', handle->cinematic.index));
        if (scene_index >= 0 && scene_index < cinematic->scene_count)
        {
            s_cinematic_tag_scene_ref * scene_ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
            if (scene_ref->tag_index != NONE)
            {
                s_cinematic_scene_layout * first = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', scene_ref->tag_index));
                if (shot_index >= 0 && shot_index < first->shot_count)
                {
                    s_scene_shot_layout * shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&first->shot_count), shot_index, sizeof(s_scene_shot_layout)));
                    if (dialogue_index >= 0 && dialogue_index < shot->dialogue_count)
                    {
                        void * dlg = tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&shot->dialogue_count), dialogue_index, 0x3C);
                        result = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(dlg) + 0x0C);
                    }
                }
            }
        }
    }
    return result;
}

long cinematic_tag_reference_get_music(long cinematic_index, long scene_index, long shot_index, long music_index)
{
    long result = NONE;
    s_scenario_cinematic_reference * header;
    header = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
    if (header->cinematic.index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', header->cinematic.index));
        if (scene_index >= 0 && scene_index < cinematic->scene_count)
        {
            s_cinematic_tag_scene_ref * scene_ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
            if (scene_ref->tag_index != NONE)
            {
                s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', scene_ref->tag_index));
                if (shot_index >= 0 && shot_index < scene->shot_count)
                {
                    s_scene_shot_layout * shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->shot_count), shot_index, sizeof(s_scene_shot_layout)));
                    if (music_index >= 0 && music_index < shot->music_count)
                    {
                        void * mus = tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&shot->music_count), music_index, 0x18);
                        result = *reinterpret_cast<long const *>(reinterpret_cast<char const *>(mus) + 0x10);
                    }
                }
            }
        }
    }
    return result;
}

long cinematic_tag_reference_get_animation(long cinematic_index, long scene_index, long object_index)
{
    long result = NONE;
    s_scenario_cinematic_reference * batch;
    batch = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
    if (batch->cinematic.index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', batch->cinematic.index));
        if (scene_index >= 0 && scene_index < cinematic->scene_count)
        {
            s_cinematic_tag_scene_ref * options = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_index, 0x10));
            if (options->tag_index != NONE)
            {
                s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', options->tag_index));
                if (object_index >= 0 && object_index < scene->object_count)
                {
                    s_scene_object_layout * item = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->object_count), object_index, sizeof(s_scene_object_layout)));
                    result = item->animation_graph_index;
                }
            }
        }
    }
    return result;
}

long cinematic_tag_reference_get_bink(long cinematic_index)
{
    s_scenario_cinematic_reference * section;
    long queue = NONE;
    section = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, 0x14));
    if (section->cinematic.index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', section->cinematic.index));
        queue = cinematic->bink_tag_index;
    }
    return queue;
}

void cinematic_render_prepare_for_window(void)
{
    if (cinematic_in_progress())
    {
        long player_index = cinematic_get_local_player_to_display();
        long player_unit_index = player_get_unit_index_even_if_dead(player_index);
        if (object_try_and_get_and_verify_type(player_unit_index, -1) != NULL && cinematic_new_globals->scene_tag_index != NONE)
        {
            s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
            for (long i = 0; i < scene->object_count; ++i)
            {
                s_scene_object_layout * obj = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(&scene->object_count),
                    i,
                    sizeof(s_scene_object_layout)));
                if ((obj->flags & (1 << 5)) != 0 || (obj->flags & (1 << 6)) != 0)
                {
                    long object_index = cinematic_object_get_internal(obj->name);
                    if (object_try_and_get_and_verify_type(object_index, -1) != NULL)
                    {
                        if ((obj->flags & (1 << 6)) != 0)
                        {
                            long blacklist[9] = { 194, 204, 205, 206, 207, 208, 209, 210, 211 };
                            objects_copy_region_information_with_blacklist(player_unit_index, object_index, blacklist, 9, false);
                        }
                        else
                        {
                            objects_copy_region_information(player_unit_index, object_index, false);
                        }
                        player_copy_object_appearance(player_index, object_index);
                    }
                }
            }
        }
    }
}

void cinematic_clips_initialize_for_shot(long shot_index)
{
    cinematic_clips_destroy();
    s_cinematic_scene_layout * inner = reinterpret_cast<s_cinematic_scene_layout *>(global_cinematic_scene_try_and_get());
    if (inner != NULL)
    {
        s_scene_shot_layout * shot;
        long final;
        if (shot_index < 0 || shot_index >= inner->shot_count)
        {
            generate_event(_event_error, "cinematic scene attempted to create lights for non-existant shot %d (maximum %d)", shot_index, inner->shot_count);
            return;
        }
        else
        {
            shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&inner->shot_count), shot_index, sizeof(s_scene_shot_layout)));
            final = game_time_get();
            for (long i = 0; i < shot->clip_count; ++i)
            {
#line 3221
                assert_tag_debug_untracked_jul_11_2011(3221, shot->clip.count <= k_maximum_scene_shot_clip_plane_count);
                s_scene_shot_clip_def * candidate = static_cast<s_scene_shot_clip_def *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&shot->clip_count), i, sizeof(s_scene_shot_clip_def)));
                s_cinematic_clip_global * clip = &cinematic_new_globals->clips[i];
                clip->plane_center = candidate->plane_center;
                clip->plane_forward = candidate->plane_forward;
                clip->start_tick = final + candidate->start_tick;
                clip->end_tick = final + candidate->end_tick;
                clip->object_count = candidate->object_index_count;
                for (long j = 0; j < candidate->object_index_count; ++j)
                {
                    long * primary = static_cast<long *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&candidate->object_index_count), j, sizeof(long)));
                    if (*primary != NONE)
                    {
                        long done = cinematic_object_try_and_get_by_index(*primary);
                        if (done == NONE)
                        {
                            generate_event(_event_error, "cinematic clip initial: fail to get object index for cinematic object (%d)", *primary);
                            continue;
                        }
                        clip->object_indices[j] = done;
                        object_datum * pool = static_cast<object_datum *>(object_get_and_verify_type(done, -1));
                        pool->object.flags.set(static_cast<e_object_data_flags>(14), true);
                    }
                }
            }
            cinematic_new_globals->clip_count = shot->clip_count;
        }
    }
}

void cinematic_object_create_cinematic_anchor(long flag_index)
{
    if (flag_index != NONE)
    {
        s_cutscene_flag_layout * flag = static_cast<s_cutscene_flag_layout *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x480),
            flag_index,
            sizeof(s_cutscene_flag_layout)));
        long cinematic_object_index = cinematic_object_create(
            flag->name,
            0,
            ((reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260)->count != 0)
                ? static_cast<s_cinematic_globals_block_layout *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(tag_get('matg', global_scenario_game_globals_index_get())) + 0x260),
                    0,
                    sizeof(s_cinematic_globals_block_layout)))
                : NULL)->anchor_tag_index,
            'scen');
        if (cinematic_object_index != NONE && cinematic_new_globals->objects[cinematic_object_index].object_index != NONE)
        {
            vector3d forward;
            vector3d up;
            vectors3d_from_euler_angles2d(&forward, &up, &flag->facing);
            object_set_position(cinematic_new_globals->objects[cinematic_object_index].object_index, &flag->position, &forward, &up, NULL);
        }
    }
}

void cinematic_reset(void)
{
    if (cinematic_static_globals.cinematic_hs_thread_index != NONE)
    {
        hs_scripting_kill_running_thread(cinematic_static_globals.cinematic_hs_thread_index);
        cinematic_static_globals.cinematic_hs_thread_index = NONE;
    }
    cinematic_destroy();
    scripted_camera_cinematic_stop();
    cinematic_stop();
    cinematic_fade_in(0.0f, 0.0f, 0.0f, 0);
    cinematic_set_early_exit(_cinematic_early_exit_state_script_done);
    set_debug_force_scripted_camera_disable(false);
    cinematic_static_globals.user_stopped = false;
    if (debug_game_speed == 0.0f)
    {
        debug_game_speed = 1.0f;
    }
}

void cinematics_game_tick(void)
{
    for (long i = 0; i < cinematic_new_globals->object_count; ++i)
    {
        if (cinematic_new_globals->objects[i].object_index != NONE
            && object_try_and_get_and_verify_type(cinematic_new_globals->objects[i].object_index, -1) == NULL)
        {
            cinematic_object_destroy_internal(i);
        }
    }
    if (cinematic_static_globals.user_stopped)
    {
        debug_game_speed = 0.0f;
    }
}

void cinematics_handle_tag_reload(void)
{
    if (cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        cinematic_new_globals->shot_index =
            ((cinematic_new_globals->shot_index > 0 ? cinematic_new_globals->shot_index : 0) < (scene->shot_count - 1))
            ? (cinematic_new_globals->shot_index > 0 ? cinematic_new_globals->shot_index : 0)
            : (scene->shot_count - 1);
    }
}

long scenario_get_cinematic_index(long scenario_tag_index, long cinematic_tag_index)
{
    long result = NONE;
    if (scenario_tag_index != NONE && cinematic_tag_index != NONE)
    {
        scenario * active_scenario = static_cast<scenario *>(tag_get('scnr', scenario_tag_index));
        for (long i = 0; i < active_scenario->cinematics.count; ++i)
        {
            s_scenario_cinematic_reference * ref = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&active_scenario->cinematics, i, 0x14));
            if (ref->cinematic.index == cinematic_tag_index)
            {
#line 3583
                vassert_tag_debug_untracked_jul_11_2011(3583, result == NONE, "Why is the same cinematic in this scenario twice?");
                result = i;
            }
        }
    }
    return result;
}

long cinematic_get_scene_index(long cinematic_tag_index, long scene_tag_index)
{
    long result = NONE;
    if (cinematic_tag_index != NONE && scene_tag_index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_tag_index));
        for (long i = 0; i < cinematic->scene_count; ++i)
        {
            s_cinematic_tag_scene_ref * ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), i, 0x10));
            if (ref->tag_index == scene_tag_index)
            {
#line 3609
                vassert_tag_debug_untracked_jul_11_2011(3609, result == NONE, "Why is the same scene in this cinematic twice?");
                result = i;
            }
        }
    }
    return result;
}

long cinematic_get_cinematic_player_index_from_object(long object_index)
{
    long result = NONE;
    if (object_index != NONE)
    {
        long cinematic_object_index = cinematic_try_and_find_object_index(object_index);
        if (cinematic_object_index != NONE)
        {
            long scene_object_index = cinematic_scene_object_try_and_get_by_name(cinematic_new_globals->objects[cinematic_object_index].object_name);
            if (scene_object_index != NONE)
            {
#line 3634
                vassert_tag_debug_untracked_jul_11_2011(3634, cinematic_new_globals->scene_tag_index != NONE, "cinematic_new_globals->scene_tag_index!=NONE");
                s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
#line 3638
                vassert_tag_debug_untracked_jul_11_2011(3638, scene_object_index >= 0 && scene_object_index < scene->object_count, "VALID_INDEX(scene_object_index, scene->objects.count)");
                s_scene_object_layout * scene_object = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->object_count), scene_object_index, sizeof(s_scene_object_layout)));
#line 3642
                assert_tag_debug_untracked_jul_11_2011(3642, scene_object);
                if ((scene_object->flags & (1 << 5)) != 0 || (scene_object->flags & (1 << 6)) != 0)
                {
                    result = cinematic_get_local_player_to_display();
                }
            }
        }
    }
    return result;
}

short cinematic_get_descriptor(void)
{
    short descriptor = 0;
    if (cinematic_new_globals->cinematic_tag_index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
        for (long i = 0; i < cinematic->scene_count; ++i)
        {
            s_cinematic_tag_scene_ref * ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), i, 0x10));
            if (ref->tag_index != NONE)
            {
                s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', ref->tag_index));
                if (scene->data_block_count > 0)
                {
                    (true) ? (descriptor |= 1) : (descriptor &= ~1);
                }
            }
        }
    }
    return descriptor;
}

void cinematic_try_to_add_facial_animation_tag_resource(c_tag_resource_collector * collector, long sound_tag_index)
{
    if (sound_tag_index != NONE)
    {
        sound_definition * sound_def = static_cast<sound_definition *>(tag_get('snd!', sound_tag_index));
        s_tag_resource * resource = sound_definition_try_and_get_facial_animation_tag_resource(sound_def);
        if (resource != NULL && *reinterpret_cast<long const *>(resource) != NONE)
        {
            collector->add_resource(resource);
        }
    }
}

void cinematic_predict_shot(s_cinematic_scene * scene_ptr, long shot_index, long, c_tag_resource_collector * collector)
{
    structures_context_cache_validate();
    s_scene_shot_layout * shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(
        reinterpret_cast<s_tag_block const *>(&reinterpret_cast<s_cinematic_scene_layout *>(scene_ptr)->shot_count),
        shot_index,
        sizeof(s_scene_shot_layout)));
    for (long i = 0; i < shot->dialogue_count; ++i)
    {
        void * dlg = tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&shot->dialogue_count), i, 0x3C);
        cinematic_try_to_add_facial_animation_tag_resource(collector, *reinterpret_cast<long const *>(reinterpret_cast<char const *>(dlg) + 0x0C));
        cinematic_try_to_add_facial_animation_tag_resource(collector, *reinterpret_cast<long const *>(reinterpret_cast<char const *>(dlg) + 0x1C));
    }
    for (long i = 0; i < reinterpret_cast<s_cinematic_scene_layout *>(scene_ptr)->object_count; ++i)
    {
        s_scene_object_layout * obj = static_cast<s_scene_object_layout *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(&reinterpret_cast<s_cinematic_scene_layout *>(scene_ptr)->object_count),
            i,
            sizeof(s_scene_object_layout)));
        if (reinterpret_cast<c_flags_no_init<long, unsigned long, 32> const *>(&obj->lightmap_shadow_shots)->test(shot_index))
        {
            if ((obj->flags & 2) == 0 && (obj->flags & 1) == 0)
            {
                predicted_resources_add_all_resources_from_object_definition(collector, obj->tag_index);
            }
            else
            {
                long object_index = object_index_from_name_index(scenario_object_name_index_from_string(global_scenario_get(), obj->name));
                predicted_resources_try_to_add_resources_from_object_index(collector, object_index);
            }
        }
    }
    structures_context_cache_validate();
}

void iterate_future_shots(long max_frames, t_iterate_future_shots_callback callback, c_tag_resource_collector * collector)
{
    if (cinematic_new_globals->cinematic_tag_index != NONE && cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
        s_cinematic_scene_layout * current_scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        if (cinematic_new_globals->shot_index >= 0 && cinematic_new_globals->shot_index < current_scene->shot_count)
        {
            long remaining_time = max_frames;
            long shot_index = cinematic_new_globals->shot_index + 1;
            long scene_idx = cinematic_get_scene_index(cinematic_new_globals->cinematic_tag_index, cinematic_new_globals->scene_tag_index);
            while (remaining_time > 0 && scene_idx >= 0 && scene_idx < cinematic->scene_count)
            {
                s_cinematic_tag_scene_ref * scene_ref = static_cast<s_cinematic_tag_scene_ref *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&cinematic->scene_count), scene_idx, 0x10));
                if (scene_ref->tag_index != NONE)
                {
                    s_cinematic_scene_layout * scene = static_cast<s_cinematic_scene_layout *>(tag_get('cisc', scene_ref->tag_index));
                    while (shot_index >= 0 && shot_index < scene->shot_count)
                    {
                        s_scene_shot_layout * shot = static_cast<s_scene_shot_layout *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(&scene->shot_count), shot_index, sizeof(s_scene_shot_layout)));
                        callback(reinterpret_cast<s_cinematic_scene *>(scene), shot_index, remaining_time, collector);
                        remaining_time -= shot->frame_count;
                        ++shot_index;
                    }
                }
                ++scene_idx;
                shot_index = 0;
            }
        }
    }
}

void cinematic_demand_important_resources(c_tag_resource_collector * collector)
{
    if (cinematic_new_globals->cinematic_tag_index != NONE && cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene * scene = static_cast<s_cinematic_scene *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        if (scene != NULL)
        {
            cinematic_predict_shot(scene, cinematic_new_globals->shot_index, k_cinematic_prediction_time, collector);
        }
    }
}

void cinematic_demand_predicted_resources(c_tag_resource_collector * collector)
{
    if (cinematic_new_globals->cinematic_tag_index != NONE && cinematic_new_globals->scene_tag_index != NONE)
    {
        s_cinematic_scene * scene = static_cast<s_cinematic_scene *>(tag_get('cisc', cinematic_new_globals->scene_tag_index));
        if (scene != NULL)
        {
            long prediction_frames = k_cinematic_prediction_time;
            if (prediction_frames > 0)
            {
                iterate_future_shots(prediction_frames, &cinematic_predict_shot, collector);
            }
        }
    }
}

void cinematic_start_user_skip_fade_out(void)
{
    rgb_color fade_color = *global_real_rgb_black;
    if (cinematic_new_globals->cinematic_tag_index != NONE)
    {
        s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', cinematic_new_globals->cinematic_tag_index));
        if (cinematic->skip_transition_tag_index != NONE)
        {
            s_cinematic_transition_layout * transition = static_cast<s_cinematic_transition_layout *>(tag_get('citr', cinematic->skip_transition_tag_index));
            fade_color = *reinterpret_cast<rgb_color const *>(transition->fade_color);
        }
    }
    cinematic_fade_out(fade_color.red, fade_color.green, fade_color.blue, 10);
    cinematic_skip_ui_set_active(false);
    cinematic_globals->cinematic_fade_active_for_user_skip = true;
}

long cinematic_find_cinematic_by_name(long name)
{
    long result = NONE;
    scenario * active_scenario = global_scenario_get();
    for (long i = 0; i < active_scenario->cinematics.count; ++i)
    {
        s_scenario_cinematic_reference * ref = static_cast<s_scenario_cinematic_reference *>(tag_block_get_element_with_size(&active_scenario->cinematics, i, 0x14));
        if (ref->cinematic.index != NONE)
        {
            s_cinematic_tag_layout * cinematic = static_cast<s_cinematic_tag_layout *>(tag_get('cine', ref->cinematic.index));
            if (cinematic != NULL && name == cinematic->name)
            {
                result = ref->cinematic.index;
                break;
            }
        }
    }
    return result;
}
