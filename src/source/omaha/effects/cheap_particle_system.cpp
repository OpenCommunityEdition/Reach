/* ---------- headers */

#include "omaha\effects\cheap_particle_system.h"

#include <math.h>
#include <xtl.h>
#include <xgraphics.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "graphicslib\render_time.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\effects\cheap_particle_system_definitions.h"
#include "omaha\game\game_globals.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sky_atm\atmosphere.h"
#include "omaha\sky_atm\atmosphere_control.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\cheap_particle_system.cpp"

/* ---------- constants */

enum
{
    k_cheap_particle_shader_initialize = 137,
    k_cheap_particle_shader_update = 138,
    k_cheap_particle_shader_render = 139,
    k_cheap_particle_shader_spawn = 140,
    k_cheap_particle_shader_debug = 150,

    k_cheap_particle_emitter_flag_no_random_tex_transform_bit = 0,
    k_cheap_particle_emitter_flag_bool_110_bit = 1,
    k_cheap_particle_emitter_flag_bool_112_bit = 2,
    k_cheap_particle_emitter_flag_bool_111_bit = 3,
    k_cheap_particle_emitter_flag_random_up_bit = 4,

    k_performance_throttle_disable_cheap_particles_bit = 4,

    k_cheap_particle_position_stride = 16,
    k_cheap_particle_velocity_stride = 8,
    k_cheap_particle_state_stride = 4,
};

#define RASTERIZER_GLOBALS_GET() \
    ((scenario_get_game_globals()->rasterizer_globals.index != NONE) \
        ? static_cast<c_rasterizer_globals const *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index)) \
        : NULL)

static float const k_natural_log_2 = 0.69314718f;
static float const k_frame_period_30hz = 1.0f / 30.0f;
static float const k_longer_than_instant_event_duration = k_frame_period_30hz * (1.0f + k_real_epsilon);
static s_quiet_nan_vector4d const k_cheap_particle_default_global_constant_data = { 0x7FC00000UL, 0x7FC00000UL, 0x7FC00000UL, 0x7FC00000UL };
static vector4d const * k_cheap_particle_default_global_constant = reinterpret_cast<vector4d const *>(&k_cheap_particle_default_global_constant_data);

/* ---------- definitions */

/* ---------- prototypes */

void __tls_set_g_cheap_particle_emitter_from_update_thread_data_allocator(void * address);
static bool map_texture_buffer_to_vertex_buffer(D3DVertexBuffer * vertex_buffer, e_surface surface, unsigned long stride, long count);
static void shader_setup_export_state(void);
static void shader_setup_global_state(float delta_time);
static bool shader_setup_type_library(bool bind_render_texture);
static void spawn_particles(s_emitter_list * emitter_list, s_particle_buffers * particle_buffers, float delta_time);
static void generate_random_texture_transform(vector4d * transform);
static void update_particles(s_particle_buffers * particle_buffers, float delta_time);
static void render_particles(s_particle_buffers * particle_buffers, float delta_time);

/* ---------- globals */

bool g_cheap_particles_spawn_enabled = true;
bool g_cheap_particles_update_enabled = true;
bool g_cheap_particles_render_enabled = true;
bool g_cheap_particles_debug_enabled = false;
float g_time_until_all_particles_die = 0.0f;
t_restricted_allocation_manager<
    k_game_state_shared_region,
    NULL,
    NULL,
    __tls_set_g_cheap_particle_emitter_from_update_thread_data_allocator>
    g_cheap_particle_emitter_from_update_thread_data_allocator;
s_emitter_list x_active_emitters;
s_particle_buffers x_particle_buffers;
__declspec(thread) s_data_array * cheap_particle_emitter_from_update_thread_data;

/* ---------- public code */

void __tls_set_g_cheap_particle_emitter_from_update_thread_data_allocator(void * address)
{
    data_set_new_base_address(&cheap_particle_emitter_from_update_thread_data, static_cast<s_data_array *>(address));
}

void s_cheap_particle_system::initialize_for_game(void)
{
    cheap_particle_emitter_from_update_thread_data = data_new(
        "cheap_particle_emitters",
        k_max_cheap_particle_emitters_from_update_thread,
        sizeof(s_cheap_particle_emitter_from_update_thread),
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        198,
        &g_cheap_particle_emitter_from_update_thread_data_allocator);
    vassert_tag_debug_untracked_jul_11_2011(
        201,
        cheap_particle_emitter_from_update_thread_data != NULL,
        "couldn't allocate cheap particle emitters from update thread");
}

void s_cheap_particle_system::initialize_for_map(void)
{
    x_particle_buffers.clear_required = true;
    data_make_valid(cheap_particle_emitter_from_update_thread_data);
}

