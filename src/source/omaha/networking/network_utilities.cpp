/* ---------- headers */

#include <stdlib.h>
#include <string.h>

#include "omaha\networking\network_utilities.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "baselib\system_identity.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\game\player_appearance.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\game\survival_mode.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\math\color_math.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\tools\network_debug_dump.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_event_handler.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\text_group.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_network_sample_averaging_maximum_samples_to_average = 128,
    k_bandwidth_usage_type_simulation_event_first = 3,
    k_bandwidth_usage_type_simulation_event_last = 54,
    k_bandwidth_usage_type_simulation_entity_creation_first = 55,
    k_bandwidth_usage_type_simulation_entity_creation_last = 70,
    k_bandwidth_usage_type_simulation_entity_update_first = 71,
    k_bandwidth_usage_type_simulation_entity_update_last = 86,
};

/* ---------- definitions */

/* ---------- prototypes */

static int bandwidth_qsort_compare(void const * p1, void const * p2);

/* ---------- globals */

char const * k_network_executable_type_strings[k_network_executable_type_count] =
{
    "tags",
    "symbols",
    "debug",
    "profile",
    "play",
    "release"
};

bool g_bandwidth_profiler_initialized;
s_bandwidth_profiler_globals g_bandwidth_profiler_globals;

/* ---------- public code */

long const get_network_compatible_version(void)
{
    return version_get_build_number();
}

bool network_is_random_player_name(wchar_t const * name)
{
    bool success = false;
    s_game_globals const * globals = scenario_get_game_globals();
    if (globals != NULL && globals->multiplayer_globals.index != NONE)
    {
        s_multiplayer_globals_definition const * multiplayer_globals = static_cast<s_multiplayer_globals_definition const *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, globals->multiplayer_globals.index));
        if (multiplayer_globals->universal.count > 0)
        {
            s_multiplayer_universal_globals_definition const * multiplayer_universal = static_cast<s_multiplayer_universal_globals_definition const *>(tag_block_get_element_with_size(&multiplayer_globals->universal, 0, sizeof(s_multiplayer_universal_globals_definition)));
            if (multiplayer_universal->random_player_names.index != NONE)
            {
                long const k_name_count = 83;
                wchar_t name_buffer[16];
                for (long name_index = 0; name_index < k_name_count; name_index++)
                {
                    c_static_wchar_string<256> random_name;
                    string_list_get_absolute_normal_string(multiplayer_universal->random_player_names.index, name_index, &random_name);
                    ustrnzcpy(name_buffer, random_name, 16);
                    for (wchar_t * check = name_buffer; *check != 0; check++)
                    {
                        if (*check == '#')
                        {
                            *check = 'x';
                        }
                    }

                    if (ustrcmp(name_buffer, name) == 0)
                    {
                        success = true;
                    }
                }
            }
        }
    }

    return success;
}

bool network_get_random_player_name(wchar_t * name, long name_length)
{
    bool success = false;
    s_game_globals const * globals = scenario_get_game_globals();
    if (globals != NULL && globals->multiplayer_globals.index != NONE)
    {
        s_multiplayer_globals_definition const * multiplayer_globals = static_cast<s_multiplayer_globals_definition const *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, globals->multiplayer_globals.index));
        if (multiplayer_globals->universal.count > 0)
        {
            s_multiplayer_universal_globals_definition const * multiplayer_universal = static_cast<s_multiplayer_universal_globals_definition const *>(tag_block_get_element_with_size(&multiplayer_globals->universal, 0, sizeof(s_multiplayer_universal_globals_definition)));
            if (multiplayer_universal->random_player_names.index != NONE)
            {
                long const k_name_count = 83;
                long name_index = _random_range(get_local_random_seed_address(), NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 178, 0, k_name_count);
                c_static_wchar_string<256> random_name;
                string_list_get_absolute_normal_string(multiplayer_universal->random_player_names.index, name_index, &random_name);
                ustrnzcpy(name, random_name, name_length);
                for (wchar_t * check = name; *check != 0; check++)
                {
                    if (*check == '#')
                    {
                        *check = 'x';
                    }
                }

                success = true;
            }
        }
    }

    return success;
}

