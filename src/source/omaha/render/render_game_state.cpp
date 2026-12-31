/* ---------- headers */

#include "omaha\render\render_game_state.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_game_state.cpp"

/* ---------- constants */

#define MAXIMUM_PLAYER_WINDOWS 4
#define FX_SELF (reinterpret_cast<s_camera_fx_values_storage_layout *>(this))
#define FX_SRC (reinterpret_cast<s_camera_fx_settings_layout const *>(settings))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

__declspec(thread) s_render_game_state * render_game_globals;
t_restricted_allocation_manager<3, 0, 0, &__tls_set_g_render_game_globals_allocator> g_render_game_globals_allocator;

/* ---------- public code */

void __tls_set_g_render_game_globals_allocator(void * address)
{
    render_game_globals = static_cast<s_render_game_state *>(address);
}

void s_render_game_state::initialize(void)
{
    render_game_globals = static_cast<s_render_game_state *>(
        g_render_game_globals_allocator.reserve_memory("render game globals", NULL, sizeof(s_render_game_state), 0));
    assert_tag_debug_untracked_jul_11_2011(12, render_game_globals);
}

void s_render_game_state::initialize_for_new_map(void)
{
    for (long player_window_index = 0; player_window_index < MAXIMUM_PLAYER_WINDOWS; player_window_index++)
    {
        reinterpret_cast<c_camera_fx_settings *>(&render_game_globals->player_windows[player_window_index].m_game_state)->set_defaults(true);
        render_game_globals->player_windows[player_window_index].m_game_state.m_camera_fx_values.set(
            reinterpret_cast<c_camera_fx_settings const *>(&render_game_globals->player_windows[player_window_index].m_game_state));
    }
}

void c_camera_fx_values::set(c_camera_fx_settings const * settings)
{
    reinterpret_cast<c_exposure *>(&FX_SELF->m_exposure)->set_exposure(FX_SRC->m_exposure.m_target);
    FX_SELF->m_exposure.m_prev_render_target = NONE;
    FX_SELF->m_exposure.m_next_render_target = NONE;
    FX_SELF->m_exposure.m_prev_exposure = 0.0f;
    FX_SELF->m_auto_exposure_sensitivity = FX_SRC->m_auto_exposure_sensitivity.m_target;
    FX_SELF->m_bloom_point = FX_SRC->m_bloom_point.m_target;
    FX_SELF->m_bloom_inherent = FX_SRC->m_bloom_inherent.m_target;
    FX_SELF->m_bloom_intensity = FX_SRC->m_bloom_intensity.m_target;
    FX_SELF->m_bloom_large_color = FX_SRC->m_bloom_large_color.m_color;
    FX_SELF->m_bloom_medium_color = FX_SRC->m_bloom_medium_color.m_color;
    FX_SELF->m_bloom_small_color = FX_SRC->m_bloom_small_color.m_color;
    FX_SELF->m_bling_intensity = FX_SRC->m_bling_intensity.m_target;
    FX_SELF->m_bling_angle = FX_SRC->m_bling_angle.m_target;
    FX_SELF->m_bling_count = FX_SRC->m_bling_count.m_target;
}

void s_render_game_state::dispose_from_old_map(void)
{
}

void s_render_game_state::dispose(void)
{
}

s_render_game_state::s_player_window * get_render_player_window_game_state(long player_window_index)
{
    assert_tag_debug_untracked_jul_11_2011(45, render_game_globals);
    assert_tag_debug_untracked_jul_11_2011(46, VALID_INDEX(player_window_index, MAXIMUM_PLAYER_WINDOWS));
    return &render_game_globals->player_windows[player_window_index];
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