void s_cheap_particle_system::prepare_for_non_bsp_zone_set_switch(
    s_game_non_bsp_zone_set const * old_zone_set,
    s_game_non_bsp_zone_set const * new_zone_set,
    c_scenario_resource_registry * registry)
{
    (void)old_zone_set;
    (void)new_zone_set;
    (void)registry;
    x_particle_buffers.clear_required = true;
    data_delete_all(cheap_particle_emitter_from_update_thread_data);
}

void s_cheap_particle_system::initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    (void)activating_structure_bsp_mask;
}

void s_cheap_particle_system::dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    (void)deactivating_structure_bsp_mask;
}

void s_cheap_particle_system::dispose_from_map(void)
{
    data_make_invalid(cheap_particle_emitter_from_update_thread_data);
}

void s_cheap_particle_system::dispose_from_game(void)
{
    if (cheap_particle_emitter_from_update_thread_data != NULL)
    {
        data_dispose(cheap_particle_emitter_from_update_thread_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 248);
        cheap_particle_emitter_from_update_thread_data = NULL;
    }
}

void s_cheap_particle_system::shell_initialize(void)
{
    x_particle_buffers.initialize();
}

void s_cheap_particle_system::handle_game_state_after_load(void)
{
    dispose_from_map();
    initialize_for_map();
}

void s_cheap_particle_system::clear_and_initialize_active_emitter_list(real_point3d const * camera_pos)
{
    x_active_emitters.clear_and_initialize_emitter_list(camera_pos);
}

void s_emitter_list::clear_and_initialize_emitter_list(real_point3d const * camera_pos)
{
    emitter_count = 0;
    camera_position = *camera_pos;
}

void s_cheap_particle_system::add_active_emitter(
    real_point3d const * position,
    vector3d const * forward,
    vector3d const * up,
    long cheap_emitter_definition_tag_index,
    float rate_scale,
    float size_scale,
    float lighting_scale,
    long object_index)
{
    assert_tag_debug_untracked_jul_11_2011(288, cheap_emitter_definition_tag_index!=NONE);
    x_active_emitters.add_emitter(position, forward, up, cheap_emitter_definition_tag_index, rate_scale, size_scale, lighting_scale, object_index);
}

void s_cheap_particle_system::add_scenario_emitters(void)
{
    for (long emitter_index = 0; emitter_index < global_scenario_get()->cheap_particle_emitters.count; emitter_index++)
    {
        s_location location;
        {
            s_scenario_cheap_particle_emitter const * scenario_emitter = static_cast<s_scenario_cheap_particle_emitter const *>(
                tag_block_get_element_with_size(
                    &global_scenario_get()->cheap_particle_emitters,
                    emitter_index,
                    sizeof(s_scenario_cheap_particle_emitter)));
            scenario_location_from_point(&location, &scenario_emitter->position);
            if (cluster_reference_valid(location.cluster_reference) &&
                (global_structure_bsp_active_mask_get() & (1UL << location.cluster_reference.bsp_index)) != 0)
            {
                vector3d forward;
                vector3d up;
                vectors3d_from_euler_angles3d(&forward, &up, &scenario_emitter->rotation);
                if (VALID_INDEX(scenario_emitter->palette_index, global_scenario_get()->cheap_particle_emitter_palette.count))
                {
                    s_scenario_cheap_particle_emitter_palette_entry const * palette_entry = static_cast<s_scenario_cheap_particle_emitter_palette_entry const *>(
                        tag_block_get_element_with_size(
                            &global_scenario_get()->cheap_particle_emitter_palette,
                            scenario_emitter->palette_index,
                            sizeof(s_scenario_cheap_particle_emitter_palette_entry)));
                    if (palette_entry->emitter.index != NONE)
                    {
                        add_active_emitter(
                            &scenario_emitter->position,
                            &forward,
                            &up,
                            palette_entry->emitter.index,
                            1.0f,
                            0.0f,
                            1.0f,
                            NONE);
                    }
                }
            }
        }
    }

    for (long index = data_next_index(cheap_particle_emitter_from_update_thread_data, NONE);
        index != NONE;
        index = data_next_index(cheap_particle_emitter_from_update_thread_data, index))
    {
        s_cheap_particle_emitter_from_update_thread * emitter = s_cheap_particle_emitter_from_update_thread::get(index);
        add_active_emitter(
            &emitter->position,
            &emitter->forward,
            &emitter->up,
            emitter->definition_tag_index,
            1.0f,
            0.0f,
            1.0f,
            NONE);
    }
    data_delete_all(cheap_particle_emitter_from_update_thread_data);
}

s_cheap_particle_emitter_from_update_thread * s_cheap_particle_emitter_from_update_thread::get(long datum_index)
{
    return static_cast<s_cheap_particle_emitter_from_update_thread *>(
        datum_get(cheap_particle_emitter_from_update_thread_data, datum_index));
}