short _random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, short min, short max)
{
    random_seed_debug(seed, "random_range", purpose, file, line);
    return static_cast<short>(min + ((((max - min) * ((*seed = (*seed) * 0x0019660D + 0x3C6EF35F) >> 16))) >> 16));
}

bool network_get_unique_player_name(wchar_t * name, long name_length, long existing_name_count, wchar_t const ** existing_names)
{
    long const k_find_name_attempts = 100;
    long attempts = 0;
    bool unique = false;

    assert_decomp(name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 218);
    assert_decomp(name_length>0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 219);
    assert_decomp(existing_name_count>=0 && existing_name_count<=k_maximum_players, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 220);
    assert_decomp(existing_names, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 221);

    memset(name, 0, sizeof(wchar_t) * name_length);

    do
    {
        bool random_name_available = network_get_random_player_name(name, name_length);
        if (!random_name_available)
        {
            generate_event(_event_error, "networking:utility: network_get_unique_player_name couldn't generate a random player name");
            break;
        }

        unique = true;
        for (long player_index = 0; player_index < existing_name_count; player_index++)
        {
            if (existing_names[player_index] != NULL && ustrcmp(existing_names[player_index], name) == 0)
            {
                unique = false;
                break;
            }
        }

        if (unique)
        {
            break;
        }

        attempts++;
        if (attempts >= k_find_name_attempts)
        {
            generate_event(_event_error, "networking:utility: network_get_unique_player_name couldn't find a unique random player name after 100 attempts");
            break;
        }
    } while (true);

    return unique;
}

long network_get_unique_player_color(long desired_color, long existing_color_count, long const * existing_colors)
{
    long const k_find_color_attempts = 100;
    long const k_find_good_color_attempts = 10;
    long player_color = NONE;
    long attempts = 0;
    bool unique;

    assert_decomp(existing_color_count>=0 && existing_color_count<=k_maximum_players, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 274);
    assert_decomp(existing_colors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 275);

    do
    {
        if (attempts == 0 && desired_color >= 0 && desired_color < player_profile_number_of_available_primary_colors())
        {
            player_color = desired_color;
        }
        else if (attempts <= k_find_good_color_attempts)
        {
            player_color = player_profile_get_random_good_color();
        }
        else
        {
            player_color = player_profile_get_random_color();
        }

        unique = true;
        for (long player_index = 0; player_index < existing_color_count; player_index++)
        {
            if (existing_colors[player_index] == player_color)
            {
                unique = false;
                break;
            }
        }

        attempts++;
    } while (!unique && attempts < k_find_color_attempts);

    if (!unique)
    {
        generate_event(_event_error, "networking:utility: network_get_unique_player_color couldn't find a unique random player color after 100 attempts");
    }

    return unique;
}

rgb_color network_get_team_color(e_multiplayer_team team_index)
{
    s_game_globals const * globals = scenario_get_game_globals();
    rgb_color team_color = *global_real_rgb_pink;
    if (game_is_survival())
    {
        s_survival_mode_globals_definition const * survival_globals = static_cast<s_survival_mode_globals_definition const *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, globals->survival_mode_globals.index));
        if (team_index >= 0 && team_index < survival_globals->team_colors.count)
        {
            team_color = *static_cast<rgb_color const *>(tag_block_get_element_with_size(&survival_globals->team_colors, team_index, sizeof(rgb_color)));
        }
    }
    else if (game_engine_multiplayer_globals_are_available(true))
    {
        s_multiplayer_globals_definition const * multiplayer_globals = static_cast<s_multiplayer_globals_definition const *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, globals->multiplayer_globals.index));
        s_multiplayer_universal_globals_definition const * universal_data = static_cast<s_multiplayer_universal_globals_definition const *>(tag_block_get_element_with_size(&multiplayer_globals->universal, 0, sizeof(s_multiplayer_universal_globals_definition)));
        if (team_index >= 0 && team_index < universal_data->team_colors.count)
        {
            team_color = *static_cast<rgb_color const *>(tag_block_get_element_with_size(&universal_data->team_colors, team_index, sizeof(rgb_color)));
        }
    }

    return team_color;
}

