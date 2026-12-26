/* ---------- headers */

#include "omaha\interface\user_interface_utilities.h"

#include <time.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\objects\objects.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\actor_types.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_model_customization.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_mapping.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_text.h"
#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_placement.h"
#include "omaha\objects\object_types.h"
#include "omaha\saved_games\storage_device_manager.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\units\bipeds.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"

/* ---------- constants */

#define UI_UTIL_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_utilities.cpp"

enum
{
    k_kilo = 1024,
    k_meg = 1024 * 1024,
    k_gig = 1024 * 1024 * 1024,
    k_seconds_per_minute = 60,
    k_minutes_per_hour = 60,
    k_hours_per_day = 24,
};

enum e_game_create_mode
{
    _game_create_outside_game_tick = 0,
    _game_create_inside_game_tick = 1,
};

enum e_tint_color_type
{
    _tint_color_type_text_widget_player = 0,
    _tint_color_type_text_widget_team = 1,
    _tint_color_type_bitmap_widget_player = 2,
    _tint_color_type_bitmap_widget_team = 3,
    k_tint_color_type_count = 4,
    k_tint_color_type_none = -1,
};

enum
{
    k_string_id_spartan = 0x15E,
    k_string_id_covenant = 0x15F,
    k_string_id_ui_date_format = 0x160,
    k_string_id_date_format_days_hours_minutes_seconds = 0x3CC,
    k_string_id_date_format_hours_minutes_seconds = 0x3CD,
    k_string_id_date_format_minutes_seconds = 0x3CE,
    k_string_id_date_format_seconds = 0x3CF,
    k_string_id_gui_gigabytes = 0x2002F,
    k_string_id_gui_megabytes = 0x20030,
    k_string_id_gui_kilobytes = 0x20031,
    k_string_id_gui_bytes = 0x20032,
    k_string_id_gui_percentage = 0x20033,
    k_string_id_gui_privacy_closed = 0x2038F,
    k_string_id_gui_privacy_invite_only = 0x20390,
    k_string_id_gui_privacy_open_to_friends = 0x20391,
    k_string_id_gui_privacy_open_to_public = 0x20392,
    k_string_id_gui_privacy_full = 0x20393,
    k_string_id_gui_privacy_offline = 0x20394,
    k_string_id_gui_privacy_system_link = 0x20395,
    k_string_id_gui_xp_format = 0x2039C,
    k_string_id_gui_alert_content_need_profile_to_save = 0x400A5,
    k_string_id_gui_dialog_need_to_select_storage_device_to_save = 0x60022,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void * texture_cache_bitmap_precache(bitmap_data const * bitmap, float lod_bias);
extern long game_create_lock_resources(e_game_create_mode mode);
extern void game_create_unlock_resources(e_game_create_mode mode, long & resource_key);

extern void object_create_children(long object_index, c_flags<e_object_placement_flags, unsigned long, k_object_placement_flag_count> const & flags);

static long get_tint_color_count(e_tint_color_type tint_color_type);
static s_tag_block const * get_tint_color_tag_block(e_tint_color_type tint_color_type);
static argb_color * get_tint_color(e_tint_color_type tint_color_type, long change_color_index, argb_color * tint_color);
static bool parse_day(tm const * date_time, wchar_t * buffer, long buffer_length);
static bool parse_month(tm const * date_time, wchar_t * buffer, long buffer_length);
static bool parse_year(tm const * date_time, wchar_t * buffer, long buffer_length);

/* ---------- globals */

/* ---------- private variables */

/* ---------- public code */

bool user_interface_global_string_get(long id, c_static_wchar_string<1024> * text)
{
    bool result = false;
    text->clear();

    if (id != static_cast<long>(NONE))
    {
        s_user_interface_shared_globals const * globals = user_interface_shared_tag_globals_try_and_get();
        if (globals != NULL)
        {
            c_game_tag_defense_push_scope defense_scope(false);
            long string_tag_index = globals->ui_string_list.index;
            if (string_tag_index != NONE)
            {
                result = string_list_get_interface_string(string_tag_index, id, text, NULL);
            }
        }
    }

    return result;
}

bool user_interface_global_string_get_and_parse_xml(e_controller_index controller_index, long screen_index, long id, wchar_t * parsed_text_buffer, long maximum_characters)
{
    assert_decomp(parsed_text_buffer!=NULL, UI_UTIL_FILE, 229);
    assert_decomp(maximum_characters>0, UI_UTIL_FILE, 230);

    c_static_wchar_string<1024> text_buffer;
    bool success = false;

    if (user_interface_global_string_get(id, &text_buffer))
    {
        bool parser_overflowed;
        if (user_interface_text_parse_xml(text_buffer.get_string(), parsed_text_buffer, maximum_characters, &parser_overflowed, screen_index))
        {
            if (user_interface_parse_string(controller_index, parsed_text_buffer, maximum_characters))
            {
                success = true;
            }
            else
            {
                generate_event(_event_warning, "ui: user_interface_parse_string() failed inside of user_interface_global_string_get_and_parse_xml()");
            }
        }
        else
        {
            generate_event(_event_warning, "ui: user_interface_global_string_get() failed inside of user_interface_global_string_get_and_parse_xml()%s",
                parser_overflowed ? " : parser overflow!" : "");
        }
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_text_parse_xml() failed inside of user_interface_global_string_get_and_parse_xml()");
    }

    return success;
}

bool user_interface_precache_bitmaps_from_tag(long bitmap_tag_index)
{
    bool success = true;
    if (bitmap_tag_index != NONE)
    {
        bitmap_group const * group = static_cast<bitmap_group const *>(tag_get('bitm', bitmap_tag_index));
        long bitmap_count = group->bitmaps.count;
        for (long bitmap_index = 0; bitmap_index < bitmap_count; bitmap_index++)
        {
            bitmap_data const * bitmap = static_cast<bitmap_data const *>(tag_block_get_element_with_size(&group->bitmaps, bitmap_index, sizeof(bitmap_data)));
            float const lod_bias = 0.0f;
            success &= texture_cache_bitmap_precache(bitmap, lod_bias) != NULL;
        }
    }

    return success;
}

bool user_interface_precache_common_characters(e_font_id font)
{
    bool result = true;
    return result;
}

bool user_interface_precache_numeric_characters(e_font_id font)
{
    c_hardware_draw_string precache;
    c_font_cache_mt_safe font_cache;
    return precache.precache_wchar_string_for_font(&font_cache, L"0123456789", font);
}

bool user_interface_precache_lowercase_alphabet_characters(e_font_id font)
{
    c_hardware_draw_string precache;
    c_font_cache_mt_safe font_cache;
    return precache.precache_wchar_string_for_font(&font_cache, L"abcdefghijklmnopqrstuvwxyz", font);
}

bool user_interface_precache_uppercase_alphabet_characters(e_font_id font)
{
    c_hardware_draw_string precache;
    c_font_cache_mt_safe font_cache;
    return precache.precache_wchar_string_for_font(&font_cache, L"ABCDEFGHIJKLMNOPQRSTUVWXYZ", font);
}

bool user_interface_precache_keyboard_symbol_characters(e_font_id font)
{
    c_hardware_draw_string precache;
    c_font_cache_mt_safe font_cache;
    return precache.precache_wchar_string_for_font(&font_cache, L"`-=[]\\;',./~!@#$%^&*()_+{}||:\"<>?", font);
}

long user_interface_get_player_appearance_biped(e_player_model_choice model_choice, long spartan_biped_name_id, long elite_biped_name_id)
{
    long biped_index = NONE;

    if (game_is_ui_shell())
    {
        long biped_name_id = (model_choice == _player_model_choice_spartan) ? spartan_biped_name_id : elite_biped_name_id;
        char const * ai_squad_name = NULL;
        long ai_starting_position = NONE;
        s_user_interface_shared_globals const * ui_shared_globals = NULL;

        if (biped_name_id == -1 || biped_name_id == 0)
        {
            ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
            if (ui_shared_globals != NULL)
            {
                if (model_choice == _player_model_choice_spartan)
                {
                    biped_name_id = ui_shared_globals->spartan_appearance_biped_name_id;
                    ai_squad_name = ui_shared_globals->spartan_appearance_ai_squad_name;
                    ai_starting_position = ui_shared_globals->spartan_appearance_ai_starting_position;
                }
                else if (model_choice == _player_model_choice_elite)
                {
                    biped_name_id = ui_shared_globals->elite_appearance_biped_name_id;
                    ai_squad_name = ui_shared_globals->elite_appearance_ai_squad_name;
                    ai_starting_position = ui_shared_globals->elite_appearance_ai_starting_position;
                }
            }
        }

        if ((biped_name_id != -1 && biped_name_id != 0)
            || (ai_squad_name != NULL && *ai_squad_name != '\0' && ai_starting_position != -1))
        {
            c_object_iterator<biped_datum> iterator;
            iterator.begin(_object_type_mask_biped, 0);
            while (iterator.next() && biped_index == NONE)
            {
                biped_datum * biped_object = iterator.get_datum();
                if (biped_name_id != -1 && biped_name_id != 0)
                {
                    scenario_object_name const * object_name_entry =
                        (biped_object->object.name_index != NONE)
                            ? static_cast<scenario_object_name const *>(tag_block_get_element_with_size(&global_scenario_get()->object_names, biped_object->object.name_index, sizeof(scenario_object_name)))
                            : NULL;
                    long object_name = (object_name_entry != NULL) ? object_name_entry->name : 0;
                    if (object_name != 0 && object_name == biped_name_id)
                    {
                        biped_index = iterator.get_index();
                    }
                }
                else if (ai_squad_name != NULL && *ai_squad_name != '\0' && ai_starting_position != -1)
                {
                    if (biped_object->unit.actor_index != NONE)
                    {
                        s_actor_spawn_data const * actor = DATUM_GET(actor_data, s_actor_spawn_data const, biped_object->unit.actor_index);
                        if (actor->squad_index != NONE && actor->spawn_point_index != NONE)
                        {
                            s_scenario_squad_datum const * squad = static_cast<s_scenario_squad_datum const *>(tag_block_get_element_with_size(
                                &global_scenario_get()->squads,
                                DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->squad_index),
                                sizeof(s_scenario_squad_datum)));
                            s_ai_spawn_point_definition const * spawn_point = static_cast<s_ai_spawn_point_definition const *>(tag_block_get_element_with_size(
                                &squad->spawn_points,
                                actor->spawn_point_index,
                                sizeof(s_ai_spawn_point_definition)));
                            if (csstricmp(squad->name, ai_squad_name) == 0 && spawn_point->name == ai_starting_position)
                            {
                                biped_index = iterator.get_index();
                            }
                        }
                    }
                }
            }
        }
    }

