#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\devices\\device_terminals.cpp"

/* ---------- headers */

#include "omaha\devices\device_terminals.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\units\units.h"
#include "omaha\game\players.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\components\story_components.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_story.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void device_terminal_place(long terminal_index, s_scenario_terminal * scenario_terminal)
{
}

bool device_terminal_new(long terminal_index, s_object_placement_data * placement_data, bool * out_of_memory)
{
    return true;
}

void device_terminal_delete(long terminal_index)
{
}

bool device_terminal_update(long terminal_index)
{
    return true;
}

long device_terminal_get_action_string(long terminal_index)
{
    object_datum const * terminal = static_cast<object_datum const *>(object_get_and_verify_type(terminal_index, FLAG(_object_type_terminal)));
    terminal_definition const * definition = static_cast<terminal_definition const *>(tag_get(TERMINAL_DEFINITION_TAG, terminal->object.definition_index));
    return definition->terminal.action_string;
}

bool device_terminal_allow_interaction(long terminal_index, real_point3d const * point)
{
    return true;
}

void device_terminal_touched(long terminal_index, long unit_index)
{
    object_wake(terminal_index);
    if (device_terminal_allow_interaction(terminal_index, 0))
    {
        start_terminal(terminal_index, unit_index);
    }
}

bool device_terminal_compute_function_value(long terminal_index, long function, long function_owner_definition_index, float * value, bool * active, bool * deterministic)
{
    float magnitude = 0.0f;
    bool exists = false;

    assert_tag_debug_untracked_jul_11_2011(112, value);
    assert_tag_debug_untracked_jul_11_2011(113, active);

    if (exists)
    {
        magnitude = PIN(magnitude, 0.0f, 1.0f);
        *value = magnitude;
        *active = magnitude > 0.0f;
    }

    return exists;
}

void start_terminal(long terminal_index, long unit_index)
{
    object_datum const * terminal = static_cast<object_datum const *>(object_get_and_verify_type(terminal_index, FLAG(_object_type_terminal)));
    terminal_definition const * definition = static_cast<terminal_definition const *>(tag_get(TERMINAL_DEFINITION_TAG, terminal->object.definition_index));

    if (definition->terminal.activation_sound.index != NONE)
    {
        scripted_sound_new(definition->terminal.activation_sound.index, terminal_index, 1.0f);
    }

    if (unit_index != NONE)
    {
        long player_index = unit_get_current_or_last_weak_player_index(unit_index);
        if (player_index != NONE && datum_try_and_get(player_data, player_index))
        {
            long player_datum_index = player_index;
            e_controller_index controller_index = player_mapping_get_input_controller(player_datum_index);
            if (controller_index >= 0 && controller_index < k_number_of_controllers)
            {
                e_window_index window_index = user_interface_get_window_for_controller(controller_index);
                c_cui_screen_parameters screen_parameters(window_index, controller_index);
                c_cui_story_parameters story_parameters(terminal->object.definition_index);
                c_cui_story_reference story_reference;
                screen_parameters.m_unknown_14 = 0;
                if (!story_reference.create(cui_screen_manager_get(), &screen_parameters, story_parameters))
                {
                    generate_event(_event_error, "device_terminals: failed to create cui story reference (unit: %d, controller %d)", unit_index, controller_index);
                }
            }
            else
            {
                generate_event(_event_error, "device_terminals: player %d has invalid controller", player_datum_index);
            }
        }
        else
        {
            generate_event(_event_error, "device_terminals: unit %d has invalid player index", unit_index);
        }
    }
    else
    {
        generate_event(_event_error, "device_terminals: invalid unit index; can't start terminal");
    }
}

/* ---------- private code */
