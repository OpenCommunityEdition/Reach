/* ---------- headers */

#include "omaha\rasterizer\xenon\rasterizer_xenon_main.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\base\base_memory_windows.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\main\main.h"
#include "omaha\main\main_render.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\rasterizer\rasterizer_d3d_allocations.h"
#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_lut_control.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surface_tiling.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\xenon\\rasterizer_xenon_main.cpp"

enum
{
    k_dds_magic = 0x20534444, // 'DDS '
    k_dds_header_size = 124,
    k_dds_flags = 0x1007, // DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT
    k_dds_pixel_format_size = 32,
    k_dds_pixel_format_rgb = 0x40, // DDPF_RGB
    k_dds_caps_texture = 0x1000, // DDSCAPS_TEXTURE
    k_max_dds_dump_width = 2048,
};

/* ---------- definitions */

struct s_dds_pixel_format
{
    unsigned long size;
    unsigned long flags;
    unsigned long four_cc;
    unsigned long rgb_bit_count;
    unsigned long r_bit_mask;
    unsigned long g_bit_mask;
    unsigned long b_bit_mask;
    unsigned long a_bit_mask;
};

struct s_dds_surface_desc2
{
    unsigned long size;
    unsigned long flags;
    unsigned long height;
    unsigned long width;
    unsigned long pitch_or_linear_size;
    unsigned long depth;
    unsigned long mip_map_count;
    unsigned long reserved1[11];
    s_dds_pixel_format pixel_format;
    unsigned long caps1;
    unsigned long caps2;
    unsigned long reserved2[3];
};

/* ---------- globals */

long c_rasterizer::last_skinning_matrix_count_of_this_frame;
s_model_skinning_matrix const * c_rasterizer::last_skinning_matrix_pointer_of_this_frame = NULL;
bool c_rasterizer::swapped_at_least_once = false;

static long g_max_sustained_swap_queue_frames = 50;
static long g_sustained_swap_queue_frames = 0;

/* ---------- public code */

e_platform c_rasterizer::get_runtime_platform(void)
{
    return _platform_xenon;
}

bool c_rasterizer::reinitialize_device(long presentation_interval)
{
    bool success = true;

    c_render_surfaces_interface::release_surfaces();
    rasterizer_occlusion_dispose();
    rasterizer_set_presentation_interval(presentation_interval);

    D3DPRESENT_PARAMETERS pp;
    get_presentation_parameters(pp);

    HRESULT hr = g_device->Reset(&pp);
    success = SUCCEEDED(hr);

    hr = c_render_surfaces_interface::initialize_surfaces();
    success &= SUCCEEDED(hr);

    rasterizer_occlusion_initialize();

    return success;
}

bool c_rasterizer::initialize_device(bool a1, bool a2)
{
    bool success = false;

    g_direct3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (g_direct3d == NULL)
    {
        generate_event(_event_critical, "Failed to initialize D3D (Direct3DCreate9)");
    }
    else
    {
        rasterizer_set_presentation_interval(0);

        D3DPRESENT_PARAMETERS pp;
        get_presentation_parameters(pp);

        {
            s_base_memory_information start_memory;
            debug_begin_tracking_nonheap_allocation(&start_memory);
            debug_platform_memory_consumer("rast::initialize_device", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 214);

            if (g_direct3d->CreateDevice(
                D3DADAPTER_DEFAULT,
                D3DDEVTYPE_HAL,
                NULL,
                0,
                &pp,
                &g_device) < 0)
            {
                generate_event(_event_critical, "Failed to initialize D3D (CreateDevice)");
            }
            else
            {
                g_thread_owning_device.set(get_current_thread_index());

                g_device->GetDeviceCaps(get_global_device_caps());
                g_device->GetDisplayMode(0, get_global_display_mode());

                success = true;
                c_d3d_resource_allocator::set_d3d_device(g_device);
                c_rasterizer_states::begin_high_quality_blend();
                c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(1));
            }

            command_buffers_initialize(g_direct3d);

            if (!g_gpu_scratch_buffer.initialize())
            {
                generate_event(_event_critical, "Failed to initialize GPU scratch buffer");
            }

            debug_platform_memory_consumer("", "", 0);

            {
                s_base_memory_information end_memory;
                base_memory_information_get(&end_memory);
                debug_end_tracking_nonheap_allocation(
                    &start_memory,
                    &end_memory,
                    g_direct3d,
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    259,
                    NONE,
                    "d3d",
                    "global d3d device",
                    NULL);
            }
        }

        if (success)
        {
            swapped_at_least_once = false;
        }
    }

    c_surface_tiling::g_configuration = static_cast<c_surface_tiling::e_configuration>(NONE);
    c_surface_tiling::update_tiling_configuration();
    return success;
}

