#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\cheats.cpp"

/* ---------- headers */

#include <stdio.h>
#include <string.h>

#include "omaha\game\cheats.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\camera\director.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effects.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\hs\hs.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\model_customization.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\physics\havok.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_definitions.h"

/* ---------- constants */

enum
{
    k_maximum_cheat_string_length = 1024,
    k_maximum_droppable_tag_types = 32,
    k_maximum_cheat_weapon_references = 32,
    k_maximum_cheat_vehicle_references = 16
};

enum
{
    _cheat_gamepad_button_start = 6,
    _cheat_gamepad_button_back = 7,
    _cheat_gamepad_button_left_thumb = 8
};

enum
{
    BIPED_DEFINITION_TAG = 'bipd',
    CONTROL_DEFINITION_TAG = 'ctrl',
    CRATE_DEFINITION_TAG = 'bloc',
    CREATURE_DEFINITION_TAG = 'crea',
    EFFECT_SCENERY_DEFINITION_TAG = 'efsc',
    EQUIPMENT_DEFINITION_TAG = 'eqip',
    GIANT_DEFINITION_TAG = 'gint',
    MACHINE_DEFINITION_TAG = 'mach',
    PROJECTILE_DEFINITION_TAG = 'proj',
    SCENERY_DEFINITION_TAG = 'scen',
    SOUND_SCENERY_DEFINITION_TAG = 'ssce',
    TERMINAL_DEFINITION_TAG = 'term',
    WEAPON_DEFINITION_TAG = 'weap'
};

/* ---------- definitions */

typedef char cheat_string_definition[k_maximum_cheat_string_length];

/* ---------- prototypes */

static e_async_completion cheats_load_task(void * data);
static void cheat_objects(s_game_globals_tag_reference const * references, short name_count);
static long cheat_player_index(void);
static long cheat_get_tag_definition(unsigned long group_tag, char const * tag_path);
static bool cheat_drop_object(unsigned long drop_group_tag, char const * drop_tag_path, unsigned long base_group_tag, long object_definition_index, long variant_name, long shader_definition_index, real_point3d const * position, vector3d const * forward, s_model_customization_region_permutation const * permutations, long permutation_count);
static bool cheat_drop_effect(unsigned long drop_group_tag, char const * drop_tag_path, long effect_definition_index, real_point3d const * position, vector3d const * forward);
static long cheat_get_region_and_permutation_array_from_string(char const * permutation_string, s_model_customization_region_permutation * out_permutations, long maximum_permutation_count);

/* ---------- globals */

char const * const k_cheat_shader_scenery_path = "test\\shader_drop_object\\shader_drop_object";
cheat_globals cheat;

/* ---------- private variables */

static cheat_string_definition cheat_strings[k_abstract_gamepad_button_count];
static s_dropped_tags g_dropped_tags;

/* ---------- public code */

void cheats_initialize(void)
{
    memset(cheat_strings, 0, sizeof(cheat_strings));
    cheat.controller_enabled = true;
}

void cheats_dispose(void)
{
}

void cheats_initialize_for_new_map(void)
{
    cheats_load();
}

void cheats_dispose_from_old_map(void)
{
}

bool cheats_process_gamepad(e_input_user_index user_index, s_game_input_state const * input_state)
{
    bool inhibit_input = false;
    long const modifier_button_index = game_is_ui_shell() ? _cheat_gamepad_button_left_thumb : _cheat_gamepad_button_back;

    if (cheat.controller_enabled && user_index != k_input_user_none)
    {
        if (input_state->abstract_gamepad_buttons[modifier_button_index].down_frames() > 0)
        {
            inhibit_input = true;

            for (long button_index = 0; button_index < k_abstract_gamepad_button_count; button_index++)
            {
                if (button_index != modifier_button_index
                    && cheat_strings[button_index][0] != '\0'
                    && input_state->abstract_gamepad_buttons[button_index].down_frames() == 1)
                {
                    output_message(cheat_strings[button_index]);
                    hs_compile_and_evaluate(_event_message, "cheats", cheat_strings[button_index], true);
                }
            }
        }
    }

    return inhibit_input;
}