void add_active_cheap_particle_emitter_from_update_thread(
    long definition_tag_index,
    real_point3d const * position,
    vector3d const * forward,
    vector3d const * up)
{
    long datum_index = datum_new(cheap_particle_emitter_from_update_thread_data);
    if (datum_index != NONE)
    {
        s_cheap_particle_emitter_from_update_thread * emitter = s_cheap_particle_emitter_from_update_thread::get(datum_index);
        emitter->position = *position;
        emitter->forward = *forward;
        emitter->up = *up;
        emitter->definition_tag_index = definition_tag_index;
    }
}

void clear_cheap_particle_emitters_from_update_thread(void)
{
    data_delete_all(cheap_particle_emitter_from_update_thread_data);
}

void s_cheap_particle_system::update(float delta_time)
{
    x_particle_buffers.clear_if_required();
    add_scenario_emitters();
    g_time_until_all_particles_die -= delta_time;
    if (g_time_until_all_particles_die <= 0.0f)
    {
        g_time_until_all_particles_die = 0.0f;
    }
    else
    {
        update_particles(&x_particle_buffers, delta_time);
    }
    spawn_particles(&x_active_emitters, &x_particle_buffers, delta_time);
}

void s_particle_buffers::clear_if_required(void)
{
    if (clear_required)
    {
        clear();
        clear_required = false;
    }
}

void s_cheap_particle_system::render(float delta_time)
{
    if (g_time_until_all_particles_die > 0.0f)
    {
        render_particles(&x_particle_buffers, delta_time);
    }
}

void s_emitter_list::add_emitter(
    real_point3d const * position,
    vector3d const * forward,
    vector3d const * up,
    long tag_index,
    float rate_scale,
    float size_scale,
    float lighting_scale,
    long object_index)
{
    s_cheap_particle_emitter const * definition = static_cast<s_cheap_particle_emitter const *>(
        tag_get(CHEAP_PARTICLE_EMITTER_TAG, tag_index));
    {
        float manhattan_distance =
            fabs(position->x - camera_position.x) +
            fabs(position->y - camera_position.y) +
            fabs(position->z - camera_position.z);
        float lod_scale = definition->calculate_LOD_scale(manhattan_distance);
        float effective_rate = rate_scale * lod_scale;
        if (effective_rate > 0.0f)
        {
            if (emitter_count < k_max_cheap_particle_emitters)
            {
                s_emitter * emitter = &emitters[emitter_count];
                emitter->position = *position;
                emitter->forward = *forward;
                if ((static_cast<unsigned short>(definition->flags) & FLAG(k_cheap_particle_emitter_flag_random_up_bit)) == 0)
                {
                    emitter->up = *up;
                }
                else
                {
                    vector3d random_axis;
                    random_axis.i = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 440, -1.0f, 1.0f);
                    random_axis.j = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 441, -1.0f, 1.0f);
                    random_axis.k = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 442, -1.0f, 1.0f);
                    normalize3d(&random_axis);
                    cross_product3d(forward, &random_axis, &emitter->up);
                }
                emitter->definition_tag_index = tag_index;
                emitter->rate_scale = effective_rate;
                emitter->size_scale = size_scale;
                emitter->lighting_scale = lighting_scale;
                emitter->object_index = object_index;
                emitter_count++;
            }
            else
            {
                generate_event(_event_warning, "effects: too many cheap particle emitters were active this frame (max %d), some may be dropped.", k_max_cheap_particle_emitters);
            }
        }
    }
}

static bool map_texture_buffer_to_vertex_buffer(D3DVertexBuffer * vertex_buffer, e_surface surface, unsigned long stride, long count)
{
    bool success = true;
    D3DTexture * texture = NULL;
    c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(surface);
    texture = render_surface->get_d3d_texture();
    if (texture != NULL && texture->Format.BaseAddress != 0)
    {
        unsigned long buffer_size;
        {
            unsigned long base_address = texture->Format.BaseAddress << 12;
            buffer_size = stride * count;
            XGSetVertexBufferHeader(buffer_size, 0, 0, 0, vertex_buffer);
            XGOffsetResourceAddress(vertex_buffer, reinterpret_cast<void *>(base_address));
        }
        assert_tag_debug_untracked_jul_11_2011(488, vertex_buffer);
        if (vertex_buffer == NULL)
        {
            success = false;
        }
    }
    else
    {
        success = false;
    }
    return success;
}

bool s_particle_buffers::initialize(void)
{
    bool success = true;
    success &= map_texture_buffer_to_vertex_buffer(&position_buffer, _surface_cheap_particle_position, k_cheap_particle_position_stride, k_max_cheap_particles);
    success &= map_texture_buffer_to_vertex_buffer(&velocity_buffer, _surface_cheap_particle_velocity, k_cheap_particle_velocity_stride, k_max_cheap_particles);
    success &= map_texture_buffer_to_vertex_buffer(&state_buffer, _surface_cheap_particle_state, k_cheap_particle_state_stride, k_max_cheap_particles);
    if (!success)
    {
        generate_event(_event_error, "failed to associate cheap particles persistent data with vertex buffer memory");
    }
    initialized = success;
    return success;
}