long get_current_thread_index(void)
{
    return g_registered_thread_index;
}

void command_buffers_initialize(Direct3D * direct3d)
{
}

void get_presentation_parameters(D3DPRESENT_PARAMETERS & presentation_parameters)
{
    memset(&presentation_parameters, 0, sizeof(presentation_parameters));
    presentation_parameters.BackBufferWidth = c_rasterizer::render_globals.k_render_resolution_x;
    presentation_parameters.BackBufferHeight = c_rasterizer::render_globals.k_render_resolution_y;

    D3DFORMAT back_buffer_format = D3DFMT_LE_A8R8G8B8;
    D3DFORMAT front_buffer_format = D3DFMT_LE_X8R8G8B8;

    presentation_parameters.BackBufferFormat = back_buffer_format;
    presentation_parameters.BackBufferCount = 1;
    presentation_parameters.MultiSampleType = D3DMULTISAMPLE_NONE;
    presentation_parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
    presentation_parameters.EnableAutoDepthStencil = FALSE;
    presentation_parameters.PresentationInterval = rasterizer_get_d3d_presentation_interval();
    presentation_parameters.DisableAutoBackBuffer = TRUE;
    presentation_parameters.DisableAutoFrontBuffer = TRUE;
    presentation_parameters.FrontBufferFormat = front_buffer_format;
    presentation_parameters.FrontBufferColorSpace = D3DCOLORSPACE_RGB;
    presentation_parameters.RingBufferParameters.PrimarySize = 0x8000;
    presentation_parameters.RingBufferParameters.SecondarySize = 0x380000;

    short_rectangle2d display_bounds;
    c_rasterizer::get_display_pixel_bounds(&display_bounds);
    if (!c_rasterizer::get_is_widescreen())
    {
        presentation_parameters.Flags |= D3DPRESENTFLAG_NO_LETTERBOX;
    }

    presentation_parameters.VideoScalerParameters.ScaledOutputWidth = display_bounds.x1;
    presentation_parameters.VideoScalerParameters.ScaledOutputHeight = display_bounds.y1;
    presentation_parameters.VideoScalerParameters.ScalerSourceRect.y1 = 0;
    presentation_parameters.VideoScalerParameters.ScalerSourceRect.x1 = 0;
    presentation_parameters.VideoScalerParameters.ScalerSourceRect.x2 = c_rasterizer::render_globals.k_render_resolution_x;
    presentation_parameters.VideoScalerParameters.ScalerSourceRect.y2 = c_rasterizer::render_globals.k_render_resolution_y;
}

void c_rasterizer::release_device(void)
{
}

void c_rasterizer::flush_hi_z_stencil(bool wait_for_flush)
{
    g_device->FlushHiZStencil(wait_for_flush ? D3DFHZS_SYNCHRONOUS : D3DFHZS_ASYNCHRONOUS);
}

void c_rasterizer::clear(unsigned long flags, unsigned long color, float z, unsigned char stencil, short_rectangle2d const * bounds)
{
    D3DRECT const * clear_rect = NULL;
    D3DRECT rect;

    if ((flags & D3DCLEAR_STENCIL) != 0)
    {
        g_device->SetRenderState(D3DRS_HISTENCILENABLE, FALSE);
        g_device->SetRenderState(D3DRS_HISTENCILWRITEENABLE, TRUE);
        g_device->SetRenderState(D3DRS_HISTENCILREF, 0);
        g_device->SetRenderState(D3DRS_HISTENCILFUNC, D3DHSCMP_NOTEQUAL);
        g_device->FlushHiZStencil(D3DFHZS_ASYNCHRONOUS);
    }

    if (bounds != NULL)
    {
        rect.x1 = bounds->x0;
        rect.x2 = bounds->x1;
        rect.y1 = bounds->y0;
        rect.y2 = bounds->y1;
        clear_rect = &rect;
    }

    if (c_rasterizer_states::m_use_floating_point_z_buffer)
    {
        z = 1.0f - z;
    }

    g_device->Clear(1, clear_rect, flags, color, z, stencil);
    g_device->SetRenderState(D3DRS_HISTENCILWRITEENABLE, FALSE);
}

