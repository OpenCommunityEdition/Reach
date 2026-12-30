/* ---------- headers */

#include <math.h>
#include <ppcintrinsics.h>
#include <stdio.h>
#include <string.h>
#include <xtl.h>
#include <xgraphics.h>
#include <d3dx9.h>
#include <pix.h>

#include "omaha\main\main_screenshot.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "graphicslib\imposter_snapshot.h"
#include "graphicslib\render_globals.h"
#include "omaha\bink\bink_playback.h"
#include "omaha\bitmaps\tiff_file.h"
#include "omaha\cache\xenon_geometry_cache.h"
#include "omaha\cache\xenon_texture_cache.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cubemaps\cubemap.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\effects\screen_effect.h"
#include "omaha\game\player_mapping.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\interface\components\film_screenshot_storage_component.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\overhead_map.h"
#include "omaha\interface\user_interface.h"
#include "omaha\main\console.h"
#include "omaha\main\main.h"
#include "omaha\main\main_render.h"
#include "omaha\main\screenshot_movie.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\tools\telnet_console.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_hue_saturation.h"
#include "omaha\rasterizer\rasterizer_lut_control.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_projection.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\render\camera_fx_settings.h"
#include "omaha\render\depth_of_field.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_frame_memory.h"
#include "omaha\render\render_objects_static_lighting.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_2d_screen_view.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\tag_files\files.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\main_screenshot.cpp"

/* ---------- constants */

enum
{
    k_maximum_screenshot_size = 32,
    k_screenshot_cubemap_size = 512,
    k_maximum_object_snapshot_task_index = 9999,
};

enum e_geometry_block_type
{
    _geometry_block_type_screenshot = 2,
};

enum e_texture_cache_block_type
{
    _texture_cache_block_type_screenshot = 2,
};

enum
{
    _clear_target = 0x0F,
};

enum
{
    _shader_scale_copy = 2,
    _shader_bloom_downsample_4x4_calc_bloom = 5,
    _shader_screenshot_combine = 28,
    _shader_downsample_2x2 = 29,
    _shader_rotate_2d = 30,
    _shader_screenshot_display = 38,
    _shader_crop = 40,
    _shader_screenshot_combine_DOF = 41,
    _shader_gamma_correct = 42,
    _shader_apply_color_matrix = 50,
    _shader_screenshot_memexport = 83,
};

enum
{
    k_ps_crop_texcoord_xform = 3,
    k_ps_crop_bounds = 4,
    k_ps_rotate_2d_offset = 3,
    k_ps_screenshot_display_swap_color_channels = 5,
    k_ps_apply_color_matrix_dest_red = 3,
    k_ps_apply_color_matrix_dest_green = 4,
    k_ps_apply_color_matrix_dest_blue = 5,
    k_ps_apply_color_matrix_dest_alpha = 6,
    k_postprocess_contrast = 132,
};

/* ---------- external declarations */

extern void render_screen_shaders(
    s_screen_effect_shader_sample_result * sample_result,
    long layer,
    e_surface target_surface,
    e_surface source_surface,
    real_rectangle2d const * bounds);

extern bool switch_to_zone_set_containing_bsp(long bsp_index);

extern bool g_cinematic_restrict_scissor_rect;
extern float g_screenspace_scale_x;
extern float g_screenspace_scale_y;
extern float g_screenspace_offset_x;
extern float g_screenspace_offset_y;
extern bool g_use_command_buffers;

/* ---------- definitions */

struct s_postprocess_settings_layout
{
    unsigned char m_reserved_00[0x08];
    long m_accum;
    unsigned char m_reserved_0C[0x14 - 0x0C];
    long m_bloom;
    unsigned char m_reserved_18[0x28 - 0x18];
    bool m_allow_debug_display;
    bool m_tone_curve;
};

struct s_screenshot_camera_fx_values_layout
{
    unsigned char m_reserved_00[0x34];
    float m_dof_param_34;
    float m_dof_param_38;
    unsigned char m_reserved_3C[0x110 - 0x3C];
    float m_bloom_point;
    float m_bloom_inherent;
};

struct s_player_view_layout
{
    unsigned char m_reserved_00[0x10];
    s_observer_depth_of_field m_observer_depth_of_field;
    unsigned char m_reserved_24[0x388 - 0x24];
    e_window_index m_window_index;
    unsigned char m_reserved_38C[0x398 - 0x38C];
    e_controller_index m_controller_index;
    unsigned char m_reserved_39C[0x3A8 - 0x39C];
    c_blur m_blur;
};

struct s_screenshot_memexport_vertex
{
    float x;
    float y;
    float u;
    float v;
    unsigned long color;
};

struct s_screenshot_globals
{
    volatile bool simple_screenshot;                       // 0x000
    volatile long screenshot_width;                        // 0x004
    volatile long screenshot_height;                       // 0x008
    volatile long num_screenshots;                         // 0x00C
    volatile long num_screenshots_taken;                   // 0x010
    volatile bool in_progress;                             // 0x014
    volatile bool calculating_bloom;                       // 0x015
    volatile bool disable_hud;                             // 0x016
    volatile bool render_ui;                               // 0x017
    volatile bool disable_screen_effects;                  // 0x018
    volatile bool take_screenshot;                         // 0x019
    volatile bool calc_bloom;                              // 0x01A
    volatile bool composite_bloom;                         // 0x01B
    volatile bool raw_HDR;                                 // 0x01C
    volatile bool anisotropic_override;                    // 0x01D
    volatile bool copy_to_display_while_rendering;         // 0x01E
    volatile bool disable_first_person;                    // 0x01F
    volatile bool force_smaller_tiles;                     // 0x020
    volatile bool override_exposure;                       // 0x021
    volatile long delay_timer;                             // 0x024
    volatile float exposure_override;                      // 0x028
    void (*volatile tile_callback)(long, long, long, long, long, long, long, long); // 0x02C
    volatile bool force_exact_tiling_by_expanding_size;    // 0x030
    s_saved_camera *volatile saved_camera_buffer;          // 0x034
    D3DTexture memexport_texture;                          // 0x038 (0x34 bytes)
    GPU_MEMEXPORT_STREAM_CONSTANT memexport_stream_constant; // 0x06C (0x10 bytes)
    c_synchronized_int32 *volatile completion_fence_handle; // 0x07C
    volatile bool take_screenshot_with_depth;              // 0x080
    volatile bool save_screenshot_as_tga;                  // 0x081
    volatile bool save_camera_to_file;                     // 0x082
    volatile bool capture_cubemap;                         // 0x083
    volatile bool use_d3d_cubemap_format;                  // 0x084
    bool (*volatile position_callback)(long, real_point3d *, float *); // 0x088
    char filename[256];                                    // 0x08C
    volatile bool render_object_thumbnails;                // 0x18C
    char thumbnail_config_filename[256];                   // 0x18D
    volatile bool object_snapshot_enabled;                 // 0x28D
    volatile long object_snapshot_task_index;              // 0x290
    volatile long object_snapshot_model_index;             // 0x294
    volatile bool structure_instance_snapshot_enabled;     // 0x298
    volatile long structure_instance_snapshot_bsp_index;   // 0x29C
};

class c_screenshot_render_engine
{
public:
    bool capture_screenshot_if_requested(c_view_stack * view_stack, c_player_view * view, c_camera_fx_values * camera_fx_values, long view_count);
    bool post_render_capture_screenshot_if_requested(void);
    static void crop_render_to_tile_size(e_surface surface, e_surface dest_surface, long tile_width, long tile_height, long explicit_shader_index);
    static void preshrink_surface(float & current_size_x, float & current_size_y, float desired_size_x, float desired_size_y, e_surface surface);

private:
    static void clear_screenshot_settings(void);
    bool init_tiling_settings(void);
    void setup_render_state(void);
    bool open_screenshot_files(void);
    void close_screenshot_files(void);
    static void init_bloom_accumulate(unsigned long color);
    void calculate_bloom(void);
    bool build_camera_view(long tile_x, long tile_y);
    void build_rasterizer_projection(void);
    void render_single_tile(void);
    void bloom_accumulate_single_tile(long tile_x, long tile_y);
    void render_screenshot(void);
    bool build_cubemap_view(long tile_x, long tile_y, real_point3d const * position, long * face_index);
    void composite_single_tile(long tile_x, long tile_y);
    static void initialize_render_display(void);
    void copy_composited_tile_to_display(long tile_x, long tile_y);
    void save_composited_tile_to_file(long tile_x, long tile_y);

    bool m_allow_game_rendering;                                            // 0x000
    c_view_stack * m_view_stack;                                            // 0x004
    c_player_view * m_view;                                                 // 0x008
    c_camera_fx_values * m_camera_fx_values;                                // 0x00C
    s_screen_effect_settings m_screen_effects;                              // 0x010
    s_screen_effect_shader_sample_result m_screen_effect_shaders;           // 0x078
    long m_screenshot_width;                                                // 0x11C
    long m_screenshot_height;                                               // 0x120
    long m_tile_width;                                                      // 0x124
    long m_tile_height;                                                     // 0x128
    long m_tile_count_x;                                                    // 0x12C
    long m_tile_count_y;                                                    // 0x130
    bool m_depth_of_field;                                                  // 0x134
    long m_player_window_count;                                             // 0x138
    void * m_tiff_handle;                                                   // 0x13C
    void * m_tiff_handle_bloom;                                             // 0x140
    void * m_tiff_handle_depth;                                             // 0x144
    char m_filename[512];                                                   // 0x148
    char m_filename_depth[512];                                             // 0x348
    char m_filename_bloom[512];                                             // 0x548
    s_file_reference m_file;                                                // 0x748
    s_file_reference m_file_depth;                                          // 0x858
    s_file_reference m_file_bloom;                                          // 0x968
};

/* ---------- prototypes */