static void shader_setup_export_state(void)
{
    c_surface::set_all(_surface_disable, _surface_cheap_particle_velocity, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer_states::set_color_write_enable(0, 0);
}

static void shader_setup_global_state(float delta_time)
{
    vector4d time_constant;
    {
        float clamped_dt;
        if (delta_time > 0.5f)
        {
            clamped_dt = 0.5f;
        }
        else
        {
            clamped_dt = delta_time;
        }
        set_real_vector4d(&time_constant, clamped_dt, 0.0f, 0.0f, 0.0f);
    }
    c_rasterizer_shaders::set_vertex_shader_constant(101, 1, &time_constant);
    c_rasterizer_shaders::set_vertex_shader_constant(100, 1, k_cheap_particle_default_global_constant);
}

void s_particle_buffers::clear(void)
{
    if (initialized)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "initialize cheap particles");
        if (c_rasterizer_shaders::set_explicit_shaders(
            k_cheap_particle_shader_initialize,
            _vertex_type_tiny_position_only,
            _transfer_vertex_none,
            _entry_point_default))
        {
            shader_setup_export_state();
            begin_memexport(0, k_max_cheap_particles);
            c_rasterizer::draw_vertices(_primitive_type_point_list, 0, k_max_cheap_particles);
            end_memexport();
        }
        RASTERIZER_PIX_END_EVENT();
        clear_required = false;
        write_offset = 0;
    }
}

void s_particle_buffers::setup_vertex_streams(void)
{
    c_vertex_declaration_table::set_explicit(static_cast<e_explicit_vertex_type>(0));
    c_rasterizer::get_device()->SetStreamSource(0, &position_buffer, 0, k_cheap_particle_position_stride);
    c_rasterizer::get_device()->SetStreamSource(1, &velocity_buffer, 0, k_cheap_particle_velocity_stride);
    c_rasterizer::get_device()->SetStreamSource(2, &state_buffer, 0, k_cheap_particle_state_stride);
}

void s_particle_buffers::begin_memexport(long particle_write_offset, long particle_count)
{
    assert_tag_debug_untracked_jul_11_2011(605, VALID_INDEX(particle_write_offset, s_cheap_particle_system::k_max_particles));
    assert_tag_debug_untracked_jul_11_2011(606, VALID_INDEX(particle_write_offset + particle_count - 1, s_cheap_particle_system::k_max_particles));

    void * pos_addr = reinterpret_cast<void *>((position_buffer.Format.BaseAddress << 2) + particle_write_offset * k_cheap_particle_position_stride);
    {
        GPU_MEMEXPORT_STREAM_CONSTANT pos_export_constant;
        GPU_SET_MEMEXPORT_STREAM_CONSTANT(&pos_export_constant, pos_addr, k_max_cheap_particles, SURFACESWAP_LOW_RED, GPUSURFACENUMBER_FLOAT, GPUCOLORFORMAT_32_32_32_32_FLOAT, GPUENDIAN128_8IN32);
        c_rasterizer::get_device()->SetVertexShaderConstantF(150, reinterpret_cast<float const *>(&pos_export_constant), 1);

        {
            GPU_MEMEXPORT_STREAM_CONSTANT vel_export_constant;
            {
                void * vel_addr = reinterpret_cast<void *>((velocity_buffer.Format.BaseAddress << 2) + particle_write_offset * k_cheap_particle_velocity_stride);
                GPU_SET_MEMEXPORT_STREAM_CONSTANT(&vel_export_constant, vel_addr, k_max_cheap_particles, SURFACESWAP_LOW_RED, GPUSURFACENUMBER_FLOAT, GPUCOLORFORMAT_16_16_16_16_FLOAT, GPUENDIAN128_8IN16);
                c_rasterizer::get_device()->SetVertexShaderConstantF(151, reinterpret_cast<float const *>(&vel_export_constant), 1);

                {
                    void * state_addr = reinterpret_cast<void *>((state_buffer.Format.BaseAddress << 2) + particle_write_offset * k_cheap_particle_state_stride);
                    {
                        GPU_MEMEXPORT_STREAM_CONSTANT state_export_constant;
                        GPU_SET_MEMEXPORT_STREAM_CONSTANT(&state_export_constant, state_addr, k_max_cheap_particles, SURFACESWAP_LOW_RED, GPUSURFACENUMBER_SINTEGER, GPUCOLORFORMAT_8_8_8_8_A, GPUENDIAN128_8IN32);
                        c_rasterizer::get_device()->SetVertexShaderConstantF(152, reinterpret_cast<float const *>(&state_export_constant), 1);
                    }
                }
            }
        }
    }

    c_rasterizer::get_device()->BeginExport(0, &position_buffer, 0);
    c_rasterizer::get_device()->BeginExport(1, &velocity_buffer, 0);
    c_rasterizer::get_device()->BeginExport(2, &state_buffer, 0);
}