    return biped_index;
}

void user_interface_update_main_menu_character_model(long biped_index, s_player_appearance const * player_appearance)
{
    assert_decomp(player_appearance, UI_UTIL_FILE, 469);

    if (biped_index != NONE && game_is_ui_shell())
    {
        assert_decomp(game_is_authoritative(), UI_UTIL_FILE, 474);

        scenario * current_scenario = global_scenario_get();
        biped_datum const * biped_object = static_cast<biped_datum const *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
        long scenario_datum_index = biped_object->object.scenario_datum_index;

        if (scenario_datum_index != NONE)
        {
            e_object_type const object_type = _object_type_biped;
            s_scenario_object const * scenario_object = scenario_object_get(current_scenario, object_type, scenario_datum_index);
            s_tag_block * palette_block = scenario_get_object_type_scenario_palette(current_scenario, object_type);
            s_object_placement_data placement_data;

            if (object_placement_data_new_from_scenario_object(object_type, scenario_datum_index, scenario_object, palette_block, true, &placement_data))
            {
                if (placement_data.definition_index != NONE)
                {
                    long resource_key = game_create_lock_resources(_game_create_inside_game_tick);
                    random_seed_allow_use();

                    c_flags<e_object_placement_flags, unsigned long, k_object_placement_flag_count> placement_flags;
                    player_model_customization_get_overrides_for_placement(player_appearance, static_cast<e_player_character_type>(NONE), &placement_data);
                    object_type_unplace(biped_index);
                    object_reinitialize_from_placement(biped_index, &placement_data, false);
                    object_type_place(biped_index, scenario_object);
                    placement_flags.clear();
                    object_destroy_children(biped_index);
                    object_create_children(biped_index, placement_flags);

                    random_seed_disallow_use();
                    game_create_unlock_resources(_game_create_inside_game_tick, resource_key);
                }
                else
                {
                    generate_event(_event_warning, "ui: failed to find character model definition index for player appearance model display!");
                }
            }
            else
            {
                generate_event(_event_warning, "ui: failed to build placement data for character model for player appearance display!");
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: invalid biped index or not at main menu!");
    }
}

void user_interface_offer_opportunity_to_select_storage_device(e_controller_index controller_index, long parent_screen_name, long parent_screen_index)
{
    c_controller_interface const * controller = controller_get(controller_index);
    if (controller->in_use())
    {
        if (controller->is_signed_in_to_machine() && !controller->is_guest() && !controller->is_unsigned_in_user())
        {
            if (cui_screen_manager_available())
            {
                c_cui_screen_parameters screen_parameters(_console_window, controller_index);
                c_cui_dialog_parameters dialog_parameters;
                c_cui_dialog_reference dialog_reference;

                screen_parameters.m_unknown_14 = 0;
                cui_dialog_parameters_load(k_string_id_gui_dialog_need_to_select_storage_device_to_save, &dialog_parameters);
                dialog_parameters.dialog_result_callback = storage_device_manager_handle_dialog_result_message;

                if (!dialog_reference.create(cui_screen_manager_get(), &screen_parameters, &dialog_parameters))
                {
                    generate_event(_event_error, "ui: failed to create dialog reference for storage device selection");
                }
            }
        }
        else
        {
            user_interface_error_manager_get()->post_error(k_string_id_gui_alert_content_need_profile_to_save, controller_index, false);
        }
    }
    else
    {
        generate_event(_event_warning, "ui: cannot offer storage device selector to controllers not in use (#%ld)", controller_index);
    }
}

void user_interface_build_local_machine_and_players(s_machine_identifier * local_machine_identifier, long * local_player_count, game_player_options * local_players)
{
    assert_decomp(local_machine_identifier, UI_UTIL_FILE, 586);
    assert_decomp(local_player_count, UI_UTIL_FILE, 587);
    assert_decomp(local_players, UI_UTIL_FILE, 588);

    {
        s_machine_identifier const * machine_identifier = reinterpret_cast<s_machine_identifier const *>(transport_unique_identifier_get());
        assert_decomp(machine_identifier!=NULL, UI_UTIL_FILE, 596);
        *local_machine_identifier = *machine_identifier;
    }

    {
        long player_count = 0;
        memset(local_players, 0, sizeof(game_player_options) * k_maximum_players);

        for (e_controller_index controller = first_controller(); controller != k_no_controller; controller = next_controller(controller))
        {
            if (user_interface_controller_is_player_profile_valid(controller))
            {
                game_player_options * player_options = &local_players[player_count++];
                assert_decomp(player_count<=k_maximum_players, UI_UTIL_FILE, 615);

                player_options->valid = true;
                player_options->machine_identifier = *local_machine_identifier;
                player_options->controller_index = controller;
                player_options->input_user_index = static_cast<e_input_user_index>(user_interface_controller_get_output_user_index(controller));
                user_interface_controller_get_player_configuration(controller, &player_options->player_identifier, &player_options->configuration);
            }
        }

        *local_player_count = player_count;
    }
}

long user_interface_get_player_model_string(e_player_character_type type)
{
    long model_id = NONE;
    switch (type)
    {
    case _player_character_type_spartan:
        model_id = k_string_id_spartan;
        break;

    case _player_character_type_elite:
        model_id = k_string_id_covenant;
        break;

    default:
        break;
    }
    return model_id;
}

bool user_interface_get_player_total_xp(long total_xp, c_static_wchar_string<1024> * text)
{
    bool result = false;
    c_static_wchar_string<1024> format_string;

    if (user_interface_global_string_get(k_string_id_gui_xp_format, &format_string))
    {
        text->print(format_string.get_string(), total_xp);
        result = true;
    }

    return result;
}

bool user_interface_error_display_allowed(void)
{
    bool error_display_allowed = true;

    if (cinematic_in_progress())
    {
        error_display_allowed = false;
    }

    if (game_in_progress() && game_is_ui_shell())
    {
        error_display_allowed = true;
    }

    return error_display_allowed;
}

long user_interface_get_emblem_color_count(void)
{
    return get_tint_color_count(_tint_color_type_bitmap_widget_player);
}

void user_interface_get_emblem_color(e_player_color_index color_index, argb_color * color)
{
    get_tint_color(_tint_color_type_bitmap_widget_player, color_index, color);
}

bool user_interface_get_bytes_size_string(long size_bytes, c_static_wchar_string<1024> * text)
{
    bool result = false;
    long size_type = NONE;
    float size_typed_bytes = 0.0f;

    if (size_bytes < 0)
    {
        size_bytes = 0;
    }

    if (size_bytes < k_kilo)
    {
        size_type = k_string_id_gui_bytes;
        size_typed_bytes = static_cast<float>(size_bytes);
    }
    else if (size_bytes < k_meg)
    {
        size_type = k_string_id_gui_kilobytes;
        size_typed_bytes = static_cast<float>(size_bytes) / static_cast<float>(k_kilo);
    }
    else if (size_bytes < k_gig)
    {
        size_type = k_string_id_gui_megabytes;
        size_typed_bytes = static_cast<float>(size_bytes) / static_cast<float>(k_meg);
    }
    else
    {
        size_type = k_string_id_gui_gigabytes;
        size_typed_bytes = static_cast<float>(size_bytes) / static_cast<float>(k_gig);
    }

    c_static_wchar_string<1024> size_type_text;
    if (user_interface_global_string_get(size_type, &size_type_text))
    {
        if (static_cast<long>(size_typed_bytes * 10.0f) % 10 == 0)
        {
            text->print(L"%d %s", static_cast<long>(size_typed_bytes), size_type_text.get_string());
        }
        else
        {
            text->print(L"%.1f %s", size_typed_bytes, size_type_text.get_string());
        }
        result = true;
    }

    return result;
}

bool user_interface_get_percentage_string(float ratio_value, c_static_wchar_string<1024> * text)
{
    bool result = false;

    long percentage_value = static_cast<long>(PIN(ratio_value, 0.0f, 1.0f) * 100.0f);

    c_static_wchar_string<1024> percentage_text;
    if (user_interface_global_string_get(k_string_id_gui_percentage, &percentage_text))
    {
        text->print(L"%d%s", percentage_value, percentage_text.get_string());
        result = true;
    }

    return result;
}

bool user_interface_get_date_string(__int64 date, c_static_wchar_string<1024> * text)
{
    assert_decomp(text!=NULL, UI_UTIL_FILE, 777);

    bool success = false;
    tm date_time;
    if (localtime_s(&date_time, &date) == 0)
    {
        long const k_ui_date_string_parser_fake_screen_id = 'date';
        wchar_t buffer[1024] = { L"" };

        c_magic_string_game_tag_parser day_parser(L"<loc_day", &date_time, reinterpret_cast<bool (*)(void *, wchar_t *, long)>(&parse_day));
        c_magic_string_game_tag_parser month_parser(L"<loc_month", &date_time, reinterpret_cast<bool (*)(void *, wchar_t *, long)>(&parse_month));
        c_magic_string_game_tag_parser year_parser(L"<loc_year", &date_time, reinterpret_cast<bool (*)(void *, wchar_t *, long)>(&parse_year));

        user_interface_text_parser_register(&day_parser, k_ui_date_string_parser_fake_screen_id);
        user_interface_text_parser_register(&month_parser, k_ui_date_string_parser_fake_screen_id);
        user_interface_text_parser_register(&year_parser, k_ui_date_string_parser_fake_screen_id);

        if (user_interface_global_string_get_and_parse_xml(
            k_no_controller,
            k_ui_date_string_parser_fake_screen_id,
            k_string_id_ui_date_format,
            buffer,
            NUMBEROF(buffer)))
        {
            text->set(buffer);
            success = buffer[0] != L'\0';
        }

        user_interface_text_parser_unregister(&day_parser, k_ui_date_string_parser_fake_screen_id);
        user_interface_text_parser_unregister(&month_parser, k_ui_date_string_parser_fake_screen_id);
        user_interface_text_parser_unregister(&year_parser, k_ui_date_string_parser_fake_screen_id);
    }

    return success;
}

bool user_interface_get_real_number_string(float number, c_static_wchar_string<1024> * text)
{
    text->clear();
    text->print(L"%.02f", number);
    return true;
}

bool user_interface_get_timespan_string(long length_in_seconds, e_user_interface_timespan_format format, bool show_unused_components, c_static_wchar_string<1024> * text)
{
    bool result = false;

    long days = length_in_seconds / k_seconds_per_minute / k_minutes_per_hour / k_hours_per_day;
    long hours = length_in_seconds / k_seconds_per_minute / k_minutes_per_hour % k_hours_per_day;
    long minutes = length_in_seconds / k_seconds_per_minute % k_minutes_per_hour;
    long seconds = length_in_seconds % k_seconds_per_minute;

    c_static_wchar_string<1024> format_text;
    if (!show_unused_components)
    {
        if (format == _user_interface_timespan_format_days_hours_minutes_seconds && days == 0)
        {
            format = _user_interface_timespan_format_hours_minutes_seconds;
        }
        if (format == _user_interface_timespan_format_hours_minutes_seconds && hours == 0)
        {
            format = _user_interface_timespan_format_minutes_seconds;
        }
        if (format == _user_interface_timespan_format_minutes_seconds && minutes == 0)
        {
            format = _user_interface_timespan_format_seconds;
        }
    }

    switch (format)
    {
    case _user_interface_timespan_format_days_hours_minutes_seconds:
        if (user_interface_global_string_get(k_string_id_date_format_days_hours_minutes_seconds, &format_text))
        {
            text->print(format_text.get_string(), days, hours, minutes, seconds);
            result = true;
        }
        break;

    case _user_interface_timespan_format_hours_minutes_seconds:
        if (user_interface_global_string_get(k_string_id_date_format_hours_minutes_seconds, &format_text))
        {
            text->print(format_text.get_string(), (days * k_hours_per_day) + hours, minutes, seconds);
            result = true;
        }
        break;

    case _user_interface_timespan_format_minutes_seconds:
        if (user_interface_global_string_get(k_string_id_date_format_minutes_seconds, &format_text))
        {
            text->print(format_text.get_string(), (((days * k_hours_per_day) + hours) * k_minutes_per_hour) + minutes, seconds);
            result = true;
        }
        break;

    case _user_interface_timespan_format_seconds:
        if (user_interface_global_string_get(k_string_id_date_format_seconds, &format_text))
        {
            text->print(format_text.get_string(), length_in_seconds);
            result = true;
        }
        break;

    default:
        break;
    }

    return result;
}

bool parse_xml_ui_screen_party_privacy(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool result = false;
    assert_decomp(this_ptr, UI_UTIL_FILE, 910);

    if (user_interface_squad_exists())
    {
        // This build selects a privacy string but never formats it into the output buffer.
        c_static_wchar_string<1024> text;
        long privacy_string_id = NONE;

        if (user_interface_squad_get_player_count() >= user_interface_squad_get_maximum_player_count())
        {
            privacy_string_id = k_string_id_gui_privacy_full;
        }
        else if (user_interface_squad_get_session_class() == static_cast<e_network_session_class>(2))
        {
            privacy_string_id = k_string_id_gui_privacy_system_link;
        }
        else if (user_interface_squad_get_session_class() == static_cast<e_network_session_class>(1))
        {
            privacy_string_id = k_string_id_gui_privacy_offline;
        }
        else if (user_interface_squad_get_closed())
        {
            // The closed-squad path stores the string ID twice.
            privacy_string_id = privacy_string_id = k_string_id_gui_privacy_closed;
        }
        else
        {
            switch (user_interface_squad_get_join_permission())
            {
            case _squad_join_permission_open:
                privacy_string_id = k_string_id_gui_privacy_open_to_public;
                break;

            case _squad_join_permission_friends:
                privacy_string_id = k_string_id_gui_privacy_open_to_friends;
                break;

            case _squad_join_permission_invite:
                privacy_string_id = k_string_id_gui_privacy_invite_only;
                break;

            case _squad_join_permission_closed:
                privacy_string_id = k_string_id_gui_privacy_closed;
                break;

            default:
                do { if (!assert_handle("unreachable", UI_UTIL_FILE, 943)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
                break;
            }
        }
    }

    return result;
}

/* ---------- private code */

static long get_tint_color_count(e_tint_color_type tint_color_type)
{
    long count = 0;
    s_tag_block const * block = get_tint_color_tag_block(tint_color_type);
    if (block != NULL)
    {
        count = block->count;
    }
    return count;
}

static s_tag_block const * get_tint_color_tag_block(e_tint_color_type tint_color_type)
{
    s_tag_block const * block = NULL;
    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();

    if (ui_shared_globals != NULL && ui_shared_globals->color_lists.count > 0)
    {
        s_user_interface_color_list const * tint_colors = static_cast<s_user_interface_color_list const *>(tag_block_get_element_with_size(&ui_shared_globals->color_lists, 0, sizeof(s_user_interface_color_list)));
        switch (tint_color_type)
        {
        case _tint_color_type_text_widget_player:
            block = &tint_colors->player_text_tint_colors;
            break;

        case _tint_color_type_text_widget_team:
            block = &tint_colors->team_text_tint_colors;
            break;

        case _tint_color_type_bitmap_widget_player:
            block = &tint_colors->player_bitmap_tint_colors;
            break;

        case _tint_color_type_bitmap_widget_team:
            block = &tint_colors->team_bitmap_tint_colors;
            break;

        default:
            do { if (!assert_handle("unreachable", UI_UTIL_FILE, 1026)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0);
            break;
        }
    }

    return block;
}

static argb_color * get_tint_color(e_tint_color_type tint_color_type, long change_color_index, argb_color * tint_color)
{
    s_tag_block const * block = NULL;
    *tint_color = *global_real_argb_white;

    block = get_tint_color_tag_block(tint_color_type);
    if (block != NULL)
    {
        if (block != NULL && VALID_INDEX(change_color_index, block->count))
        {
            *tint_color = *static_cast<argb_color const *>(tag_block_get_element_with_size(block, change_color_index, sizeof(argb_color)));
        }
    }

    return tint_color;
}

static bool parse_day(tm const * date_time, wchar_t * buffer, long buffer_length)
{
    usnzprintf(buffer, buffer_length, L"%02d", date_time->tm_mday);
    return true;
}

static bool parse_month(tm const * date_time, wchar_t * buffer, long buffer_length)
{
    usnzprintf(buffer, buffer_length, L"%02d", date_time->tm_mon + 1);
    return true;
}

static bool parse_year(tm const * date_time, wchar_t * buffer, long buffer_length)
{
    usnzprintf(buffer, buffer_length, L"%02d", (date_time->tm_year + 1900) % 100);
    return true;
}