void screenshot_to_memory_tile_callback(long tile_x, long tile_y, long tile_width, long tile_height, long screenshot_width, long screenshot_height, long screenshot_index, long surface_index);
bool screenshot_allow_screen_effects(void);
void get_snapshot_filename_prefix(char const * base_name, char const * category, long task_index, char * out_prefix);

/* ---------- globals */

long g_screenshot_anisotropic_level = 16;
float g_screenshot_gamma = 1.95f;

/* ---------- private variables */

static s_screenshot_globals screenshot_globals;
static long g_debug_bmp_save_count;
static bool g_debug_save_screenshot_bmp;

/* ---------- public code */

bool is_taking_screenshot(void)
{
    __lwsync();
    return screenshot_globals.take_screenshot;
}

void reset_num_screenshots_taken(void)
{
    screenshot_globals.num_screenshots_taken = 0;
}

void dump_camera_to_file(char const * name, render_camera const * camera)
{
    if (screenshot_globals.tile_callback == NULL)
    {
        char filename[512];
        FILE * file = NULL;
        c_debug_output_path debug_output_path;

        csnzprintf(filename, NUMBEROF(filename), "%s%s_camera.txt", debug_output_path.get_root(), name);
        file = fopen(filename, "w");
        if (file != NULL)
        {
            real_rectangle2d frustum_bounds;
            render_projection projection;

            render_camera_build_viewport_frustum_bounds(camera, &frustum_bounds);
            render_camera_build_projection(camera, &frustum_bounds, &projection, 0.0f);
            fwrite(camera, sizeof(*camera), 1, file);
            fwrite(&frustum_bounds, sizeof(frustum_bounds), 1, file);
            fwrite(&projection, sizeof(projection), 1, file);
            fclose(file);
        }
    }
}

bool screenshot_render(c_view_stack * view_stack, c_player_view * player_view, c_camera_fx_values * fx_values, long player_window_count)
{
    c_screenshot_render_engine screenshot_engine;
    return screenshot_engine.capture_screenshot_if_requested(view_stack, player_view, fx_values, player_window_count);
}

bool c_screenshot_render_engine::capture_screenshot_if_requested(c_view_stack * view_stack, c_player_view * view, c_camera_fx_values * camera_fx_values, long view_count)
{
    vassert_tag_debug_untracked_jul_11_2011(357, view_stack, "view");

    m_view_stack = view_stack;
    m_view = view;
    m_camera_fx_values = camera_fx_values;
    m_allow_game_rendering = true;
    m_player_window_count = view_count;

    if (!main_is_switching_zone_sets()
        && (screenshot_globals.take_screenshot || movie_recording())
        && !screenshot_globals.simple_screenshot)
    {
        if (screenshot_globals.delay_timer > 0)
        {
            screenshot_globals.delay_timer--;
        }
        else
        {
            m_allow_game_rendering = false;
            if (!movie_recording() || movie_record_this_frame())
            {
                if (view_count > 1)
                {
                    generate_event(_event_warning, "screenshot: cannot capture multiple-view screenshot - capturing only the first player's view");
                }
                if (init_tiling_settings())
                {
                    bool old_cinematic_restrict_scissor_rect;

                    screenshot_globals.in_progress = true;
                    screenshot_globals.calculating_bloom = false;
                    old_cinematic_restrict_scissor_rect = g_cinematic_restrict_scissor_rect;
                    g_cinematic_restrict_scissor_rect = false;
                    if (!open_screenshot_files())
                    {
                        generate_event(_event_warning, "screenshots: cannot open screenshot files, file name may be invalid, or disk full");
                    }
                    else
                    {
                        setup_render_state();
                        if (screenshot_globals.save_camera_to_file)
                        {
                            dump_camera_to_file(screenshot_globals.filename, view_stack->get_rasterizer_camera());
                        }
    if (screenshot_globals.saved_camera_buffer != NULL)
    {
        render_camera const * camera = view_stack->get_rasterizer_camera();

        screenshot_globals.saved_camera_buffer->camera = *camera;
        render_camera_build_viewport_frustum_bounds(
            camera,
            reinterpret_cast<real_rectangle2d *>(screenshot_globals.saved_camera_buffer->m_camera_metadata));
        render_camera_build_projection(
            camera,
            reinterpret_cast<real_rectangle2d *>(screenshot_globals.saved_camera_buffer->m_camera_metadata),
            &screenshot_globals.saved_camera_buffer->projection,
            0.0f);
    }
                        if (screenshot_globals.calc_bloom || screenshot_globals.composite_bloom)
                        {
                            calculate_bloom();
                        }
                        else
                        {
                            init_bloom_accumulate(0xFF000000);
                        }
                        render_screenshot();
                        close_screenshot_files();
                        if (screenshot_globals.completion_fence_handle != NULL)
                        {
                            unsigned long fence = c_rasterizer::insert_fence();
                            screenshot_globals.completion_fence_handle->set(fence);
                        }
                        g_screenspace_scale_x = 1.0f;
                        g_screenspace_scale_y = 1.0f;
                        g_screenspace_offset_x = 0.0f;
                        g_screenspace_offset_y = 0.0f;
                        g_cinematic_restrict_scissor_rect = old_cinematic_restrict_scissor_rect;
                    }
                }
            }
            bool clear_settings = true;
            if (!movie_advance_frame())
            {
            }
            else
            {
                m_allow_game_rendering = false;
                clear_settings = false;
            }
            screenshot_globals.in_progress = false;
            if (clear_settings)
            {
                clear_screenshot_settings();
            }
        }
    }
    return m_allow_game_rendering;
}

void c_screenshot_render_engine::clear_screenshot_settings(void)
{
    screenshot_globals.take_screenshot = false;
    screenshot_globals.disable_hud = false;
    screenshot_globals.render_ui = true;
    screenshot_globals.disable_screen_effects = false;
    screenshot_globals.calc_bloom = false;
    screenshot_globals.composite_bloom = false;
    screenshot_globals.raw_HDR = false;
    screenshot_globals.simple_screenshot = false;
    screenshot_globals.anisotropic_override = false;
    screenshot_globals.copy_to_display_while_rendering = true;
    screenshot_globals.force_smaller_tiles = true;
    screenshot_globals.disable_first_person = false;
    screenshot_globals.tile_callback = NULL;
    screenshot_globals.force_exact_tiling_by_expanding_size = false;
    screenshot_globals.saved_camera_buffer = NULL;
    screenshot_globals.override_exposure = false;
    screenshot_globals.completion_fence_handle = NULL;
    screenshot_globals.take_screenshot_with_depth = false;
    screenshot_globals.save_screenshot_as_tga = false;
    screenshot_globals.save_camera_to_file = false;
    screenshot_globals.capture_cubemap = false;
    screenshot_globals.use_d3d_cubemap_format = false;
}

bool c_screenshot_render_engine::init_tiling_settings(void)
{
    bool result = false;

    if (screenshot_globals.capture_cubemap)
    {
        m_tile_width = screenshot_globals.screenshot_width;
        m_tile_height = screenshot_globals.screenshot_height;
        m_tile_count_x = 4;
        m_tile_count_y = 3;
        m_screenshot_width = m_tile_width * m_tile_count_x;
        m_screenshot_height = m_tile_height * m_tile_count_y;
        m_depth_of_field = false;
    }
    else
    {
        m_screenshot_width = screenshot_globals.screenshot_width;
        m_screenshot_height = screenshot_globals.screenshot_height;
        m_depth_of_field = s_depth_of_field::get_enabled() || (reinterpret_cast<s_player_view_layout *>(m_view)->m_observer_depth_of_field.flags & 1) != 0;
        bool distortion = c_render_globals::get_distortion_history();
        bool force_smaller_tiles = c_render_globals::get_force_smaller_screenshot_tiles();
        if (m_depth_of_field || distortion || force_smaller_tiles || screenshot_globals.force_smaller_tiles)
        {
            float scale_x = static_cast<float>(m_screenshot_width) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
            float scale_y = static_cast<float>(m_screenshot_height) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
            long depth_of_field_blur_extent_x = static_cast<long>(ceil(20.0f * scale_x));
            long depth_of_field_blur_extent_y = static_cast<long>(ceil(20.0f * scale_y));

            if (4 * depth_of_field_blur_extent_x > c_rasterizer::render_globals.k_render_resolution_x
                || 4 * depth_of_field_blur_extent_y > c_rasterizer::render_globals.k_render_resolution_y)
            {
                long maximum_size_x = static_cast<long>(static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x * c_rasterizer::render_globals.k_render_resolution_x) / 72.0f);
                long maximum_size_y = static_cast<long>(static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y * c_rasterizer::render_globals.k_render_resolution_y) / 72.0f);

                generate_event(_event_warning, "screenshot: screenshot is too large to support depth of field (maximum size is approx. %d x %d).  decrease size or turn off depth of field", maximum_size_x, maximum_size_y);
                goto done;
            }
            m_tile_width = static_cast<long>(ceil(static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x) * 0.5f));
            m_tile_height = static_cast<long>(ceil(static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y) * 0.5f));
        }
        else
        {
            m_tile_width = c_rasterizer::render_globals.k_render_resolution_x;
            m_tile_height = c_rasterizer::render_globals.k_render_resolution_y;
        }
        m_tile_width &= ~15;
        m_tile_height &= ~15;
        assert_tag_debug_untracked_jul_11_2011(589, (m_tile_width > 0) && (m_tile_height > 0));
        m_tile_count_x = static_cast<long>(ceil(static_cast<float>(m_screenshot_width) / static_cast<float>(m_tile_width)));
        m_tile_count_y = static_cast<long>(ceil(static_cast<float>(m_screenshot_height) / static_cast<float>(m_tile_height)));
        while (m_tile_count_x * (m_tile_width - 16) >= m_screenshot_width)
        {
            m_tile_width -= 16;
        }
        while (m_tile_count_y * (m_tile_height - 16) >= m_screenshot_height)
        {
            m_tile_height -= 16;
        }
        if (screenshot_globals.force_exact_tiling_by_expanding_size)
        {
            m_screenshot_width = m_tile_width * m_tile_count_x;
            m_screenshot_height = m_tile_height * m_tile_count_y;
        }
        if (screenshot_globals.take_screenshot_with_depth)
        {
            assert_tag_debug_untracked_jul_11_2011(612, screenshot_globals.take_screenshot);
        }
    }
    assert_tag_debug_untracked_jul_11_2011(618, m_tile_count_x * m_tile_width >= m_screenshot_width);
    assert_tag_debug_untracked_jul_11_2011(619, m_tile_count_y * m_tile_height >= m_screenshot_height);
    assert_tag_debug_untracked_jul_11_2011(620, m_tile_width % 16 == 0);
    assert_tag_debug_untracked_jul_11_2011(621, m_tile_height % 16 == 0);
    assert_tag_debug_untracked_jul_11_2011(625, !(screenshot_globals.save_screenshot_as_tga && (m_tile_count_x * m_tile_count_y != 1)));
    result = true;

