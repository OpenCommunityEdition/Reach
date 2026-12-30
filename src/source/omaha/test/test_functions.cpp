/* ---------- headers */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xtl.h>
#include <xonline.h>

#include "omaha\test\test_functions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_appearance.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_xinput.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\interface\widgets\list_widget.h"
#include "omaha\main\console.h"
#include "omaha\networking\logic\storage\network_http_request_queue.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\saved_film.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_map_variant_blf.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"
#include "omaha\toolbox\file_helpers.h"
#include "interfacelib\cui_property_description.h"

/* ---------- constants */

#define test_event(level, ...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { (level), 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
    } while (0)

char const * const k_test_utility_drive_path = "cache:\\fragment";
char const * const k_test_utility_drive_format_string = "%04x%04x%04x%04x.test";

/* ---------- definitions */

/* ---------- globals */

s_test_download_storage g_test_download_storage;

/* ---------- public code */

void test_functions_update(void)
{
    test_download_storage_file_update();
}

void test_xcr_monkey_enable(bool enable)
{
    XCR::ControlUnit::Core * xcr = XCR::XcrGet();
    if (enable)
    {
        xcr->SetComponentStringProperty("monkey", "port", "all", NULL);
        xcr->SetComponentStringProperty("monkey", "connect", "never", NULL);

        for (e_controller_index controller_index = first_controller();
            controller_index != k_no_controller;
            controller_index = next_controller(controller_index))
        {
            if (user_interface_controller_get_output_user_index(controller_index) != k_output_user_none)
            {
                char port_name[] = "_";
                port_name[0] = static_cast<char>('1' + controller_index);
                xcr->SetComponentStringProperty("monkey", "port", port_name, NULL);
                xcr->SetComponentStringProperty("monkey", "connect", "always", NULL);
                xcr->SetComponentStringProperty("monkey", "freq", "S", "0");
                xcr->SetComponentStringProperty("monkey", "freq", "Z", "0");
                xcr->SetComponentStringProperty("monkey", "freq", "K", "0");
            }
        }

        xcr->SelectComponent("monkey");
    }
    else
    {
        xcr->SelectComponent("ports");
    }
}

void test_show_guide_status(void)
{
    if (user_interface_xbox_guide_is_active())
    {
        test_event(_event_message, "automation: Xenon Guide is active");
    }
    else
    {
        test_event(_event_message, "automation: Xenon Guide is inactive");
    }
}

void test_show_users_xuids(void)
{
    bool any_signed_in = false;
    for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++)
    {
        c_controller_interface * controller = controller_get(static_cast<e_controller_index>(controller_index));
        if (controller->is_signed_in_to_machine())
        {
            unsigned __int64 xuid = controller->get_player_xuid();
            any_signed_in = true;
            if (controller->is_silver_or_gold_live())
            {
                if (controller->is_signed_in_to_live())
                {
                    test_event(_event_message, "automation: controller %d is online with a live profile. xuid=%I64X", controller_index, xuid);
                }
                else
                {
                    test_event(_event_message, "automation: controller %d is offline with a live profile. xuid=%I64X", controller_index, xuid);
                }
            }
            else
            {
                test_event(_event_message, "automation: controller %d has a offline profile.  xuid=%I64X", controller_index, xuid);
            }
        }
        else if (controller->is_unsigned_in_user())
        {
            test_event(_event_message, "automation: controller %d is using a temporary account", controller_index);
        }
    }

    if (!any_signed_in)
    {
        test_event(_event_message, "automation: no accounts signed in");
    }
}

void test_show_are_users_friends(long controller_index, char const * xuid_string)
{
    BOOL are_friends = FALSE;
    unsigned __int64 xuid = get_xuid_from_string(xuid_string);
    if (XUserAreUsersFriends(controller_index, &xuid, 1, &are_friends, NULL) == ERROR_SUCCESS && are_friends)
    {
        test_event(_event_message, "automation: user %s is a friend", xuid_string);
    }
    else
    {
        test_event(_event_message, "automation: user %s is not a friend", xuid_string);
    }
}

void test_invite_friend(long controller_index, char const * xuid_string)
{
    unsigned __int64 xuid = get_xuid_from_string(xuid_string);
    online_guide_show_friend_request_ui(
        static_cast<e_controller_index>(
            ((controller_index > first_controller() ? controller_index : first_controller()) < k_number_of_controllers)
                ? (controller_index > first_controller() ? controller_index : first_controller())
                : k_number_of_controllers),
        xuid);
}

void test_get_squad_session_id(void)
{
    s_transport_secure_identifier session_id;
    if (user_interface_squad_get_session_id(&session_id))
    {
        test_event(_event_message, "automation: session id 0x%I64x", *reinterpret_cast<unsigned __int64 *>(&session_id));
    }
    else
    {
        test_event(_event_message, "automation: couldnt get session id");
    }
}