void network_get_player_colors(e_player_model_choice player_model_choice, c_enum_no_init<e_player_color_index, char, -1, 32, s_default_enum_string_resolver> const * const color_indices, rgb_color * const colors)
{
    colors[0] = player_profile_get_rgb_color(color_indices[0]);
    colors[1] = player_profile_get_rgb_color(color_indices[1]);
    if (player_model_choice == _player_model_choice_spartan)
    {
        colors[2] = player_visor_get_rgb_color_tertiary(color_indices[2]);
        colors[3] = player_visor_get_rgb_color_quaternary(color_indices[2]);
    }
    else
    {
        elite_specular_get_rgb_color_tertiary(&colors[2], &colors[3]);
    }
}

void network_set_machine_name_ascii(char const * name)
{
    wchar_t machine_name[16];

    assert_decomp(name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 378);
    ascii_string_to_wchar_string(name, machine_name, 16, NULL);
}

void network_set_machine_name(wchar_t const * name)
{
    (void)name;
    generate_event(_event_error, "networking:utility: network_set_machine_name not supported on pc");
}

bool network_get_machine_name(wchar_t * name, long maximum_name_length)
{
    bool success = false;
    char system_identifier[256];
    system_get_system_identifier(system_identifier, 256);
    ascii_string_to_wchar_string(system_identifier, name, maximum_name_length, NULL);
    success = true;
    return success;
}

void network_remote_reporting_initialize(void)
{
    char system_identifier_string[160];
    system_get_system_identifier(system_identifier_string, 160);
    netdebug_initialize(
        version_get_target_application(),
        version_get_build_string(),
        version_get_target_configuration(),
        version_get_target_variant(),
        system_identifier_string,
        system_get_system_identifier);
}

void network_remote_reporting_dispose(void)
{
    netdebug_dispose();
}

void network_get_build_identifiers(long * executable_type, long * executable_version, long * compatible_version)
{
    assert_decomp(executable_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 452);
    assert_decomp(executable_version, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 453);
    assert_decomp(compatible_version, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 454);

    if (network_globals.ignore_version_checking)
    {
        *executable_type = _network_executable_type_debug;
        *executable_version = NONE;
        *compatible_version = NONE;
    }
    else
    {
        *executable_type = _network_executable_type_tags;
        *executable_version = version_get_build_number();
        *compatible_version = get_network_compatible_version();
    }
}

bool network_build_is_compatible(long executable_type, long executable_version, long compatible_version)
{
    bool compatible = true;
    long local_executable_type;
    long local_executable_version;
    long local_compatible_version;
    network_get_build_identifiers(&local_executable_type, &local_executable_version, &local_compatible_version);
    compatible = compatible && (executable_type == local_executable_type);
    compatible = compatible && (executable_version >= local_compatible_version);
    compatible = compatible && (local_executable_version >= compatible_version);
    return compatible;
}

char const * network_describe_executable_type(long executable_type)
{
    char const * description = "<unknown>";
    if (executable_type >= 0 && executable_type < k_network_executable_type_count)
    {
        description = k_network_executable_type_strings[executable_type];
    }
    return description;
}

bool network_joining_should_be_disabled(void)
{
    bool result;
    if (saved_game_files_enumeration_in_progress())
    {
        result = true;
    }
    else
    {
        result = false;
    }
    return result;
}