done:
    return result;
}

void c_screenshot_render_engine::setup_render_state(void)
{
    console_clear();
    console_close();
    c_rasterizer_shaders::set_gprs_allocation(_gpr_allocation_default);
    geometry_cache_block_for_one_frame(_geometry_block_type_screenshot);
    texture_cache_block_for_one_frame(_texture_cache_block_type_screenshot);
    m_screen_effects.set_defaults();
    m_screen_effect_shaders.set_defaults();
    if (screenshot_allow_screen_effects())
    {
        screen_effect_sample(
            first_output_user(),
            &m_view_stack->get_rasterizer_camera()->position,
            &m_view_stack->get_rasterizer_camera()->forward,
            &m_screen_effects,
            &m_screen_effect_shaders);
    }
}

bool c_screenshot_render_engine::open_screenshot_files(void)
{
    bool result = false;

    m_tiff_handle = NULL;
    m_tiff_handle_bloom = NULL;
    m_tiff_handle_depth = NULL;
    if (screenshot_globals.tile_callback == NULL)
    {
        if (movie_recording())
        {
            movie_build_filename(m_filename, NUMBEROF(m_filename));
        }
        else
        {
            char const * extension = screenshot_globals.save_screenshot_as_tga ? "tga" : "tif";

            csnzprintf(m_filename, NUMBEROF(m_filename), "%s.%s", screenshot_globals.filename, extension);
            csnzprintf(m_filename_depth, NUMBEROF(m_filename_depth), "%s_depth.%s", screenshot_globals.filename, extension);
            csnzprintf(m_filename_bloom, NUMBEROF(m_filename_bloom), "%s_bloom.%s", screenshot_globals.filename, extension);
        }
        file_reference_create_from_path(&m_file, m_filename, false);
        file_create_parent_directories_if_not_present(&m_file);
        if (screenshot_globals.take_screenshot_with_depth)
        {
            file_reference_create_from_path(&m_file_depth, m_filename_depth, false);
            file_create_parent_directories_if_not_present(&m_file_depth);
        }
        if (screenshot_globals.calc_bloom && screenshot_globals.raw_HDR)
        {
            file_reference_create_from_path(&m_file_bloom, m_filename_bloom, false);
            file_create_parent_directories_if_not_present(&m_file_bloom);
        }
        if (screenshot_globals.save_screenshot_as_tga)
        {
            result = true;
        }
        else
        {
            char const * error_message;

            error_message = tiff_export_begin_tiled(
                &m_file,
                m_screenshot_width,
                m_screenshot_height,
                m_tile_width,
                m_tile_height,
                4,
                screenshot_globals.raw_HDR ? 16 : 8,
                screenshot_globals.raw_HDR,
                &m_tiff_handle);
            result = error_message == NULL;
            if (result && screenshot_globals.calc_bloom && screenshot_globals.raw_HDR)
            {
                error_message = tiff_export_begin_tiled(
                    &m_file_bloom,
                    c_rasterizer::render_globals.k_render_resolution_x / 4,
                    c_rasterizer::render_globals.k_render_resolution_y / 4,
                    c_rasterizer::render_globals.k_render_resolution_x / 4,
                    c_rasterizer::render_globals.k_render_resolution_y / 4,
                    4,
                    16,
                    true,
                    &m_tiff_handle_bloom);
                result = error_message == NULL;
            }
            if (result && screenshot_globals.take_screenshot_with_depth)
            {
                error_message = tiff_export_begin_tiled(
                    &m_file_depth,
                    m_screenshot_width,
                    m_screenshot_height,
                    m_tile_width,
                    m_tile_height,
                    1,
                    32,
                    true,
                    &m_tiff_handle_depth);
                result = error_message == NULL;
            }
        }
    }
    else
    {
        result = true;
    }
    return result;
}

void c_screenshot_render_engine::close_screenshot_files(void)
{
    if (screenshot_globals.tile_callback == NULL)
    {
        if (!screenshot_globals.save_screenshot_as_tga)
        {
            tiff_export_end_tiled(m_tiff_handle);
            if (screenshot_globals.calc_bloom && m_tiff_handle_bloom != NULL)
            {
                tiff_export_end_tiled(m_tiff_handle_bloom);
            }
            if (screenshot_globals.take_screenshot_with_depth && m_tiff_handle_depth != NULL)
            {
                tiff_export_end_tiled(m_tiff_handle_depth);
            }
        }
        if (screenshot_globals.take_screenshot_with_depth)
        {
        }
    }
}

void c_screenshot_render_engine::init_bloom_accumulate(unsigned long color)
{
    c_surface::set(0, _surface_aux_small);
    c_rasterizer::clear(_clear_target, color, 1.0f, 0);
    c_surface::resolve(_surface_aux_small, 0);
}

void c_screenshot_render_engine::calculate_bloom(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "screenshot bloom");

    screenshot_globals.calculating_bloom = true;
    assert_tag_debug_untracked_jul_11_2011(1332, !screenshot_globals.capture_cubemap);
    bool old_render_ui = screenshot_globals.render_ui;
    screenshot_globals.render_ui = false;
    init_bloom_accumulate(0);
    for (long tile_y = 0; tile_y < m_tile_count_y; tile_y++)
    {
        for (long tile_x = 0; tile_x < m_tile_count_x; tile_x++)
        {
            build_camera_view(tile_x, tile_y);
            render_single_tile();
            bloom_accumulate_single_tile(tile_x, tile_y);
        }
    }
    screenshot_globals.render_ui = old_render_ui;
    bool old_debug_display = reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings)->m_allow_debug_display;
    const_cast<s_postprocess_settings_layout *>(reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings))->m_allow_debug_display = false;
    c_screen_postprocess::postprocess_bloom_buffer(_surface_aux_small, *m_camera_fx_values, _splitscreen_res_default);
    const_cast<s_postprocess_settings_layout *>(reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings))->m_allow_debug_display = old_debug_display;
    if (m_tiff_handle_bloom != NULL)
    {
        tiff_export_add_tile_from_surface(
            m_tiff_handle_bloom,
            _surface_aux_small,
            _surface_screenshot_composite_16f,
            0,
            0,
            0,
            0,
            c_rasterizer::render_globals.k_render_resolution_x / 4,
            c_rasterizer::render_globals.k_render_resolution_y / 4);
    }

    RASTERIZER_PIX_END_EVENT();
    screenshot_globals.calculating_bloom = false;
}

bool c_screenshot_render_engine::build_camera_view(long tile_x, long tile_y)
{
    real_rectangle2d frustum_bounds;
    render_camera * camera = m_view_stack->get_rasterizer_camera_modifiable();

    *m_view_stack->get_render_camera_modifiable() = *camera;
    camera->enlarge_view = true;
    camera->enlarge_size_x = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x) / static_cast<float>(m_screenshot_width);
    camera->enlarge_size_y = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y) / static_cast<float>(m_screenshot_height);
    camera->enlarge_center.x = (((static_cast<float>(tile_x) + 0.5f) * static_cast<float>(m_tile_width)) / static_cast<float>(m_screenshot_width)) * 2.0f - 1.0f;
    camera->enlarge_center.y = (((static_cast<float>(tile_y) + 0.5f) * static_cast<float>(m_tile_height)) / static_cast<float>(m_screenshot_height)) * -2.0f + 1.0f;
    *m_view_stack->get_rasterizer_camera_modifiable() = *camera;
    render_camera_build_viewport_frustum_bounds(m_view_stack->get_rasterizer_camera(), &frustum_bounds);
    render_camera_build_projection(m_view_stack->get_rasterizer_camera(), &frustum_bounds, m_view_stack->get_rasterizer_projection_modifiable(), 0.0f);
    *m_view_stack->get_render_projection_modifiable() = *m_view_stack->get_rasterizer_projection();
    g_screenspace_scale_x = static_cast<float>(m_screenshot_width) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
    g_screenspace_scale_y = static_cast<float>(m_screenshot_height) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
    g_screenspace_offset_x = -(static_cast<float>(tile_x * m_tile_width) - static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) * 0.5f);
    g_screenspace_offset_y = -(static_cast<float>(tile_y * m_tile_height) - static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) * 0.5f);
    reinterpret_cast<s_player_view_layout *>(m_view)->m_blur.setup_for_camera(m_view_stack->get_rasterizer_camera(), 1, true, true);
    build_rasterizer_projection();
    return true;
}

void c_screenshot_render_engine::build_rasterizer_projection(void)
{
    vector2d projection_offset = { 0.0f, 0.0f };
    m_view->m_rasterizer_projection.build(
        &m_view_stack->get_rasterizer_projection()->world_to_view,
        m_view_stack->get_rasterizer_projection()->projection_matrix,
        &m_view_stack->get_rasterizer_camera()->render_pixel_bounds,
        &projection_offset);
}