void test_download_storage_file(char const * url, char const * local_path)
{
    c_network_http_request_queue * queue = c_network_http_request_queue::get(_network_http_request_queue_type_optional);
    if (g_test_download_storage.request_cookie != 0)
    {
        file_close(&g_test_download_storage.file);
        if (g_test_download_storage.request_cookie != 0)
        {
            queue->cancel_request(g_test_download_storage.request_cookie);
            g_test_download_storage.request_cookie = 0;
        }
    }

    memset(&g_test_download_storage.file, 0, sizeof(g_test_download_storage.file));
    file_reference_create_from_path(&g_test_download_storage.file, local_path, false);
    file_create_parent_directories_if_not_present(&g_test_download_storage.file);
    if (!file_exists(&g_test_download_storage.file) || file_delete(&g_test_download_storage.file))
    {
        unsigned long error = 0;
        if (file_create(&g_test_download_storage.file) && file_open(&g_test_download_storage.file, 7, &error))
        {
            c_network_http_request_description description(url, _http_request_type_get);
            g_test_download_storage.request_cookie = queue->start_request(static_cast<e_online_lsp_service_type>(0), &description);
        }
    }
}

void test_download_storage_file_update(void)
{
    if (g_test_download_storage.request_cookie != 0)
    {
        c_network_http_request_queue * first = c_network_http_request_queue::get(_network_http_request_queue_type_optional);
        char buffer[4096];
        long bytes_read;
        e_network_http_request_result result = first->read_bytes(
            g_test_download_storage.request_cookie,
            buffer,
            sizeof(buffer),
            &bytes_read,
            NULL,
            NULL);
        bool token = true;

        if (bytes_read > 0)
        {
            if (!file_write(&g_test_download_storage.file, bytes_read, buffer))
            {
                token = false;
            }
        }

        if (result == _network_http_request_result_succeeded)
        {
            generate_event(_event_message, "test:download_storage_file: http request completed successfully.");
            g_test_download_storage.request_cookie = 0;
            token = false;
        }
        else if (result == _network_http_request_result_failed)
        {
            generate_event(_event_message, "test:download_storage_file: http request failed, cancelling.");
            g_test_download_storage.request_cookie = 0;
            token = false;
        }
        else if (result == _network_http_request_result_reset)
        {
            generate_event(_event_message, "test:download_storage_file: http request failed, retrying.");
            if (file_set_position(&g_test_download_storage.file, 0, true))
            {
                file_set_eof(&g_test_download_storage.file, 0);
            }
            else
            {
                token = false;
            }
        }

        if (!token)
        {
            file_close(&g_test_download_storage.file);
            if (g_test_download_storage.request_cookie != 0)
            {
                first->cancel_request(g_test_download_storage.request_cookie);
                g_test_download_storage.request_cookie = 0;
            }
        }
    }
}

void test_game_results_save_to_file(char const * filename)
{
    s_file_reference previous;
    file_reference_create_from_path(&previous, filename, false);
    if (file_exists(&previous))
    {
        file_delete(&previous);
    }

    c_file_reference file(filename, _permission_write_bit);
    file_write(&file, sizeof(g_current_game_results), &g_current_game_results);
}

void test_game_results_load_from_file(char const * filename)
{
    c_file_reference file(filename, _permission_read_bit);
    unsigned long file_size = 0;
    if (file_get_size(&file, &file_size))
    {
        if (file_size == sizeof(g_current_game_results))
        {
            file_read(&file, sizeof(g_current_game_results), false, &g_current_game_results);
        }
        else
        {
            generate_event(_event_warning, "test: game_results file is the wrong size");
        }
    }
}

void test_game_results_make_random(void)
{
    if (user_interface_squad_get_game_variant() != NULL)
    {
        game_results_randomize_realistic(0);
        game_results_copy_current_game_variant();
        generate_event(_event_message, "test:test_game_results_make_random: made random results from current variant");
    }
    else
    {
        generate_event(_event_message, "test:test_game_results_make_random: not in a lobby, cannot make random results");
    }
}

