#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\items\\airstrike.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\items\airstrike.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effect_globals.h"
#include "omaha\effects\effects.h"
#include "omaha\game\game_time.h"
#include "omaha\items\weapon_definitions.h"
#include "omaha\items\weapons.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\simple_font.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * airstrike_battery_state_strings[k_airstrike_battery_state_count] =
{
    "idle",
    "warmup",
    "firing",
    "fire_recovery",
    "payload arrived",
    "cooldown",
    "out of ammo",
};

bool debug_airstrike = false;
__declspec(thread) s_airstrike_system * g_airstrike_system = NULL;

t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, __tls_set_g_airstrike_system_allocator> g_airstrike_system_allocator;

static s_tag_field airstrike_fire_location_fields[] =
{
    { _field_real_point_2d, "offset", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable airstrike_fire_location_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition airstrike_fire_location_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim airstrike_fire_location_block_struct_definition_vtable_shim(
    &airstrike_fire_location_block_struct_definition_legacy_vtable,
    &airstrike_fire_location_block_struct_definition_manual_fixup);

static s_tag_struct_definition airstrike_fire_location_block_struct_definition =
{
    "airstrike_fire_location_block",
    "airstrike_fire_location_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    704,
    { 0xE2478600, 0x27BE4DD0, 0x093DEB6C, 0xD71074B3 },
    airstrike_fire_location_fields,
    sizeof(real_point2d),
    "sizeof(real_point2d)",
    0,
    0xFFFFFFFF,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &airstrike_fire_location_block_struct_definition_vtable_shim,
};

static s_tag_block_definition airstrike_fire_location_block =
{
    "airstrike_fire_location_block",
    "airstrike_fire_location_block",
    s_airstrike_battery_definition::max_fire_locations,
    "s_airstrike_battery_definition::max_fire_locations",
    &airstrike_fire_location_block_struct_definition,
};

static s_tag_struct_legacy_vtable airstrike_battery_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    airstrike_battery_on_new_proc,
    NULL,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition airstrike_battery_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim airstrike_battery_block_struct_definition_vtable_shim(
    &airstrike_battery_block_struct_definition_legacy_vtable,
    &airstrike_battery_block_struct_definition_manual_fixup);

static s_tag_field airstrike_battery_fields[] =
{
    { _field_real, "launch radius:wu#each shot will be fired with a random offset in this radius in the x/y plane above the target location", NULL, NULL },
    { _field_real, "launch z height:wu#strike will be launched at this plane height above the target location", NULL, NULL },
    { _field_real, "launch warmup:seconds#seconds to wait before launching the strike", NULL, NULL },
    { _field_real, "launch arrival:seconds#seconds to wait until the launch site marker is removed", NULL, NULL },
    { _field_real, "launch cooldown:seconds#seconds to wait before the next launch will be ready", NULL, NULL },
    { _field_real, "launch duration:seconds#how long a launch should take to fire all rounds", NULL, NULL },
    { _field_long_integer, "shots per launch#number of rounds to fire per launch", NULL, NULL },
    { _field_long_integer, "initial launches#number of launches available (zero is infinite)", NULL, NULL },
    { _field_tag_reference, "fire effect#the effect that will be created when the strike fires.", &global_effect_reference, NULL },
    { _field_block, "fire offsets", &airstrike_fire_location_block, NULL },
    { _field_tag_reference, "request weapon#the type of weapon that is used to call in airstrikes.", &global_weapon_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition airstrike_battery_block_struct_definition =
{
    "airstrike_battery_block",
    "airstrike_battery_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    711,
    { 0xE2478600, 0x27BE4DD0, 0x9B3DEB6C, 0xD71074B3 },
    airstrike_battery_fields,
    sizeof(s_airstrike_battery_definition),
    "sizeof(s_airstrike_battery_definition)",
    0,
    0xFFFFFFFF,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &airstrike_battery_block_struct_definition_vtable_shim,
};

static s_tag_block_definition airstrike_battery_block =
{
    "airstrike_battery_block",
    "airstrike_battery_block",
    s_airstrike_system::max_airstrike_batteries,
    "s_airstrike_system::max_airstrike_batteries",
    &airstrike_battery_block_struct_definition,
};

static s_tag_field airstrike_fields[] =
{
    { _field_block, "batteries", &airstrike_battery_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable airstrike_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition airstrike_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim airstrike_struct_definition_vtable_shim(
    &airstrike_struct_definition_legacy_vtable,
    &airstrike_struct_definition_manual_fixup);

static s_tag_struct_definition airstrike_struct_definition =
{
    "airstrike_struct_definition",
    "airstrike_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    728,
    { 0x74418E97, 0x4B464172, 0xBA070FC0, 0x21EC279C },
    airstrike_fields,
    sizeof(s_airstrike_system_definition),
    "sizeof(s_airstrike_system_definition)",
    0,
    0xFFFFFFFF,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &airstrike_struct_definition_vtable_shim,
};

s_tag_block_definition airstrike_block =
{
    "airstrike_block",
    "airstrike_block",
    1,
    "1",
    &airstrike_struct_definition,
};

s_tag_reference_definition global_airstrike_reference =
{
    0,
    AIRSTRIKE_DEFINITION_TAG,
};

s_tag_group_legacy_vtable legacy_airstrike_vtable;
s_tag_group_stream_definition legacy_airstrike_stream_definition;
s_tag_group_sync_definition legacy_airstrike_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_airstrike_vtable_shim(
    &legacy_airstrike_vtable,
    &legacy_airstrike_stream_definition,
    &legacy_airstrike_xsync_declaration);

s_tag_group airstrike_group =
{
    "airstrike",
    2,
    AIRSTRIKE_DEFINITION_TAG,
    NONE,
    1,
    false,
    &legacy_airstrike_vtable_shim,
    &airstrike_block,
};

/* ---------- public code */

void s_airstrike_battery_state_string_resolver::to_string(e_airstrike_battery_state value, c_static_string<64> * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(62, (long)value >= (long)c_airstrike_battery_state::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(62, (long)value < (long)c_airstrike_battery_state::k_maximum_value_plus_one);
    value = static_cast<e_airstrike_battery_state>(PIN(value, _airstrike_battery_state_idle, k_airstrike_battery_state_count - 1));
    buffer->set(airstrike_battery_state_strings[value]);
}

void __tls_set_g_airstrike_system_allocator(void * new_address)
{
    g_airstrike_system = static_cast<s_airstrike_system *>(new_address);
}

void airstrike_initialize(void)
{
    g_airstrike_system = static_cast<s_airstrike_system *>(g_airstrike_system_allocator.reserve_memory("airstrike", NULL, sizeof(s_airstrike_system), 0));
    assert_tag_debug_untracked_jul_11_2011(132, g_airstrike_system);
}

void airstrike_dispose(void)
{
}

void airstrike_initialize_for_new_map(void)
{
    scenario * current_scenario = global_scenario_get();
    memset(g_airstrike_system, 0, sizeof(s_airstrike_system));
    g_airstrike_system->definition_index = current_scenario->airstrike.index;
    if (g_airstrike_system->definition_index != NONE)
    {
        s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
        g_airstrike_system->enabled = true;
        for (long battery_index = 0; battery_index < definition->batteries.count; battery_index++)
        {
            s_airstrike_battery & battery = g_airstrike_system->batteries[battery_index];
            s_airstrike_battery_definition * battery_definition = static_cast<s_airstrike_battery_definition *>(tag_block_get_element_with_size(&definition->batteries, battery_index, sizeof(s_airstrike_battery_definition)));
            battery.state = _airstrike_battery_state_idle;
            battery.launches_remaining = battery_definition->initial_launches > 0 ? battery_definition->initial_launches : NONE;
        }
    }
}

void airstrike_dispose_from_old_map(void)
{
}

void airstrike_update(void)
{
    if (g_airstrike_system->enabled)
    {
        s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
        for (long battery_index = 0; battery_index < definition->batteries.count; battery_index++)
        {
            s_airstrike_battery & battery = g_airstrike_system->batteries[battery_index];
            s_airstrike_battery_definition * battery_definition = static_cast<s_airstrike_battery_definition *>(tag_block_get_element_with_size(&definition->batteries, battery_index, sizeof(s_airstrike_battery_definition)));
            switch (battery.state)
            {
            case _airstrike_battery_state_idle:
            case _airstrike_battery_state_out_of_ammo:
                break;

            case _airstrike_battery_state_warmup:
                if (battery.timer == 0)
                {
                    battery.state = _airstrike_battery_state_firing;
                    battery.timer = 0;
                    if (battery.launches_remaining != NONE)
                    {
                        assert_tag_debug_untracked_jul_11_2011(201, battery.launches_remaining>0);
                        battery.launches_remaining--;
                    }
                    if (object_try_and_get_and_verify_type(battery.target_projectile_index, _object_mask_all) != NULL)
                    {
                        object_detach(battery.target_projectile_index);
                    }
                }
                break;

            case _airstrike_battery_state_firing:
                generate_event(_event_status, "airstrike: firing battery %d", battery_index);
                if (battery.target_position.z < battery_definition->launch_z_height)
                {
                    long effect_definition_index = battery_definition->fire_effect.index;
                    real_point3d fire_position = battery.target_position;
                    if (battery.shots_fired == 0)
                    {
                        void * target_projectile = object_try_and_get_and_verify_type(battery.target_projectile_index, _object_mask_all);
                        if (target_projectile != NULL)
                        {
                            object_get_origin(battery.target_projectile_index, &battery.target_position);
                        }
                        fire_position = battery.target_position;
                    }
                    if (battery_definition->fire_offsets.count > battery.shots_fired)
                    {
                        real_point2d * fire_offset = static_cast<real_point2d *>(tag_block_get_element_with_size(&battery_definition->fire_offsets, battery.shots_fired, sizeof(real_point2d)));
                        fire_position.x += fire_offset->x;
                        fire_position.y += fire_offset->y;
                    }
                    else
                    {
                        fire_position.x += _real_random_range(get_random_seed_address(), "airstrike-x-offset", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 248, -battery_definition->launch_radius, battery_definition->launch_radius);
                        fire_position.y += _real_random_range(get_random_seed_address(), "airstrike-y-offset", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 249, -battery_definition->launch_radius, battery_definition->launch_radius);
                    }
                    fire_position.z = battery_definition->launch_z_height;
                    if (effect_definition_index != NONE)
                    {
                        s_damage_reporting_info damage_reporting_info;
                        damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_airstrike, _damage_reporting_modifier_none);
                        long effect_index = effect_new_from_point_vector_damage(
                            effect_definition_index,
                            damage_reporting_info,
                            &battery.damage_owner,
                            &fire_position,
                            global_down3d,
                            global_up3d,
                            _match_all_markers_yes,
                            _effect_deterministic,
                            NULL,
                            NULL);
                        if (debug_airstrike)
                        {
                            argb_color const * marker_color = battery.shots_fired == 0 ? global_real_argb_yellow : global_real_argb_green;
                            c_render_debug_duration_scoper duration_scoper(3.0f);
                            render_debug_sphere(true, &fire_position, 0.1f, marker_color);
                        }
                        if (effect_index == NONE)
                        {
                            generate_event(_event_warning, "airstrike: unable to be create effect '%s' at launch site.", tag_name_strip_path(tag_get_name(effect_definition_index)));
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "airstrike: no airstrike effect specified.");
                    }
                }
                else
                {
                    generate_event(_event_warning, "airstrike: target projectile is above launch site");
                }
                battery.shots_fired++;
                battery.state = _airstrike_battery_state_fire_recovery;
                battery.timer = battery_definition->shots_per_launch > 0
                    ? game_seconds_to_ticks_round(battery_definition->launch_duration / static_cast<float>(battery_definition->shots_per_launch))
                    : 0;
                break;

            case _airstrike_battery_state_fire_recovery:
                if (battery.timer == 0 || battery.timer == NONE)
                {
                    if (battery.shots_fired < battery_definition->shots_per_launch)
                    {
                        battery.state = _airstrike_battery_state_firing;
                        battery.timer = 0;
                    }
                    else
                    {
                        battery.state = _airstrike_battery_state_payload_arrived;
                        battery.timer = game_seconds_to_ticks_round(battery_definition->launch_arrival);
                    }
                }
                break;

            case _airstrike_battery_state_payload_arrived:
                if (battery.timer == 0 || battery.timer == NONE)
                {
                    battery.shots_fired = 0;
                    if (battery.launches_remaining != 0)
                    {
                        battery.state = _airstrike_battery_state_cooldown;
                        battery.timer = game_seconds_to_ticks_round(battery_definition->launch_cooldown);
                    }
                    else
                    {
                        battery.state = _airstrike_battery_state_out_of_ammo;
                        battery.timer = 0;
                    }
                }
                break;

            case _airstrike_battery_state_cooldown:
                if (battery.timer == 0 || battery.timer == NONE)
                {
                    battery.state = _airstrike_battery_state_idle;
                }
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(344, "unreachable");
                break;
            }

            if (battery.timer <= 0)
            {
                battery.timer = NONE;
            }
            else
            {
                battery.timer--;
            }
        }
    }
}

void airstrike_enable(bool enable)
{
    g_airstrike_system->enabled = enable;
    if (enable)
    {
        if (global_scenario_get()->airstrike.index == NONE)
        {
            g_airstrike_system->enabled = false;
            generate_event(_event_warning, "airstrike: no airstrikes are defined for this scenario - system is offline!");
        }
    }
}

bool airstrike_is_enabled(void)
{
    return g_airstrike_system->enabled;
}

bool airstrike_launch_is_available(void)
{
    return airstrike_find_available_battery() != NONE;
}

long airstrike_find_available_battery(void)
{
    long available_index = NONE;
    if (g_airstrike_system->enabled)
    {
        for (long battery_index = 0; battery_index < s_airstrike_system::max_airstrike_batteries; battery_index++)
        {
            s_airstrike_battery & battery = g_airstrike_system->batteries[battery_index];
            if (battery.state == _airstrike_battery_state_idle && (battery.launches_remaining == NONE || battery.launches_remaining > 0))
            {
                available_index = battery_index;
            }
        }
    }
    return available_index;
}

bool airstrike_launch_is_underway(void)
{
    return g_airstrike_system->batteries[0].state == _airstrike_battery_state_warmup
        || g_airstrike_system->batteries[0].state == _airstrike_battery_state_firing
        || g_airstrike_system->batteries[0].state == _airstrike_battery_state_fire_recovery
        || g_airstrike_system->batteries[0].state == _airstrike_battery_state_payload_arrived;
}

bool airstrike_launch_is_disabled(void)
{
    return !g_airstrike_system->enabled
        || (!airstrike_launch_is_underway() && g_airstrike_system->batteries[0].state != _airstrike_battery_state_idle);
}

long airstrike_launch_state(void)
{
    return g_airstrike_system->enabled
        ? g_airstrike_system->batteries[0].state
        : c_airstrike_battery_state(k_airstrike_battery_state_count);
}

long airstrike_launches_remaining(void)
{
    return g_airstrike_system->enabled ? g_airstrike_system->batteries[0].launches_remaining : 0;
}

void airstrike_set_launches_remaining(long count)
{
    if (g_airstrike_system->enabled)
    {
        s_airstrike_battery & battery = g_airstrike_system->batteries[0];
        battery.launches_remaining = count >= 0 ? count : NONE;
        if (battery.launches_remaining == 0)
        {
            battery.state = _airstrike_battery_state_out_of_ammo;
            battery.timer = 0;
        }
        else if (battery.state == _airstrike_battery_state_out_of_ammo)
        {
            battery.state = _airstrike_battery_state_idle;
            battery.timer = 0;
        }
    }
}

float airstrike_launch_warmup_percentage_remaining(void)
{
    float percentage = 0.0f;
    if (g_airstrike_system->enabled)
    {
        if (g_airstrike_system->batteries[0].state == _airstrike_battery_state_warmup)
        {
            s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
            s_airstrike_battery_definition * battery_definition = static_cast<s_airstrike_battery_definition *>(tag_block_get_element_with_size(&definition->batteries, 0, sizeof(s_airstrike_battery_definition)));
            if (battery_definition->launch_warmup > 0.0f)
            {
                percentage = (static_cast<float>(g_airstrike_system->batteries[0].timer) * game_tick_length()) / battery_definition->launch_warmup;
            }
        }
    }
    return percentage;
}

float airstrike_launch_fire_count_percentage(void)
{
    float percentage = 0.0f;
    if (g_airstrike_system->enabled)
    {
        s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
        s_airstrike_battery_definition * battery_definition = static_cast<s_airstrike_battery_definition *>(tag_block_get_element_with_size(&definition->batteries, 0, sizeof(s_airstrike_battery_definition)));
        if (battery_definition->shots_per_launch > 0)
        {
            percentage = static_cast<float>(g_airstrike_system->batteries[0].shots_fired / battery_definition->shots_per_launch);
        }
    }
    return percentage;
}

bool airstrike_weapons_exist(void)
{
    bool weapons_exist = false;
    if (g_airstrike_system->enabled)
    {
        s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
        s_airstrike_battery_definition * battery_definition = static_cast<s_airstrike_battery_definition *>(tag_block_get_element_with_size(&definition->batteries, 0, sizeof(s_airstrike_battery_definition)));
        long weapon_definition_index = battery_definition->request_weapon.index;
        if (weapon_definition_index != NONE)
        {
            output_message("searching for airstrike weapon '%s'", tag_name_strip_path(tag_get_name(weapon_definition_index)));
            c_object_iterator<weapon_datum> iterator;
            iterator.begin(_object_type_mask_weapon, 0);
            while (iterator.next())
            {
                if (iterator.get_datum()->definition_index == weapon_definition_index)
                {
                    weapons_exist = true;
                    break;
                }
            }
        }
        else
        {
            output_message("no airstrike weapon specified in tags");
        }
    }
    return weapons_exist;
}

real_point3d airstrike_get_target_position(void)
{
    real_point3d target_position = { 0.0f, 0.0f, 0.0f };
    for (long battery_index = 0; battery_index < s_airstrike_system::max_airstrike_batteries; battery_index++)
    {
        s_airstrike_battery & battery = g_airstrike_system->batteries[battery_index];
        if (battery.state != _airstrike_battery_state_idle && battery.state != _airstrike_battery_state_out_of_ammo)
        {
            if (battery.state == _airstrike_battery_state_warmup)
            {
                void * target_projectile = object_try_and_get_and_verify_type(battery.target_projectile_index, _object_mask_all);
                if (target_projectile != NULL)
                {
                    object_get_origin(battery.target_projectile_index, &target_position);
                }
            }
            else
            {
                target_position = battery.target_position;
            }
            break;
        }
    }
    return target_position;
}

bool airstrike_request_launch(long projectile_index, s_damage_owner const * damage_owner, real_point3d * target_position)
{
    bool launch_started = false;
    assert_tag_debug_untracked_jul_11_2011(588, damage_owner);
    if (g_airstrike_system->enabled)
    {
        s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
        long battery_index = airstrike_find_available_battery();
        if (battery_index != NONE)
        {
            s_airstrike_battery & battery = g_airstrike_system->batteries[battery_index];
            s_airstrike_battery_definition * battery_definition = static_cast<s_airstrike_battery_definition *>(tag_block_get_element_with_size(&definition->batteries, battery_index, sizeof(s_airstrike_battery_definition)));
            battery.timer = game_seconds_to_ticks_round(battery_definition->launch_warmup);
            battery.state = _airstrike_battery_state_warmup;
            battery.launch_start_time = game_time_get();
            battery.damage_owner = *damage_owner;
            battery.target_projectile_index = projectile_index;
            battery.target_position = *target_position;
            generate_event(
                _event_warning,
                "airstrike: fire requested - object(%s) player(%d) projectile(0x%x)",
                damage_owner->owner_object_index != NONE ? object_describe(damage_owner->owner_object_index) : "<none>",
                damage_owner->owner_player_index,
                projectile_index);
            if (debug_airstrike)
            {
                c_render_debug_duration_scoper duration_scoper(3.0f);
                render_debug_sphere(true, &battery.target_position, 0.2f, global_real_argb_red);
            }
            launch_started = true;
        }
        else
        {
            generate_event(_event_warning, "airstrike: fire requested - all airstrikes are currently in use");
        }
    }
    else
    {
        generate_event(_event_warning, "airstrike: fire requested - system offline");
    }
    return launch_started;
}

void aistrike_debug_render(void)
{
    if (debug_airstrike)
    {
        float scale = 1.25f;
        c_simple_font_screen_display display;
        if (display.open_session(scale))
        {
            unsigned long color = NONE;
            long col;
            long row;
            real_point2d screen_position;
            set_real_point2d(&screen_position, 550.0f, 300.0f);
            display.get_text_row_column_from_screen_pos(&screen_position, &col, &row);
            if (g_airstrike_system->enabled)
            {
                s_airstrike_system_definition * definition = static_cast<s_airstrike_system_definition *>(tag_get(AIRSTRIKE_DEFINITION_TAG, g_airstrike_system->definition_index));
                display.draw(col, row++, color, "airstrike online");
                row++;
                for (long battery_index = 0; battery_index < definition->batteries.count; battery_index++)
                {
                    s_airstrike_battery & battery = g_airstrike_system->batteries[battery_index];
                    display.draw(
                        col,
                        row++,
                        color,
                        "battery: %d state: %10s timer: %4d shots_fired: %2d launches left: %d",
                        battery_index,
                        battery.state.to_string().get_string(),
                        battery.timer,
                        battery.shots_fired,
                        battery.launches_remaining);
                }
            }
            else
            {
                display.draw(col, row++, color, "airstrike is offline");
            }
        }
    }
}

bool airstrike_battery_on_new_proc(void * element)
{
    s_airstrike_battery_definition * battery = static_cast<s_airstrike_battery_definition *>(element);
    battery->launch_radius = 3.0f;
    battery->launch_z_height = 10.0f;
    battery->launch_warmup = 3.0f;
    battery->launch_arrival = 2.0f;
    battery->launch_cooldown = 30.0f;
    battery->launch_duration = 1.0f;
    battery->shots_per_launch = 1;
    battery->initial_launches = 0;
    return true;
}

/* ---------- private code */