void c_screenshot_render_engine::render_single_tile(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "screenshot tile");

    c_object_iterator<object_datum> iterator;
    iterator.begin(static_cast<unsigned long>(_object_mask_all), 0);
    while (iterator.next())
    {
        render_object_invalidate_cached_render_state(iterator.get_index());
    }
    c_render_frame_memory::reset();
    bool old_render_first_person_enabled = render_first_person_enabled;
    render_first_person_enabled = !screenshot_globals.disable_first_person;
    main_render_view(m_view_stack, m_view, 0);
    render_first_person_enabled = old_render_first_person_enabled;
    c_surface::set(0, c_surface::get_surface_accum_LDR(false));
    if (screenshot_globals.simple_screenshot)
    {
        c_rasterizer::wait_for_gpu_idle();
        c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0);
    }
    else
    {
        c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0);
        if (screenshot_globals.take_screenshot_with_depth)
        {
            c_surface::resolve(_surface_depth_stencil, 4);
        }
    }

    RASTERIZER_PIX_END_EVENT();
}

void c_screenshot_render_engine::bloom_accumulate_single_tile(long tile_x, long tile_y)
{
    float current_size_x;
    float current_size_y;
    float desired_size_x;
    float desired_size_y;
    vector4d offset;

    c_screen_postprocess::setup_rasterizer_for_postprocess(false);
    crop_render_to_tile_size(c_surface::get_surface_accum_LDR(false), c_surface::get_surface_accum_LDR(false), m_tile_width, m_tile_height, _shader_crop);
    e_surface bloom_surface = _surface_aux_bloom;
    c_screen_postprocess::copy(
        _shader_bloom_downsample_4x4_calc_bloom,
        c_surface::get_surface_accum_LDR(false),
        bloom_surface,
        _sampler_filter_point,
        _sampler_address_clamp,
        reinterpret_cast<s_screenshot_camera_fx_values_layout *>(m_camera_fx_values)->m_bloom_point,
        reinterpret_cast<s_screenshot_camera_fx_values_layout *>(m_camera_fx_values)->m_bloom_inherent,
        1.0f,
        1.0f,
        NULL);
    c_surface::resolve(bloom_surface, 0);
    desired_size_x = (static_cast<float>(m_tile_width) / static_cast<float>(m_screenshot_width)) * static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x) / 4.0f;
    desired_size_y = (static_cast<float>(m_tile_height) / static_cast<float>(m_screenshot_height)) * static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y) / 4.0f;
    current_size_x = static_cast<float>(m_tile_width) / 4.0f;
    current_size_y = static_cast<float>(m_tile_height) / 4.0f;
    preshrink_surface(current_size_x, current_size_y, desired_size_x, desired_size_y, bloom_surface);
    offset.i = 0.5f - (current_size_x / desired_size_x) * (static_cast<float>(tile_x) + 0.5f) * static_cast<float>(m_tile_width) / static_cast<float>(m_screenshot_width);
    offset.j = 0.5f - (current_size_y / desired_size_y) * (static_cast<float>(tile_y) + 0.5f) * static_cast<float>(m_tile_height) / static_cast<float>(m_screenshot_height);
    offset.k = offset.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_rotate_2d_offset, 1, &offset);
    c_screen_postprocess::apply_binary_op_ex(
        _shader_rotate_2d,
        bloom_surface,
        _surface_aux_small,
        _surface_aux_small,
        _sampler_filter_bilinear,
        _sampler_address_border,
        current_size_x / desired_size_x,
        0.0f,
        0.0f,
        current_size_y / desired_size_y,
        NULL);
    c_surface::resolve(_surface_aux_small, 0);
}

void c_screenshot_render_engine::crop_render_to_tile_size(e_surface surface, e_surface dest_surface, long tile_width, long tile_height, long explicit_shader_index)
{
    if (tile_width != c_rasterizer::render_globals.k_render_resolution_x
        || tile_height != c_rasterizer::render_globals.k_render_resolution_y
        || surface != dest_surface)
    {
        vector4d crop_bounds;
        vector4d xform;

        crop_bounds.i = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x - tile_width) * 0.5f / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
        crop_bounds.j = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y - tile_height) * 0.5f / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
        crop_bounds.k = 1.0f - crop_bounds.i;
        crop_bounds.l = 1.0f - crop_bounds.j;
        c_rasterizer_shaders::set_pixel_shader_constant(k_ps_crop_bounds, 1, &crop_bounds);
        xform.i = xform.j = 1.0f;
        xform.k = xform.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(k_ps_crop_texcoord_xform, 1, &xform);
        c_screen_postprocess::copy(explicit_shader_index, surface, dest_surface, _sampler_filter_point, _sampler_address_clamp, 1.0f, 1.0f, 1.0f, 1.0f, NULL);
        c_surface::resolve(dest_surface, 0);
    }
}

void c_screenshot_render_engine::preshrink_surface(float & current_size_x, float & current_size_y, float desired_size_x, float desired_size_y, e_surface surface)
{
    long downsample_x = current_size_x > 1.5f * desired_size_x;
    long downsample_y = current_size_y > 1.5f * desired_size_y;

    while (downsample_x || downsample_y)
    {
        c_screen_postprocess::copy(
            _shader_downsample_2x2,
            surface,
            surface,
            _sampler_filter_bilinear,
            _sampler_address_border,
            downsample_x ? 2.0f : 1.0f,
            downsample_y ? 2.0f : 1.0f,
            downsample_x ? -0.5f : 0.0f,
            downsample_y ? -0.5f : 0.0f,
            NULL);
        c_surface::resolve(surface, 0);
        current_size_x = current_size_x * (downsample_x ? 0.5f : 1.0f);
        current_size_y = current_size_y * (downsample_y ? 0.5f : 1.0f);
        downsample_x = current_size_x > 1.5f * desired_size_x;
        downsample_y = current_size_y > 1.5f * desired_size_y;
    }
}

void c_screenshot_render_engine::render_screenshot(void)
{
    for (long screenshot_index = 0; screenshot_index < screenshot_globals.num_screenshots; screenshot_index++)
    {
        real_point3d screenshot_position;

        screenshot_globals.override_exposure = false;
        screenshot_globals.exposure_override = 0.0f;
        if (screenshot_globals.position_callback != NULL)
        {
            float exposure_override = 0.0f;
            bool position_valid = screenshot_globals.position_callback(screenshot_index, &screenshot_position, &exposure_override);

            if (!position_valid)
            {
                continue;
            }
            screenshot_globals.override_exposure = true;
            screenshot_globals.exposure_override = exposure_override;
        }
        else
        {
            screenshot_position = m_view_stack->get_rasterizer_camera()->position;
        }
        if (screenshot_globals.copy_to_display_while_rendering)
        {
            initialize_render_display();
        }
        for (long tile_y = 0; tile_y < m_tile_count_y; tile_y++)
        {
            for (long tile_x = 0; tile_x < m_tile_count_x; tile_x++)
            {
                bool render_tile = true;

                if (screenshot_globals.capture_cubemap)
                {
                    long face_index = NONE;

                    c_surface::set_depth_stencil(_surface_depth_stencil);
                    render_tile = build_cubemap_view(tile_x, tile_y, &screenshot_position, &face_index);
                }
                else if (!screenshot_globals.simple_screenshot)
                {
                    c_surface::set_depth_stencil(_surface_depth_stencil);
                    render_tile = build_camera_view(tile_x, tile_y);
                }
                if (render_tile)
                {
                    render_single_tile();
                }
                else
                {
                    c_surface::set(0, c_surface::get_surface_accum_LDR(false));
                    c_rasterizer::clear(_clear_target, 0, 1.0f, 0);
                    c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0);
                }
                composite_single_tile(tile_x, tile_y);
                if (screenshot_globals.copy_to_display_while_rendering)
                {
                    copy_composited_tile_to_display(tile_x, tile_y);
                }
                if (screenshot_globals.tile_callback != NULL)
                {
                    e_surface source_surface = screenshot_globals.raw_HDR ? _surface_window_18 : _surface_screenshot_composite_8bit;
                    screenshot_globals.tile_callback(tile_x, tile_y, m_tile_width, m_tile_height, m_screenshot_width, m_screenshot_height, screenshot_index, source_surface);
                }
                save_composited_tile_to_file(tile_x, tile_y);
            }
        }
        if (screenshot_globals.num_screenshots > 1)
        {
            screenshot_globals.num_screenshots_taken++;
            telnet_console_printf("screenshot:cubemaps: PROGRESS: captured screenshot %d\n", screenshot_globals.num_screenshots_taken);
        }
        c_ui_view::get()->set_is_screenshot(false);
    }
}

void c_ui_view::set_is_screenshot(bool is_screenshot)
{
    m_is_screenshot = is_screenshot;
}