long network_compute_sample_average(long sample_count, long const * samples, float drop_fraction)
{
    assert_decomp(sample_count>0 && sample_count<=k_network_sample_averaging_maximum_samples_to_average, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 570);

    long mean_value;
    long good_sample_count;
    long drop_amount = static_cast<long>(static_cast<float>(sample_count) * drop_fraction);
    long samples_temp[k_network_sample_averaging_maximum_samples_to_average];
    if (drop_amount > 0)
    {
        good_sample_count = 0;
        for (long sample_index = 0; sample_index < sample_count; sample_index++)
        {
            for (long insert_index = good_sample_count; insert_index >= 0; insert_index--)
            {
                if (insert_index > 0 && samples_temp[insert_index - 1] > samples[sample_index])
                {
                    samples_temp[insert_index] = samples_temp[insert_index - 1];
                }
                else
                {
                    samples_temp[insert_index] = samples[sample_index];
                    break;
                }
            }
            good_sample_count++;
        }

        good_sample_count -= 2 * drop_amount;
        assert_decomp(good_sample_count>0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 603);
        memmove(samples_temp, samples_temp + drop_amount, good_sample_count * sizeof(long));
    }
    else
    {
        memcpy(samples_temp, samples, sample_count * sizeof(long));
        good_sample_count = sample_count;
    }

    {
        long sample_sum = 0;
        for (long sum_index = 0; sum_index < good_sample_count; sum_index++)
        {
            sample_sum += samples_temp[sum_index];
        }

        assert_decomp(good_sample_count>0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 623);
        mean_value = sample_sum / good_sample_count;
    }
    return mean_value;
}

void bandwidth_profiler_record_push(e_bandwidth_usage_type type, e_bandwidth_usage_context context, c_bitstream * bitstream)
{
    assert_decomp(bitstream, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 636);

    if (!g_bandwidth_profiler_initialized)
    {
        for (long type_index = 0; type_index < k_bandwidth_usage_type_count; type_index++)
        {
            g_bandwidth_profiler_globals.bandwidth[type_index].initialize(2000);
            g_bandwidth_profiler_globals.cached_bandwidth_kbps[type_index] = 0.0f;
        }

        g_bandwidth_profiler_globals.usage_context = _bandwidth_usage_context_send;
        g_bandwidth_profiler_globals.enabled = false;
        g_bandwidth_profiler_globals.pop_expected = false;
        g_bandwidth_profiler_initialized = true;
    }

    assert_decomp(!g_bandwidth_profiler_globals.pop_expected, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 652);

    if (context == g_bandwidth_profiler_globals.usage_context)
    {
        g_bandwidth_profiler_globals.current_type = type;
        g_bandwidth_profiler_globals.current_bits = bitstream->get_current_stream_bit_position();
        g_bandwidth_profiler_globals.pop_expected = true;
    }
}