static e_async_completion cheats_load_task(void * data)
{
    FILE * cheat_file = fopen("d:\\cheats.txt", "r");
    if (cheat_file == NULL)
    {
        cheat_file = fopen("d:\\cheats_default.txt", "r");
    }

    if (cheat_file != NULL)
    {
        for (short button_index = 0; button_index < static_cast<short>(NUMBEROF(cheat_strings)); button_index++)
        {
            char filebuf[k_maximum_cheat_string_length];
            if (fgets(filebuf, NUMBEROF(filebuf), cheat_file) != NULL)
            {
                char * token = strpbrk(filebuf, "\r\n\t;");
                if (token != filebuf)
                {
                    if (button_index == _cheat_gamepad_button_back || button_index == _cheat_gamepad_button_start)
                    {
                        generate_event(_event_warning, "Cannot execute cheats attached to the back or start button");
                    }
                    else
                    {
                        *token = '\0';
                        csstrnzcpy(cheat_strings[button_index], filebuf, sizeof(cheat_strings[button_index]));
                    }
                }
            }
            else
            {
                break;
            }
        }

        fclose(cheat_file);
    }

    return _async_completion_retry;
}

void cheats_load(void)
{
    c_async_completion_flag completion_flag;
    int task_data = 0;
    s_async_task_id task = async_task_add(7, &task_data, 14, cheats_load_task, &completion_flag);

    if (async_task_id_is_valid(task))
    {
        async_yield_until_done_internal(&completion_flag, false, false);
    }
    else
    {
        generate_event(_event_error, "cheats: failed to kick off async task to load cheats.");
    }
}

void cheats_handle_deleted_object(long object_index)
{
    for (long index = 0; index < k_maximum_dropped_tags; index++)
    {
        if (g_dropped_tags.entries[index].object_index == object_index)
        {
            g_dropped_tags.entries[index].object_index = NONE;
            g_dropped_tags.entries[index].tag_index = NONE;
        }
    }
}

void cheat_all_weapons(void)
{
    long weapon_definition_index = NONE;
    short weapon_count = 0;
    s_game_globals_tag_reference weapon_references[k_maximum_cheat_weapon_references];
    tag_iterator iterator;

    tag_iterator_new(&iterator, WEAPON_DEFINITION_TAG);
    while ((weapon_definition_index = tag_iterator_next(&iterator)) != NONE
        && static_cast<unsigned long>(weapon_count) < NUMBEROF(weapon_references))
    {
        weapon_references[weapon_count++].reference.index = weapon_definition_index;
    }

    cheat_objects(weapon_references, weapon_count);
}

void cheat_all_powerups(void)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    cheat_objects(
        game_globals->cheat_powerups.count != 0
            ? static_cast<s_game_globals_tag_reference const *>(tag_block_get_element_with_size(&game_globals->cheat_powerups, 0, sizeof(s_game_globals_tag_reference)))
            : NULL,
        static_cast<short>(game_globals->cheat_powerups.count));
}

void cheat_all_vehicles(void)
{
    tag_iterator iterator;
    s_game_globals_tag_reference vehicle_references[k_maximum_cheat_vehicle_references];
    long vehicle_definition_index = NONE;
    short vehicle_count = 0;

    tag_iterator_new(&iterator, VEHICLE_DEFINITION_TAG);
    while ((vehicle_definition_index = tag_iterator_next(&iterator)) != NONE
        && static_cast<unsigned long>(vehicle_count) < NUMBEROF(vehicle_references))
    {
        vehicle_definition const * vehicle = static_cast<vehicle_definition const *>(tag_get(VEHICLE_DEFINITION_TAG, vehicle_definition_index));
        if (vehicle->powered_seats.count > 0)
        {
            char const * tag_name = tag_get_name(vehicle_definition_index);
            vehicle_references[vehicle_count++].reference.index = vehicle_definition_index;
        }
    }

    cheat_objects(vehicle_references, vehicle_count);
}

void cheat_teleport_to_camera(void)
{
    long object_index;
    real_point3d teleport_position;

    if (cheat_get_teleport_to_camera_information(&object_index, &teleport_position))
    {
        if (game_is_authoritative())
        {
            simulation_action_unit_debug_teleport(object_index, &teleport_position);
        }
        else
        {
            simulation_request_unit_debug_teleport(object_index, &teleport_position);
        }
    }
}