void test_fragment_utility_drive(long file_count, long repetition_count, long maximum_file_size)
{
    s_file_reference directory;
    file_reference_create_from_path(&directory, k_test_utility_drive_path, true);
    if (file_create_parent_directories_if_not_present(&directory))
    {
        generate_event(_event_message, "test:test_fragment_utility_drive: deleting existing files");
        test_event(_event_message, "automation: deleting existing files");

        {
            s_find_file_data find_data;
            find_files_start(&find_data, 0, &directory);
            s_file_reference found_file;
            while (find_files_next(&find_data, &found_file, NULL))
            {
                file_delete(&found_file);
            }
            find_files_end(&find_data);
        }
        shell_flush_utility_drive();

        generate_event(_event_message, "test:test_fragment_utility_drive: writing %d files of 0-%d bytes", file_count, maximum_file_size);
        test_event(_event_message, "automation: writing %d files of 0-%d bytes", file_count, maximum_file_size);

        for (long file_index = 0; file_index < file_count; file_index++)
        {
            while (true)
            {
                c_static_string<256> path;
                path.set(k_test_utility_drive_path);
                path.append("\\");
                path.append_print(k_test_utility_drive_format_string, rand(), rand(), rand(), rand());

                s_file_reference file_ref;
                file_reference_create_from_path(&file_ref, path.get_string(), false);
                if (!file_exists(&file_ref))
                {
                    c_file_reference status(&file_ref, _permission_write_bit);
                    unsigned __int64 file_size;
                    XNetRandom(reinterpret_cast<BYTE *>(&file_size), sizeof(file_size));
                    file_size %= maximum_file_size;
                    file_set_eof(&status, static_cast<unsigned long>(file_size));
                    break;
                }
            }
        }

        shell_flush_utility_drive();

        for (long repetition = 0; repetition < repetition_count; repetition++)
        {
            generate_event(_event_message, "test:test_fragment_utility_drive: running growth repetition %d", repetition);
            test_event(_event_message, "test:test_fragment_utility_drive: running growth repetition %d", repetition);

            s_find_file_data head;
            find_files_start(&head, 0, &directory);
            s_file_reference secondary;
            while (find_files_next(&head, &secondary, NULL))
            {
                unsigned long current_size;
                if (file_get_size(&secondary, &current_size))
                {
                    c_file_reference status(&secondary, _permission_write_bit | 4);
                    unsigned __int64 growth_size;
                    XNetRandom(reinterpret_cast<BYTE *>(&growth_size), sizeof(growth_size));
                    growth_size %= maximum_file_size;
                    file_set_eof(&status, static_cast<unsigned long>(current_size + growth_size));
                }
            }
            find_files_end(&head);
        }

        generate_event(_event_message, "test:test_fragment_utility_drive: done");
        test_event(_event_message, "automation: done");
    }
}

void test_auto_cui_get_active_screens(long sequence_id)
{
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    for (e_window_index window_index = _window_0; window_index < k_number_of_render_windows; window_index++)
    {
        c_cui_screen_widget * active_screen = screen_manager->get_active(window_index);
        if (active_screen != NULL)
        {
            test_event(
                _event_message,
                "automation:cui_get_active_screens: %d- window %d, name %s",
                sequence_id,
                window_index,
                string_id_get_string_const(active_screen->get_name()));
        }
    }
    test_event(_event_message, "automation:cui_get_active_screens: %d- DONE", sequence_id);
}

void test_auto_cui_get_screen_components(long sequence_id, long window_index)
{
    if (VALID_INDEX(window_index, k_number_of_render_windows))
    {
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        c_cui_screen_widget * active_screen = screen_manager->get_active(static_cast<e_window_index>(window_index));
        if (active_screen != NULL)
        {
            test_auto_cui_get_screen_components_internal(sequence_id, active_screen, 0);
            test_event(_event_message, "automation:cui_get_screen_components: %d- DONE", sequence_id);
        }
        else
        {
            test_event(_event_message, "automation:cui_get_screen_components: %d- ERROR active screen not found", sequence_id);
        }
    }
    else
    {
        test_event(_event_message, "automation:cui_get_screen_components: %d- ERROR window index is invalid", sequence_id);
    }
}

void test_auto_cui_get_screen_components_internal(long sequence_id, c_cui_component * component, int depth)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 485);

    c_static_string<128> indent;
    char const * component_name = "(none)";
    if (component->get_name() != -1 && component->get_name() != 0)
    {
        component_name = string_id_get_string_const(component->get_name());
    }

    for (int depth_index = 0; depth_index < depth; depth_index++)
    {
        indent.append("-");
    }

    test_event(
        _event_message,
        "automation:cui_get_screen_components: %d- %s type %s, name %s",
        sequence_id,
        indent.get_string(),
        string_id_get_string_const(component->get_description()->name),
        component_name);

    for (c_cui_component * child = component->get_first_child();
        child != NULL;
        child = component->get_next_child(child))
    {
        test_auto_cui_get_screen_components_internal(sequence_id, child, depth + 1);
    }
}