bool c_screenshot_render_engine::build_cubemap_view(long tile_x, long tile_y, real_point3d const * position, long * face_index)
{
    if (screenshot_globals.use_d3d_cubemap_format)
    {
        *face_index = c_cubemap::get_tile_face_index_d3d(tile_x, tile_y);
    }
    else
    {
        *face_index = c_cubemap::get_tile_face_index(tile_x, tile_y);
    }
    if (*face_index != NONE)
    {
        real_rectangle2d frustum_bounds;
        render_camera * camera;
        render_projection * projection;
        struct
        {
            real_point3d position;
            unsigned char reserved_0C[0x28 - 0x0C];
            vector3d forward;
            vector3d up;
            float fov_copy;
            unsigned char reserved_44[0x6C - 0x44];
            float vertical_field_of_view;
            float field_of_view_scale;
        } observer;

        observer.position = *position;
        observer.vertical_field_of_view = 1.5707963705062866f;
        observer.fov_copy = observer.vertical_field_of_view;
        observer.field_of_view_scale = 1.0f;
        observer.forward = c_cubemap::face_forward[*face_index];
        if (screenshot_globals.use_d3d_cubemap_format)
        {
            observer.up = c_cubemap::face_up[*face_index];
        }
        else
        {
            observer.up = c_cubemap::face_up_bungie[*face_index];
        }
        camera = m_view_stack->get_rasterizer_camera_modifiable();
        camera->position = observer.position;
        camera->forward = observer.forward;
        camera->up = observer.up;
        camera->vertical_field_of_view = observer.vertical_field_of_view;
        camera->field_of_view_scale = observer.field_of_view_scale;
        camera->mirrored = false;
        rasterizer_get_z_planes(&camera->z_near, &camera->z_far);
        camera->enlarge_view = true;
        camera->enlarge_size_y = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y) / static_cast<float>(m_tile_height);
        camera->enlarge_size_x = camera->enlarge_size_y * (720.0f / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y)) / (1280.0f / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x));
        camera->enlarge_center.x = 0.0f;
        camera->enlarge_center.y = 0.0f;
        *m_view_stack->get_render_camera_modifiable() = *camera;
        *m_view_stack->get_rasterizer_camera_modifiable() = *camera;
        render_camera_build_viewport_frustum_bounds(camera, &frustum_bounds);
        projection = m_view_stack->get_rasterizer_projection_modifiable();
        render_camera_build_projection(camera, &frustum_bounds, projection, 0.0f);
        *m_view_stack->get_render_projection_modifiable() = *projection;
        projection->world_to_screen_size.i = projection->world_to_screen_size.i * 4.0f;
        projection->world_to_screen_size.j = projection->world_to_screen_size.j * 4.0f;
        reinterpret_cast<s_player_view_layout *>(m_view)->m_blur.setup_for_camera(m_view_stack->get_rasterizer_camera(), 1, true, true);
        build_rasterizer_projection();
    }
    return *face_index != NONE;
}

void c_screenshot_render_engine::composite_single_tile(long tile_x, long tile_y)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "composite tile");

    vector4d tile_uv_xform;
    real_rectangle2d window_rect;
    long old_accum_setting;
    e_surface bloom_surface;
    e_surface dest_surface;

    c_screen_postprocess::setup_rasterizer_for_postprocess(true);
    if (m_depth_of_field)
    {
        float color_scale;
        float blur_x;
        float blur_y;
        float blur_sigma;
        color_scale = pow(2.0f, c_camera_fx_values::g_HDR_target_stops);
        c_screen_postprocess::copy(
            _shader_scale_copy,
            c_surface::get_surface_accum_LDR(false),
            _surface_depth_of_field_blur,
            _sampler_filter_bilinear,
            _sampler_address_clamp,
            color_scale,
            color_scale,
            color_scale,
            1.0f,
            NULL);
        c_surface::resolve(_surface_depth_of_field_blur, 0);
        blur_sigma = s_depth_of_field::get()->get_depth_of_field_blur_sigma(&reinterpret_cast<s_player_view_layout *>(m_view)->m_observer_depth_of_field) / 4.0f;
        blur_x = blur_sigma * static_cast<float>(m_screenshot_width) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
        blur_y = blur_sigma * static_cast<float>(m_screenshot_height) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
        c_screen_postprocess::gaussian_blur_arbitrary(_surface_depth_of_field_blur, _surface_depth_of_field_blur, blur_x, blur_y);
    }

    dest_surface = screenshot_globals.raw_HDR ? _surface_window_18 : _surface_screenshot_composite_8bit;
    bloom_surface = get_splitscreen_res_surface(_surface_aux_small, _splitscreen_res_default);

    window_rect.x0 = -(static_cast<float>(tile_x * m_tile_width) - static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) * 0.5f) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
    window_rect.y0 = -(static_cast<float>(tile_y * m_tile_height) - static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) * 0.5f) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
    window_rect.x1 = window_rect.x0 + static_cast<float>(m_screenshot_width) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
    window_rect.y1 = window_rect.y0 + static_cast<float>(m_screenshot_height) / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);

    tile_uv_xform.i = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x) / static_cast<float>(m_screenshot_width);
    tile_uv_xform.j = static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y) / static_cast<float>(m_screenshot_height);
    tile_uv_xform.k = (static_cast<float>(tile_x * m_tile_width) - static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) * 0.5f) / static_cast<float>(m_screenshot_width);
    tile_uv_xform.l = (static_cast<float>(tile_y * m_tile_height) - static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) * 0.5f) / static_cast<float>(m_screenshot_height);

    c_hue_saturation_control::x_in_gamestate->set_hue_saturaton_and_color_filters(
        m_screen_effects.hue_right - m_screen_effects.hue_left,
        m_screen_effects.saturation - m_screen_effects.desaturation,
        m_screen_effects.contrast_enhance,
        &m_screen_effects.color_filter,
        &m_screen_effects.color_floor);
    {
        vector4d gamma;
        float gamma_value = 1.0f + m_screen_effects.gamma_enhance - m_screen_effects.gamma_reduce;
        gamma_value = PIN(gamma_value, 0.01f, 10.0f);
        gamma.i = gamma.j = gamma_value;
        gamma.k = gamma_value * 0.5f;
        gamma.l = gamma_value - 1.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(k_postprocess_contrast, 1, &gamma);
    }

    old_accum_setting = reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings)->m_accum;
    const_cast<s_postprocess_settings_layout *>(reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings))->m_accum = screenshot_globals.simple_screenshot ? 1 : 1;
    if (screenshot_globals.raw_HDR)
    {
        const_cast<s_postprocess_settings_layout *>(reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings))->m_accum = 3;
    }
    c_screen_postprocess::postprocess_final_composite(
        (m_depth_of_field && !screenshot_globals.raw_HDR) ? _shader_screenshot_combine_DOF : _shader_screenshot_combine,
        dest_surface,
        bloom_surface,
        1.0f,
        !screenshot_globals.raw_HDR && !screenshot_globals.simple_screenshot && reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings)->m_tone_curve,
        !screenshot_globals.raw_HDR,
        m_depth_of_field,
        m_view_stack->get_rasterizer_camera()->z_near,
        m_view_stack->get_rasterizer_camera()->z_far,
        m_screen_effects.bright_noise,
        m_screen_effects.dark_noise,
        NULL,
        &tile_uv_xform,
        &reinterpret_cast<s_player_view_layout *>(m_view)->m_observer_depth_of_field);

    if (screenshot_globals.render_ui && !screenshot_globals.raw_HDR)
    {
        c_player_view::set_current(m_view);
        c_view_stack::begin(m_view_stack, c_player_view::render_setup);
        c_surface::set(0, dest_surface);
        c_rasterizer_states::setup_render_target_globals_with_exposure(1.0f, 1.0f, 7.0f, true);
        vassert_tag_debug_untracked_jul_11_2011(1088, m_view_stack, "m_view");
        {
            e_controller_index controller = reinterpret_cast<s_player_view_layout *>(m_view)->m_controller_index;
            e_window_index window = reinterpret_cast<s_player_view_layout *>(m_view)->m_window_index;
            e_output_user_index user_index = first_output_user();
            short_rectangle2d window_bounds;

            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "preui screen_shaders");
            render_screen_shaders(&m_screen_effect_shaders, 1, dest_surface, dest_surface, &window_rect);
            RASTERIZER_PIX_END_EVENT();

            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "user_interface_render");
            interface_get_current_window_settings(NULL, NULL, &window_bounds, NULL);
            user_interface_render(controller, user_index, window, &window_bounds, dest_surface, true);
            RASTERIZER_PIX_END_EVENT();

            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "chud_draw_screen");
            chud_draw_screen(user_index);
            RASTERIZER_PIX_END_EVENT();

            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "player_training");
            RASTERIZER_PIX_END_EVENT();

            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "overhead_map");
            overhead_map_render(user_index);
            RASTERIZER_PIX_END_EVENT();

            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "postui screen_shaders");
            render_screen_shaders(&m_screen_effect_shaders, 0, dest_surface, dest_surface, &window_rect);
            RASTERIZER_PIX_END_EVENT();
        }
        c_view_stack::end();
        c_player_view::set_current(NULL);
        {
            c_ui_view::get()->setup_camera(NULL, dest_surface);
            c_view_stack::begin(c_ui_view::get_view_stack_element(), NULL);
            if (bink_playback_in_progress())
            {
                bink_playback_render();
            }
            cinematic_render(true, true);
            c_ui_view::get()->set_is_screenshot(true);
            c_ui_view::get()->render();
            c_view_stack::end();
        }
    }
    c_surface::resolve(dest_surface, 0);
    if (!screenshot_globals.raw_HDR)
    {
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);
        c_screen_postprocess::copy(_shader_gamma_correct, dest_surface, _surface_screenshot_composite_8bit, _sampler_filter_point, _sampler_address_clamp, 2.0f / g_screenshot_gamma, 1.0f, 1.0f, 1.0f, NULL);
        c_surface::resolve(_surface_screenshot_composite_8bit, 0);
    }
    const_cast<s_postprocess_settings_layout *>(reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings))->m_accum = old_accum_setting;

    RASTERIZER_PIX_END_EVENT();
}

void c_screenshot_render_engine::initialize_render_display(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "initialize render display");

    vector4d color;
    c_screen_postprocess::setup_rasterizer_for_postprocess(true);
    color.i = color.j = color.k = color.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_apply_color_matrix_dest_alpha, 1, &color);
    color.i = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_apply_color_matrix_dest_red, 1, &color);
    color.i = 0.0f;
    color.j = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_apply_color_matrix_dest_green, 1, &color);
    color.j = 0.0f;
    color.k = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_apply_color_matrix_dest_blue, 1, &color);
    c_screen_postprocess::restore_surface_to_EDRAM(_surface_display, _shader_apply_color_matrix);
    c_surface::resolve(_surface_display, 0);

    RASTERIZER_PIX_END_EVENT();
}