void s_particle_buffers::end_memexport(void)
{
    c_rasterizer::get_device()->EndExport(2, &state_buffer, 0);
    c_rasterizer::get_device()->EndExport(1, &velocity_buffer, 0);
    c_rasterizer::get_device()->EndExport(0, &position_buffer, 0);
}

static bool shader_setup_type_library(bool bind_render_texture)
{
    c_rasterizer_globals const * rasterizer_globals;
    {
        bool success = false;
        rasterizer_globals = RASTERIZER_GLOBALS_GET();
        if (rasterizer_globals != NULL)
        {
            if (reinterpret_cast<s_tag_reference const *>(reinterpret_cast<unsigned char const *>(rasterizer_globals) + 0x78)->index != NONE)
            {
                s_cheap_particle_type_library const * type_library = s_cheap_particle_type_library::get(
                    reinterpret_cast<s_tag_reference const *>(reinterpret_cast<unsigned char const *>(rasterizer_globals) + 0x78)->index);
                {
                    c_rasterizer_texture_ref random_texture;
                    bitmap_group_get_bitmap_hardware_format(type_library->random.index, 0, &random_texture);
                    c_rasterizer_samplers::set_sampler_texture(20, random_texture);
                    c_rasterizer_samplers::set_sampler_address_mode(20, _sampler_address_wrap);

                    {
                        c_rasterizer_texture_ref type_texture;
                        bitmap_group_get_bitmap_hardware_format(type_library->type_texture.index, 0, &type_texture);
                        c_rasterizer_samplers::set_sampler_texture(23, type_texture);
                        c_rasterizer_samplers::set_sampler_address_mode(23, _sampler_address_clamp);

                        if (bind_render_texture)
                        {
                            c_rasterizer_texture_ref render_texture;
                            bitmap_group_get_bitmap_hardware_format(type_library->render_texture.index, 0, &render_texture);
                            c_rasterizer_samplers::set_sampler_texture(0, render_texture);
                            c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
                        }
                    }
                }
                success = true;
            }
        }
        return success;
    }
}

s_cheap_particle_type_library const * s_cheap_particle_type_library::get(long tag_index)
{
    return static_cast<s_cheap_particle_type_library const *>(
        tag_get(CHEAP_PARTICLE_TYPE_LIBRARY_TAG, tag_index));
}

static void spawn_particles(s_emitter_list * emitter_list, s_particle_buffers * particle_buffers, float delta_time)
{
    s_performance_throttles const * throttles = c_performance_throttles::get_current_performance_throttles();
    if (g_cheap_particles_spawn_enabled &&
        (*reinterpret_cast<unsigned long const *>(throttles) & FLAG(k_performance_throttle_disable_cheap_particles_bit)) == 0 &&
        particle_buffers->initialized &&
        emitter_list->emitter_count > 0)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "spawn cheap particles");
        if (c_rasterizer_shaders::set_explicit_shaders(
            k_cheap_particle_shader_spawn,
            _vertex_type_tiny_position_only,
            _transfer_vertex_none,
            _entry_point_default) &&
            shader_setup_type_library(false))
        {
            shader_setup_global_state(delta_time);
            shader_setup_export_state();
            particle_buffers->begin_memexport(0, k_max_cheap_particles);
            for (long emitter_index = 0; emitter_index < emitter_list->emitter_count; emitter_index++)
            {
                emitter_list->emitters[emitter_index].spawn(particle_buffers, delta_time);
            }
            particle_buffers->end_memexport();
        }
        RASTERIZER_PIX_END_EVENT();
    }
}