void test_auto_cui_get_component_properties(long sequence_id, long window_index, long component_name)
{
    char const * command_name = "cui_get_component_properties";
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    c_cui_screen_widget * active_screen = screen_manager->get_active(static_cast<e_window_index>(window_index));
    if (active_screen != NULL)
    {
        c_cui_component * component = test_auto_find_component_by_name(active_screen, component_name);
        if (component != NULL)
        {
            for (long property_index = 0; property_index < component->get_property_count(); property_index++)
            {
                s_cui_property_description property_description;
                if (component->get_property_description(property_index, &property_description))
                {
                    char const * type_name = get_property_type_name(static_cast<e_cui_property_type>(property_description.type));
                    test_event(
                        _event_message,
                        "automation:%s: %d- type %s, name %s, count %d",
                        command_name,
                        sequence_id,
                        type_name,
                        string_id_get(property_description.name),
                        component->get_property_element_count(property_index));

                    for (long element_index = 0; element_index < component->get_property_element_count(property_index); element_index++)
                    {
                        s_cui_property_value property_value;
                        if (component->get_property_element(property_index, element_index, &property_value))
                        {
                            bool converted = false;
                            c_static_wchar_string<256> value_string;
                            converted = cui_property_editor_to_string(&property_value, value_string.get_buffer(), 256);
                            if (!converted && property_value.type == _cui_property_type_string_id)
                            {
                                if (property_value.string_id_value == -1)
                                {
                                    value_string.set_char("<none>");
                                }
                                else if (property_value.string_id_value == 0)
                                {
                                    value_string.set_char("<empty>");
                                }
                                converted = true;
                            }
                            else if (!converted && property_value.type == _cui_property_type_component_ptr)
                            {
                                if (property_value.component_ptr_value != NULL)
                                {
                                    value_string.set_char(string_id_get(property_value.component_ptr_value->get_name()));
                                }
                                else
                                {
                                    value_string.set_char("<none>");
                                }
                                converted = true;
                            }

                            if (converted)
                            {
                                test_event(
                                    _event_message,
                                    "automation:%s: %d-     value %S",
                                    command_name,
                                    sequence_id,
                                    value_string.get_string());
                            }
                            else
                            {
                                test_event(
                                    _event_message,
                                    "automation:%s: %d-     <no conversion>",
                                    command_name,
                                    sequence_id);
                            }
                        }
                    }
                }
            }
        }
        else
        {
            test_event(
                _event_error,
                "automation:%s: %d- ERROR component %s not found",
                command_name,
                sequence_id,
                string_id_get(component_name));
        }
    }

    test_event(_event_message, "automation:%s: %d- DONE", command_name, sequence_id);
}

void test_auto_cui_send_button_press(long sequence_id, long window_index, long controller_index, char const * button_text)
{
    bool config = (window_index >= 0 && window_index < k_number_of_render_windows);
    bool valid_controller = (controller_index >= 0 && controller_index < k_number_of_controllers);
    if (config ^ valid_controller)
    {
        e_event_type event_type;
        e_controller_component component;
        if (parse_button_text(button_text, &event_type, &component))
        {
            e_controller_index resolved_controller = static_cast<e_controller_index>(controller_index);
            if (resolved_controller == k_no_controller)
            {
                c_cui_screen_widget * active_screen = cui_screen_manager_get()->get_active(static_cast<e_window_index>(window_index));
                if (active_screen != NULL)
                {
                    resolved_controller = active_screen->get_controller_index();
                    if (resolved_controller == k_no_controller)
                    {
                        test_event(
                            _event_error,
                            "automation:cui_send_button_press: %d- ERROR window %d doesn't have a screen with a valid controller.",
                            sequence_id,
                            window_index);
                    }
                }
                else
                {
                    test_event(
                        _event_error,
                        "automation:cui_send_button_press: %d- ERROR window %d doesn't contain a screen.",
                        sequence_id,
                        window_index);
                }
            }

            if (resolved_controller != k_no_controller)
            {
                s_event_record event_record;
                event_record.controller = resolved_controller;
                event_record.type = event_type;
                event_record.event_value = 255;
                event_record.component = component;
                window_manager_get()->handle_global_controller_event(&event_record);
            }
        }
        else
        {
            test_event(
                _event_error,
                "automation:cui_send_button_press: %d- ERROR controller component '%s' unknown.  valid names area, b, x, y, black, white, left_trigger, right_trigger, up, down, left, right, start, back",
                sequence_id,
                button_text);
        }
    }
    else
    {
        test_event(
            _event_error,
            "automation:cui_send_button_press: %d- ERROR must specify either a valid controller index (0-3) or a valid window index (0-4) but not both.",
            sequence_id);
    }
}

void test_auto_cui_invoke_list_item_by_string_id(long sequence_id, long window_index, long list_name, long component_name, long property_name, long value)
{
    s_cui_property_value property_value;
    property_value.type = _cui_property_type_string_id;
    property_value.string_id_value = value;
    char const * command_name = "cui_invoke_list_item_by_string_id";
    test_auto_cui_invoke_list_item_internal(
        command_name,
        sequence_id,
        window_index,
        list_name,
        component_name,
        property_name,
        "string_id",
        &property_value);
}