void c_screenshot_render_engine::copy_composited_tile_to_display(long tile_x, long tile_y)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "display tile");

    float current_size_x;
    e_surface source_surface;
    vector4d xform;
    vector4d swap_color_channels;
    float desired_size_x;
    vector4d offset;
    float current_size_y;
    vector4d crop_bounds;
    e_surface dest_surface;
    float desired_size_y;

    c_screen_postprocess::setup_rasterizer_for_postprocess(true);
    source_surface = screenshot_globals.raw_HDR ? _surface_window_18 : _surface_screenshot_composite_8bit;
    dest_surface = _surface_screenshot_display;
    swap_color_channels.i = swap_color_channels.j = swap_color_channels.k = screenshot_globals.raw_HDR ? 0.0f : 1.0f;
    swap_color_channels.l = g_screenshot_gamma / 2.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_screenshot_display_swap_color_channels, 1, &swap_color_channels);
    crop_render_to_tile_size(source_surface, dest_surface, m_tile_width, m_tile_height, _shader_screenshot_display);
    desired_size_x = static_cast<float>(m_tile_width) / static_cast<float>(m_screenshot_width) * static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
    desired_size_y = static_cast<float>(m_tile_height) / static_cast<float>(m_screenshot_height) * static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
    current_size_x = static_cast<float>(m_tile_width);
    current_size_y = static_cast<float>(m_tile_height);
    preshrink_surface(current_size_x, current_size_y, desired_size_x, desired_size_y, dest_surface);
    crop_bounds.i = 0.0f;
    crop_bounds.j = 0.0f;
    crop_bounds.k = 1.0f;
    crop_bounds.l = 1.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_crop_bounds, 1, &crop_bounds);
    xform.i = xform.j = 1.0f;
    xform.k = xform.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_crop_texcoord_xform, 1, &xform);
    c_screen_postprocess::restore_surface_to_EDRAM(_surface_display, _shader_crop);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_additive);
    offset.i = 0.5f - (current_size_x / desired_size_x) * (static_cast<float>(tile_x) + 0.5f) * static_cast<float>(m_tile_width) / static_cast<float>(m_screenshot_width);
    offset.j = 0.5f - (current_size_y / desired_size_y) * (static_cast<float>(tile_y) + 0.5f) * static_cast<float>(m_tile_height) / static_cast<float>(m_screenshot_height);
    offset.k = offset.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_rotate_2d_offset, 1, &offset);
        c_screen_postprocess::apply_binary_op_ex(
            _shader_rotate_2d,
            dest_surface,
            _surface_disable,
        _surface_display,
        _sampler_filter_bilinear,
        _sampler_address_border,
        current_size_x / desired_size_x,
        0.0f,
        0.0f,
        current_size_y / desired_size_y,
        NULL);
    c_surface::resolve(_surface_display, 0);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);

    RASTERIZER_PIX_END_EVENT();
}

void c_screenshot_render_engine::save_composited_tile_to_file(long tile_x, long tile_y)
{
    if (screenshot_globals.tile_callback == NULL && !screenshot_globals.save_screenshot_as_tga)
    {
        e_surface source_surface = screenshot_globals.raw_HDR ? _surface_window_18 : _surface_screenshot_composite_8bit;
        assert_tag_debug_untracked_jul_11_2011(1483, m_tiff_handle);
        c_rasterizer::wait_for_gpu_idle();
        tiff_export_add_tile_from_surface(
            m_tiff_handle,
            source_surface,
            _surface_screenshot_display,
            tile_x * m_tile_width,
            tile_y * m_tile_height,
            (c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) / 2,
            (c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) / 2,
            m_tile_width,
            m_tile_height);
        if (m_tiff_handle_depth != NULL)
        {
            c_screen_postprocess::copy(_shader_scale_copy, _surface_depth_stencil, _surface_screenshot_depth, _sampler_filter_point, _sampler_address_clamp, 1.0f, 1.0f, 1.0f, 1.0f, NULL);
            c_surface::resolve(_surface_screenshot_depth, 0);
            tiff_export_add_tile_from_surface(
                m_tiff_handle_depth,
                _surface_screenshot_depth,
                c_surface::get_surface_accum_LDR(false),
                tile_x * m_tile_width,
                tile_y * m_tile_height,
                (c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) / 2,
                (c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) / 2,
                m_tile_width,
                m_tile_height);
        }
    }
}

bool screenshot_post_render(void)
{
    c_screenshot_render_engine screenshot_engine;
    return screenshot_engine.post_render_capture_screenshot_if_requested();
}

bool c_screenshot_render_engine::post_render_capture_screenshot_if_requested(void)
{
    if ((screenshot_globals.take_screenshot || movie_recording()) && screenshot_globals.simple_screenshot)
    {
        m_screenshot_width = c_rasterizer::render_globals.k_render_resolution_x;
        m_screenshot_height = c_rasterizer::render_globals.k_render_resolution_y;
        m_tile_width = c_rasterizer::render_globals.k_render_resolution_x;
        m_tile_height = c_rasterizer::render_globals.k_render_resolution_y;
        m_tile_count_x = 1;
        m_tile_count_y = 1;
        m_depth_of_field = false;
        if (!open_screenshot_files())
        {
            generate_event(_event_warning, "screenshots: cannot open screenshot files, file name may be invalid, or disk full");
        }
        else
        {
            c_rasterizer::wait_for_gpu_idle();
            c_surface::resolve(_surface_display_pre_gamma, 0);
            c_screen_postprocess::setup_rasterizer_for_postprocess(false);
            c_screen_postprocess::copy(
                _shader_gamma_correct,
                _surface_display_pre_gamma,
                _surface_screenshot_composite_8bit,
                _sampler_filter_point,
                _sampler_address_clamp,
                2.0f / g_LUT_control.display_gamma,
                1.0f,
                1.0f,
                1.0f,
                NULL);
            c_surface::resolve(_surface_screenshot_composite_8bit, 0);
            assert_tag_debug_untracked_jul_11_2011(498, m_tiff_handle);
            c_rasterizer::wait_for_gpu_idle();
            tiff_export_add_tile_from_surface(
                m_tiff_handle,
                _surface_screenshot_composite_8bit,
                _surface_screenshot_display,
                0,
                0,
                (c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) / 2,
                (c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) / 2,
                m_tile_width,
                m_tile_height);
            close_screenshot_files();
        }
        clear_screenshot_settings();
    }
    return true;
}

bool init_screenshot(short width, short height, char const * path_prefix)
{
    bool result = false;

    if (screenshot_globals.in_progress)
    {
        generate_event(_event_warning, "cannot take screenshot - previous screenshot is not finished yet");
    }
    else
    {
        screenshot_globals.simple_screenshot = false;
        screenshot_globals.screenshot_width = width;
        screenshot_globals.screenshot_height = height;
        screenshot_globals.num_screenshots = 1;
        screenshot_globals.disable_hud = false;
        screenshot_globals.render_ui = true;
        screenshot_globals.disable_screen_effects = false;
        screenshot_globals.tile_callback = NULL;
        screenshot_globals.force_exact_tiling_by_expanding_size = false;
        screenshot_globals.saved_camera_buffer = NULL;
        screenshot_globals.completion_fence_handle = NULL;
        screenshot_globals.take_screenshot_with_depth = false;
        screenshot_globals.save_screenshot_as_tga = false;
        screenshot_globals.save_camera_to_file = false;
        screenshot_globals.capture_cubemap = false;
        screenshot_globals.use_d3d_cubemap_format = false;
        screenshot_globals.position_callback = NULL;
        csstrnzcpy(screenshot_globals.filename, path_prefix, NUMBEROF(screenshot_globals.filename));
        screenshot_globals.calc_bloom = reinterpret_cast<s_postprocess_settings_layout const *>(c_screen_postprocess::x_settings)->m_bloom != 0;
        screenshot_globals.composite_bloom = screenshot_globals.calc_bloom;
        screenshot_globals.raw_HDR = false;
        screenshot_globals.anisotropic_override = true;
        screenshot_globals.copy_to_display_while_rendering = true;
        screenshot_globals.force_smaller_tiles = true;
        screenshot_globals.disable_first_person = false;
        screenshot_globals.delay_timer = 0;
        screenshot_globals.object_snapshot_enabled = false;
        screenshot_globals.object_snapshot_model_index = NONE;
        screenshot_globals.structure_instance_snapshot_enabled = false;
        screenshot_globals.structure_instance_snapshot_bsp_index = NONE;
        result = true;
    }
    return result;
}

void clear_snapshot_settings(void)
{
    screenshot_globals.object_snapshot_enabled = false;
    screenshot_globals.object_snapshot_model_index = NONE;
    screenshot_globals.structure_instance_snapshot_enabled = false;
    screenshot_globals.structure_instance_snapshot_bsp_index = NONE;
    screenshot_globals.render_object_thumbnails = false;
}