bool cheat_get_teleport_to_camera_information(long * out_object_index, real_point3d * out_position)
{
    bool success = false;
    e_output_user_index user_index = player_mapping_first_active_output_user();

    if (user_index != k_output_user_none)
    {
        s_observer_result const * result = observer_get_camera(user_index);
        assert_tag_debug_untracked_jul_11_2011(373, result);

        if (location_valid(result->location))
        {
            long unit_index = player_mapping_get_unit_by_output_user(user_index);
            *out_object_index = object_get_ultimate_parent(unit_index);
            *out_position = result->position;
            success = true;
        }
        else
        {
            output_error("Camera is outside BSP... cannot initiate teleportation...");
        }
    }

    return success;
}

void cheat_active_camouflage(bool enable)
{
    cheat_active_camouflage_by_player(
        player_mapping_get_player_by_input_user(player_mapping_first_active_input_user()),
        enable);
}

void cheat_active_camouflage_by_player(long player_index, bool enable)
{
    e_input_user_index user_index = player_mapping_get_input_user(player_index);
    if (VALID_INDEX(user_index, k_number_of_input_users))
    {
        cheat.active_camouflage[user_index] = enable;
    }
}

void cheat_drop_tag_name(char const * tag_name)
{
    cheat_drop_tag_name_with_variant_and_permutations(tag_name, NULL, NULL, 0);
}

void cheat_get_droppable_tag_types(unsigned long * const out_group_tags, long * out_count)
{
    unsigned long const tag_group_list[] =
    {
        VEHICLE_DEFINITION_TAG,
        BIPED_DEFINITION_TAG,
        CREATURE_DEFINITION_TAG,
        WEAPON_DEFINITION_TAG,
        CRATE_DEFINITION_TAG,
        EQUIPMENT_DEFINITION_TAG,
        MACHINE_DEFINITION_TAG,
        CONTROL_DEFINITION_TAG,
        PROJECTILE_DEFINITION_TAG,
        TERMINAL_DEFINITION_TAG,
        SOUND_SCENERY_DEFINITION_TAG,
        SCENERY_DEFINITION_TAG,
        EFFECT_SCENERY_DEFINITION_TAG,
        EFFECT_DEFINITION_TAG,
    };

    *out_count = NUMBEROF(tag_group_list);
    for (long index = 0; index < *out_count; index++)
    {
        out_group_tags[index] = tag_group_list[index];
    }
}

void cheat_drop_tag_name_with_variant_and_permutations(
    char const * tag_name,
    char const * variant_name,
    s_model_customization_region_permutation const * permutations,
    long permutation_count)
{
    char tagnamebuf[256];
    char * separator;
    char const * tag_group;
    unsigned long group_tag = static_cast<unsigned long>(NONE);
    bool success = false;

    csstrnzcpy(tagnamebuf, tag_name, sizeof(tagnamebuf));
    separator = strrchr(tagnamebuf, '.');
    if (separator != NULL)
    {
        *separator = '\0';
        tag_group = separator + 1;
        group_tag = group_name_to_group_tag(tag_group);
        if (group_tag != NONE)
        {
            cheat_drop_tag(group_tag, tagnamebuf, variant_name, permutations, permutation_count);
        }
        else if (strlen(tag_group) > 0)
        {
            generate_event(_event_warning, "cheats: unknown tag group '%s'", tag_group);
        }
    }

    if (group_tag == NONE)
    {
        long tag_group_count = 0;
        unsigned long tag_group_list[k_maximum_droppable_tag_types];
        cheat_get_droppable_tag_types(tag_group_list, &tag_group_count);

        for (long tag_group_index = 0; tag_group_index < tag_group_count; tag_group_index++)
        {
            if (cheat_drop_tag(tag_group_list[tag_group_index], tagnamebuf, variant_name, permutations, permutation_count) != NONE)
            {
                success = true;
                break;
            }
        }

        if (!success)
        {
            generate_event(_event_warning, "cheats: could not find any tags named '%s' to drop", tagnamebuf);
        }
    }
}