void test_auto_cui_invoke_list_item_by_long(long sequence_id, long window_index, long list_name, long component_name, long property_name, long value)
{
    s_cui_property_value property_value;
    property_value.type = _cui_property_type_long;
    property_value.long_value = value;
    char const * command_name = "cui_invoke_list_item_by_long";
    test_auto_cui_invoke_list_item_internal(
        command_name,
        sequence_id,
        window_index,
        list_name,
        component_name,
        property_name,
        "long",
        &property_value);
}

void test_auto_cui_invoke_list_item_by_boolean(long sequence_id, long window_index, long list_name, long component_name, long property_name, bool value)
{
    s_cui_property_value property_value;
    property_value.type = _cui_property_type_bool;
    property_value.bool_value = value;
    char const * command_name = "cui_invoke_list_item_by_boolean";
    test_auto_cui_invoke_list_item_internal(
        command_name,
        sequence_id,
        window_index,
        list_name,
        component_name,
        property_name,
        "bool",
        &property_value);
}

void test_auto_cui_invoke_list_item_by_text(long sequence_id, long window_index, long list_name, long component_name, long property_name, char const * value)
{
    s_cui_property_value property_value;
    property_value.type = _cui_property_type_const_char_ptr;
    *reinterpret_cast<char const **>(property_value.storage) = value;
    char const * command_name = "cui_invoke_list_item_by_text";
    test_auto_cui_invoke_list_item_internal(
        command_name,
        sequence_id,
        window_index,
        list_name,
        component_name,
        property_name,
        "char*",
        &property_value);
}

void test_auto_cui_invoke_list_item_internal(
    char const * command_name,
    long sequence_id,
    long window_index,
    long list_name,
    long component_name,
    long property_name,
    char const * type_name,
    s_cui_property_value * target_value)
{
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    c_cui_screen_widget * active_screen = screen_manager->get_active(static_cast<e_window_index>(window_index));
    if (active_screen != NULL)
    {
        c_cui_component * component = test_auto_find_component_by_name(active_screen, component_name);
        if (component != NULL)
        {
            long property_index = component->get_property_index(property_name);
            if (property_index != NONE)
            {
                s_cui_property_description property_description;
                if (component->get_property_description(property_index, &property_description))
                {
                    if (component_property_type_is_comparable(static_cast<e_cui_property_type>(property_description.type), target_value->type))
                    {
                        bool found = false;
                        for (long element_index = 0; element_index < component->get_property_element_count(property_index); element_index++)
                        {
                            s_cui_property_value element_value;
                            if (component->get_property_element(property_index, element_index, &element_value))
                            {
                                if (component_property_equals(target_value, &element_value))
                                {
                                    test_auto_invoke_list_item_by_index_internal(sequence_id, command_name, active_screen, list_name, element_index);
                                    found = true;
                                    break;
                                }
                            }
                            else
                            {
                                test_event(
                                    _event_error,
                                    "automation:%s: %d- ERROR couldn't retrieve property %s[%d] from component %s",
                                    command_name,
                                    sequence_id,
                                    string_id_get(property_name),
                                    element_index,
                                    string_id_get(component_name));
                            }
                        }

                        if (!found)
                        {
                            test_event(
                                _event_warning,
                                "automation:%s: %d- ERROR component %s, property %s, value not found",
                                command_name,
                                sequence_id,
                                string_id_get(component_name),
                                string_id_get(property_name));
                        }
                    }
                    else
                    {
                        test_event(
                            _event_error,
                            "automation:%s: %d- ERROR component %s, property %s was a %s, not a %s",
                            command_name,
                            sequence_id,
                            string_id_get(component_name),
                            string_id_get(property_name),
                            get_property_type_name(static_cast<e_cui_property_type>(property_description.type)),
                            get_property_type_name(target_value->type));
                    }
                }
                else
                {
                    test_event(
                        _event_error,
                        "automation:%s: %d- ERROR couldn't retrieve property description from component %s for property %s",
                        command_name,
                        sequence_id,
                        string_id_get(component_name),
                        string_id_get(property_name));
                }
            }
            else
            {
                test_event(
                    _event_error,
                    "automation:%s: %d- ERROR component %s doesn't have property %s",
                    command_name,
                    sequence_id,
                    string_id_get(component_name),
                    string_id_get(property_name));
            }
        }
        else
        {
            test_event(
                _event_error,
                "automation:%s: %d- ERROR list %s not found",
                command_name,
                sequence_id,
                string_id_get(component_name));
        }
    }

    test_event(_event_message, "automation:%s: %d- DONE", command_name, sequence_id);
}