void s_emitter_list::s_emitter::spawn(s_particle_buffers * buffers, float delta_time)
{
    float expected_count;
    {
        s_cheap_particle_emitter const * definition = static_cast<s_cheap_particle_emitter const *>(
            tag_get(CHEAP_PARTICLE_EMITTER_TAG, definition_tag_index));
        {
            float spawn_rate = 0.0f;
            {
                long spawn_count;
                {
                    float function_range;
                    {
                        float function_input = g_render_time.four_hour_time;
                        function_range = _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 770);
                        if (object_index != NONE)
                        {
                            switch (definition->spawn_rate_function.input_variable)
                            {
                            case 0:
                                break;
                            case 440:
                                function_input = rate_scale;
                                break;
                            default:
                                function_input = object_get_function_value_simple(object_index, definition->spawn_rate_function.input_variable, NONE);
                                break;
                            }

                            switch (definition->spawn_rate_function.range_variable)
                            {
                            case 0:
                                break;
                            default:
                                function_range = object_get_function_value_simple(object_index, definition->spawn_rate_function.range_variable, NONE);
                                break;
                            }
                        }

                        spawn_rate = definition->spawn_rate_function.mapping.evaluate_scalar(function_input, function_range);
                    }
                    expected_count = (spawn_rate * delta_time) * rate_scale;
                    spawn_count = static_cast<long>(floor(expected_count + _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 802, 0.0f, 1.0f - k_real_epsilon)));
                }
                if (spawn_count > 0)
                {
                    setup_emitter_spawn_state();
                    buffers->spawn(spawn_count);
                    g_time_until_all_particles_die = real_max(g_time_until_all_particles_die, definition->lifetime_max + 0.1f);
                }
            }
        }
    }
}

static void generate_random_texture_transform(vector4d * transform)
{
    float u = static_cast<float>((_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 826) & 1) * -3 + 1)
        + _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 826);
    float v = static_cast<float>((_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 827) & 1) * -3 + 1)
        + _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 827);
    u *= 0.015625f;
    v *= 0.015625f;
    set_real_vector4d(
        transform,
        u,
        v,
        _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 834),
        _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 834));
}