void c_rasterizer::clear(unsigned long flags, unsigned long color, float z, unsigned char stencil)
{
    clear(flags, color, z, stencil, NULL);
}

void c_rasterizer::clearf(unsigned long flags, vector4d const * color, float z, unsigned long stencil)
{
    if (c_rasterizer_states::m_use_floating_point_z_buffer)
    {
        z = 1.0f - z;
    }

    XMVECTOR clear_color;
    clear_color.x = color->n[0];
    clear_color.y = color->n[1];
    clear_color.z = color->n[2];
    clear_color.w = color->n[3];

    g_device->ClearF(flags, NULL, &clear_color, z, stencil);
}

bool c_rasterizer::begin_frame(void)
{
    g_device->BeginScene();
    g_device->SetRenderState(D3DRS_PRESENTIMMEDIATETHRESHOLD, get_present_immediate_threshold());

    if (g_triliner_threshold >= 0 && g_triliner_threshold <= 3)
    {
        for (long sampler_index = 0; sampler_index < 26; ++sampler_index)
        {
            g_device->SetSamplerState(sampler_index, D3DSAMP_TRILINEARTHRESHOLD, g_triliner_threshold);
        }
    }

    rasterizer_profile_frame_begin();
    const_cast<s_model_skinning_matrix const *&>(last_skinning_matrix_pointer_of_this_frame) = NULL;
    last_skinning_matrix_count_of_this_frame = 0;
    return true;
}

long c_rasterizer::get_present_immediate_threshold(void)
{
    return g_present_immediate_threshold;
}

bool c_rasterizer::empty_frame(void)
{
    return true;
}

bool c_rasterizer::end_frame_pregame(void)
{
    rasterizer_profile_frame_end();
    g_device->EndScene();
    g_device->Present(NULL, NULL, NULL, NULL);
    set_DAC_LUT_curve();
    return true;
}

bool c_rasterizer::end_frame(void)
{
    rasterizer_profile_frame_end();
    g_device->EndScene();

    if (c_render_surfaces_interface::ready())
    {
        bool swap = true;
        e_surface surface = _surface_display;
        c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(surface);
        D3DTexture * texture = render_surface->get_d3d_texture();

        main_render_work_stop_watch_pause();
        g_device->SynchronizeToPresentationInterval();
        main_render_work_stop_watch_resume();

        c_surface::resolve(surface, 0);
        c_rasterizer_shaders::set_gprs_allocation(_gpr_allocation_default);

        if (get_enqueued_swap_count() > 1)
        {
            ++g_sustained_swap_queue_frames;
        }

        if (g_sustained_swap_queue_frames > g_max_sustained_swap_queue_frames)
        {
            swap = false;
            g_sustained_swap_queue_frames = 0;
            generate_event(_event_error, "render: Skipped present of a frame due to sustained >1 swap queue length.");
        }

        if (swap)
        {
            short_rectangle2d display_bounds;
            c_rasterizer::get_display_pixel_bounds(&display_bounds);

            if (!c_rasterizer::get_is_widescreen() && main_render_get_player_window_count() == 2)
            {
                D3DVIDEO_SCALER_PARAMETERS scaler_parameters;
                scaler_parameters.ScalerSourceRect.x1 = 112;
                scaler_parameters.ScalerSourceRect.y1 = 0;
                scaler_parameters.ScalerSourceRect.x2 = 1040;
                scaler_parameters.ScalerSourceRect.y2 = c_rasterizer::render_globals.k_render_resolution_y;
                scaler_parameters.ScaledOutputWidth = display_bounds.x1;
                scaler_parameters.ScaledOutputHeight = display_bounds.y1;
                scaler_parameters.FilterProfile = 0;
                g_device->Swap(texture, &scaler_parameters);
            }
            else
            {
                D3DVIDEO_SCALER_PARAMETERS scaler_parameters;
                scaler_parameters.ScalerSourceRect.x1 = 0;
                scaler_parameters.ScalerSourceRect.y1 = 0;
                scaler_parameters.ScalerSourceRect.x2 = c_rasterizer::render_globals.k_render_resolution_x;
                scaler_parameters.ScalerSourceRect.y2 = c_rasterizer::render_globals.k_render_resolution_y;
                scaler_parameters.ScaledOutputWidth = display_bounds.x1;
                scaler_parameters.ScaledOutputHeight = display_bounds.y1;
                scaler_parameters.FilterProfile = 0;
                g_device->Swap(texture, &scaler_parameters);
            }
        }
    }
    else
    {
        c_rasterizer_shaders::set_gprs_allocation(_gpr_allocation_default);
        g_device->Present(NULL, NULL, NULL, NULL);
    }

    swapped_at_least_once = true;
    set_DAC_LUT_curve();
    return true;
}

