/* ---------- headers */

#include "omaha\render\render_information.h"
#include "omaha\cseries\cseries.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_globals.h"
#include "graphicslib\render_globals.h"
#include "graphicslib\render_time.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cache\restricted_memory_section.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\game_options.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_instance_occlusion.h"
#include "omaha\rasterizer\rasterizer_occlusion_queries.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_surface_tiling.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_commands.h"
#include "omaha\render\render_flags.h"
#include "omaha\render\render_frame_memory.h"
#include "omaha\render\render_lens_flares.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\render_sky.h"
#include "omaha\render\render_structure.h"
#include "omaha\render\render_visibility.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render.cpp"

/* ---------- constants */

static long const k_global_render_memory_size = 0x80000;

static float const k_instant_event_duration = 1.0f / 30.0f;
static float const k_longer_than_instant_event_duration = k_instant_event_duration * (1.0f + k_real_epsilon);

/* ---------- definitions */

/* ---------- prototypes */

extern void reset_single_pass_render_distance(void);
extern bool game_is_ui_shell(void);
extern real_vector4d * set_real_vector4d(real_vector4d * vector, float i, float j, float k, float l);

static void render_fullscreen_text_internal(s_render_fullscreen_text_context const * context, c_draw_string * draw_string, c_font_cache_base * font_cache);

/* ---------- globals */

void * g_restricted_render_memory = NULL;
c_restricted_section g_restricted_render_memory_section;

/* ---------- public code */

void render_initialize(void)
{
    g_restricted_render_memory = _physical_memory_malloc(_memory_stage_game_initialize, "render data", k_global_render_memory_size, 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 81);
    g_restricted_render_memory_section.initialize(g_restricted_render_memory, k_global_render_memory_size, static_cast<e_critical_sections>(35), static_cast<e_synchronization_semaphore>(NONE));
    restricted_region_create(k_global_render_data_region, &g_restricted_render_memory_section, static_cast<e_critical_sections>(34), NULL);
    restricted_region_lock_primary(k_global_render_data_region);
    c_render_globals::set_frame_index(0);
    c_render_globals::set_frame_time(0.0f);
    debug_checkpoint_memory("after c_render_primitive_list::initialize_for_game()", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 93);
    render_objects_initialize();
    render_debug_initialize();
    c_object_renderer::initialize();
}

void render_initialize_for_new_map(void)
{
    debug_render_freeze = false;
    c_player_view::last_static_instance_bsp_mask = 0;
    c_render_globals::set_frame_time(0.0f);
    g_render_time.init();
    render_objects_initialize_for_new_map();
    reset_single_pass_render_distance();
}

void render_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    (void)activating_structure_bsp_mask;
    c_structure_renderer::reset();
}

void render_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    (void)deactivating_structure_bsp_mask;
}

void render_dispose_from_old_map(void)
{
    render_objects_dispose_from_old_map();
    c_structure_renderer::reset();
}

void render_dispose(void)
{
    render_objects_dispose();
    render_debug_dispose();
    restricted_region_unlock_primary(k_global_render_data_region);
    restricted_region_destroy(k_global_render_data_region);
    if (g_restricted_render_memory != NULL)
    {
        physical_memory_free(g_restricted_render_memory);
        g_restricted_render_memory = NULL;
    }
}

void render_prepare_for_window(long player_window_index, e_output_user_index user_index)
{
    render_objects_prepare_for_window(user_index);
    render_sky_prepare_for_window();
    c_render_flags::prepare_for_player_window(player_window_index);
    cinematic_render_prepare_for_window();

    bool expire_old_entries = true;
    expire_old_entries = !debug_render_freeze;
    unsigned long type_mask = 0x34;
    rasterizer_occlusions_retrieve(player_window_index, type_mask, expire_old_entries);
    rasterizer_instance_occlusions_retrieve(player_window_index);
}

void render_frame_begin(void)
{
    bool repeating_frame;
    static long profile_definition_index = profiler_add_new_definition("render_frame_begin", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 201);
    c_profile_instance profiler_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profiler_instance.begin();
    }

    repeating_frame = false;
    render_update_debug_commands();
    c_render_frame_memory::reset();
    if (!repeating_frame)
    {
        render_visibility_reset_visible_clusters_for_frame();
    }
    c_render_information::clear_frame();
    c_render_flags::prepare_for_frame();
    occlusion_profile_get()->clear();
    lens_flares_garbage_collect();
    chud_render_frame_begin();
    if (game_options_valid())
    {
        c_surface_tiling::force_4x_msaa_enable(game_is_ui_shell());
    }
    else
    {
        c_surface_tiling::force_4x_msaa_enable(false);
    }
    c_surface_tiling::update_tiling_configuration();
}

void render_window_reset(e_output_user_index user_index)
{
    (void)user_index;
    static long profile_definition_index = profiler_add_new_definition("render_window_reset", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 254);
    c_profile_instance profile_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    c_rasterizer::window_reset();
}

void initialize_default_shader_extern_info(s_shader_extern_info * info)
{
    memset(info, 0, sizeof(s_shader_extern_info));

    info->context = NONE;
    info->cpu_memory_pool_designator = NONE;
    info->memory_pool_designator = NONE;
    info->tertiary_memory_pool_designator = NONE;
    info->secondary_memory_pool_designator = NONE;
    info->lighting.lightprobe_sample = c_geometry_sampler::m_default_lightprobe_sample;
    negate_vector3d(global_up3d, &info->lighting.shadow_direction);
    info->lighting.cinematic_sh_light_index = NONE;
    info->lighting.cubemap_state.set_defaults();
    set_real_vector4d(&info->dynamic_parameters_0, 0.0f, 0.0f, 0.0f, 0.0f);
    set_real_vector4d(&info->dynamic_parameters_1, 0.0f, 0.0f, 0.0f, 0.0f);
}

void render_fullscreen_text(s_render_fullscreen_text_context const * context, bool game_has_crashed)
{
    if (game_has_crashed)
    {
        c_simple_font_draw_string draw_string;
        render_fullscreen_text_internal(context, &draw_string, NULL);
    }
    else
    {
        c_rasterizer_draw_string draw_string;
        c_font_cache_mt_safe font_cache;
        draw_string.set_font(_font_id_fallback);
        render_fullscreen_text_internal(context, &draw_string, &font_cache);
    }
}

/* ---------- private code */

static void render_fullscreen_text_internal(s_render_fullscreen_text_context const * context, c_draw_string * draw_string, c_font_cache_base * font_cache)
{
    argb_color text_argb_color;
    argb_color shadow_argb_color;
    argb_color const * shadow_color_ptr = NULL;

    assert_tag_debug_untracked_jul_11_2011(297, context!=NULL);

    real_rgb_color const * text_color = context->text_color == NULL ? global_real_rgb_white : context->text_color;
    text_argb_color.rgb = *text_color;
    text_argb_color.alpha = 1.0f;

    if (context->shadow_color != NULL)
    {
        shadow_argb_color.rgb = *context->shadow_color;
        shadow_argb_color.alpha = 1.0f;
        shadow_color_ptr = &shadow_argb_color;
        draw_string->set_shadow_color(shadow_color_ptr);
    }

    draw_string->set_color(&text_argb_color);
    draw_string->set_scale(context->font_scale);
    draw_string->draw(font_cache, version_get_full_string());

    if (context->string != NULL)
    {
        draw_string->draw_more(font_cache, "\r\n");
        draw_string->draw_more(font_cache, context->string);
    }
}