void s_emitter_list::s_emitter::setup_emitter_spawn_state(void)
{
    s_cheap_particle_emitter const * definition = static_cast<s_cheap_particle_emitter const *>(
        tag_get(CHEAP_PARTICLE_EMITTER_TAG, definition_tag_index));
    {
        vector4d forward_constant;
        {
            float lighting = (log(lighting_scale) / k_natural_log_2) * definition->lighting_contrast + definition->lighting_offset;
            lighting = real_pin(lighting, definition->lighting_min, definition->lighting_max);
            float encoded_lighting = (lighting * 256.0f) / 22.0f + 128.0f;

            {
                vector4d up_constant;
                {
                    vector4d pos_constant;
                    set_real_vector4d(&pos_constant, position.x, position.y, position.z, encoded_lighting);
                    c_rasterizer_shaders::set_vertex_shader_constant(102, 1, &pos_constant);

                    set_real_vector4d(&forward_constant, forward.i, forward.j, forward.k, 0.0f);
                    c_rasterizer_shaders::set_vertex_shader_constant(103, 1, &forward_constant);

                    set_real_vector4d(&up_constant, up.i, up.j, up.k, 0.0f);
                    c_rasterizer_shaders::set_vertex_shader_constant(104, 1, &up_constant);

                    c_rasterizer_shaders::set_vertex_shader_constant(105, 5, &definition->spawn_params0);

                    {
                        vector4d tex_transform;
                        generate_random_texture_transform(&tex_transform);
                        c_rasterizer_shaders::set_vertex_shader_constant(114, 1, &tex_transform);
                        generate_random_texture_transform(&tex_transform);
                        c_rasterizer_shaders::set_vertex_shader_constant(115, 1, &tex_transform);
                        if ((static_cast<unsigned short>(definition->flags) & FLAG(k_cheap_particle_emitter_flag_no_random_tex_transform_bit)) == 0)
                        {
                            generate_random_texture_transform(&tex_transform);
                        }
                        c_rasterizer_shaders::set_vertex_shader_constant(116, 1, &tex_transform);

                        {
                            c_rasterizer_texture_ref pos_texture;
                            bitmap_group_get_bitmap_hardware_format(definition->position_texture.index, 0, &pos_texture);
                            c_rasterizer_samplers::set_sampler_texture(21, pos_texture);
                            c_rasterizer_samplers::set_sampler_address_mode(21, _sampler_address_wrap);

                            {
                                c_rasterizer_texture_ref vel_texture;
                                bitmap_group_get_bitmap_hardware_format(definition->velocity_texture.index, 0, &vel_texture);
                                c_rasterizer_samplers::set_sampler_texture(22, vel_texture);
                                c_rasterizer_samplers::set_sampler_address_mode(22, _sampler_address_wrap);

                                {
                                    int bool_111 = (static_cast<unsigned short>(definition->flags) & FLAG(k_cheap_particle_emitter_flag_bool_111_bit)) != 0;
                                    c_rasterizer_shaders::set_vertex_shader_constant_bool(111, 1, &bool_111);
                                }
                                {
                                    int bool_112;
                                    {
                                        int bool_110 = (static_cast<unsigned short>(definition->flags) & FLAG(k_cheap_particle_emitter_flag_bool_110_bit)) != 0;
                                        c_rasterizer_shaders::set_vertex_shader_constant_bool(110, 1, &bool_110);
                                    }
                                    bool_112 = (static_cast<unsigned short>(definition->flags) & FLAG(k_cheap_particle_emitter_flag_bool_112_bit)) != 0;
                                    c_rasterizer_shaders::set_vertex_shader_constant_bool(112, 1, &bool_112);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void s_particle_buffers::spawn(long count)
{
    while (count > 0)
    {
        long pass_spawn_count;
        {
            long remaining = k_max_cheap_particles - write_offset;
            pass_spawn_count = (count < remaining) ? count : remaining;
        }
        assert_tag_debug_untracked_jul_11_2011(916, pass_spawn_count > 0);
        vassert_tag_debug_untracked_jul_11_2011(
            917,
            write_offset + pass_spawn_count <= s_cheap_particle_system::k_max_particles,
            "spawn_offset + pass_spawn_count <= s_cheap_particle_system::k_max_particles");
        {
            vector4d spawn_offset_constant;
            set_real_vector4d(&spawn_offset_constant, static_cast<float>(write_offset), 0.0f, 0.0f, 0.0f);
            c_rasterizer_shaders::set_vertex_shader_constant(113, 1, &spawn_offset_constant);
        }
        c_rasterizer::draw_vertices(_primitive_type_point_list, 0, pass_spawn_count);
        write_offset = (write_offset + pass_spawn_count) % k_max_cheap_particles;
        count -= pass_spawn_count;
    }
}

static void update_particles(s_particle_buffers * particle_buffers, float delta_time)
{
    s_performance_throttles const * throttles = c_performance_throttles::get_current_performance_throttles();
    if (g_cheap_particles_update_enabled &&
        (*reinterpret_cast<unsigned long const *>(throttles) & FLAG(k_performance_throttle_disable_cheap_particles_bit)) == 0 &&
        particle_buffers->initialized)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "cheap particles update");
        if (c_rasterizer_shaders::set_explicit_shaders(
            k_cheap_particle_shader_update,
            _vertex_type_tiny_position_only,
            _transfer_vertex_none,
            _entry_point_default) &&
            shader_setup_type_library(false))
        {
            shader_setup_global_state(delta_time);
            shader_setup_export_state();

            c_surface::set_surface_as_texture(20, _surface_depth_stencil);
            c_rasterizer_samplers::set_sampler_address_mode(20, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(20, _sampler_filter_point);

            c_surface::set_possibly_stale_surface_as_texture(21, _surface_weather_occlusion);
            c_rasterizer_samplers::set_sampler_address_mode(21, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(21, _sampler_filter_point);

            vector4d turbulence_constant;
            {
                c_rasterizer_globals const * rasterizer_globals = RASTERIZER_GLOBALS_GET();
                {
                    s_cheap_particle_type_library const * type_library = s_cheap_particle_type_library::get(
                        reinterpret_cast<s_tag_reference const *>(reinterpret_cast<unsigned char const *>(rasterizer_globals) + 0x78)->index);
                    {
                        c_rasterizer_texture_ref turbulence_texture;
                        bitmap_group_get_bitmap_hardware_format(type_library->turbulence.index, 0, &turbulence_texture);
                        c_rasterizer_samplers::set_sampler_texture(22, turbulence_texture);
                        c_rasterizer_samplers::set_sampler_address_mode(22, _sampler_address_wrap);
                        c_rasterizer_samplers::set_sampler_filter_mode(22, _sampler_filter_bilinear);

                        {
                            vector4d z_constants;
                            {
                                float z_far;
                                {
                                    float z_near;
                                    {
                                        c_view_stack * view = c_view_stack::top();
                                        {
                                            render_camera const * camera = view->get_rasterizer_camera();
                                            z_near = camera->z_near;
                                            z_far = camera->z_far;
                                        }
                                    }
                                    z_constants.i = 1.0f / z_near;
                                    z_constants.j = -(z_far - z_near) / (z_far * z_near);
                                    z_constants.k = 0.0f;
                                    z_constants.l = 0.0f;
                                    c_rasterizer_shaders::set_vertex_shader_constant(117, 1, &z_constants);
                                }
                            }
                        }

                        particle_buffers->turbulence_offset_u += type_library->turbulence_du_dt * delta_time;
                        particle_buffers->turbulence_offset_v += type_library->turbulence_dv_dt * delta_time;
                        particle_buffers->turbulence_offset_u -= floor(particle_buffers->turbulence_offset_u);
                        particle_buffers->turbulence_offset_v -= floor(particle_buffers->turbulence_offset_v);

                        turbulence_constant.i = type_library->turbulence_du_dp;
                        turbulence_constant.j = type_library->turbulence_dv_dp;
                        turbulence_constant.k = particle_buffers->turbulence_offset_u;
                        turbulence_constant.l = particle_buffers->turbulence_offset_v;
                        c_rasterizer_shaders::set_vertex_shader_constant(118, 1, &turbulence_constant);
                    }
                }
            }

            particle_buffers->setup_vertex_streams();
            particle_buffers->update();
        }
        RASTERIZER_PIX_END_EVENT();
    }
}

void s_particle_buffers::update(void)
{
    begin_memexport(0, k_max_cheap_particles);
    c_rasterizer::draw_vertices(_primitive_type_point_list, 0, k_max_cheap_particles);
    end_memexport();
}

static void render_particles(s_particle_buffers * particle_buffers, float delta_time)
{
    s_performance_throttles const * throttles = c_performance_throttles::get_current_performance_throttles();
    if (g_cheap_particles_render_enabled &&
        (*reinterpret_cast<unsigned long const *>(throttles) & FLAG(k_performance_throttle_disable_cheap_particles_bit)) == 0 &&
        particle_buffers->initialized)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "cheap particles render");
        c_surface::set_all(_surface_depth_stencil, _surface_accum_LDR, _surface_disable, _surface_disable, _surface_disable);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        c_rasterizer_states::begin_high_quality_blend();
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_alpha_blend);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer_states::set_color_write_enable(0, 7);

        void * view_camera = &c_player_view::get_current()->m_view;
        c_rasterizer_shaders::set_vertex_shader_constant(
            140,
            4,
            reinterpret_cast<vector4d const *>(reinterpret_cast<unsigned char const *>(view_camera) + 0x1C0));

        s_atmosphere_parameters const * atmosphere_params = &c_player_view::g_current_view_atmosphere_parameters;
        c_atmosphere_fog_interface::set_screen_fog_LUT_constants_for_cheap_particles(atmosphere_params);

        if (g_rasterizer_game_states->atmosphere_fog_enabled && atmosphere_params->fog_active())
        {
            c_surface::set_surface_as_texture(22, _surface_screen_fog_lut);
        }
        else
        {
            c_rasterizer_globals const * rasterizer_globals = RASTERIZER_GLOBALS_GET();
            c_rasterizer_samplers::set_sampler_texture(22, rasterizer_globals->get_default_texture_rasterizer_texture_ref(4));
        }
        c_rasterizer_samplers::set_sampler_address_mode(22, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(22, _sampler_filter_bilinear);

        if (c_rasterizer_shaders::set_explicit_shaders(
            k_cheap_particle_shader_render,
            _vertex_type_tiny_position_only,
            _transfer_vertex_none,
            _entry_point_default) &&
            shader_setup_type_library(true))
        {
            c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_pre_multiplied_alpha);
            c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_off);
            c_rasterizer_states::begin_high_quality_blend();
            shader_setup_global_state(delta_time);
            particle_buffers->setup_vertex_streams();
            c_rasterizer::draw_vertices(_primitive_type_quad_list, 0, k_max_cheap_particles * 4);
            c_rasterizer_states::end_high_quality_blend();
        }
        render_method_submit_valid(false);
        RASTERIZER_PIX_END_EVENT();
    }
}

void render_debug_cheap_particles(bool enable)
{
    g_cheap_particles_debug_enabled = enable;
}

void s_cheap_particle_system::debug_render(void)
{
    if (g_cheap_particles_debug_enabled)
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);

        c_surface::set_possibly_stale_surface_as_texture(0, _surface_cheap_particle_position);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);

        c_surface::set_possibly_stale_surface_as_texture(1, _surface_cheap_particle_state);
        c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);

        if (c_rasterizer_shaders::set_explicit_shaders(
            k_cheap_particle_shader_debug,
            _vertex_type_screen,
            _transfer_vertex_none,
            _entry_point_default))
        {
            vector4d constants;
            constants.i = 1.0f;
            constants.j = 1.0f;
            constants.k = 1.0f;
            constants.l = g_time_until_all_particles_die;
            c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &constants);

            {
                long width = 384;
                long height = 192;
                if (width != 0 && height != 0)
                {
                    float inv_res_x = 1.0f / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_x);
                    float inv_res_y = 1.0f / static_cast<float>(c_rasterizer::render_globals.k_render_resolution_y);
                    c_rasterizer_dynamic_geometry::draw_textured_screen_quad(
                        50.0f * inv_res_x * 2.0f - 1.0f,
                        70.0f * inv_res_y * 2.0f - 1.0f,
                        static_cast<float>(50 + width) * inv_res_x * 2.0f - 1.0f,
                        static_cast<float>(70 + height) * inv_res_y * 2.0f - 1.0f);
                }
            }
            c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(NONE));
        }
    }
}

s_emitter_list::s_emitter_list(void) :
    emitter_count(0)
{
}

s_particle_buffers::s_particle_buffers(void)
{
    initialized = false;
    clear_required = true;
    write_offset = 0;
    turbulence_offset_v = 0.0f;
    turbulence_offset_u = 0.0f;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