void test_auto_invoke_list_item_by_index_internal(long sequence_id, char const * command_name, c_cui_screen_widget * cui_screen, long list_name, long item_index)
{
    assert_decomp(cui_screen, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 808);

    c_cui_component * list_component = test_auto_find_component_by_name(cui_screen, list_name);
    if (list_component != NULL)
    {
        c_list_widget * list_widget = cui_dynamic_cast<c_list_widget *>(list_component);
        if (list_widget != NULL)
        {
            c_cui_screen_manager * screen_manager = cui_screen_manager_get();
            c_cui_update_context update_context(screen_manager->get_milliseconds(), screen_manager, cui_screen);
            list_widget->set_selected_item_index(item_index);
            screen_manager->update_all();
            list_widget->test_activate_selected_item(&update_context, cui_screen->get_controller_index());
        }
        else
        {
            test_event(
                _event_error,
                "automation:%s: %d- ERROR list %s not found",
                command_name,
                sequence_id,
                string_id_get(list_name));
        }
    }
    else
    {
        test_event(
            _event_error,
            "automation:%s: %d- ERROR list %s not found",
            command_name,
            sequence_id,
            string_id_get(list_name));
    }
}

c_cui_component * test_auto_find_component_by_name(c_cui_component * component, long component_name)
{
    c_cui_component * result = NULL;
    if (component->get_name() == component_name)
    {
        result = component;
    }
    else
    {
        for (c_cui_component * child = component->get_first_child();
            child != NULL;
            child = component->get_next_child(child))
        {
            c_cui_component * found = test_auto_find_component_by_name(child, component_name);
            if (found != NULL)
            {
                result = found;
                break;
            }
        }
    }

    return result;
}

unsigned __int64 get_xuid_from_string(char const * xuid_string)
{
    unsigned __int64 xuid = 0;
    char format_string[64];
    csstrnzcpy(format_string, "%I64x", sizeof(format_string));
    sscanf(xuid_string, format_string, &xuid);
    return xuid;
}

void test_create_content_item_slayer(void)
{
}

void test_create_content_item_screenshot(void)
{
}

void test_create_content_blf_screenshot(char const * filename, char const * display_name)
{
    assert_decomp(filename, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1061);
    assert_decomp(display_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1062);

    wchar_t display_name_wide[k_content_item_display_string_length];
    s_blf_saved_screenshot context;
    s_blf_chunk_end_of_file eof_chunk;
    s_content_item_metadata * metadata = &reinterpret_cast<s_blf_chunk_content_header *>(&context.saved_game_file.start_of_file + 1)->metadata;

    utf8_string_to_wchar_string(reinterpret_cast<utf8 const *>(display_name), display_name_wide, NUMBEROF(display_name_wide), NULL);

    content_item_metadata_set_defaults(metadata);
    content_item_metadata_set_file_information(metadata, _content_item_type_screenshot, sizeof(context));
    content_item_metadata_set_display_information(metadata, display_name_wide, L"");
    content_item_metadata_create(metadata, _controller_0);
    metadata->general.gui_game_mode = _gui_game_mode_campaign_lobby;
    metadata->general.game_mode = _game_mode_campaign;
    metadata->campaign.campaign_id = 1;
    metadata->campaign.difficulty = _campaign_difficulty_level_easy;
    metadata->campaign.metagame_scoring = _campaign_metagame_scoring_none;

    context.data.data_size = 0;
    eof_chunk.authentication_data_size = sizeof(context);
    c_file_reference batch(filename, _permission_write_bit);
    file_write(&batch, sizeof(context), &context);
    file_write(&batch, sizeof(eof_chunk), &eof_chunk);
}

void test_create_content_blf_film(char const * filename, char const * display_name)
{
    assert_decomp(filename, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1095);
    assert_decomp(display_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1096);

    wchar_t display_name_wide[k_content_item_display_string_length];
    s_blf_saved_film film_blf;
    s_blf_chunk_end_of_file eof_chunk;
    s_content_item_metadata * metadata = &reinterpret_cast<s_blf_chunk_content_header *>(&film_blf.start_of_file + 1)->metadata;

    utf8_string_to_wchar_string(reinterpret_cast<utf8 const *>(display_name), display_name_wide, NUMBEROF(display_name_wide), NULL);

    content_item_metadata_set_defaults(metadata);
    content_item_metadata_set_file_information(metadata, _content_item_type_film, sizeof(film_blf));
    content_item_metadata_set_display_information(metadata, display_name_wide, L"");
    content_item_metadata_create(metadata, _controller_0);
    metadata->general.gui_game_mode = _gui_game_mode_campaign_lobby;
    metadata->general.game_mode = _game_mode_survival;
    metadata->firefight.difficulty = _campaign_difficulty_level_easy;

    eof_chunk.authentication_data_size = sizeof(film_blf);
    c_file_reference file_ref(filename, _permission_write_bit);
    file_write(&file_ref, sizeof(film_blf), &film_blf);
    file_write(&file_ref, sizeof(eof_chunk), &eof_chunk);
}