void c_surface::resolve(e_surface surface, long index)
{
    resolve(surface, index, NULL, 0, 0);
}

D3DTexture * c_render_surface::get_d3d_texture(void)
{
    return m_d3d_texture;
}

c_render_surface * c_render_surfaces_interface::get_render_surface(e_surface surface)
{
    return m_surface_groups[surface].get_specialized_surface(surface);
}

bool c_render_surfaces_interface::ready(void)
{
    return m_initialized;
}

long c_rasterizer::get_enqueued_swap_count(void)
{
    D3DSWAP_STATUS swap_status;
    g_device->QuerySwapStatus(&swap_status);
    return swap_status.EnqueuedCount;
}

long c_rasterizer::get_last_enqueued_swap_index(void)
{
    D3DSWAP_STATUS swap_status;
    g_device->QuerySwapStatus(&swap_status);
    return swap_status.Swap;
}

void c_rasterizer::prepare_for_tag_reload(void)
{
    bool acquired = rasterizer_thread_owns_device();
    assert_tag_debug_untracked_jul_11_2011(603, acquired);
    cleanup_d3d_states(true);
}

void c_rasterizer::set_DAC_LUT_curve(void)
{
    g_LUT_control.brightness = global_preferences_get_display_brightness();
    if (!g_debug_turn_on_cache_render_state || !g_LUT_control.same_curve_as(g_last_LUT_control))
    {
        g_last_LUT_control = g_LUT_control;

        c_render_surface * display_surface = c_render_surfaces_interface::get_render_surface(_surface_display);
        unsigned long gpu_format = XGGetGpuFormat(display_surface->get_surface_description().m_texture_format);
        if (gpu_format == GPUTEXTUREFORMAT_8_8_8_8)
        {
            D3DGAMMARAMP ramp;
            g_LUT_control.compute_LUT(ramp);
            g_device->SetGammaRamp(0, 0, &ramp);
        }
        else
        {
            D3DPWLGAMMA pwl_gamma;
            g_LUT_control.compute_LUT(pwl_gamma);
            g_device->SetPWLGamma(0, &pwl_gamma);
        }
    }
}

s_surface_description const & c_render_surface::get_surface_description(void) const
{
    return m_surface_desc;
}

void rasterizer_set_target(short target, short source, bool resolve)
{
}

bool rasterizer_wait_complete(void)
{
    return true;
}

void rasterizer_vblank_callback(void const * data)
{
    D3DVBLANKDATA const * vblank_data = static_cast<D3DVBLANKDATA const *>(data);
    rasterizer_globals_vblank_callback(vblank_data->Swap);
}

void c_rasterizer::rasterizer_set_vblank_callback(void (* callback)(void const *))
{
    HRESULT hr = g_device->SetVerticalBlankCallback(reinterpret_cast<D3DVBLANKCALLBACK>(callback));
    if (FAILED(hr))
    {
        long ignored = 0;
    }
}

void c_rasterizer::rasterizer_device_release_thread(void)
{
    assert_tag_debug_untracked_jul_11_2011(674, g_device);
    long previous_owner = g_thread_owning_device.set(NONE);
    assert_tag_debug_untracked_jul_11_2011(676, previous_owner == get_current_thread_index());

    c_rasterizer_samplers::clear_sampler_textures(0xFFFFFFFF);
    get_device()->UnsetAll();
    g_device->InsertFence();
    g_device->ReleaseThreadOwnership();
}

D3DDevice * c_rasterizer::get_device(void)
{
    return g_device;
}