void cheat_drop_tag_name_with_variant_hs(char const * tag_name, char const * variant_name)
{
    cheat_drop_tag_name_with_variant_and_permutations(tag_name, variant_name, NULL, 0);
}

void cheat_drop_tag_name_with_permutation_hs(char const * tag_name, char const * permutation_string)
{
    long permutation_count;
    s_model_customization_region_permutation region_permutations[k_maximum_model_customization_region_permutations];

    memset(region_permutations, NONE, sizeof(region_permutations));
    permutation_count = cheat_get_region_and_permutation_array_from_string(permutation_string, region_permutations, NUMBEROF(region_permutations));
    cheat_drop_tag_name_with_variant_and_permutations(tag_name, NULL, region_permutations, permutation_count);
}

void cheat_drop_tag_safe(
    long tag_index,
    long variant_name,
    s_model_customization_region_permutation const * permutations,
    long permutation_count)
{
    if (hs_get_executing_determinized_script())
    {
        cheat_drop_tag_in_main_event_loop(tag_index, variant_name, permutations, permutation_count, true);
    }
    else
    {
        main_cheat_drop_tag(tag_index, variant_name, permutations, permutation_count);
    }
}

void cheat_drop_tag_safe_hs(long tag_index)
{
    cheat_drop_tag_safe(tag_index, NONE, NULL, 0);
}

void cheat_drop_tag_in_main_event_loop(
    long tag_index,
    long variant_name,
    s_model_customization_region_permutation const * permutations,
    long permutation_count,
    bool deterministic)
{
    if (tag_index != NONE)
    {
        e_output_user_index user_index = player_mapping_first_active_output_user();
        if (VALID_INDEX(user_index, k_number_of_output_users))
        {
            bool found_position = false;
            real_point3d position = *global_origin3d;
            vector3d forward = *global_forward3d;
            unsigned long base_group_tag;
            unsigned long group_tag;

            if (!deterministic)
            {
                s_observer_result const * camera = observer_try_and_get_camera(user_index);
                if (camera != NULL)
                {
                    position = camera->position;
                    forward = camera->forward;
                    found_position = true;
                }
            }
            else
            {
                c_data_iterator<player_datum> player_iterator;
                player_iterator.begin(player_data);
                while (player_iterator.next())
                {
                    player_datum * player = player_iterator.get_datum();
                    if (player->unit_index != NONE)
                    {
                        director_game_camera_deterministic(player->unit_index, &position, &forward);
                        found_position = true;
                        break;
                    }
                }
            }

            group_tag = tag_get_group_tag(tag_index);
            switch (group_tag)
            {
            case MACHINE_DEFINITION_TAG:
            case CONTROL_DEFINITION_TAG:
            case BIPED_DEFINITION_TAG:
            case CRATE_DEFINITION_TAG:
            case CREATURE_DEFINITION_TAG:
            case EFFECT_SCENERY_DEFINITION_TAG:
            case EQUIPMENT_DEFINITION_TAG:
            case GIANT_DEFINITION_TAG:
            case TERMINAL_DEFINITION_TAG:
            case PROJECTILE_DEFINITION_TAG:
            case SCENERY_DEFINITION_TAG:
            case SOUND_SCENERY_DEFINITION_TAG:
            case VEHICLE_DEFINITION_TAG:
            case WEAPON_DEFINITION_TAG:
                base_group_tag = OBJECT_DEFINITION_TAG;
                break;
            default:
                base_group_tag = group_tag;
                break;
            }

            random_seed_allow_use();
            havok_can_modify_state_allow();

            if (found_position)
            {
                switch (base_group_tag)
                {
                case OBJECT_DEFINITION_TAG:
                    cheat_drop_object(group_tag, tag_get_name(tag_index), base_group_tag, tag_index, variant_name, NONE, &position, &forward, permutations, permutation_count);
                    break;
                case EFFECT_DEFINITION_TAG:
                    cheat_drop_effect(group_tag, tag_get_name(tag_index), tag_index, &position, &forward);
                    break;
                default:
                    generate_event(_event_warning, "cheats: don't know how to place tags of type '%s'", tag_group_get_name(group_tag));
                    break;
                }
            }

            havok_can_modify_state_disallow();
            random_seed_disallow_use();
        }
    }
}