void bandwidth_profiler_record_pop(e_bandwidth_usage_type usage_type, e_bandwidth_usage_context context, c_bitstream * bitstream)
{
    assert_decomp(bitstream, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 669);

    if (g_bandwidth_profiler_initialized && context == g_bandwidth_profiler_globals.usage_context)
    {
        assert_decomp(g_bandwidth_profiler_globals.pop_expected, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 674);
        assert_decomp(g_bandwidth_profiler_globals.current_type == usage_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 675);
        assert_decomp((bitstream->get_current_stream_bit_position() - g_bandwidth_profiler_globals.current_bits) >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_utilities.cpp", 676);
        g_bandwidth_profiler_globals.bandwidth[usage_type].add_event(bitstream->get_current_stream_bit_position() - g_bandwidth_profiler_globals.current_bits);
        g_bandwidth_profiler_globals.pop_expected = false;
    }
}

void bandwidth_profiler_render(void)
{
    if (g_bandwidth_profiler_initialized && g_bandwidth_profiler_globals.enabled)
    {
        c_static_string<3072> temp_string;
        short_rectangle2d bounds = { 0 };
        short tab_stops[1];
        s_bandwidth_profiler_element bandwidth_list[k_bandwidth_usage_type_count];

        tab_stops[0] = 500;

        c_rasterizer_draw_string draw_string;
        c_font_cache_mt_safe font_cache;

        draw_string.set_tab_stops(tab_stops, 1);
        interface_get_current_display_settings(NULL, NULL, NULL, &bounds);
        bounds.x0 += 20;
        bounds.y0 = 130;

        for (long type_index = 0; type_index < k_bandwidth_usage_type_count; type_index++)
        {
            bandwidth_list[type_index].usage_type = static_cast<e_bandwidth_usage_type>(type_index);
            bandwidth_list[type_index].bandwidth_kbps = g_bandwidth_profiler_globals.cached_bandwidth_kbps[type_index];
        }

        qsort(bandwidth_list, k_bandwidth_usage_type_count, sizeof(s_bandwidth_profiler_element), bandwidth_qsort_compare);

        for (long type_index = 0; type_index < k_bandwidth_usage_type_count; type_index++)
        {
            e_bandwidth_usage_type usage_type = bandwidth_list[type_index].usage_type;
            float kbps = bandwidth_list[type_index].bandwidth_kbps;
            if (kbps > 0.0f)
            {
                if (usage_type == _bandwidth_usage_type_0)
                {
                    temp_string.append_print("[motion] :|t%4.2fkbps|n", kbps);
                }
                else if (usage_type == _bandwidth_usage_type_1)
                {
                    temp_string.append_print("[prediction] :|t%4.2fkbps|n", kbps);
                }
                else if (usage_type == _bandwidth_usage_type_message_queue)
                {
                    temp_string.append_print("[message] :|t%4.2fkbps|n", kbps);
                }
                else if (usage_type >= k_bandwidth_usage_type_simulation_event_first && usage_type <= k_bandwidth_usage_type_simulation_event_last)
                {
                    c_simulation_world * world = simulation_get_world();
                    c_simulation_event_handler * event_handler = world->get_event_handler();
                    e_simulation_event_type event_type = static_cast<e_simulation_event_type>(usage_type - k_bandwidth_usage_type_simulation_event_first);
                    temp_string.append_print("[event:%s] :|t%4.2fkbps|n", event_handler->get_event_type_name(event_type), kbps);
                }
                else if (usage_type >= k_bandwidth_usage_type_simulation_entity_creation_first && usage_type <= k_bandwidth_usage_type_simulation_entity_creation_last)
                {
                    c_simulation_world * world = simulation_get_world();
                    c_simulation_entity_database * entity_database = world->get_entity_database();
                    e_simulation_entity_type entity_type = static_cast<e_simulation_entity_type>(usage_type - k_bandwidth_usage_type_simulation_entity_creation_first);
                    temp_string.append_print("[entity:creation:%s] :|t%4.2fkbps|n", entity_database->get_entity_type_name(entity_type), kbps);
                }
                else if (usage_type >= k_bandwidth_usage_type_simulation_entity_update_first && usage_type <= k_bandwidth_usage_type_simulation_entity_update_last)
                {
                    c_simulation_world * world = simulation_get_world();
                    c_simulation_entity_database * entity_database = world->get_entity_database();
                    e_simulation_entity_type entity_type = static_cast<e_simulation_entity_type>(usage_type - k_bandwidth_usage_type_simulation_entity_update_first);
                    temp_string.append_print("[entity:update:%s] :|t%4.2fkbps|n", entity_database->get_entity_type_name(entity_type), kbps);
                }
            }
        }

        draw_string.set_bounds(&bounds);
        draw_string.draw(&font_cache, temp_string.get_string());
    }
}

void bandwidth_profiler_enable(bool enabled)
{
    g_bandwidth_profiler_globals.enabled = enabled;
}

void bandwidth_profiler_set_context(bool send)
{
    g_bandwidth_profiler_globals.usage_context = static_cast<e_bandwidth_usage_context>(!send);
}

void bandwidth_profiler_update(void)
{
    if (g_bandwidth_profiler_initialized && g_bandwidth_profiler_globals.enabled)
    {
        for (long type_index = 0; type_index < k_bandwidth_usage_type_count; type_index++)
        {
            g_bandwidth_profiler_globals.cached_bandwidth_kbps[type_index] = g_bandwidth_profiler_globals.bandwidth[type_index].average_values_per_second() / 1024.0f;
        }
    }
}

/* ---------- private code */

static int bandwidth_qsort_compare(void const * p1, void const * p2)
{
    int result = 0;
    s_bandwidth_profiler_element const * tp1 = static_cast<s_bandwidth_profiler_element const *>(p1);
    s_bandwidth_profiler_element const * tp2 = static_cast<s_bandwidth_profiler_element const *>(p2);
    if (tp1->bandwidth_kbps >= tp2->bandwidth_kbps)
    {
        result = -1;
    }
    else
    {
        result = 1;
    }
    return result;
}
