/* ---------- headers */

#include "omaha\game\player_rumble.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\player_effects.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\main\main_game.h"
#include "omaha\main\main_time.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\simulation.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rumble.cpp"

/* ---------- constants */

#define REAL_ROUND_TO_UNSIGNED_SHORT(value) \
    static_cast<unsigned short>(static_cast<long>((value) + real_sgn(value) * 0.5f))

/* ---------- definitions */

/* ---------- prototypes */

static rumble_data rumble_calculate(player_rumble_datum const * datum);

/* ---------- globals */

bool g_rumble_enable_in_playback;

static s_tag_struct_legacy_vtable rumble_frequency_definition_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition rumble_frequency_definition_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim rumble_frequency_definition_struct_vtable_shim(
    &rumble_frequency_definition_struct_legacy_vtable,
    &rumble_frequency_definition_struct_manual_fixup);

static s_tag_struct_legacy_vtable rumble_definition_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition rumble_definition_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim rumble_definition_struct_vtable_shim(
    &rumble_definition_struct_legacy_vtable,
    &rumble_definition_struct_manual_fixup);

static s_tag_struct_legacy_vtable rumble_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition rumble_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim rumble_struct_definition_vtable_shim(
    &rumble_struct_definition_legacy_vtable,
    &rumble_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_rumble_vtable = {};
s_tag_group_stream_definition legacy_rumble_stream_definition = {};
s_tag_group_sync_definition legacy_rumble_xsync_declaration = {};

t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_rumble_globals_allocator> g_rumble_globals_allocator;

c_legacy_tag_group_vtable_shim legacy_rumble_vtable_shim(
    &legacy_rumble_vtable,
    &legacy_rumble_stream_definition,
    &legacy_rumble_xsync_declaration);

__declspec(thread) rumble_global_data * rumble_globals;

/* ---------- public code */

void __tls_set_g_rumble_globals_allocator(void * new_address)
{
    rumble_globals = static_cast<rumble_global_data *>(new_address);
}

void rumble_initialize(void)
{
    rumble_globals = static_cast<rumble_global_data *>(
        g_rumble_globals_allocator.reserve_memory("rumble", NULL, sizeof(rumble_global_data), 0));
}

void rumble_dispose(void)
{
}

void rumble_initialize_for_new_map(void)
{
    memset(rumble_globals, 0, sizeof(rumble_global_data));
    rumble_player_clear_all();
}

void rumble_dispose_from_old_map(void)
{
    rumble_clear_all_now();
}

void rumble_player_clear_scripted_effect(void)
{
    rumble_globals->scripted_rumble.scale = 0.0f;
    rumble_globals->scripted_rumble.left_frequency = 0.0f;
    rumble_globals->scripted_rumble.right_frequency = 0.0f;
}

void rumble_player_set_scripted_values(real left, real right)
{
    rumble_globals->scripted_rumble.left_frequency = left;
    rumble_globals->scripted_rumble.right_frequency = right;
}

void rumble_player_set_scripted_values_for_player(long player_index, real left, real right)
{
    c_player_output_user_iterator iterator;
    iterator.begin_player(player_index);
    while (iterator.next())
    {
        rumble_get(iterator.get_output_user_index())->left_frequency_continuous = left;
        rumble_get(iterator.get_output_user_index())->right_frequency_continuous = right;
    }
}

player_rumble_datum * rumble_get(e_output_user_index output_user_index)
{
    assert_tag_debug_untracked_jul_11_2011(75, rumble_globals);
    assert_tag_debug_untracked_jul_11_2011(76, VALID_INDEX(output_user_index, k_number_of_output_users));
    return &rumble_globals->player_rumble_data[output_user_index];
}

void rumble_player_set_scripted_scale(real scale)
{
    rumble_globals->scripted_rumble.scale = scale;
}

void rumble_update(real dt)
{
    bool rumble_updated[k_number_of_controllers];
    memset(rumble_updated, 0, sizeof(rumble_updated));

    if (main_time_halted() ||
        simulation_starting_up() ||
        (game_is_playback() && !g_rumble_enable_in_playback))
    {
    }
    else
    {
        for (e_output_user_index output_user_index = first_output_user();
            output_user_index != k_output_user_none;
            output_user_index = next_output_user(output_user_index))
        {
            player_rumble_datum * rumble_datum = rumble_get(output_user_index);
            long player_index = player_mapping_get_player_by_output_user(output_user_index);
            if (player_index != NONE)
            {
                e_controller_index controller_index = controller_index_from_output_user_index(output_user_index);
                if (controller_index != k_no_controller && user_interface_controller_get_rumble_enabled(controller_index))
                {
                    long impulse_index;
                    for (impulse_index = 0; impulse_index < k_maximum_rumble_impulses; impulse_index++)
                    {
                        rumble_datum->time_elapsed[impulse_index] += dt;
                        rumble_datum->impulses[impulse_index].area_control.update();
                    }

                    rumble_data rumble = rumble_calculate(rumble_datum);
                    input_set_gamepad_rumbler_state(
                        static_cast<short>(controller_index),
                        rumble.left_frequency,
                        rumble.right_frequency);

                    assert_tag_debug_untracked_jul_11_2011(213, VALID_CONTROLLER(controller_index));
                    rumble_updated[controller_index] = true;
                }
            }
        }
    }

    for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++)
    {
        if (!rumble_updated[controller_index])
        {
            input_set_gamepad_rumbler_state(static_cast<short>(controller_index), 0, 0);
        }
    }
}