void test_create_content_blf_film_clip(char const * filename, char const * display_name)
{
    assert_decomp(filename, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1125);
    assert_decomp(display_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1126);

    wchar_t display_name_wide[k_content_item_display_string_length];
    s_blf_saved_film film_blf;
    s_blf_chunk_end_of_file eof_chunk;
    s_content_item_metadata * metadata = &reinterpret_cast<s_blf_chunk_content_header *>(&film_blf.start_of_file + 1)->metadata;

    utf8_string_to_wchar_string(reinterpret_cast<utf8 const *>(display_name), display_name_wide, NUMBEROF(display_name_wide), NULL);

    content_item_metadata_set_defaults(metadata);
    content_item_metadata_set_file_information(metadata, _content_item_type_film_clip, sizeof(film_blf));
    content_item_metadata_set_display_information(metadata, display_name_wide, L"");
    content_item_metadata_create(metadata, _controller_0);
    metadata->general.gui_game_mode = _gui_game_mode_campaign_lobby;
    metadata->general.game_mode = _game_mode_survival;
    metadata->firefight.difficulty = _campaign_difficulty_level_easy;
    film_blf.film_header.m_is_film_clip = true;

    eof_chunk.authentication_data_size = sizeof(film_blf);
    c_file_reference file_ref(filename, _permission_write_bit);
    file_write(&file_ref, sizeof(film_blf), &film_blf);
    file_write(&file_ref, sizeof(eof_chunk), &eof_chunk);
}

void test_create_content_blf_game_variant(char const * filename, char const * display_name)
{
    (void)filename;
    (void)display_name;
}

void test_create_content_blf_map_variant(char const * filename, char const * display_name)
{
    assert_decomp(filename, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1191);
    assert_decomp(display_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1192);

    wchar_t mode[k_content_item_display_string_length];
    s_blffile_map_variant map_variant_blf;
    s_content_item_metadata * metadata = &reinterpret_cast<s_blf_chunk_content_header *>(&map_variant_blf.start_of_file + 1)->metadata;

    utf8_string_to_wchar_string(reinterpret_cast<utf8 const *>(display_name), mode, NUMBEROF(mode), NULL);

    c_map_variant map_variant;
    map_variant.set_name(mode);
    map_variant_blf.variant.encode_from(&map_variant);

    content_item_metadata_set_defaults(metadata);
    content_item_metadata_set_file_information(metadata, _content_item_type_map_variant, sizeof(map_variant_blf));
    content_item_metadata_set_display_information(metadata, mode, L"");
    content_item_metadata_create(metadata, _controller_0);
    metadata->general.gui_game_mode = _gui_game_mode_map_editor_lobby;
    metadata->general.game_mode = _game_mode_multiplayer;
    metadata->general.game_engine_type = static_cast<e_game_engine_type>(1);

    c_file_reference file(filename, _permission_write_bit);
    file_write(&file, sizeof(map_variant_blf), &map_variant_blf);
}

void test_player_appearance_encode_for_sneakernet(void)
{
    e_controller_index controller_index = controller_get_first_signed_in_controller_with_real_profile();
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface const * stream = controller->get_player_profile_interface();
        s_player_appearance appearance;
        memset(&appearance, 0, sizeof(appearance));
        stream->get_player_appearance(&appearance);

        c_static_string<256> next;
        unsigned __int64 player_xuid = controller->get_player_xuid();
        player_appearance_encode_for_sneakernet(&appearance, &player_xuid, &next);
        output_message("player appearance sneakernet string: %s", next.get_string());
    }
    else
    {
        test_event(_event_warning, "test: couldn't find signed in controller");
    }
}

