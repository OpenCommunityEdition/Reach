/* ---------- headers */

#include <string.h>
#include "omaha\rasterizer\rasterizer_performance_throttles.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\main\main_render.h"
#include "omaha\objects\object_types.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable performane_throttle_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition performane_throttle_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim performane_throttle_block_struct_definition_vtable_shim(
    &performane_throttle_block_struct_definition_legacy_vtable,
    &performane_throttle_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable performance_throttles_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition performance_throttles_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim performance_throttles_struct_definition_vtable_shim(
    &performance_throttles_struct_definition_legacy_vtable,
    &performance_throttles_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_performance_throttles_vtable =
{
    c_performance_throttles::postprocess_tag,
    0,
    0,
    0
};
s_tag_group_stream_definition legacy_performance_throttles_stream_definition = { 0, 0 };
s_tag_group_sync_definition legacy_performance_throttles_xsync_declaration = { 0, 0, 0 };
c_legacy_tag_group_vtable_shim legacy_performance_throttles_vtable_shim(
    &legacy_performance_throttles_vtable,
    &legacy_performance_throttles_stream_definition,
    &legacy_performance_throttles_xsync_declaration);

float g_object_fade_modifiers[k_object_types_count] =
{
    1.0f, // _object_type_biped
    1.0f, // _object_type_vehicle
    0.8f, // _object_type_weapon
    0.5f, // _object_type_equipment
    1.0f, // _object_type_terminal
    1.0f, // _object_type_projectile
    1.0f, // _object_type_scenery
    1.0f, // _object_type_machine
    1.0f, // _object_type_control
    1.0f, // _object_type_sound_scenery
    0.5f, // _object_type_crate
    1.0f, // _object_type_creature
    1.0f, // _object_type_giant
    1.0f  // _object_type_effect_scenery
};

s_performance_throttles c_performance_throttles::m_playtest_throttles =
{
    0xF,
    0.0f, 0.1f, 0.1f, 0.25f, 1.0f, 0.0f, 1.0f, 0.1f, 0.4f,
    0, 0.0f,
    0, 0.0f,
    2, 0.1f,
    0, 0.0f,
    0.0f
};

s_performance_throttles c_performance_throttles::m_default_throttles[k_maximum_player_windows] =
{
    { // one window
        0,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 6.0f,
        1, 2.0f,
        1, 100.0f,
        1, 20.0f,
        0, 0.0f,
        0.0f
    },
    { // two windows
        0,
        0.0f, 0.8f, 0.25f, 0.8f, 0.8f, 0.0f, 1.0f, 0.8f, 3.0f,
        0, 1.0f,
        0, 100.0f,
        1, 20.0f,
        0, 0.0f,
        0.0f
    },
    { // three windows
        3,
        0.0f, 0.3f, 0.25f, 0.5f, 0.5f, 0.0f, 1.0f, 0.5f, 0.0f,
        0, 0.0f,
        0, 100.0f,
        1, 20.0f,
        0, 0.0f,
        0.0f
    },
    { // four windows
        3,
        0.0f, 0.0f, 0.25f, 0.5f, 0.3f, 0.0f, 1.0f, 0.3f, 0.0f,
        0, 0.0f,
        0, 100.0f,
        1, 20.0f,
        0, 0.0f,
        0.0f
    }
};

s_performance_throttles c_performance_throttles::m_current_throttles;
bool c_performance_throttles::m_single_pass_rendering_only;
bool c_performance_throttles::m_force_playtest_performance_throttles;
bool c_performance_throttles::m_ignore_predefined_performance_throttles;

/* ---------- public code */

void s_performance_throttles::update_version(long old_version, long index)
{
    switch (old_version)
    {
    case 0:
        structure_lod = 1.0f;
    case 1:
        SET_FLAG(flags, _performance_throttle_flag_8, index > 0);
        break;
    }
}

bool c_performance_throttles::postprocess_tag(long tag_index, bool for_editor)
{
    s_performance_throttles_definition * definition = static_cast<s_performance_throttles_definition *>(tag_get(PERFORMANCE_THROTTLES_TAG, tag_index));
    for (long index = 0; index < definition->throttles.count; index++)
    {
        s_performance_throttles * throttles = static_cast<s_performance_throttles *>(tag_block_get_element_with_size(&definition->throttles, (index + 1) - 1, sizeof(s_performance_throttles)));
        throttles->update_version(definition->version, index);
    }
    definition->version = 2;
    return true;
}

long c_performance_throttles::get_active_player_window_count(void)
{
    long count = main_render_get_player_window_count();
    if (debug_force_player_view_count != 0)
    {
        count = PIN(debug_force_player_view_count, 1, k_maximum_player_windows);
    }
    return count;
}

void c_performance_throttles::update_current_performance_throttles(void)
{
    long active_window_count = get_active_player_window_count();
    s_performance_throttles const * throttles = &m_default_throttles[active_window_count - 1];
    if (!m_ignore_predefined_performance_throttles)
    {
        if (reinterpret_cast<s_tag_reference const *>(&global_scenario_get()->pad_694[0x744 - 0x694])->index != NONE)
        {
            s_performance_throttles_definition const * definition = static_cast<s_performance_throttles_definition const *>(
                tag_get(PERFORMANCE_THROTTLES_TAG, reinterpret_cast<s_tag_reference const *>(&global_scenario_get()->pad_694[0x744 - 0x694])->index));
            if (active_window_count <= definition->throttles.count)
            {
                throttles = static_cast<s_performance_throttles const *>(
                    tag_block_get_element_with_size(&definition->throttles, active_window_count - 1, sizeof(s_performance_throttles)));
            }
        }
        else
        {
            c_rasterizer_globals * rasterizer_globals = scenario_get_game_globals()->rasterizer_globals.index != NONE
                ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
                : 0;
            if (rasterizer_globals->get_default_performance_throttles_ref()->index != NONE)
            {
                s_performance_throttles_definition const * definition = static_cast<s_performance_throttles_definition const *>(
                    tag_get(PERFORMANCE_THROTTLES_TAG, rasterizer_globals->get_default_performance_throttles_ref()->index));
                if (active_window_count <= definition->throttles.count)
                {
                    throttles = static_cast<s_performance_throttles const *>(
                        tag_block_get_element_with_size(&definition->throttles, active_window_count - 1, sizeof(s_performance_throttles)));
                }
            }
        }
    }

    if (m_force_playtest_performance_throttles)
    {
        throttles = &m_playtest_throttles;
    }

    memcpy(&m_current_throttles, throttles, sizeof(s_performance_throttles));

    if (TEST_BIT(m_current_throttles.flags, _performance_throttle_scale_in_coop_bit) &&
        m_current_throttles.coop_fade_scale != 0.0f &&
        game_is_campaign_or_survival() &&
        players_get_active_and_in_game_count(true) > 2)
    {
        m_current_throttles.object_fade_modifier *= m_current_throttles.coop_fade_scale;
        m_current_throttles.object_lod_modifier *= m_current_throttles.coop_fade_scale;
        m_current_throttles.structure_lod *= m_current_throttles.coop_fade_scale;
    }
}

s_tag_reference const * c_rasterizer_globals::get_default_performance_throttles_ref(void) const
{
    return &m_default_performance_throttles;
}

s_performance_throttles * c_performance_throttles::get_current_performance_throttles(void)
{
    return &m_current_throttles;
}

void set_performance_throttle(char const * throttle_name, long num_players, float value)
{
    c_performance_throttles::set_performance_throttle(throttle_name, num_players, value);
}

float get_performance_throttle(char const * throttle_name, long num_players)
{
    return c_performance_throttles::get_performance_throttle(throttle_name, num_players);
}

void c_performance_throttles::set_performance_throttle(char const * throttle_name, long num_players, float value)
{
    if (num_players >= 1 && num_players <= k_maximum_player_windows)
    {
        if (csstricmp(throttle_name, "water") == 0)
        {
            m_default_throttles[num_players - 1].water_lod = value;
        }
        else if (csstricmp(throttle_name, "decorator") == 0)
        {
            m_default_throttles[num_players - 1].decorator_fade_distance_scale = value;
        }
        else if (csstricmp(throttle_name, "effect") == 0)
        {
            m_default_throttles[num_players - 1].effects_lod_distance_scale = value;
        }
        else if (csstricmp(throttle_name, "instance") == 0)
        {
            m_default_throttles[num_players - 1].instance_fade_modifier = value;
        }
        else if (csstricmp(throttle_name, "object_fade") == 0)
        {
            m_default_throttles[num_players - 1].object_fade_modifier = value;
        }
        else if (csstricmp(throttle_name, "biped_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_biped] = value;
        }
        else if (csstricmp(throttle_name, "vehicle_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_vehicle] = value;
        }
        else if (csstricmp(throttle_name, "weapon_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_weapon] = value;
        }
        else if (csstricmp(throttle_name, "equipment_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_equipment] = value;
        }
        else if (csstricmp(throttle_name, "scenery_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_scenery] = value;
        }
        else if (csstricmp(throttle_name, "machine_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_machine] = value;
        }
        else if (csstricmp(throttle_name, "crate_modifier") == 0)
        {
            g_object_fade_modifiers[_object_type_crate] = value;
        }
        else if (csstricmp(throttle_name, "decals") == 0)
        {
            m_default_throttles[num_players - 1].decal_fade_distance_scale = value;
        }
        else if (csstricmp(throttle_name, "structure_lod") == 0)
        {
            m_default_throttles[num_players - 1].structure_lod = value;
        }
        else if (csstricmp(throttle_name, "cpu_light_count") == 0)
        {
            m_default_throttles[num_players - 1].cpu_dynamic_light_max_count = static_cast<long>(value);
        }
        else if (csstricmp(throttle_name, "gpu_light_count") == 0)
        {
            m_default_throttles[num_players - 1].gpu_dynamic_light_max_count = static_cast<long>(value);
        }
        else if (csstricmp(throttle_name, "shadow_count") == 0)
        {
            m_default_throttles[num_players - 1].shadow_generate_count = static_cast<long>(value);
        }
        else if (csstricmp(throttle_name, "shadow_quality") == 0)
        {
            m_default_throttles[num_players - 1].shadow_quality_lod = value;
        }
    }
}

float c_performance_throttles::get_performance_throttle(char const * throttle_name, long num_players)
{
    if (num_players >= 1 && num_players <= k_maximum_player_windows)
    {
        if (csstricmp(throttle_name, "water") == 0)
        {
            return m_default_throttles[num_players - 1].water_lod;
        }
        else if (csstricmp(throttle_name, "decorator") == 0)
        {
            return m_default_throttles[num_players - 1].decorator_fade_distance_scale;
        }
        else if (csstricmp(throttle_name, "effect") == 0)
        {
            return m_default_throttles[num_players - 1].effects_lod_distance_scale;
        }
        else if (csstricmp(throttle_name, "instance") == 0)
        {
            return m_default_throttles[num_players - 1].instance_fade_modifier;
        }
        else if (csstricmp(throttle_name, "object_fade") == 0)
        {
            return m_default_throttles[num_players - 1].object_fade_modifier;
        }
        else if (csstricmp(throttle_name, "biped_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_biped];
        }
        else if (csstricmp(throttle_name, "vehicle_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_vehicle];
        }
        else if (csstricmp(throttle_name, "weapon_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_weapon];
        }
        else if (csstricmp(throttle_name, "equipment_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_equipment];
        }
        else if (csstricmp(throttle_name, "scenery_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_scenery];
        }
        else if (csstricmp(throttle_name, "machine_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_machine];
        }
        else if (csstricmp(throttle_name, "crate_modifier") == 0)
        {
            return g_object_fade_modifiers[_object_type_crate];
        }
        else if (csstricmp(throttle_name, "decals") == 0)
        {
            return m_default_throttles[num_players - 1].decal_fade_distance_scale;
        }
        else if (csstricmp(throttle_name, "structure_lod") == 0)
        {
            return m_default_throttles[num_players - 1].structure_lod;
        }
        else if (csstricmp(throttle_name, "cpu_light_count") == 0)
        {
            return static_cast<float>(m_default_throttles[num_players - 1].cpu_dynamic_light_max_count);
        }
        else if (csstricmp(throttle_name, "gpu_light_count") == 0)
        {
            return static_cast<float>(m_default_throttles[num_players - 1].gpu_dynamic_light_max_count);
        }
        else if (csstricmp(throttle_name, "shadow_count") == 0)
        {
            return static_cast<float>(m_default_throttles[num_players - 1].shadow_generate_count);
        }
        else if (csstricmp(throttle_name, "shadow_quality") == 0)
        {
            return m_default_throttles[num_players - 1].shadow_quality_lod;
        }
    }
    return -1.0f;
}

void c_performance_throttles::update_single_pass_rendering_only(bool single_pass_only)
{
    m_single_pass_rendering_only = single_pass_only;
    if (!m_single_pass_rendering_only)
    {
        s_performance_throttles * throttles = get_current_performance_throttles();
        m_single_pass_rendering_only =
            throttles->gpu_dynamic_light_cluster_max_count <= 0 &&
            throttles->decal_fade_distance_scale <= 0.0f &&
            throttles->shadow_generate_count <= 0;
    }
}

/* ---------- private code */