void c_rasterizer::rasterizer_device_acquire_thread(void)
{
    assert_tag_debug_untracked_jul_11_2011(686, g_device);
    long previous_owner = g_thread_owning_device.set(get_current_thread_index());
    assert_tag_debug_untracked_jul_11_2011(688, previous_owner == NONE);

    g_device->AcquireThreadOwnership();
    g_device->InsertFence();
}

void c_rasterizer::rasterizer_wait_for_idle(void)
{
    assert_tag_debug_untracked_jul_11_2011(695, g_device);
    g_device->BlockUntilIdle();
}

unsigned long c_rasterizer::rasterizer_insert_fence(void)
{
    assert_tag_debug_untracked_jul_11_2011(701, g_device);
    unsigned long fence = g_device->InsertFence();
    return fence;
}

void c_rasterizer::rasterizer_block_on_fence(unsigned long fence)
{
    assert_tag_debug_untracked_jul_11_2011(709, g_device);
    g_device->BlockOnFence(fence);
}

bool c_rasterizer::rasterizer_is_fence_pending(unsigned long fence)
{
    assert_tag_debug_untracked_jul_11_2011(718, g_device);
    bool pending = g_device->IsFencePending(fence) != 0;
    return pending;
}

bool c_rasterizer::rasterizer_thread_owns_device(void)
{
    return g_thread_owning_device.peek() == get_current_thread_index();
}

unsigned long c_rasterizer::get_managed_pool_type(void)
{
    return D3DPOOL_MANAGED;
}

unsigned long c_rasterizer::get_managed_mesh_type(void)
{
    return 544;
}

unsigned long c_rasterizer::get_managed_usage(void)
{
    return 0;
}

void c_rasterizer::prepare_for_fatal_guide_ui(void)
{
    if (get_device() != NULL)
    {
        _internal_halt_render_thread_and_lock_resources(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 754);
        if (!swapped_at_least_once)
        {
            main_loop_status_message(L"");
        }
        get_device()->Suspend();
    }
}

void c_rasterizer::rebuild_hi_z(void)
{
    c_rasterizer_shaders::set_explicit_shaders(51, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default);
    c_rasterizer_shaders::set_pixel_shader(NULL, _entry_point_default);

    g_device->SetRenderState(D3DRS_ZENABLE, TRUE);
    g_device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    g_device->SetRenderState(D3DRS_ZFUNC, D3DCMP_NEVER);
    g_device->SetRenderState(D3DRS_HIZENABLE, D3DHIZ_DISABLE);
    g_device->SetRenderState(D3DRS_HIZWRITEENABLE, D3DHIZ_ENABLE);

    c_rasterizer_dynamic_geometry::draw_fullscreen_quad();

    g_device->SetRenderState(D3DRS_HIZENABLE, D3DHIZ_AUTOMATIC);
    g_device->SetRenderState(D3DRS_HIZWRITEENABLE, D3DHIZ_AUTOMATIC);
}