void cheat_update_dropped_tag_permutation_in_main_event_loop(
    long object_index,
    s_model_customization_region_permutation const * permutations,
    long permutation_count)
{
    if (object_index != NONE)
    {
        if (object_try_and_get_and_verify_type(object_index, NONE))
        {
            for (long index = 0; index < permutation_count; index++)
            {
                object_set_region_permutation_direct(
                    object_index,
                    permutations[index].region_name,
                    permutations[index].permutation_name,
                    true);
            }

            generate_event(_event_message, "cheats: updated %i permutation on object with index %i", permutation_count, object_index);
        }
        else
        {
            generate_event(_event_error, "cheats: tried to update permutation on an object with index %i which doesn't exist", object_index);
        }
    }
}

long cheat_drop_tag(
    unsigned long group_tag,
    char const * tag_path,
    char const * variant_name,
    s_model_customization_region_permutation const * permutations,
    long permutation_count)
{
    long tag_index = NONE;
    long variant = NONE;
    char const * group_name;

    group_name = tag_group_get_name(group_tag);
    tag_index = cheat_get_tag_definition(group_tag, tag_path);
    if (variant_name != NULL)
    {
        variant = string_id_retrieve(variant_name);
    }

    if (tag_index != NONE)
    {
        cheat_drop_tag_safe(tag_index, variant, permutations, permutation_count);
    }
    else
    {
        generate_event(_event_warning, "cheats: couldn't load tag '%s.%s' to place", tag_path, group_name);
    }

    return tag_index;
}

void cheat_update_dropped_tag_permutation_hs(char const * tag_name, char const * permutation_string)
{
    s_model_customization_region_permutation replacement_permutations[k_maximum_model_customization_region_permutations];
    long permutation_count;
    char const * dot_pos;
    long object_index;
    long tag_index;
    unsigned long group_tag;

    memset(replacement_permutations, NONE, sizeof(replacement_permutations));
    permutation_count = cheat_get_region_and_permutation_array_from_string(permutation_string, replacement_permutations, NUMBEROF(replacement_permutations));

    group_tag = static_cast<unsigned long>(NONE);
    tag_index = NONE;
    object_index = NONE;
    dot_pos = strrchr(tag_name, '.');

    c_static_string<256> tag_buffer;
    c_static_string<256> base_name;
    tag_buffer.set(tag_name);

    if (dot_pos != NULL)
    {
        char const * tag_extension = dot_pos + 1;
        group_tag = group_name_to_group_tag(tag_extension);
        if (group_tag != NONE)
        {
            tag_buffer.substring(0, static_cast<long>(dot_pos - tag_name), &base_name);
            tag_index = cheat_get_tag_definition(group_tag, base_name.get_string());
        }
        else if (strlen(tag_extension) > 0)
        {
            generate_event(_event_warning, "cheats: unknown tag group '%s'", tag_extension);
        }
    }

    if (tag_index != NONE)
    {
        for (long index = 0; index < k_maximum_dropped_tags; index++)
        {
            if (g_dropped_tags.entries[index].tag_index == tag_index)
            {
                object_index = g_dropped_tags.entries[index].object_index;
                break;
            }
        }
    }

    if (object_index != NONE)
    {
        main_cheat_update_dropped_tag_permutation(object_index, replacement_permutations, permutation_count);
    }
    else
    {
        main_cheat_drop_tag(tag_index, NONE, replacement_permutations, permutation_count);
        generate_event(_event_error, "cheats: could not find previously dropped tag named '%s'", tag_name);
    }
}

void game_arcani_unlock_stylus(long unused_value)
{
}

bool game_arcani_get_unlockability(void)
{
    return false;
}

/* ---------- private code */