void test_player_appearance_decode_from_sneakernet(char const * encoded_string)
{
    s_player_appearance appearance;
    c_static_string<256> top(encoded_string);
    if (player_appearance_decode_from_sneakernet(&top, NULL, &appearance))
    {
        e_controller_index controller_index = controller_get_first_signed_in_controller_with_real_profile();
        if (VALID_CONTROLLER(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            profile->set_player_appearance(&appearance, false);
            output_message("player appearance set");
        }
        else
        {
            test_event(_event_warning, "test: couldn't find signed in controller");
        }
    }
    else
    {
        test_event(_event_warning, "test: player appearance couldn't be decoded from string");
    }
}

bool parse_button_text(char const * button_text, e_event_type * out_event_type, e_controller_component * out_controller_component)
{
    *out_event_type = _event_type_none;
    *out_controller_component = static_cast<e_controller_component>(-1);

    c_static_wchar_string<256> button_name;
    button_name.set_char(button_text);

    if (button_name.is_equal(L"a"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_a;
    }
    else if (button_name.is_equal(L"b"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_b;
    }
    else if (button_name.is_equal(L"x"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_x;
    }
    else if (button_name.is_equal(L"y"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_y;
    }
    else if (button_name.is_equal(L"black"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_right_shoulder;
    }
    else if (button_name.is_equal(L"white"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_left_shoulder;
    }
    else if (button_name.is_equal(L"left_shoulder"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_left_shoulder;
    }
    else if (button_name.is_equal(L"right_shoulder"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_right_shoulder;
    }
    else if (button_name.is_equal(L"left_trigger"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_left_trigger;
    }
    else if (button_name.is_equal(L"right_trigger"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_right_trigger;
    }
    else if (button_name.is_equal(L"start"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_start;
    }
    else if (button_name.is_equal(L"back"))
    {
        *out_event_type = _event_type_button_press;
        *out_controller_component = _controller_component_button_back;
    }
    else if (button_name.is_equal(L"up"))
    {
        *out_event_type = _event_type_tab_up;
    }
    else if (button_name.is_equal(L"down"))
    {
        *out_event_type = _event_type_tab_down;
    }
    else if (button_name.is_equal(L"left"))
    {
        *out_event_type = _event_type_tab_left;
    }
    else if (button_name.is_equal(L"right"))
    {
        *out_event_type = _event_type_tab_right;
    }

    return *out_event_type != _event_type_none;
}

bool component_property_type_is_comparable(e_cui_property_type type_a, e_cui_property_type type_b)
{
    bool comparable = false;
    comparable = comparable || (type_a == type_b);
    comparable = comparable || cui_property_editor_can_convert(type_a, type_b);
    comparable = comparable || (component_property_type_is_string(type_a) && component_property_type_is_string(type_b));
    return comparable;
}

bool component_property_type_is_string(e_cui_property_type type)
{
    return type == _cui_property_type_const_char_ptr
        || type == _cui_property_type_const_wchar_ptr
        || type == _cui_property_type_const_utf8_ptr;
}

bool component_property_equals(s_cui_property_value * value_a, s_cui_property_value * value_b)
{
    bool equal = false;
    s_cui_property_value value_a_as_b;
    if (cui_property_editor_convert(value_a, value_b->type, &value_a_as_b))
    {
        value_a = NULL;
        assert_decomp(value_b->type == value_a_as_b.type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1346);
        equal = equal || (value_b->type == _cui_property_type_string_id && value_a_as_b.string_id_value == value_b->string_id_value);
        equal = equal || (value_b->type == _cui_property_type_long && value_a_as_b.long_value == value_b->long_value);
        equal = equal || (value_b->type == _cui_property_type_bool && value_a_as_b.bool_value == value_b->bool_value);
        equal = equal || (value_b->type == _cui_property_type_real && value_a_as_b.real_value == value_b->real_value);
    }
    else if (component_property_type_is_string(value_a->type) && component_property_type_is_string(value_b->type))
    {
        c_static_wchar_string<256> value_string_a;
        c_static_wchar_string<256> value_string_b;
        if (component_property_get_string(value_a, &value_string_a) && component_property_get_string(value_b, &value_string_b))
        {
            equal = value_string_a.is_equal(value_string_b.get_string(), false);
        }
    }
    return equal;
}

bool component_property_get_string(s_cui_property_value * value_a, c_static_wchar_string<256> * out_string)
{
    assert_decomp(component_property_type_is_string(value_a->type), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\test\\test_functions.cpp", 1316);
    return cui_property_editor_to_string(value_a, out_string->get_buffer(), 256);
}

char const * get_property_type_name(e_cui_property_type type)
{
    char const * result = NULL;
    switch (type)
    {
    case _cui_property_type_bool:
        result = "bool";
        break;
    case _cui_property_type_long:
        result = "long";
        break;
    case _cui_property_type_real:
        result = "real";
        break;
    case _cui_property_type_const_wchar_ptr:
        result = "wchar*";
        break;
    case _cui_property_type_component_ptr:
        result = "component*";
        break;
    case _cui_property_type_tag_reference:
        result = "tag_reference";
        break;
    case _cui_property_type_string_id:
        result = "string_id";
        break;
    case _cui_property_type_argb_color:
        result = "argb_color";
        break;
    case _cui_property_type_qword:
        result = "qword";
        break;
    case _cui_property_type_player_configuration_ptr:
        result = "player_configuration*";
        break;
    case _cui_property_type_emblem_info:
        result = "emblem_info";
        break;
    case _cui_property_type_player_identifier:
        result = "player_identifier";
        break;
    case _cui_property_type_const_char_ptr:
        result = "char*";
        break;
    case _cui_property_type_const_utf8_ptr:
        result = "utf8*";
        break;
    default:
        result = "unknown";
        break;
    }
    return result;
}