bool rasterizer_dump_display_to_dds(char const * filename, bool downsampled)
{
    bool success = false;
    if (filename != NULL && c_render_surfaces_interface::ready())
    {
        s_file_reference file_ref;
        unsigned long error_code = 0;
        if (file_reference_create_from_path(&file_ref, filename, false) &&
            file_create(&file_ref) &&
            file_open(&file_ref, _permission_write_bit, &error_code))
        {
            D3DTexture * texture = c_render_surfaces_interface::get_render_surface(_surface_display)->get_d3d_texture();

            c_aligned_stored_buffered_file_writer<4096> writer;
            long sampling_factor = downsampled ? 2 : 1;
            long sample_area = sampling_factor * sampling_factor;
            writer.initialize(&file_ref);

            if (texture != NULL)
            {
                D3DSURFACE_DESC description;
                D3DLOCKED_RECT locked_rectangle;
                if (texture->GetLevelDesc(0, &description) >= 0 &&
                    texture->LockRect(0, &locked_rectangle, NULL, D3DLOCK_READONLY) >= 0)
                {
                    unsigned long magic = k_dds_magic;
                    s_dds_surface_desc2 header = { 0 };
                    word_rgb_color final_scan_line[k_max_dds_dump_width] = { 0 };

                    header.size = k_dds_header_size;
                    header.width = description.Width / sampling_factor;
                    header.height = description.Height / sampling_factor;
                    header.flags = k_dds_flags;
                    header.pixel_format.size = k_dds_pixel_format_size;
                    header.pixel_format.flags = k_dds_pixel_format_rgb;
                    header.pixel_format.rgb_bit_count = 16;
                    header.pixel_format.a_bit_mask = 0;
                    header.pixel_format.r_bit_mask = 0xF800;
                    header.pixel_format.g_bit_mask = 0x07E0;
                    header.pixel_format.b_bit_mask = 0x001F;
                    header.caps1 = k_dds_caps_texture;

                    byte_swap_memory(&magic, 1, _4byte);
                    byte_swap_memory(&header, 31, _4byte);
                    writer.write(reinterpret_cast<char const *>(&magic), sizeof(magic));
                    writer.write(reinterpret_cast<char const *>(&header), sizeof(header));

                    assert_tag_debug_untracked_jul_11_2011(908, VALID_COUNT(description.Width, NUMBEROF(final_scan_line)));
                    assert_tag_debug_untracked_jul_11_2011(909, description.Width % sampling_factor==0);
                    assert_tag_debug_untracked_jul_11_2011(910, description.Height % sampling_factor==0);

                    if (description.Width <= k_max_dds_dump_width)
                    {
                        for (unsigned long y = 0; y < description.Height; ++y)
                        {
                            for (unsigned long x = 0; x < description.Width; ++x)
                            {
                                unsigned long pixel_offset = XGAddress2DTiledOffset(x, y, locked_rectangle.Pitch / 4u, 4);
                                word_rgb_color color = { 0 };

                                long target_x = static_cast<long>(x) / sampling_factor;
                                assert_tag_debug_untracked_jul_11_2011(922, pixel_offset < (locked_rectangle.Pitch * description.Height));

                                color = pixel32_8_8_8_8_gamma2_to_word_rgb_color(static_cast<unsigned long *>(locked_rectangle.pBits)[pixel_offset]);

                                final_scan_line[target_x].red += color.red / sample_area;
                                final_scan_line[target_x].green += color.green / sample_area;
                                final_scan_line[target_x].blue += color.blue / sample_area;
                            }

                            if ((static_cast<long>(y) % sampling_factor) == (sampling_factor - 1))
                            {
                                for (unsigned long x = 0; x < description.Width / sampling_factor; ++x)
                                {
                                    unsigned short swapped = static_cast<unsigned short>(
                                        (word_rgb_color_to_pixel16_565_pinned(&final_scan_line[x]) >> 8) |
                                        (word_rgb_color_to_pixel16_565_pinned(&final_scan_line[x]) << 8));
                                    writer.write(reinterpret_cast<char const *>(&swapped), sizeof(swapped));
                                }
                                memset(final_scan_line, 0, sizeof(final_scan_line));
                            }
                        }
                    }

                    texture->UnlockRect(0);
                    success = true;
                }
            }

            writer.flush();
            file_close(&file_ref);
        }
    }

    return success;
}

unsigned short word_rgb_color_to_pixel16_565_pinned(word_rgb_color * color)
{
    unsigned char red = static_cast<unsigned char>(PIN(color->red, 0, BYTE_MAX));
    unsigned char green = static_cast<unsigned char>(PIN(color->green, 0, BYTE_MAX));
    unsigned char blue = static_cast<unsigned char>(PIN(color->blue, 0, BYTE_MAX));
    return static_cast<unsigned short>(
        ((((((red << 16) | (green << 8) | blue) >> 16) & 0xFF) >> 3) << 11) |
        ((((((red << 16) | (green << 8) | blue) >> 8) & 0xFF) >> 2) << 5) |
        ((((red << 16) | (green << 8) | blue) & 0xFF) >> 3));
}

word_rgb_color pixel32_8_8_8_8_gamma2_to_word_rgb_color(unsigned long pixel)
{
    word_rgb_color rgb_color = { 0 };

    unsigned long packed =
        (pixel >> 24) |
        ((pixel >> 8) & 0xFF00) |
        ((pixel << 8) & 0xFF0000) |
        (pixel << 24);

    unsigned short channel_red = static_cast<unsigned short>((packed >> 16) & 0xFF);
    unsigned short green = static_cast<unsigned short>((packed >> 8) & 0xFF);
    unsigned short channel_blue = static_cast<unsigned short>(packed & 0xFF);

    rgb_color.red = channel_red;
    rgb_color.green = green;
    rgb_color.blue = channel_blue;
    return rgb_color;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