static void cheat_objects(s_game_globals_tag_reference const * references, short name_count)
{
    float placed_radius;
    short name_index;
    long player_index;
    float const placed_height = 0.8f;

    placed_radius = 0.0f;
    player_index = cheat_player_index();

    for (name_index = 0; name_index < name_count; name_index++)
    {
        long definition_index = references[name_index].reference.index;
        if (definition_index != NONE)
        {
            s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, definition_index));
            placed_radius = MAX(placed_radius, object_definition->bounding_radius + 1.5f);
        }
    }

    if (player_index != NONE)
    {
        player_datum const * player = player_get(player_index);
        vector3d up;
        vector3d forward;
        real_point3d origin;

        object_get_origin(player->unit_index, &origin);
        object_get_orientation(player->unit_index, &forward, &up);

        for (name_index = 0; name_index < name_count; name_index++)
        {
            long definition_index = references[name_index].reference.index;
            if (definition_index != NONE)
            {
                s_object_placement_data data;
                float angle = arctangent(forward.i, forward.j) + (static_cast<float>(name_index) * k_full_circle / static_cast<float>(name_count));

                object_placement_data_new(&data, definition_index, NONE, NULL);
                data.position.x = origin.x + (placed_radius * cosine(angle));
                data.position.y = origin.y + (placed_radius * sine(angle));
                data.position.z = origin.z + placed_height;
                data.forward = forward;
                data.up = up;

                long object_index = object_new(&data);
            }
        }
    }
}

static long cheat_player_index(void)
{
    c_data_iterator<player_datum> player_iterator;
    long result_index = NONE;

    player_iterator.begin(player_data);
    while (player_iterator.next())
    {
        player_datum * player = player_iterator.get_datum();
        if (player->unit_index != NONE)
        {
            result_index = player_iterator.get_index();
            break;
        }
    }

    return result_index;
}

static long cheat_get_tag_definition(unsigned long group_tag, char const * tag_path)
{
    long tag_index;

    if (scenario_try_and_get_game_globals() != NULL)
    {
        tag_index = scenario_tag_load(group_tag, tag_path);
    }
    else
    {
        generate_event(_event_warning, "cheats: can't drop objects when globals aren't available (do you have a drop command in your init.txt?)");
        tag_index = NONE;
    }

    return tag_index;
}

static bool cheat_drop_object(
    unsigned long drop_group_tag,
    char const * drop_tag_path,
    unsigned long base_group_tag,
    long object_definition_index,
    long variant_name,
    long shader_definition_index,
    real_point3d const * position,
    vector3d const * forward,
    s_model_customization_region_permutation const * permutations,
    long permutation_count)
{
    bool success = false;
    char const * group_name = "unknown";
    s_tag_group const * group;

    group = tag_group_get(drop_group_tag);
    if (group != NULL)
    {
        group_name = group->name;
    }

    if (game_is_predicted())
    {
        // only the authority creates objects
    }
    else
    {
        if (object_definition_index != NONE)
        {
            s_object_definition const * object_definition;
            s_object_placement_data placement_data;
            long object_index;

            object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object_definition_index));
            object_placement_data_new(&placement_data, object_definition_index, NONE, NULL);
            point_from_line3d(position, forward, 1.0f + object_definition->bounding_radius, &placement_data.position);

            if (variant_name != k_string_id_invalid)
            {
                placement_data.variant_name = variant_name;
            }

            if (permutations != NULL)
            {
                for (long index = 0; index < permutation_count; index++)
                {
                    placement_data.region_permutations[index].region_name = permutations[index].region_name;
                    placement_data.region_permutations[index].permutation_name = permutations[index].permutation_name;
                    placement_data.region_permutation_count++;
                }
            }

            object_index = object_new(&placement_data);
            if (object_index != NONE)
            {
                object_force_inside_bsp(object_index, position, NONE);
                if (shader_definition_index != NONE)
                {
                    object_override_set_shader(object_index, shader_definition_index);
                }

                if (object_definition->object_type == _object_type_biped)
                {
                    biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_biped));
                    if (biped->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary] == NONE)
                    {
                        long weapon_definition_index = NONE;
                        tag_iterator iterator;

                        tag_iterator_new(&iterator, WEAPON_DEFINITION_TAG);
                        while ((weapon_definition_index = tag_iterator_next(&iterator)) != NONE)
                        {
                            s_object_placement_data weapon_placement_data;
                            object_placement_data_new(&weapon_placement_data, weapon_definition_index, NONE, NULL);

                            long weapon_index = object_new(&weapon_placement_data);
                            if (weapon_index != NONE)
                            {
                                if (unit_add_weapon_to_inventory(object_index, weapon_index, _unit_add_weapon_silently))
                                {
                                    break;
                                }
                                else
                                {
                                    object_delete(weapon_index);
                                }
                            }
                        }
                    }
                }

                long tag_index = cheat_get_tag_definition(drop_group_tag, drop_tag_path);
                g_dropped_tags.entries[g_dropped_tags.next_entry_index].object_index = object_index;
                g_dropped_tags.entries[g_dropped_tags.next_entry_index].tag_index = tag_index;
                g_dropped_tags.next_entry_index++;
                g_dropped_tags.next_entry_index %= k_maximum_dropped_tags;

                output_message("placed '%s.%s'", drop_tag_path, group_name);
                success = true;
            }
            else
            {
                generate_event(_event_warning, "cheats: couldn't place '%s.%s'", drop_tag_path, group_name);
            }
        }
        else if (base_group_tag == OBJECT_DEFINITION_TAG)
        {
            generate_event(_event_warning, "cheats: couldn't load object '%s.%s' to drop it", drop_tag_path, group_name);
        }
    }

    return success;
}