void screenshot_size(short width, short height, char const * name)
{
    if (init_screenshot(width, height, name))
    {
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void screenshot_multiple(short screen_size_multiple, char const * name)
{
    screen_size_multiple = static_cast<short>(PIN(screen_size_multiple, 1, k_maximum_screenshot_size));
    if (init_screenshot(
        static_cast<short>(screen_size_multiple * 1280),
        static_cast<short>(screen_size_multiple * 720),
        name))
    {
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void screenshot_single(char const * name)
{
    if (init_screenshot(
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y),
        name))
    {
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void screenshot_single_webmap(char const * name)
{
    if (init_screenshot(
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y),
        name))
    {
        screenshot_globals.save_camera_to_file = true;
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void screenshot_multiple_raw(short screen_size_multiple, char const * name)
{
    screen_size_multiple = static_cast<short>(PIN(screen_size_multiple, 1, k_maximum_screenshot_size));
    if (init_screenshot(
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x * screen_size_multiple),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y * screen_size_multiple),
        name))
    {
        screenshot_globals.raw_HDR = true;
        screenshot_globals.composite_bloom = false;
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void screenshot_simple(char const * name)
{
    console_clear();
    console_close();
    if (init_screenshot(
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y),
        name))
    {
        screenshot_globals.simple_screenshot = true;
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void object_snapshot(long task_index, char const * name)
{
    g_use_command_buffers = false;
    long model_index;
    bool started = false;
    char object_name[1024];

    csstrnzcpy(object_name, name, NUMBEROF(object_name));
    model_index = c_imposter_snapshot::get_target_model_index_from_name(object_name);
    if (model_index != NONE)
    {
        console_clear();
        console_close();
        if (init_screenshot(
            static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x),
            static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y),
            name))
        {
            screenshot_globals.simple_screenshot = true;
            screenshot_globals.object_snapshot_model_index = model_index;
            screenshot_globals.object_snapshot_task_index = PIN(task_index, 0, k_maximum_object_snapshot_task_index);
            __lwsync();
            screenshot_globals.object_snapshot_enabled = true;
            started = true;
        }
    }
    if (!started)
    {
        telnet_console_printf("imposters:object_snapshot: TASK SKIPPED : fail to initial model <%s>", object_name);
    }
}

void object_thumbnail(char const * config_filename, char const * model_name, char const * output_filename)
{
    long model_index = c_imposter_snapshot::get_target_model_index_from_name(const_cast<char *>(model_name));
    console_clear();
    console_close();
    if (init_screenshot(
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x),
        static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y),
        output_filename))
    {
        screenshot_globals.simple_screenshot = true;
        screenshot_globals.object_snapshot_model_index = model_index;
        csstrnzcpy(screenshot_globals.thumbnail_config_filename, config_filename, NUMBEROF(screenshot_globals.thumbnail_config_filename));
        __lwsync();
        screenshot_globals.render_object_thumbnails = true;
    }
}

void structure_instance_snapshot(long bsp_index)
{
    g_use_command_buffers = false;
    if (bsp_index != NONE)
    {
        console_clear();
        console_close();
        if (init_screenshot(
            static_cast<short>(c_rasterizer::render_globals.k_render_resolution_x),
            static_cast<short>(c_rasterizer::render_globals.k_render_resolution_y),
            "unused"))
        {
            if (switch_to_zone_set_containing_bsp(bsp_index))
            {
                screenshot_globals.delay_timer = 5;
                screenshot_globals.simple_screenshot = true;
                screenshot_globals.structure_instance_snapshot_bsp_index = bsp_index;
                __lwsync();
                screenshot_globals.structure_instance_snapshot_enabled = true;
            }
            else
            {
                generate_event(_event_warning, "structure_instance_snapshot: cannot find a zone set containing that bsp");
                telnet_console_printf("imposters:structure_instance_snapshot: WARNING: BSP can't be found in any zone set");
                telnet_console_printf("imposters:structure_instance_snapshot: SKIPPED");
            }
        }
    }
}

void screenshot_cubemap(char const * name)
{
    if (init_screenshot(k_screenshot_cubemap_size, k_screenshot_cubemap_size, name))
    {
        screenshot_globals.raw_HDR = true;
        screenshot_globals.composite_bloom = false;
        screenshot_globals.calc_bloom = false;
        screenshot_globals.disable_hud = true;
        screenshot_globals.render_ui = false;
        screenshot_globals.disable_screen_effects = true;
        screenshot_globals.capture_cubemap = true;
        screenshot_globals.use_d3d_cubemap_format = false;
        screenshot_globals.disable_first_person = true;
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

void screenshot_cubemap_callback(void (*tile_callback)(long, long, long, long, long, long, long, long), bool (*position_callback)(long, real_point3d *, float *), long num_screenshots)
{
    if (init_screenshot(k_screenshot_cubemap_size, k_screenshot_cubemap_size, "dummy.tif"))
    {
        screenshot_globals.raw_HDR = true;
        screenshot_globals.composite_bloom = false;
        screenshot_globals.calc_bloom = false;
        screenshot_globals.disable_hud = true;
        screenshot_globals.capture_cubemap = true;
        screenshot_globals.use_d3d_cubemap_format = true;
        screenshot_globals.disable_first_person = true;
        screenshot_globals.num_screenshots = num_screenshots;
        screenshot_globals.disable_screen_effects = true;
        screenshot_globals.tile_callback = tile_callback;
        screenshot_globals.position_callback = position_callback;
        screenshot_globals.delay_timer = 5;
        __lwsync();
        screenshot_globals.take_screenshot = true;
    }
}

long get_object_snapshot_model_index(char * out_model_name, long * out_task_index)
{
    if (screenshot_globals.object_snapshot_enabled)
    {
        if (out_model_name != NULL)
        {
            csnzprintf(out_model_name, 256, "%s", screenshot_globals.filename);
        }
        if (out_task_index != NULL)
        {
            *out_task_index = screenshot_globals.object_snapshot_task_index;
        }
        return screenshot_globals.object_snapshot_model_index;
    }
    else
    {
        return NONE;
    }
}

void screenshot_get_object_imposter_settings(long * out_model_index, char * out_model_name, char * out_snapshot_file_prefix)
{
    assert_tag_debug_untracked_jul_11_2011(2073, out_model_index && out_model_name && out_snapshot_file_prefix);

    *out_model_index = NONE;
    if (screenshot_globals.object_snapshot_enabled)
    {
        *out_model_index = screenshot_globals.object_snapshot_model_index;
        if (*out_model_index != NONE)
        {
            csnzprintf(out_model_name, 256, "%s", screenshot_globals.filename);
            get_snapshot_filename_prefix(
                screenshot_globals.filename,
                "objects",
                screenshot_globals.object_snapshot_task_index,
                out_snapshot_file_prefix);
        }
    }
}

void get_snapshot_filename_prefix(char const * base_name, char const * category, long task_index, char * out_prefix)
{
    csnzprintf(out_prefix, 256, "%s\\task%04d", category, screenshot_globals.object_snapshot_task_index);
}

bool screenshot_should_render_object_thumbnails(void)
{
    return screenshot_globals.render_object_thumbnails;
}

void screenshot_get_object_thumbnail_settings(long * out_model_index, char * out_config_file_path, char * out_thumbnail_file_path)
{
    assert_tag_debug_untracked_jul_11_2011(2108, out_model_index && out_config_file_path && out_thumbnail_file_path);

    *out_model_index = NONE;
    if (screenshot_globals.render_object_thumbnails)
    {
        if (out_model_index != NULL)
        {
            *out_model_index = screenshot_globals.object_snapshot_model_index;
        }
        if (out_config_file_path != NULL)
        {
            csnzprintf(out_config_file_path, 256, "%s", screenshot_globals.thumbnail_config_filename);
        }
        if (out_thumbnail_file_path != NULL)
        {
            csnzprintf(out_thumbnail_file_path, 256, "%s", screenshot_globals.filename);
        }
    }
}

long get_structure_instance_snapshot_bsp_index(void)
{
    long result = NONE;

    if (!main_is_switching_zone_sets() && screenshot_globals.structure_instance_snapshot_enabled)
    {
        if (screenshot_globals.delay_timer > 0)
        {
            screenshot_globals.delay_timer--;
        }
        else
        {
            result = screenshot_globals.structure_instance_snapshot_bsp_index;
        }
    }
    return result;
}

bool screenshot_in_progress(void)
{
    return screenshot_globals.in_progress;
}

bool screenshot_full_anisotropic(void)
{
    return screenshot_globals.in_progress && screenshot_globals.anisotropic_override;
}

long screenshot_get_anisotropic_level(void)
{
    return PIN(g_screenshot_anisotropic_level, 1, 16);
}

bool screenshot_allow_postprocess(void)
{
    return !screenshot_globals.in_progress || screenshot_globals.simple_screenshot;
}

bool screenshot_allow_antialias_blur(void)
{
    return !screenshot_globals.in_progress;
}

bool screenshot_allow_ui_render(void)
{
    return !screenshot_globals.in_progress || screenshot_globals.simple_screenshot;
}

bool screenshot_allow_screen_effects(void)
{
    return !screenshot_globals.disable_screen_effects;
}

bool screenshot_allow_motion_blur(void)
{
    return !screenshot_globals.in_progress;
}

bool screenshot_allow_instance_occlusion(void)
{
    return !screenshot_globals.in_progress;
}

float screenshot_get_frame_update_time_delta(void)
{
    return screenshot_globals.in_progress
        ? 0.0f
        : *reinterpret_cast<float const *>(reinterpret_cast<char const *>(g_main_render_timing_data) + 0x0C);
}

void screenshot_override_ssao(long * out_ssao_mode)
{
    if (screenshot_in_progress())
    {
        if (screenshot_globals.calculating_bloom)
        {
            *out_ssao_mode = 0;
        }
        else
        {
            *out_ssao_mode = 4;
        }
    }
}

void screenshot_override_exposure(float * out_exposure_scale, float * out_exposure_bias)
{
    if (screenshot_globals.override_exposure)
    {
        *out_exposure_scale = pow(2.0f, screenshot_globals.exposure_override);
        *out_exposure_bias = 1.0f;
    }
}

bool screenshot_disable_hud(void)
{
    return screenshot_globals.in_progress && screenshot_globals.disable_hud && !screenshot_globals.simple_screenshot;
}

float screenshot_mipmap_lod_bias(void)
{
    return 0.0f;
}

void screenshot_get_scales(float * scale_x, float * scale_y)
{
    *scale_x = 1.0f;
    *scale_y = 1.0f;
    if (screenshot_globals.in_progress)
    {
        *scale_x = static_cast<float>(screenshot_globals.screenshot_width / c_rasterizer::render_globals.k_render_resolution_x);
        *scale_y = static_cast<float>(screenshot_globals.screenshot_height / c_rasterizer::render_globals.k_render_resolution_y);
    }
}

void screenshot_debug(void)
{
}

bool screenshot_to_memory(
    long render_width,
    long render_height,
    long buffer_width,
    long buffer_height,
    void * buffer,
    long buffer_bytes,
    s_saved_camera * out_saved_camera,
    c_synchronized_int32 * completion_fence_handle)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(2510, buffer_width > 0);
    assert_tag_debug_untracked_jul_11_2011(2511, buffer_height > 0);
    assert_tag_debug_untracked_jul_11_2011(2512, buffer_width <= render_width);
    assert_tag_debug_untracked_jul_11_2011(2513, buffer_height <= render_height);
    assert_tag_debug_untracked_jul_11_2011(2514, buffer);

    if (init_screenshot(static_cast<short>(render_width), static_cast<short>(render_height), "dummy.tif"))
    {
        screenshot_globals.raw_HDR = false;
        screenshot_globals.tile_callback = screenshot_to_memory_tile_callback;
        screenshot_globals.force_exact_tiling_by_expanding_size = true;
        screenshot_globals.completion_fence_handle = completion_fence_handle;
        screenshot_globals.force_smaller_tiles = true;
        memset(buffer, 0, buffer_bytes);
        unsigned long bytes = XGSetTextureHeader(
            buffer_width,
            buffer_height,
            1,
            4,
            D3DFMT_LIN_A8R8G8B8,
            0,
            0,
            0,
            0,
            &screenshot_globals.memexport_texture,
            NULL,
            NULL);
        assert_tag_debug_untracked_jul_11_2011(2545, bytes <= buffer_bytes);
        XGOffsetBaseTextureAddress(&screenshot_globals.memexport_texture, buffer, buffer);
        GPU_SET_MEMEXPORT_STREAM_CONSTANT(
            &screenshot_globals.memexport_stream_constant,
            buffer,
            buffer_bytes / 4,
            SURFACESWAP_LOW_RED,
            static_cast<GPUSURFACENUMBER>(0),
            static_cast<GPUCOLORFORMAT>(6),
            static_cast<GPUENDIAN128>(2));
        __lwsync();
        screenshot_globals.saved_camera_buffer = out_saved_camera;
        screenshot_globals.take_screenshot = true;
        result = true;
    }
    return result;
}

void screenshot_to_memory_tile_callback(
    long tile_x,
    long tile_y,
    long tile_width,
    long tile_height,
    long screenshot_width,
    long screenshot_height,
    long screenshot_index,
    long surface_index)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "screenshot_to_memory_tile_callback");

    D3DDevice * d3d_device;
    long surface_height;
    long source_width;
    vector4d swap_channels;
    float dst_height;
    e_surface target_surface;
    XGTEXTURE_DESC surface_desc;
    float desired_size_x;
    float current_width;
    float current_height;
    e_surface src_surface = static_cast<e_surface>(surface_index);
    c_screen_postprocess::setup_rasterizer_for_postprocess(true);
    target_surface = _surface_screenshot_composite_8bit;
    source_width = c_surface::get_surface_width(src_surface);
    surface_height = c_surface::get_surface_height(src_surface);
    XGGetTextureDesc(&screenshot_globals.memexport_texture, 0, &surface_desc);

    swap_channels.i = swap_channels.j = swap_channels.k = 1.0f;
    swap_channels.l = 1.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(k_ps_screenshot_display_swap_color_channels, 1, &swap_channels);
    c_screenshot_render_engine::crop_render_to_tile_size(src_surface, target_surface, tile_width, tile_height, _shader_screenshot_display);

    desired_size_x = (static_cast<float>(tile_width) / static_cast<float>(screenshot_width)) * static_cast<float>(surface_desc.Width);
    dst_height = (static_cast<float>(tile_height) / static_cast<float>(screenshot_height)) * static_cast<float>(surface_desc.Height);
    current_width = static_cast<float>(tile_width);
    current_height = static_cast<float>(tile_height);
    c_screenshot_render_engine::preshrink_surface(current_width, current_height, desired_size_x, dst_height, target_surface);

    d3d_device = c_rasterizer::get_device();
    d3d_device->BeginExport(0, &screenshot_globals.memexport_texture, D3DBEGINEXPORT_PIXELSHADER);
    if (c_rasterizer_shaders::set_explicit_shaders(_shader_screenshot_memexport, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
    {
        c_surface::set_surface_as_texture(0, src_surface);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_border);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);
        c_rasterizer_samplers::set_sampler_texture_direct(1, &screenshot_globals.memexport_texture);
        c_surface::set(0, target_surface);
        c_surface::set(1, _surface_disable);

        vector4d uv_transform;
        vector4d dest_info;
        real_rectangle2d norm_rect;
        short_rectangle2d dest_rect;
        real_rectangle2d src_uv_rect;
        real_rectangle2d tex_rect;
        vector4d memexport_params;

        norm_rect.x0 = static_cast<float>(tile_x * tile_width) / static_cast<float>(screenshot_width);
        norm_rect.x1 = static_cast<float>((tile_x + 1) * tile_width) / static_cast<float>(screenshot_width);
        norm_rect.y0 = static_cast<float>(tile_y * tile_height) / static_cast<float>(screenshot_height);
        norm_rect.y1 = static_cast<float>((tile_y + 1) * tile_height) / static_cast<float>(screenshot_height);

        tex_rect.x0 = norm_rect.x0 * static_cast<float>(surface_desc.Width);
        tex_rect.x1 = norm_rect.x1 * static_cast<float>(surface_desc.Width);
        tex_rect.y0 = norm_rect.y0 * static_cast<float>(surface_desc.Height);
        tex_rect.y1 = norm_rect.y1 * static_cast<float>(surface_desc.Height);

        dest_rect.x0 = static_cast<short>(floor(tex_rect.x0) - 2.0f);
        dest_rect.x1 = static_cast<short>(ceil(tex_rect.x1) + 2.0f);
        dest_rect.y0 = static_cast<short>(floor(tex_rect.y0) - 2.0f);
        dest_rect.y1 = static_cast<short>(ceil(tex_rect.y1) + 2.0f);
        dest_rect.x0 = PIN(dest_rect.x0, 0, surface_desc.Width);
        dest_rect.x1 = PIN(dest_rect.x1, 0, surface_desc.Width);
        dest_rect.y0 = PIN(dest_rect.y0, 0, surface_desc.Height);
        dest_rect.y1 = PIN(dest_rect.y1, 0, surface_desc.Height);

        src_uv_rect.x0 = 0.5f - 0.5f * (current_width / static_cast<float>(source_width));
        src_uv_rect.x1 = 0.5f + 0.5f * (current_width / static_cast<float>(source_width));
        src_uv_rect.y0 = 0.5f - 0.5f * (current_height / static_cast<float>(surface_height));
        src_uv_rect.y1 = 0.5f + 0.5f * (current_height / static_cast<float>(surface_height));

        dest_info.i = 1.0f;
        dest_info.j = 1.0f;
        dest_info.k = static_cast<float>(dest_rect.x0);
        dest_info.l = static_cast<float>(dest_rect.y0);
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &dest_info);

        uv_transform.i = (src_uv_rect.x1 - src_uv_rect.x0) / (tex_rect.x1 - tex_rect.x0);
        uv_transform.j = (src_uv_rect.y1 - src_uv_rect.y0) / (tex_rect.y1 - tex_rect.y0);
        uv_transform.k = src_uv_rect.x0 - (tex_rect.x0 - 0.5f) * uv_transform.i;
        uv_transform.l = src_uv_rect.y0 - (tex_rect.y0 - 0.5f) * uv_transform.j;
        c_rasterizer_shaders::set_pixel_shader_constant(3, 1, &uv_transform);

        memexport_params.i = static_cast<float>(surface_desc.RowPitch / (surface_desc.BitsPerPixel / 8));
        memexport_params.j = memexport_params.i * static_cast<float>(surface_desc.Height);
        memexport_params.k = g_screenshot_gamma;
        memexport_params.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(4, 1, &memexport_params);

        d3d_device->SetPixelShaderConstantF(5, reinterpret_cast<float const *>(&screenshot_globals.memexport_stream_constant), 1);

        s_screenshot_memexport_vertex rect_vertices[3];
        rect_vertices[0].x = -1.0f;
        rect_vertices[0].y = 1.0f;
        rect_vertices[0].u = 0.0f;
        rect_vertices[0].v = 0.0f;
        rect_vertices[1].x = (static_cast<float>(dest_rect.x1 - dest_rect.x0) * 2.0f / static_cast<float>(source_width)) - 1.0f;
        rect_vertices[1].y = 1.0f;
        rect_vertices[1].u = 1.0f;
        rect_vertices[1].v = 0.0f;
        rect_vertices[2].x = -1.0f;
        rect_vertices[2].y = (static_cast<float>(dest_rect.y1 - dest_rect.y0) * -2.0f / static_cast<float>(surface_height)) + 1.0f;
        rect_vertices[2].u = 0.0f;
        rect_vertices[2].v = 1.0f;

        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        d3d_device->SetIndices(NULL);
        d3d_device->DrawPrimitiveUP(D3DPT_RECTLIST, 1, rect_vertices, sizeof(rect_vertices[0]));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
        c_rasterizer_samplers::force_clear_sampler_textures(2);
    }
    d3d_device->EndExport(0, &screenshot_globals.memexport_texture, 0);
    if (g_debug_save_screenshot_bmp)
    {
        c_debug_output_path debug_output_path;
        c_rasterizer::wait_for_gpu_idle();
        c_rasterizer_samplers::clear_sampler_textures(0xFFFF);
        HRESULT hr = D3DXSaveTextureToFileA(
            debug_output_path.get_path("screenshot.bmp"),
            D3DXIFF_BMP,
            &screenshot_globals.memexport_texture,
            NULL);
        if (hr != S_OK)
        {
            g_debug_bmp_save_count++;
        }
    }

    RASTERIZER_PIX_END_EVENT();
}

/* ---------- private code */