void rumble_player_impulse(
    e_output_user_index output_user_index,
    long rumble_definition_index,
    real scale,
    s_area_control_datum const * area_control)
{
    if (rumble_definition_index != NONE)
    {
        player_rumble_datum * rumble_datum = rumble_get(output_user_index);
        long slot_index = rumble_find_available_impulse_index(output_user_index);
        rumble_datum->impulses[slot_index].rumble_definition_index = rumble_definition_index;
        rumble_datum->impulses[slot_index].scale = scale;
        rumble_datum->time_elapsed[slot_index] = 0.0f;
        if (area_control != NULL)
        {
            rumble_datum->impulses[slot_index].area_control = *area_control;
        }
        else
        {
            rumble_datum->impulses[slot_index].area_control.clear();
        }
        generate_event(
            _event_verbose,
            "rumble:impulse: (slot: [%d]) %s",
            slot_index,
            tag_name_strip_path(tag_get_name(rumble_definition_index)));
    }
}

long rumble_find_available_impulse_index(e_output_user_index output_user_index)
{
    player_rumble_datum * rumble_datum = rumble_get(output_user_index);
    long best_index = NONE;

    for (unsigned long impulse_index = 0; impulse_index < NUMBEROF(rumble_datum->impulses); impulse_index++)
    {
        if (rumble_datum->impulses[impulse_index].rumble_definition_index == NONE)
        {
            best_index = impulse_index;
        }
    }

    if (best_index == NONE)
    {
        best_index = 0;
        real largest_time_elapsed = rumble_datum->time_elapsed[0];
        for (unsigned long impulse_index = 1; impulse_index < NUMBEROF(rumble_datum->impulses); impulse_index++)
        {
            if (rumble_datum->time_elapsed[impulse_index] > largest_time_elapsed)
            {
                best_index = impulse_index;
                largest_time_elapsed = rumble_datum->time_elapsed[impulse_index];
            }
        }
    }

    return best_index;
}

void rumble_player_clear(e_output_user_index output_user_index)
{
    player_rumble_datum * rumble_datum = rumble_get(output_user_index);
    memset(rumble_datum, 0, sizeof(player_rumble_datum));

    for (long impulse_index = 0; impulse_index < k_maximum_rumble_impulses; impulse_index++)
    {
        rumble_datum->impulses[impulse_index].rumble_definition_index = NONE;
        rumble_datum->impulses[impulse_index].scale = 1.0f;
        rumble_datum->impulses[impulse_index].area_control.clear();
    }
}

void rumble_player_clear_all(void)
{
    for (e_output_user_index output_user_index = first_output_user();
        output_user_index != k_output_user_none;
        output_user_index = next_output_user(output_user_index))
    {
        rumble_player_clear(output_user_index);
    }
}

void rumble_clear_all_now(void)
{
    memset(rumble_globals, 0, sizeof(rumble_global_data));
    rumble_player_clear_all();
    input_clear_all_rumblers();
}

void rumble_player_continuous(e_output_user_index output_user_index, real low_frequency, real high_frequency)
{
    player_rumble_datum * rumble_datum = rumble_get(output_user_index);
    rumble_datum->left_frequency_continuous = low_frequency;
    rumble_datum->right_frequency_continuous = high_frequency;
}

void rumble_handle_deleted_object(long object_index)
{
    for (e_output_user_index output_user_index = first_output_user();
        output_user_index != k_output_user_none;
        output_user_index = next_output_user(output_user_index))
    {
        player_rumble_datum * rumble_datum = rumble_get(output_user_index);
        for (long impulse_index = 0; impulse_index < k_maximum_rumble_impulses; impulse_index++)
        {
            rumble_datum->impulses[impulse_index].area_control.handle_deleted_object(object_index);
        }
    }
}

/* ---------- private code */

static rumble_data rumble_calculate(player_rumble_datum const * datum)
{
    real magnitudes[k_rumble_frequency_count];
    rumble_data result;

    magnitudes[_rumble_frequency_low] = datum->left_frequency_continuous;
    magnitudes[_rumble_frequency_high] = datum->right_frequency_continuous;

    for (long impulse_index = 0; impulse_index < k_maximum_rumble_impulses; impulse_index++)
    {
        if (datum->impulses[impulse_index].rumble_definition_index != NONE)
        {
            rumble_definition const * definition = static_cast<rumble_definition const *>(
                tag_get(k_rumble_definition_group_tag, datum->impulses[impulse_index].rumble_definition_index));
            real time_elapsed = datum->time_elapsed[impulse_index];

            for (long frequency_index = 0; frequency_index < k_rumble_frequency_count; frequency_index++)
            {
                rumble_frequency_definition const * frequency = &definition->frequencies[frequency_index];
                if (frequency->duration > time_elapsed)
                {
                    real scale = datum->impulses[impulse_index].scale;
                    scale *= datum->impulses[impulse_index].area_control.m_scale;
                    magnitudes[frequency_index] += scale * frequency->function.evaluate_scalar(
                        PIN(time_elapsed / frequency->duration, 0.0f, 1.0f),
                        1.0f);
                }
            }
        }
    }

    if (rumble_globals->scripted_rumble.scale != 0.0f)
    {
        magnitudes[_rumble_frequency_low] += rumble_globals->scripted_rumble.left_frequency * rumble_globals->scripted_rumble.scale;
        magnitudes[_rumble_frequency_high] += rumble_globals->scripted_rumble.right_frequency * rumble_globals->scripted_rumble.scale;
    }

    result.left_frequency = REAL_ROUND_TO_UNSIGNED_SHORT(PIN(magnitudes[_rumble_frequency_low] * 65535.0f, 0.0f, 65535.0f));
    result.right_frequency = REAL_ROUND_TO_UNSIGNED_SHORT(PIN(magnitudes[_rumble_frequency_high] * 65535.0f, 0.0f, 65535.0f));
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