static bool cheat_drop_effect(
    unsigned long drop_group_tag,
    char const * drop_tag_path,
    long effect_definition_index,
    real_point3d const * position,
    vector3d const * forward)
{
    bool success;

    vassert_tag_debug_untracked_jul_11_2011(1039, valid_real_normal3d(forward), c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "forward", forward->i, forward->j, forward->k));

    success = false;
    if (effect_definition_index != NONE)
    {
        s_collision_test_flags collision_flags = _collision_test_structure_geometry_flags;
        collision_result collision;
        vector3d displacement;

        scale_vector3d(forward, 1000.0f, &displacement);
        if (collision_test_vector(collision_flags, position, &displacement, NONE, NONE, &collision))
        {
            real_point3d point = collision.point;
            point.x -= forward->i * 0.25f;
            point.y -= forward->j * 0.25f;
            point.z -= forward->k * 0.25f;

            effect_new_from_point_vector(
                effect_definition_index,
                &point,
                forward,
                &collision.plane.n,
                _match_all_markers_yes,
                _effect_deterministic,
                NULL,
                NULL);
            success = true;
        }
        else
        {
            generate_event(_event_warning, "cheats: couldn't find location to drop effect '%s.effect'", drop_tag_path);
        }
    }
    else
    {
        generate_event(_event_warning, "cheats: couldn't load effect '%s.effect' to drop it", drop_tag_path);
    }

    return success;
}

static long cheat_get_region_and_permutation_array_from_string(
    char const * permutation_string,
    s_model_customization_region_permutation * out_permutations,
    long maximum_permutation_count)
{
    c_static_string<1022> permutation_text;
    permutation_text.set(permutation_string);
    long size = permutation_text.length();
    c_static_string<1022> substring;
    long count = 0;
    long current_index = 0;
    long end_index = 0;
    long region_id;
    long permutation_id;

    while (end_index < size && count < maximum_permutation_count)
    {
        end_index = permutation_text.next_index_of("=", current_index);
        if (end_index == c_static_string<1022>::k_index_not_found)
        {
            generate_event(_event_error, "error dropping permutation: string '%s' is in an unexpected format!", permutation_string);
            break;
        }

        permutation_text.substring(current_index, end_index - current_index, &substring);
        region_id = string_id_retrieve(substring.get_string());
        current_index = end_index + 1;
        region_id = (region_id == k_string_id_invalid) ? string_id_new(substring.get_string()) : region_id;

        end_index = permutation_text.next_index_of(",", current_index);
        end_index = (end_index == c_static_string<1022>::k_index_not_found) ? size : end_index;

        permutation_text.substring(current_index, end_index - current_index, &substring);
        permutation_id = string_id_retrieve(substring.get_string());
        current_index = end_index + 1;
        permutation_id = (permutation_id == k_string_id_invalid) ? string_id_new(substring.get_string()) : permutation_id;

        if (region_id != k_string_id_invalid && permutation_id != k_string_id_invalid)
        {
            out_permutations[count].region_name = region_id;
            out_permutations[count].permutation_name = permutation_id;
            count++;
        }
    }

    return count;
}
